#include <revolution/OS.h>
#include <revolution/WPAD.h>
#include <revolution/WPAD/WPADInternal.h>
#include <revolution/WPAD/debug_msg.h>

#include <string.h>

#include <decomp/decomp.h>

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

void __a1_32_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p;
    WPADStatusEx* pStatus;
    WPADFSStatus* pFS;
    WPADCLStatus* pCL;
    u8* pBuf;
    BOOL enabled;
    s32 i;
    s16 x, y;

    enabled = OSDisableInterrupts();
    p = _wpdcb[chan];
    pStatus = (WPADStatusEx*)p->rxBufs[p->rxBufIndex];
    pBuf = (u8*)pStatus;
    for (i = 0; i < RX_BUFFER_SIZE; i += 8) {
        pBuf[i] = 0;
        pBuf[i + 1] = 0;
        pBuf[i + 2] = 0;
        pBuf[i + 3] = 0;
        pBuf[i + 4] = 0;
        pBuf[i + 5] = 0;
        pBuf[i + 6] = 0;
        pBuf[i + 7] = 0;
    }

    pStatus->button = (p_rpt[1] | (p_rpt[2] << 8)) & 0x9F1F;

    if (p->dataFormat == 0 || p->dataFormat == 3 || p->dataFormat == 6) {
        pStatus->err = 0;
    } else {
        pStatus->err = WPAD_ERR_INVALID;
    }

    pStatus->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;

    memcpy(checkBuffer, p_rpt + 3, 8);
    WPADiDecode(chan, p_rpt + 3, 8, 0);

    if (p->wpInfo.attach) {
        if (p->devType == WPAD_DEV_FREESTYLE) {
            pFS = (WPADFSStatus*)p->rxBufs[p->rxBufIndex];
            pFS->fsStickX = p_rpt[3];
            pFS->fsStickY = p_rpt[4];
            pFS->fsAccX = (((p_rpt[5] << 2) & ~3) | ((p_rpt[8] >> 2) & 3)) - p->extConfig.u.fs.accX0g;
            pFS->fsAccY = (((p_rpt[6] << 2) & ~3) | ((p_rpt[8] >> 4) & 3)) - p->extConfig.u.fs.accY0g;
            pFS->fsAccZ = (((p_rpt[7] << 2) & ~3) | ((p_rpt[8] >> 6) & 3)) - p->extConfig.u.fs.accZ0g;
            pFS->button |= (u16)(((u16)(~p_rpt[8]) << 13) & 0x6000);

            if (!p->calibrated) {
                p->calibrated = 1;
                p->extConfig.u.fs.stickXCenter = pFS->fsStickX;
                p->extConfig.u.fs.stickYCenter = pFS->fsStickY;
            }

            x = (s16)((u8)pFS->fsStickX - (u8)p->extConfig.u.fs.stickXCenter);
            y = (s16)((u8)pFS->fsStickY - (u8)p->extConfig.u.fs.stickYCenter);

            if (x < -0x80) {
                pFS->fsStickX = -0x80;
            } else if (x > 0x7F) {
                pFS->fsStickX = 0x7F;
            } else {
                pFS->fsStickX = (s8)x;
            }

            if (y < -0x80) {
                pFS->fsStickY = -0x80;
            } else if (y > 0x7F) {
                pFS->fsStickY = 0x7F;
            } else {
                pFS->fsStickY = (s8)y;
            }
        } else if (p->devType == WPAD_DEV_CLASSIC) {
            switch (p->devMode) {
            case 1:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                pCL->clLStickX = (s16)(((p_rpt[3] & 0x3F) << 4) - 0x200);
                pCL->clLStickY = (s16)(((p_rpt[4] & 0x3F) << 4) - 0x200);
                pCL->clRStickX = (s16)((((p_rpt[3] >> 3) & 0x18) | ((p_rpt[4] >> 5) & 6) | ((p_rpt[5] >> 7) & 1)) << 5) - 0x200;
                pCL->clRStickY = (s16)(((p_rpt[5] & 0x1F) << 5) - 0x200);
                pCL->clTriggerL = (u8)((((p_rpt[5] >> 2) & 0x18) | ((p_rpt[6] >> 5) & 7)) << 3);
                pCL->clTriggerR = (u8)((p_rpt[6] & 0x1F) << 3);
                pCL->clButton = (u16)(((p_rpt[7] << 8) | p_rpt[8]) ^ 0xFFFF);
                break;
            case 2:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                pCL->clLStickX = (s16)((((p_rpt[3] << 2) & ~3) | (p_rpt[7] & 3)) - 0x200);
                pCL->clRStickX = (s16)((((p_rpt[4] << 2) & ~3) | ((p_rpt[7] >> 2) & 3)) - 0x200);
                pCL->clLStickY = (s16)((((p_rpt[5] << 2) & ~3) | ((p_rpt[7] >> 4) & 3)) - 0x200);
                pCL->clRStickY = (s16)((((p_rpt[6] << 2) & ~3) | ((p_rpt[7] >> 6) & 3)) - 0x200);
                pCL->clTriggerL = p_rpt[8];
                pCL->clTriggerR = p_rpt[9];
                pCL->clButton = (u16)(((p_rpt[10] << 8) | p_rpt[11]) ^ 0xFFFF);
                break;
            case 3:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                pCL->clLStickX = (s16)((p_rpt[3] << 2) - 0x200);
                pCL->clRStickX = (s16)((p_rpt[4] << 2) - 0x200);
                pCL->clLStickY = (s16)((p_rpt[5] << 2) - 0x200);
                pCL->clRStickY = (s16)((p_rpt[6] << 2) - 0x200);
                pCL->clTriggerL = p_rpt[7];
                pCL->clTriggerR = p_rpt[8];
                pCL->clButton = (u16)(((p_rpt[9] << 8) | p_rpt[10]) ^ 0xFFFF);
                break;
            }

            if (!p->calibrated) {
                p->calibrated = 1;
                p->extConfig.u.cl.lStickXCenter = pCL->clLStickX;
                p->extConfig.u.cl.lStickYCenter = pCL->clLStickY;
                p->extConfig.u.cl.rStickXCenter = pCL->clRStickX;
                p->extConfig.u.cl.rStickYCenter = pCL->clRStickY;
                p->extConfig.u.cl.triggerLZero = pCL->clTriggerL;
                p->extConfig.u.cl.triggerRZero = pCL->clTriggerR;
            }

            x = (s16)(pCL->clLStickX - p->extConfig.u.cl.lStickXCenter);
            y = (s16)(pCL->clLStickY - p->extConfig.u.cl.lStickYCenter);

            if (x < -0x200) {
                pCL->clLStickX = -0x200;
            } else if (x > 0x1FF) {
                pCL->clLStickX = 0x1FF;
            } else {
                pCL->clLStickX = x;
            }

            if (y < -0x200) {
                pCL->clLStickY = -0x200;
            } else if (y > 0x1FF) {
                pCL->clLStickY = 0x1FF;
            } else {
                pCL->clLStickY = y;
            }

            x = (s16)(pCL->clRStickX - p->extConfig.u.cl.rStickXCenter);
            y = (s16)(pCL->clRStickY - p->extConfig.u.cl.rStickYCenter);

            if (x < -0x200) {
                pCL->clRStickX = -0x200;
            } else if (x > 0x1FF) {
                pCL->clRStickX = 0x1FF;
            } else {
                pCL->clRStickX = x;
            }

            if (y < -0x200) {
                pCL->clRStickY = -0x200;
            } else if (y > 0x1FF) {
                pCL->clRStickY = 0x1FF;
            } else {
                pCL->clRStickY = y;
            }

            x = (s16)(pCL->clTriggerL - p->extConfig.u.cl.triggerLZero);
            y = (s16)(pCL->clTriggerR - p->extConfig.u.cl.triggerRZero);

            if (x < 0) {
                pCL->clTriggerL = 0;
            } else {
                pCL->clTriggerL = (u8)x;
            }

            if (y < 0) {
                pCL->clTriggerR = 0;
            } else {
                pCL->clTriggerR = (u8)y;
            }
        }

        if (memcmp(checkBuffer, checkInvalidData, 8) == 0) {
            if (pStatus->err == 0) {
                pStatus->err = WPAD_ERR_CORRUPTED;
            }
        }
    }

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

void getDevConfig(s32 chan, s32 result, WPADStatusEx* pStatus, u8* p_rpt);
void getExtConfig(s32 chan, s32 result);
void getExtType(s32 chan, s32 result);
void getGameInfo(s32 chan, s32 result, u8 index) DECOMP_DONT_INLINE;

void __a1_21_user_data(u8 chan, u8* p_rpt) {
    WPADCB* p;
    BOOL enabled;
    WPADStatusEx* pStatus;
    u8* pBuf;
    u16 addr;
    u16 base;
    s32 err;
    u8 len;
    s16 offset;
    s32 status;
    s32 i;

    enabled = OSDisableInterrupts();

    p = _wpdcb[chan];
    pStatus = (WPADStatusEx*)p->rxBufs[p->rxBufIndex];
    pBuf = (u8*)pStatus;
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

    err = p_rpt[3] & 0x0F;
    len = (p_rpt[3] >> 4) + 1;
    addr = (p_rpt[4] << 8) | p_rpt[5];

    if (err != 0) {
        DEBUGPrint("read error happens!\n");
        p->wmReadHadError = -1;
        if (p->cmdBlkCB != NULL) {
            if (p->extensionCB == NULL || p->extensionCB != p->cmdBlkCB) {
                p->cmdBlkCB(chan, WPAD_ERR_TRANSFER);
            }
            p->cmdBlkCB = NULL;
        }
        p->status = WPAD_ERR_OK;
    }

    base = p->wmReadAddress & 0xFFFF;
    offset = addr - base;

    if (addr >= base && addr <= base + p->wmReadLength) {
        memcpy((u8*)p->wmReadDataPtr + offset, p_rpt + 6, len);

        if (base + p->wmReadLength == addr + len) {
            DEBUGPrint("base addr: %08x\n", p->wmReadAddress);
            DEBUGPrint("length   : %d\n", p->wmReadLength);
            status = p->wmReadHadError < 0 ? (s32)WPAD_ERR_TRANSFER : (s32)WPAD_ERR_OK;

            if ((p->wmReadAddress == 0 && p->configIndex == 0) ||
                (p->wmReadAddress == 0x176C && p->configIndex == 1)) {
                getDevConfig(chan, status, pStatus, p_rpt);
            }
            if (p->wmReadAddress == WM_REG_EXTENSION_CONFIG) {
                getExtConfig(chan, status);
            }
            if (p->wmReadAddress == WM_REG_EXTENSION_DEV_MODE) {
                getExtType(chan, status);
            }
            if (p->wmReadAddress == 0x2A) {
                getGameInfo(chan, status, 0);
            }
            if (p->wmReadAddress == 0x62) {
                getGameInfo(chan, status, 1);
            }

            if (p->cmdBlkCB != NULL) {
                p->cmdBlkCB(chan, status);
                p->cmdBlkCB = NULL;
            }
            p->status = WPAD_ERR_OK;
        }
    } else {
        DEBUGPrint("received data is out of range!\n");
    }

    pStatus->err = WPAD_ERR_BUSY;
    pStatus->dev = p->devType;
    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}

// TODO(fork): 98.21% registers: err takes r24 where retail reuses r27 (p_rpt's register) and
// status takes r27 where retail reuses r28 (pStatus's); every instruction is otherwise identical.
void __a1_22_ack(u8 chan, u8* p_rpt) {
    WPADCB* p = _wpdcb[chan];
    BOOL enabled;
    u8 type;
    u8 err;
    WPADStatusEx* pStatus;
    u8* pBuf;
    s32 status;
    s32 i;

    enabled = OSDisableInterrupts();

    DEBUGPrint("Received ack!\n");

    p = _wpdcb[chan];
    pStatus = (WPADStatusEx*)p->rxBufs[p->rxBufIndex];
    pBuf = (u8*)pStatus;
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

    type = p_rpt[3];
    err = p_rpt[4];

    DEBUGPrint("ack --> report ID = %02x, error code = %d\n", type, err);

    pStatus->err = WPAD_ERR_BUSY;
    status = !err ? (s32)WPAD_ERR_OK : (s32)WPAD_ERR_TRANSFER;
    pStatus->dev = p->devType;

    if (err != 0) {
        DEBUGPrint("ack error --> report ID = %d, error code = %d\n", type, err);
    }

    if (p->lastReportID == type) {
        if (p->cmdBlkCB != NULL) {
            p->cmdBlkCB(chan, status);
            p->cmdBlkCB = NULL;
        }
        p->status = WPAD_ERR_OK;
    } else {
        DEBUGPrint("invalid ack!\n");
    }

    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}

// Data report handlers that do nothing.
void __a1_34_data_type(u8 chan, u8* p_rpt) {}
void __a1_3d_data_type(u8 chan, u8* p_rpt) {}
void __a1_unused_report(u8 chan, u8* p_rpt) {}

void __a1_35_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p;
    WPADStatusEx* pStatus;
    WPADFSStatus* pFS;
    WPADCLStatus* pCL;
    u8* pBuf;
    BOOL enabled;
    s32 i;
    s16 x, y;

    enabled = OSDisableInterrupts();
    p = _wpdcb[chan];
    pStatus = (WPADStatusEx*)p->rxBufs[p->rxBufIndex];
    pBuf = (u8*)pStatus;
    for (i = 0; i < RX_BUFFER_SIZE; i += 8) {
        pBuf[i] = 0;
        pBuf[i + 1] = 0;
        pBuf[i + 2] = 0;
        pBuf[i + 3] = 0;
        pBuf[i + 4] = 0;
        pBuf[i + 5] = 0;
        pBuf[i + 6] = 0;
        pBuf[i + 7] = 0;
    }

    pStatus->button = (p_rpt[1] | (p_rpt[2] << 8)) & 0x9F1F;

    if (p->dataFormat == 1 || p->dataFormat == 3 || p->dataFormat == 4) {
        pStatus->err = 0;
    } else {
        pStatus->err = WPAD_ERR_INVALID;
    }

    pStatus->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;
    pStatus->accX = 0;
    pStatus->accY = 0;
    pStatus->accZ = 0;

    memcpy(checkBuffer, p_rpt + 12, 16);
    WPADiDecode(chan, p_rpt + 12, 16, 0);

    if (p->wpInfo.attach) {
        if (p->devType == WPAD_DEV_FREESTYLE) {
            pFS = (WPADFSStatus*)p->rxBufs[p->rxBufIndex];
            pFS->fsStickX = p_rpt[12];
            pFS->fsStickY = p_rpt[13];
            pFS->fsAccX = (((p_rpt[14] << 2) & ~3) | ((p_rpt[17] >> 2) & 3)) - p->extConfig.u.fs.accX0g;
            pFS->fsAccY = (((p_rpt[15] << 2) & ~3) | ((p_rpt[17] >> 4) & 3)) - p->extConfig.u.fs.accY0g;
            pFS->fsAccZ = (((p_rpt[16] << 2) & ~3) | ((p_rpt[17] >> 6) & 3)) - p->extConfig.u.fs.accZ0g;
            pFS->button |= (u16)(((u16)(~p_rpt[17]) << 13) & 0x6000);

            if (!p->calibrated) {
                p->calibrated = 1;
                p->extConfig.u.fs.stickXCenter = pFS->fsStickX;
                p->extConfig.u.fs.stickYCenter = pFS->fsStickY;
            }

            x = (s16)((u8)pFS->fsStickX - (u8)p->extConfig.u.fs.stickXCenter);
            y = (s16)((u8)pFS->fsStickY - (u8)p->extConfig.u.fs.stickYCenter);

            if (x < -0x80) {
                pFS->fsStickX = -0x80;
            } else if (x > 0x7F) {
                pFS->fsStickX = 0x7F;
            } else {
                pFS->fsStickX = (s8)x;
            }

            if (y < -0x80) {
                pFS->fsStickY = -0x80;
            } else if (y > 0x7F) {
                pFS->fsStickY = 0x7F;
            } else {
                pFS->fsStickY = (s8)y;
            }
        } else if (p->devType == WPAD_DEV_CLASSIC) {
            switch (p->devMode) {
            case 1:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                pCL->clLStickX = (s16)(((p_rpt[12] & 0x3F) << 4) - 0x200);
                pCL->clLStickY = (s16)(((p_rpt[13] & 0x3F) << 4) - 0x200);
                pCL->clRStickX = (s16)((((p_rpt[12] >> 3) & 0x18) | ((p_rpt[13] >> 5) & 6) | ((p_rpt[14] >> 7) & 1)) << 5) - 0x200;
                pCL->clRStickY = (s16)(((p_rpt[14] & 0x1F) << 5) - 0x200);
                pCL->clTriggerL = (u8)((((p_rpt[14] >> 2) & 0x18) | ((p_rpt[15] >> 5) & 7)) << 3);
                pCL->clTriggerR = (u8)((p_rpt[15] & 0x1F) << 3);
                pCL->clButton = (u16)(((p_rpt[16] << 8) | p_rpt[17]) ^ 0xFFFF);
                break;
            case 2:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                pCL->clLStickX = (s16)((((p_rpt[12] << 2) & ~3) | (p_rpt[16] & 3)) - 0x200);
                pCL->clRStickX = (s16)((((p_rpt[13] << 2) & ~3) | ((p_rpt[16] >> 2) & 3)) - 0x200);
                pCL->clLStickY = (s16)((((p_rpt[14] << 2) & ~3) | ((p_rpt[16] >> 4) & 3)) - 0x200);
                pCL->clRStickY = (s16)((((p_rpt[15] << 2) & ~3) | ((p_rpt[16] >> 6) & 3)) - 0x200);
                pCL->clTriggerL = p_rpt[17];
                pCL->clTriggerR = p_rpt[18];
                pCL->clButton = (u16)(((p_rpt[19] << 8) | p_rpt[20]) ^ 0xFFFF);
                break;
            case 3:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                pCL->clLStickX = (s16)((p_rpt[12] << 2) - 0x200);
                pCL->clLStickY = (s16)((p_rpt[13] << 2) - 0x200);
                pCL->clRStickX = (s16)((p_rpt[14] << 2) - 0x200);
                pCL->clRStickY = (s16)((p_rpt[15] << 2) - 0x200);
                pCL->clTriggerL = p_rpt[16];
                pCL->clTriggerR = p_rpt[17];
                pCL->clButton = (u16)(((p_rpt[18] << 8) | p_rpt[19]) ^ 0xFFFF);
                break;
            }

            if (!p->calibrated) {
                p->calibrated = 1;
                p->extConfig.u.cl.lStickXCenter = pCL->clLStickX;
                p->extConfig.u.cl.lStickYCenter = pCL->clLStickY;
                p->extConfig.u.cl.rStickXCenter = pCL->clRStickX;
                p->extConfig.u.cl.rStickYCenter = pCL->clRStickY;
                p->extConfig.u.cl.triggerLZero = pCL->clTriggerL;
                p->extConfig.u.cl.triggerRZero = pCL->clTriggerR;
            }

            x = (s16)(pCL->clLStickX - p->extConfig.u.cl.lStickXCenter);
            y = (s16)(pCL->clLStickY - p->extConfig.u.cl.lStickYCenter);

            if (x < -0x200) {
                pCL->clLStickX = -0x200;
            } else if (x > 0x1FF) {
                pCL->clLStickX = 0x1FF;
            } else {
                pCL->clLStickX = x;
            }

            if (y < -0x200) {
                pCL->clLStickY = -0x200;
            } else if (y > 0x1FF) {
                pCL->clLStickY = 0x1FF;
            } else {
                pCL->clLStickY = y;
            }

            x = (s16)(pCL->clRStickX - p->extConfig.u.cl.rStickXCenter);
            y = (s16)(pCL->clRStickY - p->extConfig.u.cl.rStickYCenter);

            if (x < -0x200) {
                pCL->clRStickX = -0x200;
            } else if (x > 0x1FF) {
                pCL->clRStickX = 0x1FF;
            } else {
                pCL->clRStickX = x;
            }

            if (y < -0x200) {
                pCL->clRStickY = -0x200;
            } else if (y > 0x1FF) {
                pCL->clRStickY = 0x1FF;
            } else {
                pCL->clRStickY = y;
            }

            x = (s16)(pCL->clTriggerL - p->extConfig.u.cl.triggerLZero);
            y = (s16)(pCL->clTriggerR - p->extConfig.u.cl.triggerRZero);

            if (x < 0) {
                pCL->clTriggerL = 0;
            } else {
                pCL->clTriggerL = (u8)x;
            }

            if (y < 0) {
                pCL->clTriggerR = 0;
            } else {
                pCL->clTriggerR = (u8)y;
            }
        }

        if (memcmp(checkBuffer, checkInvalidData, 16) == 0) {
            if (pStatus->err == 0) {
                pStatus->err = WPAD_ERR_CORRUPTED;
            }
        }
    }

    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}


// TODO(fork): 93.99% registers: the accel/stick sequences and the devMode-3 shift form follow retail instruction for
// instruction, but MWCC colours the temporaries differently from index 0x148 on (retail keeps the button temp in r5,
// we take r3) and does not leave retail's dead srawi before the rotated masks in the extension-accel block
void __a1_37_data_type(u8 chan, u8* p_rpt) {
    WPADCB* p;
    WPADStatusEx* pStatus;
    WPADFSStatus* pFS;
    WPADCLStatus* pCL;
    u8* pBuf;
    BOOL enabled;
    s32 i;
    s16 x, y;

    p = _wpdcb[chan];
    pStatus = (WPADStatusEx*)p->rxBufs[p->rxBufIndex];
    pBuf = (u8*)pStatus;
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

    if (p->dataFormat <= 8) {
        pStatus->err = 0;
    } else {
        pStatus->err = -4;
    }

    pStatus->dev = p->devType;
    p->wpInfo.nearempty = (p_rpt[1] >> 7) & 1;

    pStatus->accX = (s16)((s16)((s16)(p_rpt[3] << 2) & ~3) |
                          (s16)((p_rpt[1] >> 5) & 3)) -
                    p->devConfig.accX0g;
    pStatus->accY = (s16)((s16)((s16)(p_rpt[4] << 2) & ~3) |
                          (s16)((p_rpt[2] >> 4) & 2)) -
                    p->devConfig.accY0g;
    pStatus->accZ = (s16)((s16)((s16)(p_rpt[5] << 2) & ~3) |
                          (s16)((p_rpt[2] >> 5) & 2)) -
                    p->devConfig.accZ0g;

    __parse_dpd_data(&pStatus, p->currentDpdCommand, p_rpt + 6, 10);
    memcpy(checkBuffer, p_rpt + 16, 6);
    WPADiDecode(chan, p_rpt + 16, 6, 0);

    if (p->wpInfo.attach) {
        if (p->devType == WPAD_DEV_FREESTYLE) {
            pFS = (WPADFSStatus*)p->rxBufs[p->rxBufIndex];
            pFS->fsStickX = p_rpt[16];
            pFS->fsStickY = p_rpt[17];
            x = (s16)(p_rpt[18] << 2);
            x &= ~3;
            x |= (p_rpt[21] >> 2) & 3;
            pFS->fsAccX = x - p->extConfig.u.fs.accX0g;
            x = (s16)(p_rpt[19] << 2);
            x &= ~3;
            x |= (p_rpt[21] >> 4) & 3;
            pFS->fsAccY = x - p->extConfig.u.fs.accY0g;
            x = (s16)(p_rpt[20] << 2);
            x &= ~3;
            x |= (p_rpt[21] >> 6) & 3;
            pFS->fsAccZ = x - p->extConfig.u.fs.accZ0g;
            pFS->button |= (u16)(((u16)(~p_rpt[21]) << 13) & 0x6000);

            if (!p->calibrated) {
                p->calibrated = 1;
                p->extConfig.u.fs.stickXCenter = pFS->fsStickX;
                p->extConfig.u.fs.stickYCenter = pFS->fsStickY;
            }

            x = (s16)((u8)pFS->fsStickX - (u8)p->extConfig.u.fs.stickXCenter);
            y = (s16)((u8)pFS->fsStickY - (u8)p->extConfig.u.fs.stickYCenter);

            if (x < -0x80) {
                pFS->fsStickX = -0x80;
            } else if (x > 0x7F) {
                pFS->fsStickX = 0x7F;
            } else {
                pFS->fsStickX = (s8)x;
            }

            if (y < -0x80) {
                pFS->fsStickY = -0x80;
            } else if (y > 0x7F) {
                pFS->fsStickY = 0x7F;
            } else {
                pFS->fsStickY = (s8)y;
            }
        } else if (p->devType == WPAD_DEV_CLASSIC) {
            switch (p->devMode) {
            case 1:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                x = (s16)((p_rpt[16] & 0x3F) << 4);
                pCL->clLStickX = x - 0x200;
                x = (s16)((p_rpt[17] & 0x3F) << 4);
                pCL->clLStickY = x - 0x200;
                pCL->clRStickX = (s16)((((p_rpt[16] >> 3) & 0x18) | ((p_rpt[17] >> 5) & 6) | ((p_rpt[18] >> 7) & 1)) << 5) - 0x200;
                x = (s16)((p_rpt[18] & 0x1F) << 5);
                pCL->clRStickY = x - 0x200;
                pCL->clTriggerL = (u8)((((p_rpt[18] >> 2) & 0x18) | ((p_rpt[19] >> 5) & 7)) << 3);
                pCL->clTriggerR = (u8)((p_rpt[19] & 0x1F) << 3);
                pCL->clButton = (u16)(((p_rpt[20] << 8) | p_rpt[21]) ^ 0xFFFF);
                break;
            case 2:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                x = (s16)(p_rpt[16] << 2);
                x &= ~3;
                x |= p_rpt[20] & 3;
                pCL->clLStickX = x - 0x200;
                x = (s16)(p_rpt[17] << 2);
                x &= ~3;
                x |= (p_rpt[20] >> 2) & 3;
                pCL->clRStickX = x - 0x200;
                x = (s16)(p_rpt[18] << 2);
                x &= ~3;
                x |= (p_rpt[20] >> 4) & 3;
                pCL->clLStickY = x - 0x200;
                x = (s16)(p_rpt[19] << 2);
                x &= ~3;
                x |= (p_rpt[20] >> 6) & 3;
                pCL->clRStickY = x - 0x200;
                pCL->clTriggerL = p_rpt[21];
                pCL->clTriggerR = 0;
                pCL->clButton = 0;
                break;
            case 3:
                pCL = (WPADCLStatus*)p->rxBufs[p->rxBufIndex];
                x = p_rpt[16];
                x <<= 2;
                pCL->clLStickX = x - 0x200;
                x = p_rpt[17];
                x <<= 2;
                pCL->clRStickX = x - 0x200;
                x = p_rpt[18];
                x <<= 2;
                pCL->clLStickY = x - 0x200;
                x = p_rpt[19];
                x <<= 2;
                pCL->clRStickY = x - 0x200;
                pCL->clTriggerL = p_rpt[20];
                pCL->clTriggerR = p_rpt[21];
                pCL->clButton = 0;
                break;
            }

            if (!p->calibrated) {
                p->calibrated = 1;
                p->extConfig.u.cl.lStickXCenter = pCL->clLStickX;
                p->extConfig.u.cl.lStickYCenter = pCL->clLStickY;
                p->extConfig.u.cl.rStickXCenter = pCL->clRStickX;
                p->extConfig.u.cl.rStickYCenter = pCL->clRStickY;
                p->extConfig.u.cl.triggerLZero = pCL->clTriggerL;
                p->extConfig.u.cl.triggerRZero = pCL->clTriggerR;
            }

            x = (s16)(pCL->clLStickX - p->extConfig.u.cl.lStickXCenter);
            y = (s16)(pCL->clLStickY - p->extConfig.u.cl.lStickYCenter);

            if (x < -0x200) {
                pCL->clLStickX = -0x200;
            } else if (x > 0x1FF) {
                pCL->clLStickX = 0x1FF;
            } else {
                pCL->clLStickX = x;
            }

            if (y < -0x200) {
                pCL->clLStickY = -0x200;
            } else if (y > 0x1FF) {
                pCL->clLStickY = 0x1FF;
            } else {
                pCL->clLStickY = y;
            }

            x = (s16)(pCL->clRStickX - p->extConfig.u.cl.rStickXCenter);
            y = (s16)(pCL->clRStickY - p->extConfig.u.cl.rStickYCenter);

            if (x < -0x200) {
                pCL->clRStickX = -0x200;
            } else if (x > 0x1FF) {
                pCL->clRStickX = 0x1FF;
            } else {
                pCL->clRStickX = x;
            }

            if (y < -0x200) {
                pCL->clRStickY = -0x200;
            } else if (y > 0x1FF) {
                pCL->clRStickY = 0x1FF;
            } else {
                pCL->clRStickY = y;
            }

            x = (s16)(pCL->clTriggerL - p->extConfig.u.cl.triggerLZero);
            y = (s16)(pCL->clTriggerR - p->extConfig.u.cl.triggerRZero);

            if (x < 0) {
                pCL->clTriggerL = 0;
            } else {
                pCL->clTriggerL = (u8)x;
            }

            if (y < 0) {
                pCL->clTriggerR = 0;
            } else {
                pCL->clTriggerR = (u8)y;
            }
        }

        if (memcmp(checkBuffer, checkInvalidData, 6) == 0) {
            if (pStatus->err == 0) {
                pStatus->err = -7;
            }
        }
    }

    enabled = OSDisableInterrupts();
    p->rxBufIndex = (p->rxBufIndex == 0);
    OSRestoreInterrupts(enabled);
}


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
