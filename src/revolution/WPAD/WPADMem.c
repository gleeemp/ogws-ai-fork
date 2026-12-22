#include <revolution/OS.h>
#include <revolution/WPAD.h>

//! Offset of the face data area in the extension register space
#define WM_ADDR_MEM_FACE_DATA 0xFCA

WPADMemBlock _wmb[WPAD_MAX_CONTROLLERS];

void ResultCallback(s32 chan, s32 result);
s32 WPADReadMemoryAsync(s32 chan, void* dst, u16 size, u32 addr,
                        WPADCallback cb) DECOMP_DONT_INLINE;

void ResultCallback(s32 chan, s32 result) {
    WPADCallback cb;

    _wmb[chan].at_0x00 = 0;
    cb = _wmb[chan].at_0x10;
    _wmb[chan].at_0x10 = NULL;

    if (cb != NULL) {
        cb(chan, result);
    }
}

s32 WPADReadFaceData(s32 chan, void* dst, u16 size, u32 src, WPADCallback cb) {
    s32 status;
    WPADCB* p = _wpdcb[chan];
    BOOL handshake;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    status = p->status;
    handshake = p->handshakeFinished;

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshake) {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        } else if (_wmb[chan].at_0x00 == 0) {
            _wmb[chan].at_0x00 = 1;
            _wmb[chan].at_0x10 = cb;

            OSRestoreInterrupts(enabled);

            return WPADReadMemoryAsync(chan, dst, size,
                                       src + WM_ADDR_MEM_FACE_DATA,
                                       &ResultCallback);
        } else {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        }
    }

    OSRestoreInterrupts(enabled);

    if (cb != NULL) {
        cb(chan, status);
    }

    return status;
}

s32 WPADReadMemoryAsync(s32 chan, void* dst, u16 size, u32 addr,
                        WPADCallback cb) {
    WPADCB* p = _wpdcb[chan];
    BOOL handshakeFinished;
    s32 status;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    status = p->status;
    handshakeFinished = p->handshakeFinished;
    OSRestoreInterrupts(enabled);

    if (status != WPAD_ERR_NO_CONTROLLER) {
        if (!handshakeFinished) {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        } else if (WPADiSendReadData(&p->stdCmdQueue, dst, size, addr, cb)) {
            status = WPAD_ERR_OK;
        } else {
            status = WPAD_ERR_COMMUNICATION_ERROR;
        }
    }

    if (status != WPAD_ERR_OK && cb != NULL) {
        cb(chan, status);
    }

    return status;
}
