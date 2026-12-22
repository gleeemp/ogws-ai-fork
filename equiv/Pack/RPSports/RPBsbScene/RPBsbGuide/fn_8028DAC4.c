// Behaviour-equivalent tier: restarts the guide's single-animation state for a
// message, rewinds the layout animation and shows its pane, then sets the frame
// countdown from the incoming frame adjustment.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>

#include <nw4r/lyt/lyt_pane.h>

extern "C" f32 lbl_804C3E70;

extern "C" void fn_8028DAC4(Unk803C76F0* pThis, s32 arg1, s32 arg2) {
    pThis->mUnk1C = arg1;
    pThis->mUnk24 = 1;
    pThis->mMode = 1;

    if (arg1 == 0) {
        pThis->mpLayout->unbindAnmObj(pThis->mppAnmObj[0]);
        pThis->mppAnmObj[0]->mFrameCtrl.mPlayMode = 0;
        pThis->mppAnmObj[0]->mFrameCtrl.mUpdateRate = lbl_804C3E70;
        pThis->mppAnmObj[0]->mFrameCtrl.restart();
        RPSysLayout::bindAnmObjToPane(pThis->mppAnmObj[0], pThis->mppPane[0],
                                      true);
        pThis->mUnk18 = pThis->mppAnmObj[0]->mFrameCtrl.mEndFrame -
                        pThis->mppAnmObj[0]->mFrameCtrl.mStartFrame;
    }

    pThis->mFrame = pThis->mUnk18;
    pThis->mppPane[0]->SetVisible(true);

    if (arg2 >= 0) {
        s32 frame = arg2 - pThis->mFrame * 2;
        pThis->mUnk2C = frame;
        if (frame < 0) {
            pThis->mUnk2C = 0;
        }
    } else {
        pThis->mUnk2C = arg2;
    }
}
