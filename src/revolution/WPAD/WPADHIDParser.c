#include <revolution/OS.h>
#include <revolution/WPAD.h>
#include <revolution/WPAD/WPADInternal.h>
#include <revolution/WPAD/debug_msg.h>

#include <string.h>

// Report handlers, indexed by report ID - 0x20.
void __a1_20_status_report(u8 chan, u8* p_rpt);
void __a1_21_user_data(u8 chan, u8* p_rpt);
void __a1_22_ack(u8 chan, u8* p_rpt);
void __parse_dpd_data(WPADStatusEx** ppStatus, s32 dpdCommand, u8* pData,
                      s32 length);
void __a1_30_data_type(u8 chan, u8* p_rpt);
void __a1_31_data_type(u8 chan, u8* p_rpt);
void __a1_32_data_type(u8 chan, u8* p_rpt);
void __a1_33_data_type(u8 chan, u8* p_rpt);
void __a1_34_data_type(u8 chan, u8* p_rpt);
void __a1_35_data_type(u8 chan, u8* p_rpt);
void __a1_36_data_type(u8 chan, u8* p_rpt);
void __a1_37_data_type(u8 chan, u8* p_rpt);
void __a1_3d_data_type(u8 chan, u8* p_rpt);
void __a1_3e_data_type(u8 chan, u8* p_rpt);
void __a1_3f_data_type(u8 chan, u8* p_rpt);
void __a1_unused_report(u8 chan, u8* p_rpt);

void (*__a1_input_reports_array[0x20])(u8, u8*) = {
    __a1_20_status_report, __a1_21_user_data,    __a1_22_ack,         __a1_unused_report,
    __a1_unused_report,    __a1_unused_report,   __a1_unused_report,  __a1_unused_report,
    __a1_unused_report,    __a1_unused_report,   __a1_unused_report,  __a1_unused_report,
    __a1_unused_report,    __a1_unused_report,   __a1_unused_report,  __a1_unused_report,
    __a1_30_data_type,     __a1_31_data_type,    __a1_32_data_type,   __a1_33_data_type,
    __a1_34_data_type,     __a1_35_data_type,    __a1_36_data_type,   __a1_37_data_type,
    __a1_unused_report,    __a1_unused_report,   __a1_unused_report,  __a1_unused_report,
    __a1_unused_report,    __a1_3d_data_type,    __a1_3e_data_type,   __a1_3f_data_type,
};

u8 _retryCnt[WPAD_MAX_CONTROLLERS];

extern u8 checkBuffer[];
extern u8 checkInvalidData[];
void WPADiDecode(s32 chan, u8* pSrc, s32 len, s32 mode);

void __a1_36_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p;
    WPADStatusEx* pStatus;
    u8* pBuf;
    BOOL enabled = OSDisableInterrupts();
    s32 i;

    p = _wpdcb[chan];
    pBuf = p->rxBufs[p->rxBufIndex];
    pStatus = (WPADStatusEx*)pBuf;
    for (i = 0; i < RX_BUFFER_SIZE; i += 8) {
        pBuf[i + 0] = 0;
        pBuf[i + 1] = 0;
        pBuf[i + 2] = 0;
        pBuf[i + 3] = 0;
        pBuf[i + 4] = 0;
        pBuf[i + 5] = 0;
        pBuf[i + 6] = 0;
        pBuf[i + 7] = 0;
    }
    pStatus->button = (p_rpt[1] | (p_rpt[2] << 8)) & 0x9F1F;
    pStatus->err = -4;
    pStatus->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;
    memcpy(checkBuffer, p_rpt + 0xD, 9);
    WPADiDecode(chan, p_rpt + 0xD, 9, 0);
    if (p->wpInfo.attach && memcmp(checkBuffer, checkInvalidData, 9) == 0 && pStatus->err == 0) {
        pStatus->err = -7;
    }
    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}

void abortInitExtension(s32 chan, s32 result) {
    WPADCB* p = _wpdcb[chan];
    s32 err;

    if (result == 0) {
        return;
    }

    WPADiClearQueue(&p->extCmdQueue);

    if (result == -1) {
        err = 0xFD;
    } else if (p->wpInfo.attach) {
        if (_retryCnt[chan]++ < 0x20) {
            p = _wpdcb[chan];
            WPADiClearQueue(&p->extCmdQueue);
            WPADiSendSetReportType(&p->extCmdQueue, p->dataFormat, abortInitExtension);
            WPADiSendWriteDataCmd(&p->extCmdQueue, 0x55, 0x04A400F0, abortInitExtension);
            WPADiSendWriteDataCmd(&p->extCmdQueue, 0x00, 0x04A400FB, abortInitExtension);
            WPADiSendReadData(&p->extCmdQueue, p->wmReadDataBuf, 2, 0x04A400FE, abortInitExtension);
            return;
        }
        err = 0xFC;
    } else {
        WPADiSendSetReportType(&p->extCmdQueue, p->dataFormat, NULL);
        return;
    }

    p->devType = err;
    if (p->extensionCB != NULL) {
        p->extensionCB(chan, err);
    }
}

s32 WPADiHIDParser(u8 chan, u8* p_rpt) {
    BOOL enabled;
    s32 result = 0;

    if (*p_rpt >= 0x20 && *p_rpt <= 0x3F) {
        enabled = OSDisableInterrupts();
        __a1_input_reports_array[*p_rpt - 0x20](chan, p_rpt);
        OSRestoreInterrupts(enabled);
        WPADiExcludeButton(chan);
        WPADiCopyOut(chan);
    } else {
        result = -1;
    }

    return result;
}

void __a1_30_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p;
    u8* pBuf;
    BOOL enabled = OSDisableInterrupts();
    s32 i;

    p = _wpdcb[chan];
    pBuf = p->rxBufs[p->rxBufIndex];

    for (i = 0; i < RX_BUFFER_SIZE; i += 8) {
        pBuf[i + 0] = 0;
        pBuf[i + 1] = 0;
        pBuf[i + 2] = 0;
        pBuf[i + 3] = 0;
        pBuf[i + 4] = 0;
        pBuf[i + 5] = 0;
        pBuf[i + 6] = 0;
        pBuf[i + 7] = 0;
    }

    ((WPADStatusEx*)pBuf)->button = (p_rpt[1] | (p_rpt[2] << 8)) & 0x9F1F;

    if (p->dataFormat == 0) {
        ((WPADStatusEx*)pBuf)->err = 0;
    } else {
        ((WPADStatusEx*)pBuf)->err = -4;
    }

    ((WPADStatusEx*)pBuf)->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;
    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}

void __a1_31_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p = _wpdcb[chan];
    u8* pBuf = p->rxBufs[p->rxBufIndex];
    WPADStatusEx* pStatus = (WPADStatusEx*)pBuf;
    s16 accX;
    s16 accY;
    s16 accZ;
    BOOL enabled;
    s32 i;

    for (i = 0; i < RX_BUFFER_SIZE; i += 8) {
        pBuf[i + 0] = 0;
        pBuf[i + 1] = 0;
        pBuf[i + 2] = 0;
        pBuf[i + 3] = 0;
        pBuf[i + 4] = 0;
        pBuf[i + 5] = 0;
        pBuf[i + 6] = 0;
        pBuf[i + 7] = 0;
    }

    pStatus->button = (p_rpt[1] | (p_rpt[2] << 8)) & 0x9F1F;

    if (p->dataFormat <= 1) {
        pStatus->err = 0;
    } else {
        pStatus->err = -4;
    }

    pStatus->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;

    accX = (s16)(p_rpt[3] << 2);
    accX &= ~3;
    accX |= (p_rpt[1] >> 5) & 3;
    pStatus->accX = accX - p->devConfig.accX0g;

    accY = (s16)(p_rpt[4] << 2);
    accY &= ~3;
    accY |= (p_rpt[2] >> 4) & 2;
    pStatus->accY = accY - p->devConfig.accY0g;

    accZ = (s16)(p_rpt[5] << 2);
    accZ &= ~3;
    accZ |= (p_rpt[2] >> 5) & 2;
    pStatus->accZ = accZ - p->devConfig.accZ0g;

    enabled = OSDisableInterrupts();
    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}

void __a1_33_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p = _wpdcb[chan];
    u8* pBuf = p->rxBufs[p->rxBufIndex];
    WPADStatusEx* pStatus = (WPADStatusEx*)pBuf;
    s16 accX;
    s16 accY;
    s16 accZ;
    BOOL enabled;
    s32 i;

    for (i = 0; i < RX_BUFFER_SIZE; i += 8) {
        pBuf[i + 0] = 0;
        pBuf[i + 1] = 0;
        pBuf[i + 2] = 0;
        pBuf[i + 3] = 0;
        pBuf[i + 4] = 0;
        pBuf[i + 5] = 0;
        pBuf[i + 6] = 0;
        pBuf[i + 7] = 0;
    }

    pStatus->button = (p_rpt[1] | (p_rpt[2] << 8)) & 0x9F1F;

    if (p->dataFormat <= 2) {
        pStatus->err = 0;
    } else {
        pStatus->err = -4;
    }

    pStatus->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;

    accX = (s16)(p_rpt[3] << 2);
    accX &= ~3;
    accX |= (p_rpt[1] >> 5) & 3;
    pStatus->accX = accX - p->devConfig.accX0g;

    accY = (s16)(p_rpt[4] << 2);
    accY &= ~3;
    accY |= (p_rpt[2] >> 4) & 2;
    pStatus->accY = accY - p->devConfig.accY0g;

    accZ = (s16)(p_rpt[5] << 2);
    accZ &= ~3;
    accZ |= (p_rpt[2] >> 5) & 2;
    pStatus->accZ = accZ - p->devConfig.accZ0g;

    __parse_dpd_data(&pStatus, p->currentDpdCommand, p_rpt + 6, 12);

    enabled = OSDisableInterrupts();
    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}

// Data report handlers that do nothing.
void __a1_34_data_type(u8 chan, u8* p_rpt) {}
void __a1_3d_data_type(u8 chan, u8* p_rpt) {}
void __a1_unused_report(u8 chan, u8* p_rpt) {}

extern u8 _devMode[WPAD_MAX_CONTROLLERS];
extern u8 _devType[WPAD_MAX_CONTROLLERS * 2];
void WPADiCreateKey(s32 chan);
void WPADiCreateKeyFor3rd(s32 chan);

void getGameInfo(s32 chan, s32 result, u8 index) {
    WPADCB* p = _wpdcb[chan];
    u8* pData = p->wmReadDataPtr;
    s32 i;
    u32 sum = 0;

    if (result == 0) {
        for (i = 0; i < 47; i++) {
            sum += pData[i];
        }

        if (pData[0x2F] == (u8)(sum + WPAD_CONFIG_BLOCK_CHECKSUM_BIAS)) {
            memcpy(&p->gameInfo, pData, sizeof(WPADGameInfo));
            p->UNK_0x38[index] = 0;
        } else {
            p->UNK_0x38[index] = -4;
        }
    }
}

void getExtType(s32 chan, s32 result) {
    WPADCB* p = _wpdcb[chan];
    u8* pData = p->wmReadDataPtr;
    WPADCommandQueue* pQueue = &p->extCmdQueue;
    u8 devType;

    if (result == 0) {
        _devMode[chan] = pData[0];
        switch (pData[1]) {
        case 0:
            _devType[chan] = WPAD_DEV_FREESTYLE;
            break;
        case 1:
            _devType[chan] = WPAD_DEV_CLASSIC;
            break;
        default:
            _devType[chan] = WPAD_DEV_FUTURE;
            break;
        }

        if (_devType[chan] == WPAD_DEV_CLASSIC) {
            if (_devMode[chan] < WPAD_DEV_MODE_CLASSIC_REDUCED || _devMode[chan] > WPAD_DEV_MODE_CLASSIC_STANDARD) {
                _devType[chan] = WPAD_DEV_NOT_SUPPORTED;
            }
        }

        DEBUGPrint("type : %d\n", _devType[chan]);
        DEBUGPrint("mode : %d\n", _devMode[chan]);

        devType = _devType[chan];
        if (devType == WPAD_DEV_FUTURE || devType == WPAD_DEV_NOT_SUPPORTED) {
            p->devType = devType;
            p->devMode = _devMode[chan];
            if (p->extensionCB != NULL) {
                p->extensionCB(chan, p->devType);
            }
        } else if (devType == WPAD_DEV_FREESTYLE || devType == WPAD_DEV_CLASSIC) {
            WPADiSendWriteDataCmd(pQueue, 0xAA, WM_REG_EXTENSION_F0, abortInitExtension);
            WPADiCreateKey(chan);
            WPADiSendWriteData(pQueue, p->encryptionKey, 6, WM_REG_EXTENSION_40, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[6], 6, WM_REG_EXTENSION_40 + 6, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[12], 4, WM_REG_EXTENSION_40 + 12, abortInitExtension);
            WPADiSendReadData(pQueue, p->wmReadDataBuf, 0x20, WM_REG_EXTENSION_CONFIG, p->extensionCB);
        } else {
            WPADiSendWriteDataCmd(pQueue, 0xAA, WM_REG_EXTENSION_F0, abortInitExtension);
            WPADiCreateKeyFor3rd(chan);
            WPADiSendWriteData(pQueue, p->encryptionKey, 6, WM_REG_EXTENSION_40, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[6], 6, WM_REG_EXTENSION_40 + 6, abortInitExtension);
            WPADiSendWriteData(pQueue, &p->encryptionKey[12], 4, WM_REG_EXTENSION_40 + 12, abortInitExtension);
            WPADiSendReadData(pQueue, p->wmReadDataBuf, 0x20, WM_REG_EXTENSION_CONFIG, p->extensionCB);
        }
    } else {
        p->devType = WPAD_DEV_NOT_SUPPORTED;
        p->devMode = WPAD_DEV_MODE_NORMAL;
    }
}
