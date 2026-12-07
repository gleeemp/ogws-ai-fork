#include <MetroTRK.h>
#include <MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.h>
#include <MetroTRK/debugger/Os/dolphin/target_options.h>
#include <MetroTRK/debugger/Portable/msg.h>
#include <MetroTRK/debugger/Processor/targimpl.h>

void __TRK_copy_vectors(void);
void __TRK_reset(void);
s32 TRKTargetStop(void);
u32 TRKTargetGetPC(void);
s32 TRKTargetSingleStep(u8, s32);
s32 TRKTargetStepOutOfRange(u32, u32, s32);

typedef struct TRKACK {
    u32 length;    // at 0x0
    u8 command;    // at 0x4
    u8 pad0[3];    // at 0x5
    u8 message;    // at 0x8
    u8 pad1[3];    // at 0x9
    u32 sequence;  // at 0xC
    u8 pad2[0x30]; // at 0x10
} TRKACK;

u32 g_CurrentSequence;
BOOL IsTRKConnected;

// Sends a standard acknowledgment packet over the UART.
#define TRK_SEND_ACK(msg)                                                      \
    {                                                                          \
        TRKACK ack;                                                            \
        TRK_memset(&ack, 0, sizeof(ack));                                       \
        ack.command = 0x80;                                                    \
        ack.sequence = g_CurrentSequence++;                                     \
        ack.length = 0x40;                                                     \
        ack.message = (msg);                                                   \
        ack.sequence = g_CurrentSequence++;                                     \
        TRKWriteUARTN(&ack, 0x40);                                              \
    }

DSError TRKTargetAccessDefault(u16 start, u16 end, TRKMessageBuffer* buf,
                               u32* count, BOOL read);
DSError TRKTargetAccessFP(u16 start, u16 end, TRKMessageBuffer* buf,
                          u32* count, BOOL read);
DSError TRKTargetAccessExtended1(u16 start, u16 end, TRKMessageBuffer* buf,
                                 u32* count, BOOL read);
DSError TRKTargetAccessExtended2(u16 start, u16 end, TRKMessageBuffer* buf,
                                 u32* count, BOOL read);
DSError TRKTargetAccessMemory(void* dst, u32 addr, u32* count, BOOL read,
                              BOOL instruction);

DSError TRKDoSetOption(TRKMessageBuffer* buf) {
    u8 option = TRKMessageBufferGet(buf, u8, 0xC);
    const char* msg = "\nMetroTRK Option : SerialIO - \0Enable\n\0Disable\n";

    if (TRKMessageBufferGet(buf, u8, 8) == 1) {
        usr_puts_serial(msg + 0);
        if (option != 0) {
            usr_puts_serial(msg + 0x20);
        } else {
            usr_puts_serial(msg + 0x28);
        }
        SetUseSerialIO(option);
    }

    TRK_SEND_ACK(0);
    return kNoError;
}

DSError TRKDoStop(TRKMessageBuffer* buf) {
    DSError err = TRKTargetStop();
    u8 message;

    switch (err) {
    case kNoError:
        message = 0;
        break;
    case 0x704:
        message = 0x21;
        break;
    case 0x705:
        message = 0x22;
        break;
    case 0x706:
        message = 0x20;
        break;
    default:
        message = 1;
        break;
    }

    TRK_SEND_ACK(message);
    return kNoError;
}

DSError TRKDoStep(TRKMessageBuffer* buf) {
    u8 command;
    u8 options;
    u32 start;
    u32 end;
    u32 pc;
    DSError err;

    TRKSetBufferPosition(buf, 0);
    command = TRKMessageBufferGet(buf, u8, 8);
    start = TRKMessageBufferGet(buf, u32, 0x10);
    end = TRKMessageBufferGet(buf, u32, 0x14);

    switch (command) {
    case 0:
    case 0x10:
        options = TRKMessageBufferGet(buf, u8, 0xC);
        if (options < 1) {
            TRK_SEND_ACK(0x11);
            return kNoError;
        }
        break;
    case 1:
    case 0x11:
        pc = TRKTargetGetPC();
        if (pc < start || pc > end) {
            TRK_SEND_ACK(0x11);
            return kNoError;
        }
        break;
    default:
        TRK_SEND_ACK(0x12);
        return kNoError;
    }

    if (!TRKTargetStopped()) {
        TRK_SEND_ACK(0x16);
        return kNoError;
    }

    TRK_SEND_ACK(0);

    err = kNoError;
    switch (command) {
    case 0:
    case 0x10:
        err = TRKTargetSingleStep(options, command == 0x10);
        break;
    case 1:
    case 0x11:
        err = TRKTargetStepOutOfRange(start, end, command == 0x11);
        break;
    }

    return err;
}

DSError TRKDoContinue(TRKMessageBuffer* buf) {
    if (!TRKTargetStopped()) {
        TRK_SEND_ACK(0x16);
        return kNoError;
    }

    TRK_SEND_ACK(0);
    return TRKTargetContinue();
}

DSError TRKDoWriteRegisters(TRKMessageBuffer* buf) {
    TRKACK ack;
    u8 message;
    u32 count;
    DSError err;
    u8 command;
    u16 start;
    u16 end;

    command = TRKMessageBufferGet(buf, u8, 8);
    start = TRKMessageBufferGet(buf, u16, 0xC);
    end = TRKMessageBufferGet(buf, u16, 0x10);
    TRKSetBufferPosition(buf, 0);

    if (start > end) {
        TRK_SEND_ACK(0x14);
        return kNoError;
    }

    TRKSetBufferPosition(buf, 0x40);

    switch (command) {
    case 0:
        err = TRKTargetAccessDefault(start, end, buf, &count, FALSE);
        break;
    case 1:
        err = TRKTargetAccessFP(start, end, buf, &count, FALSE);
        break;
    case 2:
        err = TRKTargetAccessExtended1(start, end, buf, &count, FALSE);
        break;
    case 3:
        err = TRKTargetAccessExtended2(start, end, buf, &count, FALSE);
        break;
    default:
        err = 0x703;
        break;
    }

    TRKResetBuffer(buf, FALSE);

    if (err == kNoError) {
        TRK_memset(&ack, 0, sizeof(ack));
        ack.length = 0x40;
        ack.command = 0x80;
        ack.message = err;
        ack.sequence = g_CurrentSequence++;
        err = TRKAppendBuffer(buf, &ack, 0x40);
    }

    if (err != kNoError) {
        switch (err) {
        case 0x703:
            message = 0x12;
            break;
        case 0x701:
            message = 0x14;
            break;
        case 0x302:
            message = 2;
            break;
        case 0x702:
            message = 0x15;
            break;
        case 0x704:
            message = 0x21;
            break;
        case 0x705:
            message = 0x22;
            break;
        case 0x706:
            message = 0x20;
            break;
        default:
            message = 3;
            break;
        }

        TRK_SEND_ACK(message);
        return kNoError;
    }

    return TRKMessageSend(buf);
}

DSError TRKDoReadRegisters(TRKMessageBuffer* buf) {
    TRKACK ack;
    u8 message;
    u32 count;
    DSError err;

    if (TRKMessageBufferGet(buf, u16, 0xC) > TRKMessageBufferGet(buf, u16, 0x10)) {
        TRK_SEND_ACK(0x14);
        return kNoError;
    }

    ack.command = 0x80;
    ack.length = 0x468;
    ack.sequence = g_CurrentSequence++;
    TRKResetBuffer(buf, FALSE);
    TRKAppendBuffer_ui8(buf, (u8*)&ack, 0x40);

    err = TRKTargetAccessDefault(0, 0x24, buf, &count, TRUE);
    if (err == kNoError) {
        err = TRKTargetAccessFP(0, 0x21, buf, &count, TRUE);
    }
    if (err == kNoError) {
        err = TRKTargetAccessExtended1(0, 0x60, buf, &count, TRUE);
    }
    if (err == kNoError) {
        err = TRKTargetAccessExtended2(0, 0x1F, buf, &count, TRUE);
    }

    if (err != kNoError) {
        switch (err) {
        case 0x703:
            message = 0x12;
            break;
        case 0x701:
            message = 0x14;
            break;
        case 0x702:
            message = 0x15;
            break;
        case 0x704:
            message = 0x21;
            break;
        case 0x705:
            message = 0x22;
            break;
        case 0x706:
            message = 0x20;
            break;
        default:
            message = 3;
            break;
        }

        TRK_SEND_ACK(message);
        return kNoError;
    }

    return TRKMessageSend(buf);
}

DSError TRKDoWriteMemory(TRKMessageBuffer* buf) {
    TRKACK ack;
    u8 message;
    u8 data[0x820] ALIGN(32);
    u32 count;
    u8 command;
    DSError err;
    u32 addr;
    u16 len;

    command = TRKMessageBufferGet(buf, u8, 8);
    addr = TRKMessageBufferGet(buf, u32, 0x10);
    len = TRKMessageBufferGet(buf, u16, 0xC);

    if (command & 2) {
        TRK_SEND_ACK(0x12);
        return kNoError;
    }

    count = len;
    TRKSetBufferPosition(buf, 0x40);
    TRKReadBuffer(buf, data, count);
    err = TRKTargetAccessMemory(data, addr, &count, ((command >> 3) & 1) ^ 1,
                                FALSE);
    TRKResetBuffer(buf, FALSE);

    if (err == kNoError) {
        TRK_memset(&ack, 0, sizeof(ack));
        ack.length = 0x40;
        ack.command = 0x80;
        ack.message = err;
        ack.sequence = g_CurrentSequence++;
        err = TRKAppendBuffer(buf, &ack, 0x40);
    }

    if (err != kNoError) {
        switch (err) {
        case 0x702:
            message = 0x15;
            break;
        case 0x700:
            message = 0x13;
            break;
        case 0x704:
            message = 0x21;
            break;
        case 0x705:
            message = 0x22;
            break;
        case 0x706:
            message = 0x20;
            break;
        default:
            message = 3;
            break;
        }

        TRK_SEND_ACK(message);
        return kNoError;
    }

    return TRKMessageSend(buf);
}

DSError TRKDoReadMemory(TRKMessageBuffer* buf) {
    TRKACK ack;
    u8 data[0x820] ALIGN(32);
    u32 count;
    u8 command;
    DSError err;
    u8 message;
    u32 addr;
    u16 len;

    command = TRKMessageBufferGet(buf, u8, 8);
    addr = TRKMessageBufferGet(buf, u32, 0x10);
    len = TRKMessageBufferGet(buf, u16, 0xC);

    if (command & 2) {
        TRK_SEND_ACK(0x12);
        return kNoError;
    }

    count = len;
    err = TRKTargetAccessMemory(data, addr, &count, ((command >> 3) & 1) ^ 1,
                                TRUE);
    TRKResetBuffer(buf, FALSE);

    if (err == kNoError) {
        TRK_memset(&ack, 0, sizeof(ack));
        ack.length = count + 0x40;
        ack.message = err;
        ack.command = 0x80;
        ack.sequence = g_CurrentSequence++;
        err = TRKAppendBuffer(buf, &ack, 0x40);

        if (command & 0x40) {
            err = TRKAppendBuffer(buf, data + (addr & 0x1F), count);
        } else {
            err = TRKAppendBuffer(buf, data, count);
        }
    }

    if (err != kNoError) {
        switch (err) {
        case 0x702:
            message = 0x15;
            break;
        case 0x700:
            message = 0x13;
            break;
        case 0x704:
            message = 0x21;
            break;
        case 0x705:
            message = 0x22;
            break;
        case 0x706:
            message = 0x20;
            break;
        default:
            message = 3;
            break;
        }

        TRK_SEND_ACK(message);
        return kNoError;
    }

    return TRKMessageSend(buf);
}

DSError TRKDoSupportMask(TRKMessageBuffer* buf) {
    return kNoError;
}

DSError TRKDoVersions(TRKMessageBuffer* buf) {
    return kNoError;
}

DSError TRKDoOverride(TRKMessageBuffer* buf) {
    TRK_SEND_ACK(0);
    __TRK_copy_vectors();
    return kNoError;
}

DSError TRKDoReset(TRKMessageBuffer* buf) {
    TRK_SEND_ACK(0);
    __TRK_reset();
    return kNoError;
}

DSError TRKDoDisconnect(TRKMessageBuffer* buf) {
    TRKEvent event;

    IsTRKConnected = FALSE;
    TRK_SEND_ACK(0);
    TRKConstructEvent(&event, kEventWait);
    TRKPostEvent(&event);
    return kNoError;
}

DSError TRKDoConnect(TRKMessageBuffer* buf) {
    IsTRKConnected = TRUE;
    TRK_SEND_ACK(0);
    return kNoError;
}

void SetTRKConnected(BOOL connected) {
    IsTRKConnected = connected;
}

BOOL GetTRKConnected(void) {
    return IsTRKConnected;
}
