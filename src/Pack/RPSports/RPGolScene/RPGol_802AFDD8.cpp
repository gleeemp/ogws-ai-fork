#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>

// Extern Functions
extern "C" void fn_802A7B24(RPGolClubItem* pObj, int freeFlag);
extern "C" void fn_802A7B80(RPGolClubItem* pObj, int arg1);
extern "C" void fn_802A7A64(void* pObj, int arg1, int arg2, int arg3, f32 f1, f32 f2, f32 f3,
                            f32 f4, f32 f5);
extern "C" void fn_802AA6B0();
extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" void* lbl_804BF868;
extern "C" const f32 lbl_804C45A4;
extern "C" const f32 lbl_804C4640;
extern "C" const f32 lbl_804C45C8;
f32 lbl_804A8DB0[18];

// Extern Data (continued)
extern "C" u32 lbl_803C8028[];

// Extern Data (golf scene curve constants)

// Extern Functions (curve helpers)
extern "C" f32 fn_8029683C(f32 value, f32 lo, f32 hi);

/**
 * @brief Resets the timer fields
 */
extern "C" void fn_802B02F8(RPGolSimulateManagerItem* pItem) {
    pItem->mUnk58 = 0x7FFFFFFF;
    pItem->mUnk5C = 0;
}

/**
 * @brief Sets the timer fields
 */
extern "C" void fn_802B02A8(RPGolSimulateManagerItem* pItem, int arg1) {
    if (arg1 != 0) {
        if (pItem->mUnk58 == 0x80000000) {
            return;
        }
        pItem->mUnk58 = 0x80000000;
        pItem->mUnk5C = 0;
    } else {
        if (pItem->mUnk58 == 0x80000000) {
            return;
        }
        pItem->mUnk58 = 0xB4;
        pItem->mUnk5C = 0;
    }
}

/**
 * @brief Tests the cross product of two transformed vectors against a limit
 *
 * @param pItem Item
 */
extern "C" void fn_802B020C(RPGolSimulateManagerItem* pItem) {
    nw4r::math::VEC3* pPos = fn_80292294(lbl_804BF868);
    nw4r::math::VEC3* pTarget = lbl_804BF860->mp18->mpUnk40;
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;

    fn_80296E30(&a, pItem->mpUnk4C, pPos);
    fn_80296E30(&b, pTarget, pPos);

    pItem->mUnk54 = (a.z * b.x - a.x * b.z) > 0.0f;
}

/**
 * @brief Destructor
 */
extern "C" RPGolClubItem* fn_802B01B4(RPGolClubItem* pItem, int freeFlag) {
    if (pItem != NULL) {
        fn_802A7B24(pItem, 0);
        if (freeFlag > 0) {
            ::operator delete(pItem);
        }
    }
    return pItem;
}

/**
 * @brief Constructs this object
 *
 * @param pObj Object
 */
extern "C" u8* fn_802B0120(u8* pObj) {
    fn_802A7B80((RPGolClubItem*)pObj, 3);
    *(u32**)pObj = lbl_803C8028;

    lbl_804A8DB0[0] = 1.0f;
    lbl_804A8DB0[1] = 1.0f;
    lbl_804A8DB0[2] = 1.0f;
    lbl_804A8DB0[3] = 1.0f;
    lbl_804A8DB0[4] = 1.0f;
    lbl_804A8DB0[5] = 1.0f;
    lbl_804A8DB0[6] = 1.0f;
    lbl_804A8DB0[7] = 1.0f;
    lbl_804A8DB0[8] = 1.0f;
    lbl_804A8DB0[9] = 1.0f;
    lbl_804A8DB0[10] = 1.0f;
    lbl_804A8DB0[11] = 1.0f;
    lbl_804A8DB0[12] = 1.0f;
    lbl_804A8DB0[13] = 1.0f;
    lbl_804A8DB0[14] = 1.0f;
    lbl_804A8DB0[15] = 1.0f;
    lbl_804A8DB0[16] = 1.0f;

    fn_802AA6B0();
    return pObj;
}

/**
 * @brief Sets up a scaled value
 *
 * @param pObj Object
 * @param arg1 Argument
 * @param arg2 Argument
 * @param arg3 Argument
 * @param value Value
 */
extern "C" void fn_802B00A4(void* pObj, int arg1, int, int arg2, int arg3, f32 value) {
    f32 scale = 0.63f;
    f32 scaled = fn_802A3CF4(scale, value);

    fn_802A7A64(pObj, arg1, arg2, arg3, scaled, 0.004f, lbl_804C45C8, 0.0f,
                0.0f);
}

/**
 * @brief Writes a constant
 */
extern "C" void fn_802B0098(void*, f32* pOut) {
    *pOut = 0.0f;
}

/**
 * @brief Gets a constant
 */
extern "C" int fn_802B0090() {
    return 0x14;
}

/**
 * @brief Gets a constant
 */
extern "C" int fn_802B0088() {
    return 0x14;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802B0080() {
    return 5.5f;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802B0078() {
    return 0.0f;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802B0070() {
    return 0.0f;
}

/**
 * @brief Maps a value through the same curve after scaling it by the index entry
 *
 * @param value Value
 * @param index Index into lbl_804A8DB0
 */
extern "C" f32 fn_802AFF4C(void* /* unused */, f32 value, u16 index) {
    f32 scaled = value * lbl_804A8DB0[index];
    f32 threshold = Curve(0.15f, lbl_804C4640, 1.0f, lbl_804C4640, 1.0f, 0.42f);
    f32 result;

    if (scaled > 0.15f) {
        result = Curve(scaled, lbl_804C4640, 1.0f, lbl_804C4640, 1.0f, 0.42f);
    } else {
        result = Curve(scaled, lbl_804C4640, 0.15f, lbl_804C4640, threshold, 0.2f);
    }

    if (index == 2) {
        return fn_8029683C(result, lbl_804C4640, 1.0f);
    }
    if (index == 3) {
        return fn_8029683C(result, lbl_804C4640, 1.0f);
    }

    return LimitLow(result, lbl_804C4640);
}

/**
 * @brief Maps a value through the two-segment curve, scaled by the index entry
 *
 * @param value Value
 * @param index Index into lbl_804A8DB0
 */
extern "C" f32 fn_802AFE7C(void* /* unused */, f32 value, u16 index) {
    f32 threshold = Curve(0.15f, lbl_804C4640, 1.0f, lbl_804C4640, 1.0f, 0.42f);
    f32 result;

    if (value > threshold) {
        result = InverseCurve(value, lbl_804C4640, 1.0f, lbl_804C4640, 1.0f, 0.42f);
    } else {
        result = InverseCurve(value, lbl_804C4640, threshold, lbl_804C4640, 0.15f, 0.2f);
    }

    return result / lbl_804A8DB0[index];
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AFE74() {
    return 0.15f;
}

/**
 * @brief Scales the club value the given club holds
 */
extern "C" f32 fn_802AFE40(RPGolClubItem* pItem) {
    f32 value = pItem->V4();

    return 2.0f * value;
}

/**
 * @brief Scales the club value the given club holds
 */
extern "C" f32 fn_802AFE0C(RPGolClubItem* pItem) {
    f32 value = pItem->V4();

    return 1.5f * value;
}

/**
 * @brief Gets the animation speed for the current state
 */
extern "C" f32 fn_802AFDD8() {
    u16 state = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;

    if (state == 2) {
        return 0.01f;
    }
    if (state == 3) {
        return 0.01f;
    }
    return 1.0f;
}
