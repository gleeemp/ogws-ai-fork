#include <math.h>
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

static u32 __FilterSizeTable[7][8] = {
    {1789, 1999, 2333, 433, 149, 47, 73, 67},
    {149, 293, 449, 251, 103, 47, 73, 67},
    {947, 1361, 1531, 433, 137, 47, 73, 67},
    {1279, 1531, 1973, 509, 149, 47, 73, 67},
    {1531, 1847, 2297, 563, 179, 47, 73, 67},
    {1823, 2357, 2693, 571, 137, 47, 73, 67},
    {1823, 2357, 2693, 571, 179, 47, 73, 67},
};

static BOOL __AllocDelayLine(AXFX_REVERBHI_EXP* fx);
static void __BzeroDelayLines(AXFX_REVERBHI_EXP* fx);
static void __FreeDelayLine(AXFX_REVERBHI_EXP* fx);
static BOOL __InitParams(AXFX_REVERBHI_EXP* fx);

BOOL AXFXReverbHiExpInit(AXFX_REVERBHI_EXP* fx) {
    BOOL intr;

    intr = OSDisableInterrupts();
    fx->active = 1;

    if (fx->preDelayTimeMax < 0.0f) {
        AXFXReverbHiExpShutdown(fx);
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

    if (!__AllocDelayLine(fx)) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(intr);

        return FALSE;
    }

    __BzeroDelayLines(fx);

    if (!__InitParams(fx)) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(intr);

        return FALSE;
    }

    fx->active &= ~1;
    OSRestoreInterrupts(intr);

    return TRUE;
}

BOOL AXFXReverbHiExpSettings(AXFX_REVERBHI_EXP* fx) {
    BOOL intr;

    intr = OSDisableInterrupts();
    fx->active |= 1;

    AXFXReverbHiExpShutdown(fx);

    if (!AXFXReverbHiExpInit(fx)) {
        AXFXReverbHiExpShutdown(fx);
        OSRestoreInterrupts(intr);

        return FALSE;
    }

    fx->active = (fx->active | 2) & ~1;
    OSRestoreInterrupts(intr);

    return TRUE;
}

void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP* fx) {
    BOOL intr;

    intr = OSDisableInterrupts();
    fx->active |= 1;
    __FreeDelayLine(fx);
    OSRestoreInterrupts(intr);
}

static BOOL __AllocDelayLine(AXFX_REVERBHI_EXP* fx) {
    u32 i;
    u32 j;

    for (i = 0; i < 3; i++) {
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

static void __BzeroDelayLines(AXFX_REVERBHI_EXP* fx) {
    u32 i;
    u32 j;

    for (i = 0; i < 3; i++) {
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

static void __FreeDelayLine(AXFX_REVERBHI_EXP* fx) {
    u32 i;
    u32 j;

    for (i = 0; i < 3; i++) {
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

static BOOL __InitParams(AXFX_REVERBHI_EXP* fx) {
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

    fx->allpassCoef = fx->coloration;
    fx->lpfCoef = 1.0f - fx->damping;
    if (fx->lpfCoef > 0.95f) {
        fx->lpfCoef = 0.95f;
    }

    fx->lastLpfOut[0] = 0.0f;
    fx->lastLpfOut[1] = 0.0f;
    fx->lastLpfOut[2] = 0.0f;

    return TRUE;
}

u32 AXFXReverbHiExpGetMemSize(const AXFX_REVERBHI_EXP* fx) {
    u32 size;

    size = __EarlySizeTable[23] + (s32)(fx->preDelayTimeMax * 32000.0f);
    size += __FilterSizeTable[6][0];
    size += __FilterSizeTable[6][1];
    size += __FilterSizeTable[6][2];
    size += __FilterSizeTable[6][3];
    size += __FilterSizeTable[6][4];
    size *= 3;
    size += __FilterSizeTable[6][5];
    size += __FilterSizeTable[6][6];
    size += __FilterSizeTable[6][7];

    return size * 4;
}

void AXFXReverbHiExpCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_REVERBHI_EXP* reverb) {
    u32 ch, i;
    u32 samp;
    s32* input[3];
    f32 output[3];
    f32 data;
    f32* earlyLine;
    f32 earlyOut;
    f32* preDelayLine;
    f32 preDelayOut;
    f32 filterOut;
    f32* combLine;
    f32 combOutOne;
    f32* allpass;
    f32 outTmp;
    f32 allpassIn;
    f32 allpassCoef;
    f32 lpfOut;
    f32 lpfCoef1;
    f32 lpfCoef2;
    f32 fusedOut[3];
    f32 fusedGain;
    f32 crosstalkGain;
    f32 crosstalkL;
    f32 crosstalkR;
    f32 crosstalkS;
    s32* inBusData[3];
    s32* outBusData[3];

    if (reverb->active != 0) {
        reverb->active &= ~2;
        return;
    }

    input[0] = bufferUpdate->left;
    input[1] = bufferUpdate->right;
    input[2] = bufferUpdate->surround;

    if (reverb->busIn != NULL) {
        inBusData[0] = reverb->busIn->left;
        inBusData[1] = reverb->busIn->right;
        inBusData[2] = reverb->busIn->surround;
    }

    if (reverb->busOut != NULL) {
        outBusData[0] = reverb->busOut->left;
        outBusData[1] = reverb->busOut->right;
        outBusData[2] = reverb->busOut->surround;
    }

    lpfCoef1 = 1.0f - reverb->lpfCoef;
    lpfCoef2 = reverb->lpfCoef;
    allpassCoef = reverb->allpassCoef;
    fusedGain = reverb->fusedGain * 0.6f;
    crosstalkGain = reverb->crosstalk * 0.5f;

    for (samp = 0; samp < 96; samp++) {
        for (ch = 0; ch < 3; ch++) {
            if (reverb->busIn != NULL) {
                data = (f32)(*(input[ch]) + *(inBusData[ch]++));
            } else {
                data = (f32)(*input[ch]);
            }

            earlyLine = reverb->earlyLine[ch];
            earlyOut = earlyLine[reverb->earlyPos[0]] * reverb->earlyCoef[0] + earlyLine[reverb->earlyPos[1]] * reverb->earlyCoef[1] +
                       earlyLine[reverb->earlyPos[2]] * reverb->earlyCoef[2];

            if (reverb->preDelayLength != 0) {
                preDelayLine = reverb->preDelayLine[ch];
                preDelayOut = preDelayLine[reverb->preDelayPos];
                preDelayLine[reverb->preDelayPos] = data;
            } else {
                preDelayOut = data;
            }

            filterOut = 0.0f;
            for (i = 0; i < 3; i++) {
                combLine = reverb->combLine[ch][i];
                combOutOne = combLine[reverb->combPos[i]];
                combLine[reverb->combPos[i]] = preDelayOut + (combOutOne * reverb->combCoef[i]);
                filterOut += combOutOne;
            }

            for (i = 0; i < 2; i++) {
                allpass = reverb->allpassLine[ch][i];
                outTmp = allpass[reverb->allpassPos[i]];
                allpassIn = filterOut + outTmp * allpassCoef;
                allpass[reverb->allpassPos[i]] = allpassIn;
                filterOut = outTmp - allpassIn * allpassCoef;
            }

            lpfOut = lpfCoef1 * filterOut + lpfCoef2 * reverb->lastLpfOut[ch];
            reverb->lastLpfOut[ch] = lpfOut;
            allpass = reverb->lastAllpassLine[ch];
            outTmp = allpass[reverb->lastAllpassPos[ch]];
            allpassIn = lpfOut + outTmp * allpassCoef;
            allpass[reverb->lastAllpassPos[ch]] = allpassIn;
            fusedOut[ch] = outTmp - allpassIn * allpassCoef;
            if (++reverb->lastAllpassPos[ch] >= reverb->lastAllpassLength[ch]) {
                reverb->lastAllpassPos[ch] = 0;
            }

            fusedOut[ch] *= fusedGain;
            fusedOut[ch] += earlyOut;
        }

        crosstalkL = fusedOut[1] + fusedOut[2];
        crosstalkR = fusedOut[0] + fusedOut[2];
        crosstalkS = fusedOut[0] + fusedOut[1];

        output[0] = fusedOut[0] + crosstalkL * crosstalkGain;
        output[1] = fusedOut[1] + crosstalkR * crosstalkGain;
        output[2] = fusedOut[2] + crosstalkS * crosstalkGain;

        *(input[0]++) = (s32)(output[0] * reverb->outGain);
        *(input[1]++) = (s32)(output[1] * reverb->outGain);
        *(input[2]++) = (s32)(output[2] * reverb->outGain);

        if (reverb->busOut != NULL) {
            *(outBusData[0]++) = (s32)(output[0] * reverb->sendGain);
            *(outBusData[1]++) = (s32)(output[1] * reverb->sendGain);
            *(outBusData[2]++) = (s32)(output[2] * reverb->sendGain);
        }

        for (i = 0; i < 3; i++) {
            if (++reverb->earlyPos[i] >= reverb->earlyLength) {
                reverb->earlyPos[i] = 0;
            }
        }

        if (reverb->preDelayLength != 0) {
            if (++reverb->preDelayPos >= reverb->preDelayLength) {
                reverb->preDelayPos = 0;
            }
        }

        for (i = 0; i < 3; i++) {
            if (++reverb->combPos[i] >= reverb->combLength[i]) {
                reverb->combPos[i] = 0;
            }
        }

        for (i = 0; i < 2; i++) {
            if (++reverb->allpassPos[i] >= reverb->allpassLength[i]) {
                reverb->allpassPos[i] = 0;
            }
        }
    }
}

