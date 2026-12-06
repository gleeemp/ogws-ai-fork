#include <revolution/GX.h>
#include <revolution/OS.h>

// PE register block of the pixel engine
#define peReg __peReg

static GXDrawSyncCallback TokenCB;
static GXDrawDoneCallback DrawDoneCB;
u8 DrawDone;
OSThreadQueue FinishQueue;

void GXSetMisc(UNKWORD token, UNKWORD val) {
    switch (token) {
    case 0:
        break;
    case 1:
        // vNum / vNumNot
        gxdt->SHORT_0x4 = (u16)val;
        gxdt->SHORT_0x0 = (u16)val == 0;
        gxdt->lastWriteWasXF = TRUE;
        if ((u16)val != 0) {
            gxdt->gxDirtyFlags |= GX_DIRTY_VCD;
        }
        break;
    case 2:
        gxdt->dlistSave = val != 0;
        break;
    case 3:
        gxdt->BYTE_0x5FA = val != 0;
        break;
    }
}

void GXFlush(void) {
    if (gxdt->gxDirtyFlags != 0) {
        __GXSetDirtyState();
    }

    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    WGPIPE.ui = 0;
    PPCSync();
}

void GXResetWriteGatherPipe(void) {
    while (PPCMfwpar() & 0x1) {
    }

    PPCMtwpar(0xC008000);
}

extern volatile void* __memReg;
#define __PIRegs ((volatile u32*)0xCC003000)
u8 __GXIsGPFifoReady(void);
void __GXCleanGPFifo(void);
void __GXInitRevisionBits(void);

#define GX_GET_MEM_REG(offset) (*(volatile u16*)((volatile u16*)__memReg + (offset)))

static inline u32 GXReadMEMReg(u32 addrLo, u32 addrHi) {
    u32 hiStart, hiNew, lo;

    hiStart = GX_GET_MEM_REG(addrHi);
    do {
        hiNew = hiStart;
        lo = GX_GET_MEM_REG(addrLo);
        hiStart = GX_GET_MEM_REG(addrHi);
    } while (hiStart != hiNew);

    return (hiStart << 16) | lo;
}

static void __GXAbortWait(u32 clocks) {
    s64 time0;
    s64 time1;

    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while (time1 - time0 <= clocks / 4);
}

static void __GXAbortWaitPECopyDone(void) {
    u32 peCnt0;
    u32 peCnt1;

    peCnt0 = GXReadMEMReg(0x28, 0x27);
    do {
        peCnt1 = peCnt0;
        __GXAbortWait(32);
        peCnt0 = GXReadMEMReg(0x28, 0x27);
    } while (peCnt0 != peCnt1);
}

void __GXAbort(void) {
    if (gxdt->BYTE_0x5FA && __GXIsGPFifoReady()) {
        __GXAbortWaitPECopyDone();
    }

    __PIRegs[PI_REG_0x18] = 1;
    __GXAbortWait(200);
    __PIRegs[PI_REG_0x18] = 0;
    __GXAbortWait(20);
}

void GXAbortFrame(void) {
    __GXAbort();

    if (__GXIsGPFifoReady()) {
        __GXCleanGPFifo();
        __GXInitRevisionBits();
        gxdt->gxDirtyFlags = 0;
        GXFlush();
    }
}

void GXSetDrawSync(u16 token) {
    BOOL enabled;
    u32 reg;

    enabled = OSDisableInterrupts();
    reg = 0x48000000 | token;
    GX_BP_LOAD_REG(reg);
    reg = GX_BITSET(reg, 16, 16, token);
    reg = GX_BITSET(reg, 0, 8, GX_BP_REG_PETOKEN);
    GX_BP_LOAD_REG(reg);
    GXFlush();
    OSRestoreInterrupts(enabled);
    gxdt->lastWriteWasXF = FALSE;
}

void GXDrawDone(void) {
    BOOL enabled;
    BOOL waitEnabled;

    enabled = OSDisableInterrupts();
    GX_BP_LOAD_REG(0x45000002);
    GXFlush();
    DrawDone = 0;
    OSRestoreInterrupts(enabled);

    waitEnabled = OSDisableInterrupts();
    while (!DrawDone) {
        OSSleepThread(&FinishQueue);
    }
    OSRestoreInterrupts(waitEnabled);
}

void GXPixModeSync(void) {
    GX_BP_LOAD_REG(gxdt->zControl);
    gxdt->lastWriteWasXF = FALSE;
}

void GXPokeAlphaMode(GXCompare func, u8 threshold) {
    u32 reg = (u32)(func << 8 | threshold);
    peReg[3] = reg;
}

void GXPokeAlphaRead(u32 mode) {
    u32 reg = 0;
    reg = GX_BITSET(reg, 30, 2, mode);
    reg = GX_BITSET(reg, 29, 1, 1);
    peReg[4] = reg;
}

void GXPokeAlphaUpdate(GXBool updateEnable) {
    u32 reg = peReg[1];
    reg = GX_BITSET(reg, 27, 1, updateEnable);
    peReg[1] = reg;
}

void GXPokeBlendMode(GXBlendMode type, GXBlendFactor src, GXBlendFactor dst,
                     GXLogicOp op) {
    u32 reg = peReg[1];
    reg = GX_BITSET(reg, 31, 1, (type == GX_BM_BLEND) || (type == GX_BM_SUBTRACT));
    reg = GX_BITSET(reg, 20, 1, type == GX_BM_SUBTRACT);
    reg = GX_BITSET(reg, 30, 1, type == GX_BM_LOGIC);
    reg = GX_BITSET(reg, 16, 4, op);
    reg = GX_BITSET(reg, 21, 3, src);
    reg = GX_BITSET(reg, 24, 3, dst);
    reg = GX_BITSET(reg, 0, 8, 0x41);
    peReg[1] = reg;
}

void GXPokeColorUpdate(GXBool updateEnable) {
    u32 reg = peReg[1];
    reg = GX_BITSET(reg, 28, 1, updateEnable);
    peReg[1] = reg;
}

void GXPokeDstAlpha(GXBool enable, u8 alpha) {
    u32 reg = 0;
    reg = GX_BITSET(reg, 24, 8, alpha);
    reg = GX_BITSET(reg, 23, 1, enable);
    peReg[2] = reg;
}

void GXPokeDither(GXBool dither) {
    u32 reg = peReg[1];
    reg = GX_BITSET(reg, 29, 1, dither);
    peReg[1] = reg;
}

void GXPokeZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable) {
    u32 reg = 0;
    reg = GX_BITSET(reg, 31, 1, compareEnable);
    reg = GX_BITSET(reg, 28, 3, func);
    reg = GX_BITSET(reg, 27, 1, updateEnable);
    peReg[0] = reg;
}

GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback cb) {
    GXDrawSyncCallback oldcb = TokenCB;
    BOOL enabled = OSDisableInterrupts();
    TokenCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

void GXTokenInterruptHandler(s16 intr, OSContext* context) {
    OSContext exceptionContext;
    u16 token = peReg[7];

    if (TokenCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        TokenCB(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }

    peReg[5] |= 4;
}

GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback cb) {
    GXDrawDoneCallback oldcb = DrawDoneCB;
    BOOL enabled = OSDisableInterrupts();
    DrawDoneCB = cb;
    OSRestoreInterrupts(enabled);
    return oldcb;
}

void GXFinishInterruptHandler(s16 intr, OSContext* context) {
    OSContext exceptionContext;

    peReg[5] |= 8;
    DrawDone = 1;
    if (DrawDoneCB != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        DrawDoneCB();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&FinishQueue);
}

void __GXPEInit(void) {
    __OSSetInterruptHandler(0x12, GXTokenInterruptHandler);
    __OSSetInterruptHandler(0x13, GXFinishInterruptHandler);
    OSInitThreadQueue(&FinishQueue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    peReg[5] |= 0xF;
}
