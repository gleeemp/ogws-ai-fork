// Behaviour-equivalent tier: resets the background NPC manager. Restarts both model groups' blends,
// clears the movement block, re-idles the NPC state, then runs 600 movement ticks before clearing the global flag.
// TODO(fork): retail stores mMovement.animationState = -1, then mModelGroupSet = 0, and only stores animationState = 0
// after re-reading mModelGroupSet; no plain spelling tried here gives that order, so this body is not certified and
// has no row. Only a form that reorders a store past a loop would reproduce it.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <string.h>

namespace Bowling {

void fn_8034CFC4(NpcIdleState* pIdleState, int param_2, int param_3);

extern u8 lbl_804BF9F8;

void RPBowBackgroundNpcManager::Reset() {
    mModelGroupSet = 0;
    *(volatile int*)&mMovement.animationState = -1;
    *(volatile int*)&mMovement.animationState = 0;

    for (int i = 0; i < 2; i++) {
        NpcModelGroup* pGroup = mModelGroups[mModelGroupSet][i];
        RPGrpModelAnm* pAnimation = pGroup->mModelA8->GetModelAnm();
        pAnimation->StartBlend(RPGrpModelAnm::Anm_Chr, 0, 60.0f, 0.0f);
    }

    memset(&mMovement, 0, 0x30);

    mMovement.behaviorState = 0;
    mMovement.stateTimer = -1;

    fn_8034CFC4(&mIdleState, 999, 0);
    unk_0x94 = 0;

    for (int j = 0; j < 600; j++) {
        UpdateMovement(0, 0);
    }

    lbl_804BF9F8 = 0;
}

}  // namespace Bowling
