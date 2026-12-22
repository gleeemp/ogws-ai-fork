#include <types.h>
#include <revolution/OS/OSCache.h>
#include <revolution/OS/OSContext.h>
#include <revolution/OS/OSError.h>
#include <revolution/OS/OSThread.h>
#include <MetroTRK/debugger/Portable/UART.h>
#include <MetroTRK/debugger/Portable/dserror.h>

typedef void (*DBCommFunc)(void);
typedef void (*TRKCallback)(s32, void*);

typedef struct DBCommTable {
    void (*initialize)(u8** pending, TRKCallback callback); // at 0x0
    void (*initInterrupts)(void);                           // at 0x4
    void (*shutdown)(void);                                 // at 0x8
    int (*poll)(void);                                     // at 0xC
    s32 (*read)(void* dst, u32 size);                       // at 0x10
    s32 (*write)(const void* src, u32 size);                // at 0x14
    void (*open)(void);                                    // at 0x18
    void (*close)(void);                                   // at 0x1C
    void (*preContinue)(void);                             // at 0x20
    void (*postStop)(void);                                // at 0x24
} DBCommTable;

DBCommTable gDBCommTable = {NULL};
u8 TRK_Use_BBA;

void TRKInterruptHandler(u32 vector, u32 msr, u32 cr, u32 r0, u32 r1, u32 r2,
                         u32 r3, u32 r4);
void TRK_memcpy(void* dst, const void* src, size_t n);
void PPCHalt(void);
void TRKLoadContext(OSContext* ctx, u32 vector);

void TRKEXICallBack(s32 arg, void* context);

// gdev debugger driver
void gdev_cc_initialize(void);
void gdev_cc_open(void);
void gdev_cc_close(void);
s32 gdev_cc_read(void* dst, u32 size);
s32 gdev_cc_write(const void* src, u32 size);
void gdev_cc_shutdown(void);
int gdev_cc_peek(void);
void gdev_cc_pre_continue(void);
void gdev_cc_post_stop(void);
void gdev_cc_initinterrupts(void);

// UDP debugger driver
void udp_cc_initialize(void);
void udp_cc_open(void);
void udp_cc_close(void);
s32 udp_cc_read(void* dst, u32 size);
s32 udp_cc_write(const void* src, u32 size);
void udp_cc_shutdown(void);
int udp_cc_peek(void);
void udp_cc_pre_continue(void);
void udp_cc_post_stop(void);

void TRKEXICallBack(s32 arg, void* context) {
    OSEnableScheduler();
    TRKLoadContext(context, 0x500);
}

s32 InitMetroTRKCommTable(s32 hardware) {
    OSReport("Devkit set to : %ld\n", hardware);
    OSReport("MetroTRK : Sizeof Reply - %ld bytes\n", 0x40);
    TRK_Use_BBA = 0;
    if (hardware == 2) {
        OSReport("MetroTRK : Set to BBA\n");
        TRK_Use_BBA = 1;
        gDBCommTable.initialize = (void*)udp_cc_initialize;
        gDBCommTable.open = udp_cc_open;
        gDBCommTable.close = udp_cc_close;
        gDBCommTable.read = udp_cc_read;
        gDBCommTable.write = udp_cc_write;
        gDBCommTable.shutdown = udp_cc_shutdown;
        gDBCommTable.poll = udp_cc_peek;
        gDBCommTable.preContinue = udp_cc_pre_continue;
        gDBCommTable.postStop = udp_cc_post_stop;
        gDBCommTable.initInterrupts = NULL;
        return 0;
    }
    if (hardware == 1) {
        OSReport("MetroTRK : Set to NDEV hardware\n");
        gDBCommTable.initialize = (void*)gdev_cc_initialize;
        gDBCommTable.open = gdev_cc_open;
        gDBCommTable.close = gdev_cc_close;
        gDBCommTable.read = gdev_cc_read;
        gDBCommTable.write = gdev_cc_write;
        gDBCommTable.shutdown = gdev_cc_shutdown;
        gDBCommTable.poll = gdev_cc_peek;
        gDBCommTable.preContinue = gdev_cc_pre_continue;
        gDBCommTable.postStop = gdev_cc_post_stop;
        gDBCommTable.initInterrupts = gdev_cc_initinterrupts;
        return 0;
    }
    OSReport("MetroTRK : Set to UNKNOWN hardware. (%ld)\n", hardware);
    OSReport("MetroTRK : Invalid hardware ID passed from OS\n");
    OSReport("MetroTRK : Defaulting to GDEV Hardware\n");
    return 1;
}

DSError TRKInitializeIntDrivenUART(u32 baud, u8 chan, u8 flags, u8** pending) {
    gDBCommTable.initialize(pending, TRKEXICallBack);
    gDBCommTable.open();
    return 0;
}

void EnableEXI2Interrupts(void) {
    if (TRK_Use_BBA == 0 && gDBCommTable.initInterrupts != NULL) {
        gDBCommTable.initInterrupts();
    }
}

int TRKPollUART(void) {
    return gDBCommTable.poll();
}

UARTError TRKReadUARTN(void* dst, size_t n) {
    return gDBCommTable.read(dst, n) != 0 ? -1 : 0;
}

UARTError TRKWriteUARTN(const void* src, size_t n) {
    return gDBCommTable.write(src, n) != 0 ? -1 : 0;
}

BOOL ReserveEXI2Port(void) {
    gDBCommTable.postStop();
}

BOOL UnreserveEXI2Port(void) {
    gDBCommTable.preContinue();
}

void TRK_board_display(const char* msg) {
    OSReport("%s\n", msg);
}

void InitializeProgramEndTrap(void) {
    //! Program end trap instruction
    static const u32 EndofProgramInstruction = 0x00454E44;
    u32* p = (u32*)&PPCHalt;

    TRK_memcpy(p + 1, &EndofProgramInstruction, 4);
    ICInvalidateRange(p + 1, 4);
    DCFlushRange(p + 1, 4);
}

void TRKUARTInterruptHandler(void) {
}

asm void TRKLoadContext(OSContext* ctx, u32 vector) {
    // clang-format off
    nofralloc
    lwz r0, OSContext.gprs[0](r3)
    lwz r1, OSContext.gprs[1](r3)
    lwz r2, OSContext.gprs[2](r3)
    lhz r5, OSContext.state(r3)
    rlwinm. r6, r5, 0, 0x1e, 0x1e
    beq not_exc
    rlwinm r5, r5, 0, 0x1f, 0x1d
    sth r5, OSContext.state(r3)
    lmw r5, OSContext.gprs[5](r3)
    b restored
not_exc:
    lmw r13, OSContext.gprs[13](r3)
restored:
    mr r31, r3
    mr r3, r4
    lwz r4, OSContext.cr(r31)
    mtcrf 0xff, r4
    lwz r4, OSContext.lr(r31)
    mtlr r4
    lwz r4, OSContext.ctr(r31)
    mtctr r4
    lwz r4, OSContext.xer(r31)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 0x11, 0xf //Turn off external exceptions
    rlwinm r4, r4, 0, 0x1f, 0x1d //Turn off recoverable exception flag
    mtmsr r4
    mtsprg 1, r2
    lwz r4, OSContext.gprs[3](r31)
    mtsprg 2, r4
    lwz r4, OSContext.gprs[4](r31)
    mtsprg 3, r4
    lwz r2, OSContext.srr0(r31)
    lwz r4, OSContext.srr1(r31)
    lwz r31, OSContext.gprs[31](r31)
    b TRKInterruptHandler
    // clang-format on
}
