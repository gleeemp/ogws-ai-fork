// Behaviour-equivalent tier: resets the scene object's position copies, its
// trail buffer and its interpolation state, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

#include <nw4r/math.h>

// Data left in the retail binary
extern "C" f32 lbl_804A4770[3];
extern "C" const f32 lbl_804C2360;
extern "C" const f32 lbl_804C23A0;

/**
 * @brief Resets the object's transform copies, trail buffer and interpolation state
 *
 * @param pObj Object
 */
extern "C" void fn_80218C28(Unk803C38F8* pObj) {
    f32 zero = lbl_804C2360;

    pObj->mUnk4C.x = pObj->mPos.x;
    pObj->mUnk4C.y = pObj->mPos.y;
    pObj->mUnk4C.z = pObj->mPos.z;
    pObj->mUnk2DC.x = lbl_804A4770[0];
    pObj->mUnk2DC.y = lbl_804A4770[1];
    pObj->mUnk2DC.z = lbl_804A4770[2];

    TrailEntry* pEntry = &pObj->mTrail[31];
    do {
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = zero;
        pEntry->state = 3;
    } while (--pEntry >= pObj->mTrail);

    pObj->mpTrail = pObj->mTrail;
    pObj->mUnk2E8 = lbl_804C23A0;
    pObj->mUnk2EC.x = lbl_804A4770[0];
    pObj->mUnk2EC.y = lbl_804A4770[1];
    pObj->mUnk2EC.z = lbl_804A4770[2];
    pObj->mUnk2F8 = 0;
    pObj->mUnk2FC = 0;
    pObj->mUnk300 = 0;
    pObj->mUnk304 = 0;
    pObj->mUnk310[0] = pObj->mUnk310[1] = pObj->mUnk310[2] = zero;
    pObj->mUnk310[3] = pObj->mUnk310[4] = pObj->mUnk310[5] = zero;
    pObj->mUnk310[6] = pObj->mUnk310[7] = pObj->mUnk310[8] = zero;
    pObj->mUnk310[9] = pObj->mUnk310[10] = pObj->mUnk310[11] = zero;
    pObj->mUnk310[12] = pObj->mUnk310[13] = pObj->mUnk310[14] = zero;
    pObj->mUnk310[15] = pObj->mUnk310[16] = pObj->mUnk310[17] = zero;
    pObj->mUnk30C = 0;
}
