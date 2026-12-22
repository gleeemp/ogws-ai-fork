#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>

// Extern Data
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E18;
extern "C" f32 lbl_804C4E40;
extern "C" f32 lbl_804C4EA0;
extern "C" f32 lbl_8038FC08[21];
extern "C" f32 lbl_8038FC5C[21];

/**
 * @brief Scene object handled by this unit
 */
struct Unk802DAA84 {
    u8 unk00[0x14];           // at 0x0
    s32 mUnk14;               // at 0x14
    u8 unk18[0x50 - 0x18];    // at 0x18
    s32 mUnk50;               // at 0x50
    u8 unk54[0x3E8 - 0x54];   // at 0x54
    f32 mUnk3E8;              // at 0x3E8
    f32 mUnk3EC;              // at 0x3EC
    f32 mUnk3F0;              // at 0x3F0
    f32 mUnk3F4;              // at 0x3F4
    f32 mUnk3F8;              // at 0x3F8
    f32 mUnk3FC;              // at 0x3FC
    f32 mUnk400;              // at 0x400
    f32 mUnk404;              // at 0x404
    f32 mUnk408;              // at 0x408
    f32 mUnk40C;              // at 0x40C
    f32 mUnk410;              // at 0x410
    f32 mUnk414;              // at 0x414
    f32 mUnk418;              // at 0x418
    f32 mUnk41C;              // at 0x41C
    f32 mUnk420;              // at 0x420
    f32 mUnk424;              // at 0x424
    f32 mUnk428;              // at 0x428
    f32 mUnk42C;              // at 0x42C
    f32 mUnk430;              // at 0x430
    f32 mUnk434;              // at 0x434
    f32 mUnk438;              // at 0x438
};

/**
 * @brief Wraps an angle into the range bounded by lbl_804C4E40 and lbl_804C4E14
 */
static inline f32 WrapAngle(f32 value) {
    while (value > lbl_804C4E14) {
        value -= lbl_804C4E18;
    }
    while (value < lbl_804C4E40) {
        value += lbl_804C4E18;
    }
    return value;
}

/**
 * @brief Interpolates between two angles along the shortest arc
 */
static inline f32 InterpAngle(f32 target, f32 current, f32 t) {
    return WrapAngle(t * WrapAngle(target - current) + current);
}

/**
 * @brief Interpolates a three-float vector
 */
static inline void InterpVec(f32* pDst, const f32* pSrc, f32 t) {
    if (t == lbl_804C4E10) {
        return;
    }
    if (t == lbl_804C4E14) {
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
    } else {
        pDst[0] += t * (pSrc[0] - pDst[0]);
        pDst[1] += t * (pSrc[1] - pDst[1]);
        pDst[2] += t * (pSrc[2] - pDst[2]);
    }
}

/**
 * @brief Interpolates the pose of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DAA84(Unk802DAA84* pObj) {
    const f32* pSrc = lbl_8038FC08;
    if (pObj->mUnk50 == 0xA && pObj->mUnk14 == 2) {
        pSrc = lbl_8038FC5C;
    }

    f32 t = lbl_804C4EA0;

    InterpVec(&pObj->mUnk3E8, &pSrc[0], t);
    InterpVec(&pObj->mUnk3F4, &pSrc[3], t);
    InterpVec(&pObj->mUnk400, &pSrc[6], t);
    InterpVec(&pObj->mUnk40C, &pSrc[9], t);

    pObj->mUnk418 = InterpAngle(pSrc[12], pObj->mUnk418, t);
    pObj->mUnk41C = InterpAngle(pSrc[13], pObj->mUnk41C, t);
    pObj->mUnk420 = InterpAngle(pSrc[14], pObj->mUnk420, t);
    pObj->mUnk424 = InterpAngle(pSrc[15], pObj->mUnk424, t);
    pObj->mUnk428 = InterpAngle(pSrc[16], pObj->mUnk428, t);
    pObj->mUnk42C = InterpAngle(pSrc[17], pObj->mUnk42C, t);
    pObj->mUnk430 = InterpAngle(pSrc[18], pObj->mUnk430, t);
    pObj->mUnk434 = InterpAngle(pSrc[19], pObj->mUnk434, t);
    pObj->mUnk438 = InterpAngle(pSrc[20], pObj->mUnk438, t);
}
