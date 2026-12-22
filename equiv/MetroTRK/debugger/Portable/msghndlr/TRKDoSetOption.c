// Behaviour-equivalent tier (plan 96, milestone 2): the SerialIO option message, answered with an ack.
#include <MetroTRK.h>
#include <MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.h>
#include <MetroTRK/debugger/Os/dolphin/target_options.h>
#include <MetroTRK/debugger/Os/dolphin/usr_put.h>
#include <MetroTRK/debugger/Portable/msg.h>
#include <MetroTRK/debugger/Portable/msgbuf.h>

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

#define TRK_SEND_ACK(msg)                                                      \
    {                                                                          \
        TRKACK ack;                                                            \
        TRK_memset(&ack, 0, sizeof(ack));                                      \
        ack.command = 0x80;                                                    \
        ack.sequence = g_CurrentSequence++;                                    \
        ack.length = 0x40;                                                     \
        ack.message = (msg);                                                   \
        ack.sequence = g_CurrentSequence++;                                    \
        TRKWriteUARTN(&ack, 0x40);                                             \
    }

DSError TRKDoSetOption(TRKMessageBuffer* buf) {
    u8 option = TRKMessageBufferGet(buf, u8, 0xC);
    const char* msg =
        "\nMetroTRK Option : SerialIO - \0Enable\n\0Disable\n";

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
