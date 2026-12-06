#include <math.h>
#include <revolution/AX.h>
#include <revolution/AXFX.h>
#include <revolution/OS.h>
#include <string.h>

static u32 __EarlySizeTable[24] = {
    157, 479, 829, 317, 809, 1117, 479, 941, 1487, 641, 1259, 1949,
    797, 1667, 2579, 967, 1901, 2903, 1123, 2179, 3413, 1279, 2477, 3889,
};

static f32 __EarlyCoefTable[24] = {
    0.4f,  -1.0f,  0.3f, 0.5f,  -0.95f, 0.3f, 0.6f,  -0.9f,  0.3f,
    0.75f, -0.85f, 0.3f, -0.9f, 0.8f,   0.3f, -1.0f, 0.7f,   0.3f,
    -1.0f, 0.7f,   0.3f, -1.0f, 0.7f,   0.3f,
};

static u32 __FilterSizeTable[7][9] = {
    {1789, 1999, 2333, 433, 149, 47, 73, 67, 71},
    {149, 293, 449, 251, 103, 47, 73, 67, 71},
    {947, 1361, 1531, 433, 137, 47, 73, 67, 71},
    {1279, 1531, 1973, 509, 149, 47, 73, 67, 71},
    {1531, 1847, 2297, 563, 179, 47, 73, 67, 71},
    {1823, 2357, 2693, 571, 137, 47, 73, 67, 71},
    {1823, 2357, 2693, 571, 179, 47, 73, 67, 71},
};

static BOOL __AllocDelayLine(AXFX_REVERBHI_EXP_DPL2* fx);
static void __BzeroDelayLines(AXFX_REVERBHI_EXP_DPL2* fx);
static void __FreeDelayLine(AXFX_REVERBHI_EXP_DPL2* fx);
static BOOL __InitParams(AXFX_REVERBHI_EXP_DPL2* fx);

BOOL AXFXReverbHiExpInitDpl2(AXFX_REVERBHI_EXP_DPL2* fx) {
    BOOL intr;

    intr = OSDisableInterrupts();
    if (AXGetMode() != AX_OUTPUT_DPL2) {
        OSRestoreInterrupts(intr);
        return FALSE;
    }

    fx->active = 1;

    if (fx->preDelayTimeMax < 0.0f) {
        AXFXReverbHiExpShutdownDpl2(fx);
        OSRestoreInterrupts(intr);
        return FALSE;
    }

    fx->earlyMaxLength = __EarlySizeTable[23];
    fx->preDelayMaxLength = fx->preDelayTimeMax * 32000.0f;

    fx->combMaxLength[0] = __FilterSizeTable[6][0];
    fx->combMaxLength[1] = __FilterSizeTable[6][1];
    fx->combMaxLength[2] = __FilterSizeTable[6][2];
    fx->allpassMaxLength[0] = __FilterSizeTable[6][3];
    fx->allpassMaxLength[1] = __FilterSizeTable[6][4];
    fx->lastAllpassMaxLength[0] = __FilterSizeTable[6][5];
    fx->lastAllpassMaxLength[1] = __FilterSizeTable[6][6];
    fx->lastAllpassMaxLength[2] = __FilterSizeTable[6][7];
    fx->lastAllpassMaxLength[3] = __FilterSizeTable[6][8];

    if (!__AllocDelayLine(fx)) {
        AXFXReverbHiExpShutdownDpl2(fx);
        OSRestoreInterrupts(intr);

        return FALSE;
    }

    __BzeroDelayLines(fx);

    if (!__InitParams(fx)) {
        AXFXReverbHiExpShutdownDpl2(fx);
        OSRestoreInterrupts(intr);

        return FALSE;
    }

    fx->active &= ~1;
    OSRestoreInterrupts(intr);

    return TRUE;
}

BOOL AXFXReverbHiExpSettingsDpl2(AXFX_REVERBHI_EXP_DPL2* fx) {
    BOOL intr;

    intr = OSDisableInterrupts();
    fx->active |= 1;

    AXFXReverbHiExpShutdownDpl2(fx);

    if (!AXFXReverbHiExpInitDpl2(fx)) {
        AXFXReverbHiExpShutdownDpl2(fx);
        OSRestoreInterrupts(intr);

        return FALSE;
    }

    fx->active = (fx->active | 2) & ~1;
    OSRestoreInterrupts(intr);

    return TRUE;
}

void AXFXReverbHiExpShutdownDpl2(AXFX_REVERBHI_EXP_DPL2* fx) {
    BOOL intr;

    intr = OSDisableInterrupts();
    fx->active |= 1;
    __FreeDelayLine(fx);
    OSRestoreInterrupts(intr);
}

static BOOL __AllocDelayLine(AXFX_REVERBHI_EXP_DPL2* fx) {
    u32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        fx->earlyLine[i] = __AXFXAlloc(fx->earlyMaxLength * 4);
        if (fx->earlyLine[i] == NULL) {
            return FALSE;
        }

        if (fx->preDelayMaxLength != 0) {
            fx->preDelayLine[i] = __AXFXAlloc(fx->preDelayMaxLength * 4);
            if (fx->preDelayLine[i] == NULL) {
                return FALSE;
            }
        } else {
            fx->preDelayLine[i] = NULL;
        }

        for (j = 0; j < 3; j++) {
            fx->combLine[i][j] = __AXFXAlloc(fx->combMaxLength[j] * 4);
            if (fx->combLine[i][j] == NULL) {
                return FALSE;
            }
        }

        for (j = 0; j < 2; j++) {
            fx->allpassLine[i][j] = __AXFXAlloc(fx->allpassMaxLength[j] * 4);
            if (fx->allpassLine[i][j] == NULL) {
                return FALSE;
            }
        }

        fx->lastAllpassLine[i] = __AXFXAlloc(fx->lastAllpassMaxLength[i] * 4);
        if (fx->lastAllpassLine[i] == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

static void __BzeroDelayLines(AXFX_REVERBHI_EXP_DPL2* fx) {
    u32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        if (fx->earlyLine[i] != NULL) {
            memset(fx->earlyLine[i], 0, fx->earlyMaxLength * 4);
        }

        if (fx->preDelayLine[i] != NULL) {
            memset(fx->preDelayLine[i], 0, fx->preDelayMaxLength * 4);
        }

        for (j = 0; j < 3; j++) {
            if (fx->combLine[i][j] != NULL) {
                memset(fx->combLine[i][j], 0, fx->combMaxLength[j] * 4);
            }
        }

        for (j = 0; j < 2; j++) {
            if (fx->allpassLine[i][j] != NULL) {
                memset(fx->allpassLine[i][j], 0, fx->allpassMaxLength[j] * 4);
            }
        }

        if (fx->lastAllpassLine[i] != NULL) {
            memset(fx->lastAllpassLine[i], 0, fx->lastAllpassMaxLength[i] * 4);
        }
    }
}

static void __FreeDelayLine(AXFX_REVERBHI_EXP_DPL2* fx) {
    u32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        if (fx->earlyLine[i] != NULL) {
            __AXFXFree(fx->earlyLine[i]);
            fx->earlyLine[i] = NULL;
        }

        if (fx->preDelayLine[i] != NULL) {
            __AXFXFree(fx->preDelayLine[i]);
            fx->preDelayLine[i] = NULL;
        }

        for (j = 0; j < 3; j++) {
            if (fx->combLine[i][j] != NULL) {
                __AXFXFree(fx->combLine[i][j]);
                fx->combLine[i][j] = NULL;
            }
        }

        for (j = 0; j < 2; j++) {
            if (fx->allpassLine[i][j] != NULL) {
                __AXFXFree(fx->allpassLine[i][j]);
                fx->allpassLine[i][j] = NULL;
            }
        }

        if (fx->lastAllpassLine[i] != NULL) {
            __AXFXFree(fx->lastAllpassLine[i]);
            fx->lastAllpassLine[i] = NULL;
        }
    }
}

static BOOL __InitParams(AXFX_REVERBHI_EXP_DPL2* fx) {
    u32 i;

    if (fx->earlyMode >= 8) {
        return FALSE;
    }

    if (fx->preDelayTime < 0.0f || fx->preDelayTime > fx->preDelayTimeMax) {
        return FALSE;
    }

    if (fx->fusedMode >= 6) {
        return FALSE;
    }

    if (fx->fusedTime < 0.0f) {
        return FALSE;
    }

    if (fx->coloration < 0.0f || fx->coloration > 1.0f) {
        return FALSE;
    }

    if (fx->damping < 0.0f || fx->damping > 1.0f) {
        return FALSE;
    }

    if (fx->crosstalk < 0.0f || fx->crosstalk > 1.0f) {
        return FALSE;
    }

    if (fx->earlyGain < 0.0f || fx->earlyGain > 1.0f) {
        return FALSE;
    }

    if (fx->fusedGain < 0.0f || fx->fusedGain > 1.0f) {
        return FALSE;
    }

    if (fx->outGain < 0.0f || fx->outGain > 1.0f) {
        return FALSE;
    }

    if (fx->sendGain < 0.0f || fx->sendGain > 1.0f) {
        return FALSE;
    }

    fx->earlyLength = __EarlySizeTable[fx->earlyMode * 3 + 2];
    fx->earlyPos[0] = fx->earlyLength - __EarlySizeTable[fx->earlyMode * 3];
    fx->earlyCoef[0] =
        0.6f * (fx->earlyGain * __EarlyCoefTable[fx->earlyMode * 3]);
    fx->earlyPos[1] =
        fx->earlyLength - __EarlySizeTable[fx->earlyMode * 3 + 1];
    fx->earlyCoef[1] =
        0.6f * (fx->earlyGain * __EarlyCoefTable[fx->earlyMode * 3 + 1]);
    fx->earlyPos[2] =
        fx->earlyLength - __EarlySizeTable[fx->earlyMode * 3 + 2];
    fx->earlyCoef[2] =
        0.6f * (fx->earlyGain * __EarlyCoefTable[fx->earlyMode * 3 + 2]);
    fx->preDelayPos = 0;
    fx->preDelayLength = 32000.0f * fx->preDelayTime;

    for (i = 0; i < 3; i++) {
        fx->combPos[i] = 0;
        fx->combLength[i] = __FilterSizeTable[fx->fusedMode][i];
        fx->combCoef[i] =
            pow(10.0, -3.0f * fx->combLength[i] / (32000.0f * fx->fusedTime));
    }

    fx->allpassPos[0] = 0;
    fx->allpassLength[0] = __FilterSizeTable[fx->fusedMode][3];
    fx->allpassPos[1] = 0;
    fx->allpassLength[1] = __FilterSizeTable[fx->fusedMode][4];

    fx->lastAllpassPos[0] = 0;
    fx->lastAllpassLength[0] = __FilterSizeTable[fx->fusedMode][5];
    fx->lastAllpassPos[1] = 0;
    fx->lastAllpassLength[1] = __FilterSizeTable[fx->fusedMode][6];
    fx->lastAllpassPos[2] = 0;
    fx->lastAllpassLength[2] = __FilterSizeTable[fx->fusedMode][7];
    fx->lastAllpassPos[3] = 0;
    fx->lastAllpassLength[3] = __FilterSizeTable[fx->fusedMode][8];

    fx->allpassCoef = fx->coloration;
    fx->lpfCoef = 1.0f - fx->damping;
    if (fx->lpfCoef > 0.95f) {
        fx->lpfCoef = 0.95f;
    }

    fx->lastLpfOut[0] = 0.0f;
    fx->lastLpfOut[1] = 0.0f;
    fx->lastLpfOut[2] = 0.0f;
    fx->lastLpfOut[3] = 0.0f;

    return TRUE;
}

u32 AXFXReverbHiExpGetMemSizeDpl2(const AXFX_REVERBHI_EXP_DPL2* fx) {
    u32 size;

    size = __EarlySizeTable[23] + (s32)(fx->preDelayTimeMax * 32000.0f);
    size += __FilterSizeTable[6][0];
    size += __FilterSizeTable[6][1];
    size += __FilterSizeTable[6][2];
    size += __FilterSizeTable[6][3];
    size += __FilterSizeTable[6][4];
    size *= 4;
    size += __FilterSizeTable[6][5];
    size += __FilterSizeTable[6][6];
    size += __FilterSizeTable[6][7];
    size += __FilterSizeTable[6][8];

    return size * 4;
}
