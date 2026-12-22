#include <revolution/GX.h>
#include <revolution/OS.h>
#include <string.h>

static GXFifoObjImpl GPFifo;
static GXFifoObjImpl CPUFifo;

static GXBool CPGPLinked;
static OSThread* __GXCurrentThread;
static BOOL GXOverflowSuspendInProgress;
static GXBreakPtCallback BreakPointCB;
static void* __GXCurrentBP;
static u32 __GXOverflowCount;
static GXBool GPFifoReady;
static GXBool CPUFifoReady;

void __GXSaveFifo(void);
void GXCPInterruptHandler(s16 intr, OSContext* ctx);

#define TOPHYSICAL(a) (((u32)(a)) & 0x3FFFFFFF)

static void __GXFifoReadEnable(void);
static void __GXFifoReadDisable(void);
static void __GXFifoLink(GXBool en);

static void __GXWriteFifoIntEnable(GXBool hi, GXBool lo) {
    gxdt->cpCtrlReg = GX_BITSET(gxdt->cpCtrlReg, 29, 1, hi);
    gxdt->cpCtrlReg = GX_BITSET(gxdt->cpCtrlReg, 28, 1, lo);
    __cpReg[1] = gxdt->cpCtrlReg;
}

static void __GXWriteFifoIntReset(GXBool hi, GXBool lo) {
    gxdt->cpClrReg = GX_BITSET(gxdt->cpClrReg, 31, 1, hi);
    gxdt->cpClrReg = GX_BITSET(gxdt->cpClrReg, 30, 1, lo);
    __cpReg[2] = gxdt->cpClrReg;
}

static void GXOverflowHandler(s16 interrupt, OSContext* context) {
    __GXOverflowCount++;
    __GXWriteFifoIntEnable(GX_FALSE, GX_TRUE);
    __GXWriteFifoIntReset(GX_TRUE, GX_FALSE);
    GXOverflowSuspendInProgress = TRUE;
    OSSuspendThread(__GXCurrentThread);
}

static void GXUnderflowHandler(s16 interrupt, OSContext* context) {
    OSResumeThread(__GXCurrentThread);
    GXOverflowSuspendInProgress = FALSE;
    __GXWriteFifoIntReset(GX_TRUE, GX_TRUE);
    __GXWriteFifoIntEnable(GX_TRUE, GX_FALSE);
}

static void GXBreakPointHandler(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;

    gxdt->cpCtrlReg = GX_BITSET(gxdt->cpCtrlReg, 26, 1, 0);
    __cpReg[1] = gxdt->cpCtrlReg;

    if (BreakPointCB) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        BreakPointCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void GXCPInterruptHandler(s16 interrupt, OSContext* context) {
    gxdt->cpStatReg = __cpReg[0];

    if (GX_BITGET(gxdt->cpCtrlReg, 28, 1) && GX_BITGET(gxdt->cpStatReg, 30, 1)) {
        GXUnderflowHandler(interrupt, context);
    }

    if (GX_BITGET(gxdt->cpCtrlReg, 29, 1) && GX_BITGET(gxdt->cpStatReg, 31, 1)) {
        GXOverflowHandler(interrupt, context);
    }

    if (GX_BITGET(gxdt->cpCtrlReg, 26, 1) && GX_BITGET(gxdt->cpStatReg, 27, 1)) {
        GXBreakPointHandler(interrupt, context);
    }
}

static void __GXSaveFifoPIStat(void) {
    u32 reg = __piReg[5];

    CPUFifo.writePtr = OSPhysicalToCached(reg & 0x1FFFFFE0);
    CPUFifo.wrap = (u8)((reg & 0x20000000) ? 1 : 0);
}

static void __GXSaveFifoCPStat(void) {
    u32 temp;

    temp = (u32)__cpReg[0x1D] << 16;
    temp |= (u32)__cpReg[0x1C];
    GPFifo.readPtr = OSPhysicalToCached(temp);
    temp = (u32)__cpReg[0x19] << 16;
    temp |= (u32)__cpReg[0x18];
    GPFifo.count = (s32)temp;
}

void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    GXFifoObjImpl* impl = (GXFifoObjImpl*)fifo;
    BOOL enabled;

    impl->base = base;
    impl->end = (u8*)base + size - 4;
    impl->size = size;
    impl->count = 0;
    impl->hiWatermark = size - 0x4000;
    impl->loWatermark = (size >> 1) & 0x7FFFFFE0;
    enabled = OSDisableInterrupts();
    impl->readPtr = base;
    impl->writePtr = base;
    impl->count = 0;
    if ((s32)impl->count < 0) {
        impl->count = impl->size;
    }
    OSRestoreInterrupts(enabled);
}

GXBool CPGPLinkCheck(void) {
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

void GXSetCPUFifo(const GXFifoObj* fifo) {
    const GXFifoObjImpl* realFifo = (const GXFifoObjImpl*)fifo;
    BOOL en = OSDisableInterrupts();
    u32 reg;

    if (fifo == NULL) {
        CPUFifoReady = GX_FALSE;
        CPGPLinked = GX_FALSE;
        CPUFifo.bindCPU = CPUFifo.bindGP = GX_FALSE;
        OSRestoreInterrupts(en);
        return;
    }

    CPUFifo = *realFifo;
    CPUFifoReady = GX_TRUE;
    CPUFifo.bindCPU = GX_TRUE;

    if (CPGPLinkCheck()) {
        CPGPLinked = GX_TRUE;
        CPUFifo.bindGP = GX_TRUE;

        reg = 0;
        __piReg[3] = TOPHYSICAL(CPUFifo.base);
        __piReg[4] = TOPHYSICAL(CPUFifo.end);
        reg = GX_BITSET(reg, 3, 24, TOPHYSICAL(CPUFifo.writePtr) >> 5);
        reg = GX_BITSET(reg, 2, 1, 0);
        __piReg[5] = reg;

        __GXWriteFifoIntReset(GX_TRUE, GX_TRUE);
        __GXWriteFifoIntEnable(GX_TRUE, GX_FALSE);
        __GXFifoLink(GX_TRUE);
    } else {
        CPUFifo.bindGP = GX_FALSE;

        if (CPGPLinked) {
            __GXFifoLink(GX_FALSE);
            CPGPLinked = GX_FALSE;
        }

        __GXWriteFifoIntEnable(GX_FALSE, GX_FALSE);

        reg = 0;
        __piReg[3] = TOPHYSICAL(CPUFifo.base);
        __piReg[4] = TOPHYSICAL(CPUFifo.end);
        reg = GX_BITSET(reg, 3, 24, TOPHYSICAL(CPUFifo.writePtr) >> 5);
        reg = GX_BITSET(reg, 2, 1, 0);
        __piReg[5] = reg;
    }

    PPCSync();
    OSRestoreInterrupts(en);
}

void GXSetGPFifo(const GXFifoObj* fifo) {
    const GXFifoObjImpl* realFifo = (const GXFifoObjImpl*)fifo;
    BOOL en;
    u32 stbtmp;

    en = OSDisableInterrupts();
    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(GX_FALSE, GX_FALSE);

    if (fifo == NULL) {
        GPFifoReady = GX_FALSE;
        CPGPLinked = GX_FALSE;
        __GXFifoLink(GX_FALSE);
        GPFifo.bindGP = GPFifo.bindCPU = GX_FALSE;
        OSRestoreInterrupts(en);
        return;
    }

    GPFifo = *realFifo;
    GPFifoReady = GX_TRUE;
    GPFifo.bindGP = GX_TRUE;
    __cpReg[16] = TOPHYSICAL(GPFifo.base);
    __cpReg[18] = TOPHYSICAL(GPFifo.end);
    __cpReg[24] = GPFifo.count;
    __cpReg[26] = TOPHYSICAL(GPFifo.writePtr);
    __cpReg[28] = TOPHYSICAL(GPFifo.readPtr);
    __cpReg[20] = (u32)GPFifo.hiWatermark;
    __cpReg[22] = (u32)GPFifo.loWatermark;
    __cpReg[17] = TOPHYSICAL(GPFifo.base) >> 16;
    __cpReg[19] = TOPHYSICAL(GPFifo.end) >> 16;
    __cpReg[25] = GPFifo.count >> 16;
    __cpReg[27] = TOPHYSICAL(GPFifo.writePtr) >> 16;
    __cpReg[29] = TOPHYSICAL(GPFifo.readPtr) >> 16;
    __cpReg[21] = (u32)GPFifo.hiWatermark >> 16;
    __cpReg[23] = (u32)GPFifo.loWatermark >> 16;

    PPCSync();

    if (CPGPLinkCheck()) {
        CPGPLinked = GX_TRUE;
        GPFifo.bindCPU = GX_TRUE;
        __GXWriteFifoIntEnable(GX_TRUE, GX_FALSE);
        __GXFifoLink(GX_TRUE);
    } else {
        CPGPLinked = GX_FALSE;
        GPFifo.bindCPU = GX_FALSE;
        __GXWriteFifoIntEnable(GX_FALSE, GX_FALSE);
        __GXFifoLink(GX_FALSE);
    }

    stbtmp = gxdt->cpCtrlReg;
    stbtmp = GX_BITSET(stbtmp, 30, 1, 0);
    stbtmp = GX_BITSET(stbtmp, 26, 1, 0);
    __cpReg[1] = stbtmp;
    __cpReg[1] = gxdt->cpCtrlReg;
    __GXWriteFifoIntReset(GX_TRUE, GX_TRUE);
    __GXFifoReadEnable();
    OSRestoreInterrupts(en);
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
        CPUFifo.readPtr = GPFifo.readPtr;
        CPUFifo.count = GPFifo.count;
        GPFifo.writePtr = CPUFifo.writePtr;
        GPFifo.wrap = CPUFifo.wrap;
    } else if (CPUFifoReady) {
        CPUFifo.count = (u8*)CPUFifo.writePtr - (u8*)CPUFifo.readPtr;
        if (CPUFifo.count < 0) {
            CPUFifo.count += CPUFifo.size;
        }
    }

    OSRestoreInterrupts(enabled);
}

GXBool __GXIsGPFifoReady(void) {
    return GPFifoReady;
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

BOOL GXGetCPUFifo(GXFifoObj* fifo) {
    if (!CPUFifoReady) {
        return FALSE;
    }
    GXFlush();
    __GXSaveFifo();
    *(GXFifoObjImpl*)fifo = CPUFifo;
    return TRUE;
}

BOOL GXGetGPFifo(GXFifoObj* fifo) {
    if (!GPFifoReady) {
        return FALSE;
    }
    __GXSaveFifo();
    *(GXFifoObjImpl*)fifo = GPFifo;
    return TRUE;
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

GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback) {
    BOOL enabled;
    GXBreakPtCallback old = BreakPointCB;

    enabled = OSDisableInterrupts();
    BreakPointCB = callback;
    OSRestoreInterrupts(enabled);
    return old;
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

void GXDisableBreakPt(void) {
    BOOL enabled = OSDisableInterrupts();

    gxdt->cpCtrlReg &= ~0x2;
    gxdt->cpCtrlReg &= ~0x20;
    __cpReg[1] = gxdt->cpCtrlReg;
    __GXCurrentBP = NULL;
    OSRestoreInterrupts(enabled);
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    __GXCurrentThread = OSGetCurrentThread();
    GXOverflowSuspendInProgress = 0;
    memset(&CPUFifo, 0, sizeof(GXFifoObjImpl));
    memset(&GPFifo, 0, sizeof(GXFifoObjImpl));
    CPUFifoReady = 0;
    GPFifoReady = 0;
}

static void __GXFifoReadEnable(void) {
    gxdt->cpCtrlReg = GX_BITSET(gxdt->cpCtrlReg, 31, 1, 1);
    __cpReg[1] = gxdt->cpCtrlReg;
}

static void __GXFifoReadDisable(void) {
    gxdt->cpCtrlReg = GX_BITSET(gxdt->cpCtrlReg, 31, 1, 0);
    __cpReg[1] = gxdt->cpCtrlReg;
}

static void __GXFifoLink(GXBool en) {
    gxdt->cpCtrlReg = GX_BITSET(gxdt->cpCtrlReg, 27, 1, en ? 1 : 0);
    __cpReg[1] = gxdt->cpCtrlReg;
}

void __GXCleanGPFifo(void) {
    BOOL enabled;

    if (!GPFifoReady) {
        return;
    }

    enabled = OSDisableInterrupts();

    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(FALSE, FALSE);

    // Drop everything the GP has not read yet.
    GPFifo.readPtr = GPFifo.writePtr;
    GPFifo.count = 0;

    __cpReg[GX_CP_MMIO_FIFO_COUNT_LO] = GPFifo.count;
    __cpReg[GX_CP_MMIO_FIFO_WRITE_PTR_LO] = (u32)GPFifo.writePtr;
    __cpReg[GX_CP_MMIO_FIFO_READ_PTR_LO] = (u32)GPFifo.readPtr;
    __cpReg[GX_CP_MMIO_FIFO_COUNT_HI] = GPFifo.count >> 16;
    __cpReg[GX_CP_MMIO_FIFO_WRITE_PTR_HI] =
        ((u32)GPFifo.writePtr & 0x3FFFFFFF) >> 16;
    __cpReg[GX_CP_MMIO_FIFO_READ_PTR_HI] =
        ((u32)GPFifo.readPtr & 0x3FFFFFFF) >> 16;

    PPCSync();

    if (CPGPLinked) {
        CPUFifo.readPtr = GPFifo.readPtr;
        CPUFifo.writePtr = GPFifo.writePtr;
        CPUFifo.count = GPFifo.count;

        __piReg[PI_FIFO_WRITE_PTR] =
            GX_BITSET(0, 3, 24, ((u32)CPUFifo.writePtr & 0x3FFFFFFF) >> 5);

        __GXWriteFifoIntEnable(TRUE, FALSE);
        __GXFifoLink(TRUE);
    }

    // Disable the breakpoint.
    GX_CP_SET_BIT(gxdt->cpCtrlReg, GX_CP_CONTROL_BREAKPOINT, 0);
    GX_CP_SET_BIT(gxdt->cpCtrlReg, GX_CP_CONTROL_BREAKPOINT_INT, 0);
    __cpReg[GX_CP_MMIO_CONTROL] = gxdt->cpCtrlReg;
    __GXCurrentBP = NULL;

    __GXWriteFifoIntReset(TRUE, TRUE);
    __GXFifoReadEnable();

    OSRestoreInterrupts(enabled);
}

OSThread* GXGetCurrentGXThread(void) {
    return __GXCurrentThread;
}
