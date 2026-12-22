// Behaviour-equivalent tier: the camera manager's proximity test. It answers whether the static camera object
// (+0x40, a position) is farther than 50 units from the current golfer: retail compares the squared distance with
// 2500 (50*50) and returns the "greater than" result.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>

// Extern Data
extern "C" void* lbl_804BF890;

//! Squared distance (50 units) above which the static object counts as far
static const f32 sFarDistance2 = 2500.0f;

//! The golfer's position, held by pointer at +0x4C of the player condition object
static const Vec* GolferPos() {
    RPGolPlayerCond* pCond = *(RPGolPlayerCond**)((u8*)lbl_804BF890 + 0x6B4);
    return *(const Vec**)((u8*)pCond + 0x4C);
}

/**
 * @brief Tests whether the static object is farther than 50 units from the golfer
 *
 * @param pArg Unused (the caller passes the camera stub object)
 * @param pObj Static camera object
 */
extern "C" s32 fn_802A7A00(void* /* pArg */, RPGolCameraStatic* pObj) {
    return PSVECSquareDistance((const Vec*)pObj->mpUnk40, GolferPos()) >
           sFarDistance2;
}
