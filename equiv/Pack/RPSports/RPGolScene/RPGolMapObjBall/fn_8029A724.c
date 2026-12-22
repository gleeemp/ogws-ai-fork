// Behaviour-equivalent tier: initializes the ball's transform, shot history and
// array of trail entries, then creates its effect when its state and type call
// for it. Written from the disassembly and certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

//! Global table copied into new array entries
extern "C" u32 lbl_804A89CC[3];

/**
 * @brief Initializes the ball object's transform and state
 *
 * @param pObj Ball object
 */
extern "C" void fn_8029A724(RPGolSimulateManagerObj* pObj) {
    nw4r::math::VEC3* pPos = pObj->mpUnk4C;

    pObj->field_5D = 1;
    pObj->field_CC = pPos->x;
    pObj->field_D0 = pPos->y;
    pObj->field_D4 = pPos->z;
    pObj->field_D8 = 0.0f;
    pObj->field_DC = 0.0f;
    pObj->field_E0 = 0.0f;
    pObj->field_E4.x = 0.0f;
    pObj->field_E4.y = 0.0f;
    pObj->field_E4.z = 0.0f;
    pObj->field_F0 = pPos->x;
    pObj->field_F4 = pPos->y;
    pObj->field_F8 = pPos->z;
    pObj->field_FC = *pPos;
    pObj->field_12C = 0.0f;
    pObj->field_130 = 0.0f;
    pObj->field_134 = 0.0f;
    pObj->field_108 = -1;
    pObj->field_10C = -1;
    pObj->field_110 = -1;
    pObj->field_114 = -1;
    pObj->field_118 = 0;
    pObj->field_11C = 0;
    pObj->field_120 = 0;
    pObj->field_124 = 0;
    pObj->field_128 = 0;
    pObj->field_129 = 0;
    pObj->field_98 = 0;
    pObj->field_148 = 1;
    pObj->field_149 = 0;
    pObj->field_14A = 0;

    nw4r::math::VEC3 vec = *(const nw4r::math::VEC3*)lbl_804A89CC;
    for (s32 i = 0; i < pObj->field_A4; i++) {
        RPGolArrayEntry10* pEntry = &pObj->mpA0[i];
        pEntry->mUnk0 = pObj->field_90;
        pEntry->mPos = vec;
    }
    pObj->field_A8 = 0;

    if (pObj->field_50 == 0 && pObj->field_90 == 0xF) {
        pObj->field_140->create();
    }
}
