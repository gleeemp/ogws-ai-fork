#include <revolution/AXFX.h>
#include <revolution/MEM.h>
#include <revolution/OS.h>

void dummy(u32 zero, ...);

static BOOL __InitParams(AXFX_CHORUS_EXP* fx);
static BOOL __AllocDelay(AXFX_CHORUS_EXP* fx);
static BOOL __InitDelay(AXFX_CHORUS_EXP* fx);
static void __FreeDelay(AXFX_CHORUS_EXP* fx);
static void __CalcLFO(u32 param_1[], AXFX_CHORUS_EXP_LFO* fx);

u32 AXFXChorusExpGetMemSize(const AXFX_CHORUS_EXP* fx) {
    return 0x9600;
}

BOOL AXFXChorusExpInit(AXFX_CHORUS_EXP* fx) {
    BOOL enabled;

    enabled = OSDisableInterrupts();
    fx->active |= 1;
    (fx->delay).size = 0xc80;

    if (!__AllocDelay(fx)) {
        AXFXChorusExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    if (!__InitDelay(fx)) {
        AXFXChorusExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    if (!__InitParams(fx)) {
        AXFXChorusExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    fx->active &= ~1;
    OSRestoreInterrupts(enabled);

    return TRUE;
}

BOOL AXFXChorusExpSettings(AXFX_CHORUS_EXP* fx) {
    BOOL enabled;
    BOOL success;

    enabled = OSDisableInterrupts();
    fx->active |= TRUE;
    AXFXChorusExpShutdown(fx);

    success = AXFXChorusExpInit(fx);

    if (success == FALSE) {
        AXFXChorusExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    fx->active |= 2;
    fx->active &= ~1;
    OSRestoreInterrupts(enabled);

    return success;
}

void AXFXChorusExpShutdown(AXFX_CHORUS_EXP* fx) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    __FreeDelay(fx);

    OSRestoreInterrupts(enabled);
}

void AXFXChorusExpCallback(AXFX_BUFFERUPDATE* update, AXFX_CHORUS_EXP* fx) {
    s32 lfo[0x60];
    s32* pOut[3];
    s32* pIn[3];
    s32* pSend[3];
    s32 i;
    s32 ch;
    s32 k;
    u32 count;
    s32 pos;
    u32 frac;
    u32 lastPos;
    u32 histIndex;
    f32* coef;
    f32 sample;
    f32 out;

    if (fx->active != 0) {
        fx->active &= ~2;
        return;
    }

    pOut[0] = update->left;
    pOut[1] = update->right;
    pOut[2] = update->surround;

    if (fx->busIn != NULL) {
        pIn[0] = fx->busIn->left;
        pIn[1] = fx->busIn->right;
        pIn[2] = fx->busIn->surround;
    }

    if (fx->busOut != NULL) {
        pSend[0] = fx->busOut->left;
        pSend[1] = fx->busOut->right;
        pSend[2] = fx->busOut->surround;
    }

    __CalcLFO((u32*)lfo, &fx->lfo);

    for (i = 0; i < 0x60; i++) {
        pos = fx->delay.outPos + lfo[i];
        if (pos >= fx->delay.sizeFP) {
            pos -= fx->delay.sizeFP;
        } else if ((s32)pos < 0) {
            pos += fx->delay.sizeFP;
        }

        count = (pos - fx->delay.lastPos);
        if ((s32)count < 0) {
            count += fx->delay.sizeFP;
        }

        frac = count & 0xFFFF;
        count >>= 16;
        lastPos = fx->delay.lastPos >> 16;
        histIndex = fx->histIndex;

        fx->delay.lastPos = pos & ~0xFFFF;

        while (count != 0) {
            for (ch = 0; ch < 3; ch++) {
                fx->history[ch][histIndex] = fx->delay.line[ch][lastPos];
            }

            histIndex = (histIndex + 1) & 3;
            lastPos++;
            if (lastPos >= fx->delay.size) {
                lastPos = 0;
            }
            count--;
        }

        coef = __AXFXGetSrcCoef(frac >> 9);

        for (ch = 0; ch < 3; ch++) {
            sample = 0.0f;
            for (k = 0; k < 4; k++) {
                sample += coef[k] * fx->history[ch][histIndex];
                histIndex = (histIndex + 1) & 3;
            }

            if (fx->busIn != NULL) {
                out = (f32)(*pIn[ch] + *pOut[ch]);
                pIn[ch]++;
            } else {
                out = (f32)(*pOut[ch]);
            }

            fx->delay.line[ch][fx->delay.inPos] = out + fx->feedback * sample;
            *pOut[ch] = (s32)(sample * fx->outGain);
            pOut[ch]++;

            if (fx->busOut != NULL) {
                *pSend[ch] = (s32)(sample * fx->sendGain);
                pSend[ch]++;
            }
        }

        fx->histIndex = histIndex;

        fx->delay.inPos++;
        if (fx->delay.inPos >= fx->delay.size) {
            fx->delay.inPos = 0;
        }

        fx->delay.outPos += 0x10000;
        if (fx->delay.outPos >= fx->delay.sizeFP) {
            fx->delay.outPos = 0;
        }
    }
}

static BOOL __AllocDelay(AXFX_CHORUS_EXP* fx) {
    f32** line = fx->delay.line;
    u32 i;

    for (i = 0; i < 3; i++, line++) {
        *line = __AXFXAlloc(fx->delay.size * sizeof(f32));
        if (*line == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

static BOOL __InitDelay(AXFX_CHORUS_EXP* fx) {
    f32** line = fx->delay.line;
    u32 i;
    u32 uVar2;

    for (i = 0; i < 3; i++, line++) {
        if (*line == NULL) {
            return FALSE;
        }

        memset(*line, 0, (fx->delay).size * sizeof(f32));
    }

    (fx->delay).inPos = 0;
    uVar2 = (u32)(fx->delayTime * 32.0f);
    uVar2 = ((fx->delay).size - uVar2) * 0x10000;
    (fx->delay).sizeFP = (fx->delay).size << 0x10;
    (fx->delay).outPos = uVar2;
    (fx->delay).lastPos = uVar2;

    return TRUE;
}

static void __FreeDelay(AXFX_CHORUS_EXP* fx) {
    u32 i;

    fx->active |= TRUE;
    for (i = 0; i < 3; i++) {
        if (fx->delay.line[i] != NULL) {
            __AXFXFree(fx->delay.line[i]);
        }
        fx->delay.line[i] = NULL;
    }
}

static BOOL __InitParams(AXFX_CHORUS_EXP* fx) {
    s32 j;
    s32 i;
    s32* table;

    s32 phaseAdd;
    s32 tempSamp;
    f32 gradFactor;
    f32 depthSamp;
    f32 tempVal;
    f32 stepSamp;

    if ((fx->delayTime < 0.1f) || (fx->delayTime > 50.0f)) {
        return FALSE;
    }
    if ((fx->depth < 0.0f) || (fx->depth > 1.0f)) {
        return FALSE;
    }
    if ((fx->rate < 0.1f) || (fx->rate > 2.0f)) {
        return FALSE;
    }
    if ((fx->feedback < 0.0f) || (fx->feedback >= 1.0f)) {
        return FALSE;
    }
    if ((fx->outGain < 0.0f) || (fx->outGain > 1.0f)) {
        return FALSE;
    }
    if ((fx->sendGain < 0.0f) || (fx->sendGain > 1.0f)) {
        return FALSE;
    }
    table = __AXFXGetLfoSinTable();
    fx->lfo.table = table;

    depthSamp = 32.0f * fx->delayTime * fx->depth;
    if (depthSamp >= 32.0f * fx->delayTime) {
        depthSamp -= 1.0f;
        if (depthSamp < 0.0f) {
            depthSamp = 0.0f;
        }
    }

    fx->lfo.lastNum = -1;
    fx->lfo.phase = 0;
    fx->lfo.sign = 0;

    tempSamp = (s32)(65536.0f * depthSamp);
    fx->lfo.depthSamp = tempSamp;

    fx->lfo.grad = fx->lfo.lastValue = 0;

    phaseAdd = (s32)(65536.0f * (((tempVal = 256.0f) * fx->rate) / 32000.0f));
    fx->lfo.phaseAdd = phaseAdd;

    stepSamp = (1.25f / 320) * (32000 / fx->rate);
    gradFactor = depthSamp / stepSamp;

    tempSamp = (s32)(65536.0f * stepSamp);
    fx->lfo.stepSamp = tempSamp;

    fx->lfo.gradFactor = (s32)(65536.0f * gradFactor);

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            fx->history[i][j] = 0.0f;
        }
    }

    fx->histIndex = 0;

    return TRUE;
}

void __CalcLFO(u32* out, AXFX_CHORUS_EXP_LFO* lfo) {
    u32 samp;
    u32 lastNum;
    s32 tableVal;
    s64 value;
    u64 diff;
    s32 wtf;

    for (samp = 0x60; samp != 0; samp--) {
        lastNum = lfo->phase & 0xFFFF0000;
        if (lastNum != lfo->lastNum) {
            lfo->lastNum = lastNum;
            lastNum = lastNum >> 16;
            tableVal = lfo->table[lastNum];
            diff = lfo->table[(lastNum + (wtf = 1)) & 0x7F] - tableVal;
            lfo->grad = (s32)((((s64)diff) * (lfo->gradFactor)) >> 24);
            value = (((s64)tableVal) * lfo->depthSamp) >> 24;
        } else {
            value = (s64)(lfo->lastValue + lfo->grad);
        }

        lfo->lastValue = (s32)value;
        if (lfo->sign >= 1) {
            value = -value;
        }

        lfo->phase += lfo->phaseAdd;
        if ((lfo->phase & 0xFF800000) != 0) {
            lfo->phase &= 0x7FFFFF;
            lfo->sign ^= wtf;
        }
        *(out++) = (u32)value;
    }
}
