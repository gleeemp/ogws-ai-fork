// Behaviour-equivalent tier: reinitializes the camera matrix and field of view.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

extern "C" {
// Data defined in this unit
extern f32 lbl_804C4114;
extern f32 lbl_804C4124;
extern f32 lbl_804C4138;
}

/**
 * @brief Reinitializes the camera matrix
 *
 * @param pObj Object
 */
extern "C" void fn_8029C04C(RPGolCamera* pObj) {
    f32 zero = lbl_804C4114;
    f32 one = lbl_804C4124;

    pObj->mMtx[0].x = one;
    pObj->mMtx[0].y = zero;
    pObj->mMtx[0].z = zero;
    pObj->mMtx[1].x = zero;
    pObj->mMtx[1].y = one;
    pObj->mMtx[1].z = zero;
    pObj->mMtx[2].x = zero;
    pObj->mMtx[2].y = zero;
    pObj->mMtx[2].z = one;
    pObj->mMtx[3].x = zero;
    pObj->mMtx[3].y = zero;
    pObj->mMtx[3].z = zero;
    pObj->mFovY = lbl_804C4138;

    pObj->mpCamera->mFlags &= ~0x8; // at 0x110, clears the rotation sync flag
}
