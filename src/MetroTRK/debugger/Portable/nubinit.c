#include <MetroTRK.h>
#include <MetroTRK/debugger/Os/dolphin/dolphin_trk.h>
#include <MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.h>
#include <MetroTRK/debugger/Os/dolphin/usr_put.h>
#include <MetroTRK/debugger/Portable/mainloop.h>
#include <MetroTRK/debugger/Portable/serpoll.h>
#include <MetroTRK/debugger/Processor/targimpl.h>

BOOL gTRKBigEndian;

void TRKNubWelcome(void) {
    TRK_board_display("MetroTRK for Revolution v0.1");
}

DSError TRKTerminateNub(void) {
    TRKTerminateSerialHandler();
    return kNoError;
}

// TODO(fork): 99.23% registers: retail copies the TRUE constant (mr r31, r6) for
// the endian probe's error branch, where mwcc 2.7 re-materialises it (li r31, 1).
DSError TRKInitializeNub(void) {
    DSError err;
    DSError uartErr;
    u8 buffer[4];
    u32 endian;

    err = kNoError;

    gTRKBigEndian = TRUE;

    buffer[0] = 0x12;
    buffer[1] = 0x34;
    buffer[2] = 0x56;
    buffer[3] = 0x78;

    endian = *(u32*)buffer;
    if (endian == 0x12345678) {
        gTRKBigEndian = TRUE;
    } else if (endian == 0x78563412) {
        gTRKBigEndian = err;
    } else {
        err = TRUE;
    }

    if (err == kNoError) {
        usr_put_initialize();
    }

    if (err == kNoError) {
        err = TRKInitializeEventQueue();
    }

    if (err == kNoError) {
        err = TRKInitializeMessageBuffers();
    }

    if (err == kNoError) {
        err = TRKInitializeDispatcher();
    }

    InitializeProgramEndTrap();

    if (err == kNoError) {
        err = TRKInitializeSerialHandler();
    }

    if (err == kNoError) {
        err = TRKInitializeTarget();
    }

    if (err == kNoError) {
        uartErr = TRKInitializeIntDrivenUART(57600, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (uartErr != kNoError) {
            err = uartErr;
        }
    }

    return err;
}
