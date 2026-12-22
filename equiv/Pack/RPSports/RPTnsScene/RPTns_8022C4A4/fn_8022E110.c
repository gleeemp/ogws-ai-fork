#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

extern "C" void fn_8022D590(void* pObj, s32 arg);

extern "C" const f32 lbl_804C2940;
extern "C" const f32 lbl_804C293C;
extern "C" const f32 lbl_804C2984;
extern "C" const f32 lbl_804C2944;

/**
 * @brief Position of t between start and end as a ratio clamped to [0, 1]
 *
 * A zero-width span has no ratio: the result is 1 when t lies past start.
 */
static inline f32 getRatio(f32 t, f32 start, f32 end) {
    f32 range = end - start;

    if (range == lbl_804C2940) {
        return (t > start) ? lbl_804C293C : lbl_804C2940;
    }

    f32 r = (t - start) / range;

    if (r >= lbl_804C293C) {
        return lbl_804C293C;
    }
    if (r < lbl_804C2940) {
        return lbl_804C2940;
    }
    return r;
}

/**
 * @brief Initializes the animation ranges and blends the four tracked values
 *
 * fabricated: name and body; the layout is the one Unk803C4438 declares.
 */
extern "C" void fn_8022E110(Unk803C4438* pObj) {
    pObj->mUnk18 = lbl_804C2984;
    pObj->mUnk1C = lbl_804C2940;
    pObj->mUnk14 = 150;
    pObj->mUnk24 = lbl_804C2944;
    pObj->mUnk28 = 0;
    pObj->mUnk2C = 0;
    pObj->mUnk20 = lbl_804C2940;

    pObj->mUnk30 = pObj->mUnk3C + getRatio(pObj->mUnk20, pObj->mUnk34, pObj->mUnk38) * (pObj->mUnk40 - pObj->mUnk3C);
    pObj->mUnk44 = pObj->mUnk50 + getRatio(pObj->mUnk20, pObj->mUnk48, pObj->mUnk4C) * (pObj->mUnk54 - pObj->mUnk50);
    pObj->mUnk58 = pObj->mUnk64 + getRatio(pObj->mUnk20, pObj->mUnk5C, pObj->mUnk60) * (pObj->mUnk68 - pObj->mUnk64);
    pObj->mUnk6C = pObj->mUnk78 + getRatio(pObj->mUnk20, pObj->mUnk70, pObj->mUnk74) * (pObj->mUnk7C - pObj->mUnk78);

    fn_8022D590(pObj, 0);
}
