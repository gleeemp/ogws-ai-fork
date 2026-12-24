#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>

extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" void* lbl_804BF868;
// The 0.0f the cross product is tested against is the first value of the next
// file's pool (RPGolFukidasi.cpp).
extern "C" const f32 lbl_804C45D0;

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
    nw4r::math::VEC3* pTarget = lbl_804BF860->mp18->mpPos;
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;

    fn_80296E30(&a, pItem->mpUnk4C, pPos);
    fn_80296E30(&b, pTarget, pPos);

    pItem->mUnk54 = (a.z * b.x - a.x * b.z) > lbl_804C45D0;
}
