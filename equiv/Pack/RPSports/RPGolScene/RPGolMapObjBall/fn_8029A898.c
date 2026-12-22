// Behaviour-equivalent tier: resets the ball object's transform, state and
// trail entries from the selected tee's position. Written from the
// disassembly and certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

//! Global table copied into new array entries
extern "C" u32 lbl_804A89CC[3];

//! Instance of the golf field manager
extern "C" RPGolFieldManager* lbl_804BF868;

//! Position of the selected tee (RPGolFieldManager.cpp)
extern "C" nw4r::math::VEC3* fn_802922EC(RPGolFieldManager* pMgr);

/**
 * @brief Resets the ball object's transform, state and trail history
 *
 * @param pObj Ball object
 */
extern "C" void fn_8029A898(RPGolSimulateManagerObj* pObj) {
    nw4r::math::VEC3* pTeePos = fn_802922EC(lbl_804BF868);
    nw4r::math::VEC3* pPos = pObj->mpUnk4C;

    pPos->x = pTeePos->x;
    pPos->y = pTeePos->y;
    pPos->z = pTeePos->z;

    f32* pMtx = pObj->mpUnk48;
    pMtx[0] = 1.0f;
    pMtx[1] = 0.0f;
    pMtx[2] = 0.0f;
    pMtx[3] = 0.0f;
    pMtx[4] = 1.0f;
    pMtx[5] = 0.0f;
    pMtx[6] = 0.0f;
    pMtx[7] = 0.0f;
    pMtx[8] = 1.0f;

    pObj->field_54 = 0;
    pObj->field_58 = 0;
    pObj->field_5C = 0;
    pObj->field_5D = 1;
    pObj->field_60 = *pObj->mpUnk4C;
    pObj->field_6C.x = 0.0f;
    pObj->field_6C.y = 1.0f;
    pObj->field_6C.z = 0.0f;
    pObj->field_78.x = 0.0f;
    pObj->field_78.y = 0.0f;
    pObj->field_78.z = 0.0f;
    pObj->field_1A0.x = 0.0f;
    pObj->field_1A0.y = 0.0f;
    pObj->field_1A0.z = 0.0f;
    pObj->field_84 = 0.0f;
    pObj->field_88 = 0.0f;
    pObj->field_8C = 0.0f;
    pObj->field_90 = 0xF;
    pObj->field_92 = 0xF;
    pObj->field_94 = 0;
    pObj->field_9C = 0;
    pObj->field_B8 = 0;
    pObj->field_5E = 0;

    nw4r::math::VEC3 vec = *(const nw4r::math::VEC3*)lbl_804A89CC;
    for (s32 i = 0; i < pObj->field_A4; i++) {
        RPGolArrayEntry10* pEntry = &pObj->mpA0[i];
        pEntry->mUnk0 = 0;
        pEntry->mPos = vec;
    }
    pObj->field_A8 = 0;
}
