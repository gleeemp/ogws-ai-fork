// Behaviour-equivalent tier: the golf camera's view reset, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

// The camera root and the wind object this unit passes along (only their
// identity matters here)
struct Unk8029BFC0Root;
struct Unk8029BFC0Wind;

extern "C" void fn_80294584(Unk8029BFC0Root* pRoot);
extern "C" void fn_80292678(Unk8029BFC0Wind* pWind, RPGolCamera* pObj);

extern "C" {
Unk8029BFC0Root* lbl_804BF870;
Unk8029BFC0Wind* lbl_804BF868;

// Read-only small data (r2): the identity matrix and the field of view in
// degrees
const f32 lbl_804C4114 = 0.0f;
const f32 lbl_804C4124 = 1.0f;
const f32 lbl_804C4138 = 55.0f;
}

/**
 * @brief Reinitializes the camera matrix and notifies the camera manager
 */
extern "C" void fn_8029BFC0(RPGolCamera* pObj) {
    pObj->mMtx[0].x = lbl_804C4124;
    pObj->mMtx[0].y = lbl_804C4114;
    pObj->mMtx[0].z = lbl_804C4114;
    pObj->mMtx[1].x = lbl_804C4114;
    pObj->mMtx[1].y = lbl_804C4124;
    pObj->mMtx[1].z = lbl_804C4114;
    pObj->mMtx[2].x = lbl_804C4114;
    pObj->mMtx[2].y = lbl_804C4114;
    pObj->mMtx[2].z = lbl_804C4124;
    pObj->mMtx[3].x = lbl_804C4114;
    pObj->mMtx[3].y = lbl_804C4114;
    pObj->mMtx[3].z = lbl_804C4114;
    pObj->mFovY = lbl_804C4138;

    pObj->mpCamera->mFlags &= ~0x8; // at 0x110, clears the rotation sync flag

    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
}
