// Behaviour-equivalent tier: the bowling unit's lane reverse-culling setter, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

/**
 * @brief Scene object manager, as seen by this unit
 */
struct SceneObjectManagerView {
    u8 pad_00[0x4];                   // at 0x0
    ISceneSubObject* pObjects[0x78];  // at 0x4, size 0x1E0
};

/**
 * @brief Sets the reverse culling of the mirrored model groups of one lane
 *
 * @param pMgr Scene object manager
 * @param index Lane index
 * @param flag Unknown flag
 */
extern "C" void fn_80316B08(SceneObjectManagerView* pMgr, int index, u8 flag) {
    Bowling::NpcLaneDataHolder* pLaneData =
        (Bowling::NpcLaneDataHolder*)pMgr->pObjects[1];
    Bowling::ModelGroupPair* pPair = &pLaneData->groups[index];

    Bowling::NpcModelGroup* pGroupA = pPair->groupA;
    Bowling::NpcModelGroup* pGroupB = pPair->groupB;

    if (flag == 0) {
        pGroupA->mModelA8->SetReverseCulling(true);
        pGroupB->mModelA8->SetReverseCulling(true);
        pGroupB->mModelA4->SetReverseCulling(true);
    } else {
        pGroupA->mModelA8->SetReverseCulling(false);
        pGroupB->mModelA8->SetReverseCulling(false);
        pGroupB->mModelA4->SetReverseCulling(true);
    }

    pLaneData->flags[index] = flag;
}
