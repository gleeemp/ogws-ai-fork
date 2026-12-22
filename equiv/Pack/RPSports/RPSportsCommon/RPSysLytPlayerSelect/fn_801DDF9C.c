#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

// Data defined in this unit
extern "C" char* lbl_80385B10[];
extern "C" f32 lbl_804C1E78;
extern "C" f32 lbl_804C1E7C;

/**
 * @brief Switches a player-select slot to a new animation state
 *
 * @param pThis The player-select layout screen
 * @param idx Slot index (0..2)
 * @param state Requested slot state
 * @param force Non-zero to skip the unchanged-slot check
 */
extern "C" void fn_801DDF9C(RPSysLytPlayerSelect* pThis, s32 idx, s32 state,
                            s32 force) {
    if (force == 0) {
        if (pThis->mSlots[idx] == state) {
            return;
        }
        if (state + 3 == pThis->mSlots[idx]) {
            return;
        }
    }

    s32 nextState = state;
    bool resetAnm = false;
    bool stateFlag = false;

    if (force != 0 && state == 2) {
        resetAnm = true;
        nextState = 3;
    } else if (force != 0 && state == 0) {
        resetAnm = true;
        nextState = 0;
    } else if (state == 0 && pThis->mSlots[idx] == 2) {
        resetAnm = true;
        nextState = 3;
    } else if (state == 1 && pThis->mSlots[idx] == 2) {
        stateFlag = true;
        nextState = 4;
    } else if (state == 1 && pThis->mSlots[idx] == 5) {
        nextState = state + 3;
        stateFlag = true;
    } else if (pThis->mSlots[idx] >= 3) {
        nextState = state + 3;
    }

    pThis->mSlots[idx] = nextState;

    char* names[3] = {lbl_80385B10[0], lbl_80385B10[1], lbl_80385B10[2]};
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(names[idx]);

    s32 anmIdx[6] = {idx + 0x1F, idx + 0x1F, idx + 0x22,
                     idx + 0x25, idx + 0x25, idx + 0x28};
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[1]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[2]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[3]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[4]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[5]], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[anmIdx[nextState]],
                                       pPane, true);

    if (nextState != 2 && nextState != 5) {
        pThis->mAnmObjs[anmIdx[nextState]]->play(-1);
        if (nextState == 0 || nextState == 3) {
            pThis->mAnmObjs[anmIdx[nextState]]->mFrameCtrl.mUpdateRate =
                lbl_804C1E78;
        } else if (nextState == 1 || nextState == 4) {
            pThis->mAnmObjs[anmIdx[nextState]]->mFrameCtrl.mUpdateRate =
                lbl_804C1E7C;
        }
    } else {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[anmIdx[nextState]];
        pAnm->mFrameCtrl.mFrame = pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        pAnm->mFrameCtrl.mIsEnabled = 1;
    }

    if (resetAnm) {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[anmIdx[nextState]];
        pAnm->mFrameCtrl.mFrame = pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        pAnm->mFrameCtrl.mIsEnabled = 1;
        pAnm->mFrameCtrl.mUpdateRate = lbl_804C1E78;
    } else if (stateFlag) {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[anmIdx[nextState]];
        pAnm->play((s16)(pAnm->getFrameMax() - lbl_804C1E7C));
        pAnm->mFrameCtrl.mUpdateRate = lbl_804C1E7C;
    }
}
