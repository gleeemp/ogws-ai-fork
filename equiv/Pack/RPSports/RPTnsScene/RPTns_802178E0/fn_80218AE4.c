// Behaviour-equivalent tier: initializes a scene object's position, rotation
// rows, interpolation copies and trail buffer, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>

#include <nw4r/math.h>

// Data left in the retail binary
extern "C" f32 lbl_804A4770[3];
extern "C" Unk804A47AC lbl_804A47AC;
extern "C" const f32 lbl_804C2358;
extern "C" const f32 lbl_804C2360;
extern "C" const f32 lbl_804C236C;
extern "C" const f32 lbl_804C2380;
extern "C" const f32 lbl_804C23A0;

/**
 * @brief Initializes the object's transform, trail buffer and interpolation state
 *
 * @param pObj Object
 */
extern "C" void fn_80218AE4(Unk803C38F8* pObj) {
    pObj->mPos.x = lbl_804A4770[0];
    pObj->mPos.y = lbl_804A4770[1];
    pObj->mPos.z = lbl_804A4770[2];

    // The three rotation rows are one nine-word block, then two diagonal
    // elements are replaced.
    *(Unk804A47AC*)&pObj->mRow20 = lbl_804A47AC;
    pObj->mRow20.x = lbl_804C236C;
    pObj->mRow38.z = lbl_804C236C;

    pObj->mUnk2DC.x = lbl_804A4770[0];
    pObj->mUnk2DC.y = lbl_804A4770[1];
    pObj->mUnk2DC.z = lbl_804A4770[2];
    pObj->mUnk4C.x = pObj->mPos.x;
    pObj->mUnk4C.y = pObj->mPos.y;
    pObj->mUnk4C.z = pObj->mPos.z;
    pObj->mUnk2E8 = lbl_804C23A0;
    pObj->mUnk2EC.x = lbl_804A4770[0];
    pObj->mUnk2EC.y = lbl_804A4770[1];
    pObj->mUnk2EC.z = lbl_804A4770[2];
    pObj->mUnk2F8 = 0;
    pObj->mUnk300 = 0;
    pObj->mUnk304 = 0;
    pObj->mUnk30C = 0;

    for (s32 i = 31; i >= 0; i--) {
        TrailEntry* pEntry = &pObj->mTrail[i];
        pEntry->x = pObj->mPos.x;
        pEntry->y = pObj->mPos.y;
        pEntry->z = pObj->mPos.z;
        pEntry->w = lbl_804C2360;
        pEntry->state = 3;
    }
    pObj->mpTrail = pObj->mTrail;

    if (pObj->mpSound->mUnk30 != 0) {
        return;
    }
    pObj->mUnk48 += lbl_804C2380;
    if (pObj->mUnk48 > lbl_804C2358) {
        pObj->mUnk48 = lbl_804C2358;
    }
}
