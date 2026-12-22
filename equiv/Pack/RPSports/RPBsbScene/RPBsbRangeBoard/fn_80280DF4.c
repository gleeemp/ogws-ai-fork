#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>

extern "C" float lbl_804BF830;
extern "C" float lbl_804C3D00;
extern "C" float lbl_804C3D10;
extern "C" float lbl_804C3D18;
extern "C" float lbl_804C3D1C;
extern "C" float lbl_804C3D20;

/* Blend of the board's score and its derived count, each clamped into [lo, hi] and scaled by the range. */
extern "C" s32 fn_80280DF4(RPBsbRangeBoard* pThis) {
    f32 base = lbl_804BF830;
    f32 maxValue = lbl_804C3D18 * ((lbl_804C3D00 + lbl_804BF830) * base);
    f32 value = pThis->mAlt1E0.mUnk1E4;
    f32 ratio = (f32)pThis->mUnk1D4Int;

    if (value > maxValue) {
        value = maxValue;
    } else if (value < lbl_804C3D10) {
        value = lbl_804C3D10;
    }
    if (ratio > base) {
        ratio = base;
    } else if (ratio < lbl_804C3D10) {
        ratio = lbl_804C3D10;
    }
    return (s32)(lbl_804C3D1C * (value / maxValue) + lbl_804C3D20 * (ratio / base));
}
