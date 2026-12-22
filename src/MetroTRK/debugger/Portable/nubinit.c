#include <MetroTRK.h>
#include <MetroTRK/debugger/Os/dolphin/dolphin_trk.h>
#include <MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.h>
#include <MetroTRK/debugger/Os/dolphin/usr_put.h>
#include <MetroTRK/debugger/Portable/mainloop.h>
#include <MetroTRK/debugger/Portable/serpoll.h>
#include <MetroTRK/debugger/Processor/targimpl.h>

BOOL gTRKBigEndian;

static inline BOOL TRKInitializeEndian(void);

DSError TRKInitializeNub(void) {
    BOOL ret;
    DSError uartErr;

    ret = TRKInitializeEndian();

    if (ret == kNoError) {
        usr_put_initialize();
    }

    if (ret == kNoError) {
        ret = TRKInitializeEventQueue();
    }

    if (ret == kNoError) {
        ret = TRKInitializeMessageBuffers();
    }

    if (ret == kNoError) {
        ret = TRKInitializeDispatcher();
    }

    InitializeProgramEndTrap();

    if (ret == kNoError) {
        ret = TRKInitializeSerialHandler();
    }

    if (ret == kNoError) {
        ret = TRKInitializeTarget();
    }

    if (ret == kNoError) {
        uartErr = TRKInitializeIntDrivenUART(57600, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (uartErr != kNoError) {
            ret = uartErr;
        }
    }

    return ret;
}

DSError TRKTerminateNub(void) {
    TRKTerminateSerialHandler();
    return kNoError;
}

void TRKNubWelcome(void) {
    TRK_board_display("MetroTRK for Revolution v0.1");
}

static inline BOOL TRKInitializeEndian(void) {
    u8 buffer[4];
    BOOL result = FALSE;

    gTRKBigEndian = TRUE;

    buffer[0] = 0x12;
    buffer[1] = 0x34;
    buffer[2] = 0x56;
    buffer[3] = 0x78;

    if (*(u32*)buffer == 0x12345678) {
        gTRKBigEndian = TRUE;
    } else if (*(u32*)buffer == 0x78563412) {
        gTRKBigEndian = FALSE;
    } else {
        result = TRUE;
    }
    return result;
}
