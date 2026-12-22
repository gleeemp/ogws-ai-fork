// Equivalent tier: a point is clamped to a box built around a centre and an input offset.
//
// Retail writes the polar-to-cartesian box of a point: the x half-width is
// `lbl_804C5A98 * in.x` and xMax is `lbl_804C5AA4 * xMin` (the .sdata2 constant -1); the y bounds mirror around
// the centre's y, `lbl_804C5A9C` below it and `lbl_804C5AA0` above it.
#include <Pack/types_pack.h>

extern f32 lbl_804C5A90;
extern f32 lbl_804C5A98;
extern f32 lbl_804C5A9C;
extern f32 lbl_804C5AA0;
extern f32 lbl_804C5AA4;

extern "C" s32 fn_8031241C(void* pObj, f32* pOut, const f32* pIn, const f32* pCenter) {
    // The first argument (the owner object) is not read.
    pObj = NULL;
    f32 xMin = lbl_804C5A98 * pIn[0] + (lbl_804C5A90 - pCenter[0]);
    f32 xMax = lbl_804C5AA4 * xMin;
    f32 yMax = (pCenter[1] - lbl_804C5A9C) - lbl_804C5A98 * pIn[1];
    f32 yMin = lbl_804C5A98 * pIn[1] + (lbl_804C5AA0 - pCenter[1]);
    s32 changed = 0;

    if (pOut[0] > xMax) {
        pOut[0] = xMax;
        changed = 1;
    } else if (pOut[0] < xMin) {
        pOut[0] = xMin;
        changed = 1;
    }

    if (pOut[1] > yMax) {
        pOut[1] = yMax;
        return 1;
    }
    if (pOut[1] < yMin) {
        pOut[1] = yMin;
        return 1;
    }

    return changed;
}
