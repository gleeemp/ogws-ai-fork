#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

// Extern Functions
extern "C" void fn_802A7B24(RPGolClubItem* pObj, int freeFlag);
extern "C" void fn_802A7B80(RPGolClubItem* pObj, int arg1);
extern "C" f32 fn_802A3CF4(f32 value, f32 scale);
extern "C" void fn_802A7A64(void* pObj, int arg1, int arg2, int arg3, f32 f1, f32 f2, f32 f3,
                            f32 f4, f32 f5);
extern "C" void fn_802AA6B0(void* pObj);
extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" void* lbl_804BF868;
extern "C" const f32 lbl_804C45A4;
extern "C" const f32 lbl_804C45C8;
f32 lbl_804A8DB0[18];

// Extern Data (continued)
extern "C" u32 lbl_803C8028[];

// Extern Data (golf scene curve constants)

// Extern Functions (curve helpers)
extern "C" f32 fn_802A3BF4(f32 base, f32 value);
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
// TODO(fork): 84.86% registers: fn_802AA6B0 is declared with an argument here, so the empty-argument form of the best attempt cannot be used (see the attempt)
extern "C" u8* fn_802B0120(u8* pObj) {
    fn_802A7B80((RPGolClubItem*)pObj, 3);
    *(u32*)pObj = (u32)lbl_803C8028;

    for (int i = 0; i < 0x11; i++) {
        lbl_804A8DB0[i] = lbl_804C45A4;
    }

    fn_802AA6B0(pObj);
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
// TODO(fork): 85.00% registers: same curve as fn_802AFE7C; the index branch tail (see the attempt)
extern "C" f32 fn_802AFF4C(void* /* unused */, f32 value, u16 index) {
    f32 threshold;
    f32 scaled = value * lbl_804A8DB0[index];

    f32 t = fn_802A3CF4(0.42f,
                       (0.15f - 0.1f) / (1.0f - 0.1f));
    threshold = t * (1.0f - 0.1f) + 0.1f;
    f32 result;

    if (scaled > 0.15f) {
        result = fn_802A3CF4(0.42f, (scaled - 0.1f) /
                                                 (1.0f - 0.1f));
        result = (1.0f - 0.1f) * result + 0.1f;
    } else {
        result = fn_802A3CF4(0.2f, (scaled - 0.1f) /
                                                 (0.15f - 0.1f));
        result = result * (threshold - 0.1f) + 0.1f;
    }

    if (index == 2) {
        return fn_8029683C(result, 0.1f, 1.0f);
    }
    if (index == 3) {
        return fn_8029683C(result, 0.1f, 1.0f);
    }

    return result < 0.1f ? 0.1f : result;
}

/**
 * @brief Maps a value through the two-segment curve, scaled by the index entry
 *
 * @param value Value
 * @param index Index into lbl_804A8DB0
 */
// TODO(fork): 82.21% registers: constant load order and the divide tail (see the attempt)
extern "C" f32 fn_802AFE7C(void* /* unused */, f32 value, u16 index) {
    f32 t = fn_802A3CF4(0.42f,
                       (0.15f - 0.1f) /
                           (1.0f - 0.1f));
    f32 threshold = (1.0f - 0.1f) * t + 0.1f;
    f32 result;

    if (value > threshold) {
        result = fn_802A3BF4(0.42f, (value - 0.1f) /
                                                 (1.0f - 0.1f));
        result = (1.0f - 0.1f) * result + 0.1f;
    } else {
        result = fn_802A3BF4(0.2f, (value - 0.1f) /
                                                 (threshold - 0.1f));
        result = (0.15f - 0.1f) * result + 0.1f;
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
