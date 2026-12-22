#include <MetroTRK/debugger/Portable/serpoll.h>

#include <MetroTRK/debugger/Portable/UART.h>
#include <MetroTRK/debugger/Portable/msgbuf.h>
#include <MetroTRK/debugger/Portable/nubevent.h>

typedef struct TRKFramingState {
    int unk0;  // at 0x0
    u32 unk4;  // at 0x4
    u32 unk8;  // at 0x8
    u32 unkC;  // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
} TRKFramingState;

u8* gTRKInputPendingPtr;
TRKFramingState gTRKFramingState;

DSError TRKProcessInput(int packetSize);

int TRKTestForPacket(void) {
    u8 payloadBuf[0x880];
    u8 packetBuf[0x40];
    int bufID;
    TRKMessageBuffer* msg;
    DSError result;

    if (TRKPollUART() <= 0) {
        return -1;
    }

    result = TRKGetFreeBuffer(&bufID, &msg);

    TRKSetBufferPosition(msg, 0);
    if (TRKReadUARTN(packetBuf, 0x40) == kUARTNoError) {
        int readSize;

        TRKAppendBuffer_ui8(msg, packetBuf, 0x40);
        readSize = ((u32*)packetBuf)[0] - 0x40;
        result = bufID;
        if (readSize > 0) {
            if (TRKReadUARTN(payloadBuf, ((u32*)packetBuf)[0] - 0x40) == kUARTNoError) {
                TRKAppendBuffer_ui8(msg, payloadBuf, ((u32*)packetBuf)[0]);
            } else {
                TRKReleaseBuffer(result);
                result = -1;
            }
        }
    } else {
        TRKReleaseBuffer(result);
        result = -1;
    }

    return result;
}

void TRKGetInput(void) {
    TRKEvent event;
    DSError result = TRKTestForPacket();

    if (result == -1)
        return;

    TRKGetBuffer(result);
    TRKConstructEvent(&event, kEventMessage);
    gTRKFramingState.unk0 = -1;
    event.buffer = result;
    TRKPostEvent(&event);
}

DSError TRKProcessInput(int packetSize) {
    TRKEvent event;

    TRKConstructEvent(&event, kEventMessage);
    gTRKFramingState.unk0 = -1;
    event.buffer = packetSize;
    return TRKPostEvent(&event);
}

DSError TRKInitializeSerialHandler(void) {
    gTRKFramingState.unk0 = -1;
    gTRKFramingState.unk8 = 0;
    gTRKFramingState.unkC = 0;
    return 0;
}

DSError TRKTerminateSerialHandler(void) {
    return 0;
}
