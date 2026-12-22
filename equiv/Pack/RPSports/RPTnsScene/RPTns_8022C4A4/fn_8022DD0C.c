#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

typedef void (Unk803C4438::*Unk8022DD0CCallback)();

extern "C" Unk8022DD0CCallback lbl_803C43F0[];
extern "C" const f32 lbl_804C2940;
extern "C" const f32 lbl_804C293C;

/**
 * @brief Position of value between low and high as a ratio clamped to [0, 1]
 *
 * A zero-width span has no ratio: the result is 1 when value lies past low.
 */
static inline f32 CalcRollRatio(f32 value, f32 low, f32 high) {
    f32 range = high - low;

    if (range == lbl_804C2940) {
        return (value > low) ? lbl_804C293C : lbl_804C2940;
    }

    f32 ratio = (value - low) / range;

    if (ratio >= lbl_804C293C) {
        return lbl_804C293C;
    }
    if (ratio < lbl_804C2940) {
        return lbl_804C2940;
    }
    return ratio;
}

/**
 * @brief Blends the four rolls from the input value, then runs the callback
 *        the state index selects
 *
 * fabricated: name and body; the layout is the one Unk803C4438 declares.
 */
extern "C" void fn_8022DD0C(Unk803C4438* pObj) {
    f32 ratio = CalcRollRatio(pObj->mUnk20, pObj->mUnk34, pObj->mUnk38);
    pObj->mUnk30 = pObj->mUnk3C + ratio * (pObj->mUnk40 - pObj->mUnk3C);

    ratio = CalcRollRatio(pObj->mUnk20, pObj->mUnk48, pObj->mUnk4C);
    pObj->mUnk44 = pObj->mUnk50 + ratio * (pObj->mUnk54 - pObj->mUnk50);

    ratio = CalcRollRatio(pObj->mUnk20, pObj->mUnk5C, pObj->mUnk60);
    pObj->mUnk58 = pObj->mUnk64 + ratio * (pObj->mUnk68 - pObj->mUnk64);

    ratio = CalcRollRatio(pObj->mUnk20, pObj->mUnk70, pObj->mUnk74);
    pObj->mUnk6C = pObj->mUnk78 + ratio * (pObj->mUnk7C - pObj->mUnk78);

    pObj->mUnk14++;
    (pObj->*lbl_803C43F0[pObj->mUnk0C])();
}
