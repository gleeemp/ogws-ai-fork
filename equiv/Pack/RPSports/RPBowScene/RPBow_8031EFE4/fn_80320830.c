// Behaviour-equivalent tier: sets the animation frame of the two models of the lane data
// holder's selected entry; certified by equiv_test, not by bytes.
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>

/**
 * @brief Keeps the previous pane state, selects a new one and restarts the
 *        character animation of the two models of the selected entry
 *
 * @param pObj Lane data holder
 * @param arg1 First animation index
 * @param arg2 Second animation index
 */
extern "C" void fn_80320830(Bowling::NpcLaneDataHolder* pObj, u16 arg1,
                            u16 arg2) {
    // The previous state is kept for the transition
    pObj->field_0xB8 = pObj->field_0xAC;
    pObj->field_0xBA = pObj->field_0xAE;
    pObj->field_0xBC = pObj->field_0xB0;
    pObj->field_0xC0 = pObj->field_0xB4;

    pObj->field_0xAC = arg1;
    pObj->field_0xAE = arg2;
    pObj->field_0xB0 = 0.0f;
    pObj->field_0xB4 = 0.0f;

    Bowling::ModelGroupPair* pPair = &pObj->groups[pObj->field_0x08];

    for (int i = 0; i < 2; i++) {
        RPGrpModel* pModel = (i == 0) ? pPair->groupA->mModelA8
                                      : pPair->groupB->mModelA8;
        RPGrpModelAnm* pAnm = pModel->GetModelAnm();

        pAnm->Start(RPGrpModelAnm::Anm_Chr, arg1, 0.0f);
        pAnm->Start(RPGrpModelAnm::Anm_Chr, arg2, 0.0f);
    }

    pObj->field_0xC4 = 0.0f;
    pObj->field_0xC8 = 0.0f;
}
