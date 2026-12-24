#include <Pack/types_pack.h>

#include <math.h>
#include <string.h>

#include <revolution/MTX.h>
#include <Pack/RPUtility/RPUtlSplineEval.h>

// fabricated: index wrap helper shared by the spline fills in this unit
static s32 WrapSplineIndex(UnkBig* p, s32 index) {
    while (index < 0) {
        index += p->m190;
    }
    while (index >= p->m190) {
        index -= p->m190;
    }
    return index;
}

// TODO(fork): 59.44% big: Hermite spline fill; the frame is 0xA0 against retail's
// 0x110, so the original kept more intermediates live across the loop
extern "C" void fn_801C67B8(UnkBig* p, s32 arg, f32 f1, f32 f2) {
    f32 scale = p->m1B4;
    s32* pKey = &p->m198;
    for (s32 comp = 0; comp < 3; comp++, pKey++) {
        s32 key = *pKey;
        if (key >= 0) {
            s32 end = p->m18C;
            if (end < key) {
                end += p->m190;
            }
            s32 span = end - key;
            UnkSplinePoint* pPts = p->m194;

            f32 diff = pPts[WrapSplineIndex(p, key - 1)].unk0C[comp] -
                       pPts[WrapSplineIndex(p, key - 2)].unk0C[comp];
            f32 tanA = diff * (f1 * (f32)(arg + span) + p->m1AC);
            f32 tanB = -diff * (f2 * (f32)(arg + span) + p->m1B0);
            f32 base = pPts[WrapSplineIndex(p, key - 1)].unk0C[comp];
            f32 nextF = (f32)(arg + span + 1);

            s32 idx = key;
            s32 count = span;
            if (key < end) {
                do {
                    f32 t = (f32)(idx + 1 - key) / (f32)(span + 1);
                    f32 out[2];
                    EvalHermite(t, base, nextF, tanA, tanB, out);

                    f32 v = out[0];
                    if (!(v > 0.0f)) {
                        v = -v;
                    }
                    if (v > scale) {
                        pPts[WrapSplineIndex(p, idx)].unk0C[comp] = out[0];
                    }
                    idx++;
                } while (--count != 0);
            }
            *pKey = -1;
        }
    }
}
