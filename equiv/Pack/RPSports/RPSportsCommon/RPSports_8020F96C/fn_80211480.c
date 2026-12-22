// Behaviour-equivalent tier: restarts the object's two animation objects at
// their first frame, rewinds them and resets the object's state.
#include <Pack/RPSports/RPSportsCommon/RPSports_8020F96C.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <nw4r/lyt/lyt_pane.h>
#include <types.h>

// Extern Functions
extern "C" void fn_801CDDFC(void* pCounter, s32 value);
extern "C" void fn_801CDD90(void* pCounter, s32 level);

/**
 * @brief Restarts the object's animations and resets its state
 *
 * The first animation object's frame span is kept on the object, then both
 * animation objects are rewound to their first frame and enabled. The pause
 * pane is hidden and the animation counter is told the new span.
 *
 * @param pObj Object
 */
extern "C" void fn_80211480(Unk803C36C8* pObj) {
    pObj->mUnk0C = 0;
    pObj->mState = 2;

    RPSysLytAnmObj* pAnm = pObj->mpAnm9C;
    pObj->mAnmFrameRange = pAnm->mFrameCtrl.mEndFrame - pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.restart();

    pObj->mpAnmA0->mFrameCtrl.restart();

    pObj->mpUnk58->SetVisible(false);

    fn_801CDDFC(pObj->mpUnk338, pObj->mAnmFrameRange + 2);
    fn_801CDD90(pObj->mpUnk338, 2);
}
