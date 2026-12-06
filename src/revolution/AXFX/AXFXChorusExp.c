#include <revolution/AXFX.h>
#include <revolution/AXFX/AXFXLfoTable.h>
#include <revolution/OS.h>
#include <string.h>

//! Number of samples in one delay line
#define DELAY_LINE_SAMPLES 0xC80

BOOL __InitParams(AXFX_CHORUS_EXP* fx);
void __CalcLFO(s32* out, AXFX_CHORUS_EXP_LFO* lfo);

u32 AXFXChorusExpGetMemSize(const AXFX_CHORUS_EXP* fx) {
    return DELAY_LINE_SAMPLES * sizeof(f32) * ARRAY_SIZE(fx->delay.line);
}

static BOOL __AllocDelayLine(AXFX_CHORUS_EXP* fx) {
    u32 i;

    for (i = 0; i < ARRAY_SIZE(fx->delay.line); i++) {
        fx->delay.line[i] = __AXFXAlloc(fx->delay.size * sizeof(f32));
        if (fx->delay.line[i] == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

static BOOL __InitDelayLine(AXFX_CHORUS_EXP* fx) {
    u32 i;

    for (i = 0; i < ARRAY_SIZE(fx->delay.line); i++) {
        if (fx->delay.line[i] == NULL) {
            return FALSE;
        }
        memset(fx->delay.line[i], 0, fx->delay.size * sizeof(f32));
    }

    fx->delay.inPos = 0;
    fx->delay.outPos = (fx->delay.size - (u32)(32.0f * fx->delayTime)) << 16;
    fx->delay.lastPos = fx->delay.outPos;
    fx->delay.sizeFP = fx->delay.size << 16;

    return TRUE;
}

BOOL AXFXChorusExpInit(AXFX_CHORUS_EXP* fx) {
    BOOL enabled;

    enabled = OSDisableInterrupts();

    fx->active |= 1;
    fx->delay.size = DELAY_LINE_SAMPLES;

    if (!__AllocDelayLine(fx)) {
        AXFXChorusExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    if (!__InitDelayLine(fx)) {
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
    fx->active |= 1;

    AXFXChorusExpShutdown(fx);

    success = AXFXChorusExpInit(fx);
    if (!success) {
        AXFXChorusExpShutdown(fx);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    fx->active = (fx->active | 2) & ~1;
    OSRestoreInterrupts(enabled);
    return success;
}

void AXFXChorusExpShutdown(AXFX_CHORUS_EXP* fx) {
    u32 i;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    fx->active |= 1;

    for (i = 0; i < ARRAY_SIZE(fx->delay.line); i++) {
        if (fx->delay.line[i] != NULL) {
            __AXFXFree(fx->delay.line[i]);
        }

        fx->delay.line[i] = NULL;
    }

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

    __CalcLFO(lfo, &fx->lfo);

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

BOOL __InitParams(AXFX_CHORUS_EXP* fx) {
    f32 delay;
    f32 depth;
    f32 step;
    u32 i;
    u32 j;

    if (fx->delayTime < 0.1f || fx->delayTime > 50.0f) {
        return FALSE;
    }

    if (fx->depth < 0.0f || fx->depth > 1.0f) {
        return FALSE;
    }

    if (fx->rate < 0.1f || fx->rate > 2.0f) {
        return FALSE;
    }

    if (fx->feedback < 0.0f || fx->feedback > 1.0f) {
        return FALSE;
    }

    if (fx->outGain < 0.0f || fx->outGain > 1.0f) {
        return FALSE;
    }

    if (fx->sendGain < 0.0f || fx->sendGain > 1.0f) {
        return FALSE;
    }

    fx->lfo.table = __AXFXGetLfoSinTable();

    delay = 32.0f * fx->delayTime;
    depth = delay * fx->depth;
    if (depth >= delay) {
        depth -= 1.0f;
        if (depth < 0.0f) {
            depth = 0.0f;
        }
    }

    step = 32000.0f / fx->rate * 0.00390625f;

    fx->lfo.stepSamp = (s32)(65536.0f * depth);
    fx->lfo.phaseAdd = (s32)(65536.0f * (256.0f * fx->rate / 32000.0f));
    fx->lfo.depthSamp = (s32)(65536.0f * step);
    fx->lfo.gradFactor = (s32)(65536.0f * (depth / step));

    fx->lfo.phase = 0;
    fx->lfo.sign = 0;
    fx->lfo.lastNum = -1;
    fx->lfo.lastValue = 0;
    fx->lfo.grad = 0;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            fx->history[i][j] = 0.0f;
        }
    }

    fx->histIndex = 0;

    return TRUE;
}

void __CalcLFO(s32* out, AXFX_CHORUS_EXP_LFO* lfo) {
    s64 value;
    u32 num;
    u32 i;

    for (i = 0; i < 0x60; i++) {
        num = lfo->phase >> 16;

        if (num != lfo->lastNum) {
            lfo->lastNum = num;
            value = ((s64)lfo->table[num] * lfo->depthSamp) >> 24;
            lfo->grad = ((s64)(lfo->table[(num + 1) & 0x1FF] - lfo->table[num]) *
                         lfo->gradFactor) >> 24;
        } else {
            value = lfo->lastValue + lfo->grad;
        }

        lfo->lastValue = value;

        if (lfo->sign >= 1) {
            value = -value;
        }

        lfo->phase += lfo->phaseAdd;
        if (lfo->phase & 0xFF800000) {
            lfo->phase &= 0x7FFFFF;
            lfo->sign ^= 1;
        }

        *out++ = value;
    }
}
