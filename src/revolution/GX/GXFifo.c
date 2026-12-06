#include <revolution/GX.h>
#include <revolution/OS.h>
#include <string.h>

extern u8 CPUFifoReady;
extern u8 GPFifoReady;
extern u8 CPGPLinked;
extern u32 __GXOverflowCount;
extern void* BreakPointCB;
extern u32 GXOverflowSuspendInProgress;
extern OSThread* __GXCurrentThread;
extern void* __GXCurrentBP;
extern GXFifoObjImpl GPFifo;
extern GXFifoObjImpl CPUFifo;
extern u32* __piReg;

void __GXSaveFifo(void);
void GXCPInterruptHandler(s16 intr, OSContext* ctx);

static void __GXSaveFifoPIStat(void) {
    u32 reg = __piReg[5];

    GPFifo.writePtr = OSPhysicalToCached(reg & 0x1FFFFFE0);
    GPFifo.wrap = (u8)((reg & 0x20000000) ? 1 : 0);
}

static void __GXSaveFifoCPStat(void) {
    u32 temp;

    temp = (u32)__cpReg[0x1D] << 16;
    temp |= (u32)__cpReg[0x1C];
    CPUFifo.readPtr = OSPhysicalToCached(temp);
    temp = (u32)__cpReg[0x19] << 16;
    temp |= (u32)__cpReg[0x18];
    CPUFifo.count = (s32)temp;
}

void __GXSaveFifo(void) {
    BOOL enabled = OSDisableInterrupts();

    if (CPUFifoReady) {
        __GXSaveFifoPIStat();
    }

    if (GPFifoReady) {
        __GXSaveFifoCPStat();
    }

    if (CPGPLinked) {
        GPFifo.readPtr = CPUFifo.readPtr;
        GPFifo.count = CPUFifo.count;
        CPUFifo.writePtr = GPFifo.writePtr;
        CPUFifo.wrap = GPFifo.wrap;
    } else if (CPUFifoReady) {
        GPFifo.count = (u8*)GPFifo.writePtr - (u8*)GPFifo.readPtr;
        if (GPFifo.count < 0) {
            GPFifo.count += GPFifo.size;
        }
    }

    OSRestoreInterrupts(enabled);
}

BOOL __GXIsGPFifoReady(void) {
    return GPFifoReady;
}

void GXGetFifoPtrs(const GXFifoObj* fifo, void** readPtr, void** writePtr) {
    GXFifoObjImpl* impl = (GXFifoObjImpl*)fifo;

    *readPtr = impl->readPtr;
    *writePtr = impl->writePtr;
}

u32 GXGetFifoCount(GXFifoObj* fifo) {
    return ((GXFifoObjImpl*)fifo)->count;
}

u8 GXGetFifoWrap(GXFifoObj* fifo) {
    return ((GXFifoObjImpl*)fifo)->wrap;
}

OSThread* GXGetCurrentGXThread(void) {
    return __GXCurrentThread;
}

void GXGetGPStatus(GXBool* overhi, GXBool* underlow, GXBool* readIdle,
                   GXBool* cmdIdle, GXBool* brkpt) {
    gxdt->cpStatReg = __cpReg[0];
    *overhi = gxdt->cpStatReg & 1;
    *underlow = (gxdt->cpStatReg >> 1) & 1;
    *readIdle = (gxdt->cpStatReg >> 2) & 1;
    *cmdIdle = (gxdt->cpStatReg >> 3) & 1;
    *brkpt = (gxdt->cpStatReg >> 4) & 1;
}

void* GXSetBreakPtCallback(void* cb) {
    void* old = BreakPointCB;
    BOOL enabled = OSDisableInterrupts();

    BreakPointCB = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

void GXDisableBreakPt(void) {
    BOOL enabled = OSDisableInterrupts();

    gxdt->cpCtrlReg &= ~0x2;
    gxdt->cpCtrlReg &= ~0x20;
    __cpReg[1] = gxdt->cpCtrlReg;
    __GXCurrentBP = NULL;
    OSRestoreInterrupts(enabled);
}

void GXEnableBreakPt(void* bp) {
    BOOL enabled = OSDisableInterrupts();

    gxdt->cpCtrlReg &= ~0x1;
    __cpReg[1] = gxdt->cpCtrlReg;
    __cpReg[30] = (u32)bp;
    __cpReg[31] = ((u32)bp >> 16) & 0x3FFF;
    gxdt->cpCtrlReg &= ~0x2;
    gxdt->cpCtrlReg &= ~0x20;
    __cpReg[1] = gxdt->cpCtrlReg;
    gxdt->cpCtrlReg |= 0x2;
    gxdt->cpCtrlReg |= 0x20;
    __cpReg[1] = gxdt->cpCtrlReg;
    __GXCurrentBP = bp;
    gxdt->cpCtrlReg |= 0x1;
    __cpReg[1] = gxdt->cpCtrlReg;
    OSRestoreInterrupts(enabled);
}

BOOL CPGPLinkCheck(void) {
    u32 check = 0;
    s32 range1;
    s32 range2;
    BOOL overlap;

    if (!CPUFifoReady || !GPFifoReady) {
        return FALSE;
    }

    if (CPUFifo.base == GPFifo.base) {
        check++;
    }

    if (CPUFifo.end == GPFifo.end) {
        check++;
    }

    if (check == 2) {
        return TRUE;
    }

    range1 = (s32)((u8*)CPUFifo.end - (u8*)GPFifo.base);
    range2 = (s32)((u8*)GPFifo.end - (u8*)CPUFifo.base);
    overlap = (range1 > 0 && range2 > 0) || (range1 < 0 && range2 < 0);

    if (overlap) {
        OSReport("CPUFifo: %08X - %08X\n", (u32)CPUFifo.base, (u32)CPUFifo.end);
        OSReport("GP Fifo: %08X - %08X\n", (u32)GPFifo.base, (u32)GPFifo.end);
    }

    return FALSE;
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    __GXCurrentThread = OSGetCurrentThread();
    GXOverflowSuspendInProgress = 0;
    memset(&GPFifo, 0, sizeof(GXFifoObjImpl));
    memset(&CPUFifo, 0, sizeof(GXFifoObjImpl));
    CPUFifoReady = 0;
    GPFifoReady = 0;
}

BOOL GXGetCPUFifo(GXFifoObj* fifo) {
    if (!CPUFifoReady) {
        return FALSE;
    }
    GXFlush();
    __GXSaveFifo();
    *(GXFifoObjImpl*)fifo = GPFifo;
    return TRUE;
}

BOOL GXGetGPFifo(GXFifoObj* fifo) {
    if (!GPFifoReady) {
        return FALSE;
    }
    __GXSaveFifo();
    *(GXFifoObjImpl*)fifo = CPUFifo;
    return TRUE;
}

void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    GXFifoObjImpl* impl = (GXFifoObjImpl*)fifo;
    BOOL enabled;

    impl->base = base;
    impl->end = (u8*)base + size - 4;
    impl->size = size;
    impl->count = 0;
    impl->hiWatermark = (void*)(size - 0x4000);
    impl->loWatermark = (void*)((size >> 1) & 0x7FFFFFE0);
    enabled = OSDisableInterrupts();
    impl->readPtr = base;
    impl->writePtr = base;
    impl->count = 0;
    if ((s32)impl->count < 0) {
        impl->count = impl->size;
    }
    OSRestoreInterrupts(enabled);
}
