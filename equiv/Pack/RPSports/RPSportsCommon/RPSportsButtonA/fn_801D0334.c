// Behaviour-equivalent tier: puts the layout button into its play state: binds its animation
// object to the six panes, resets the animation frame, and starts the two button sounds.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

// Extern Data
extern u8 lbl_80383ED0[];
extern f32 lbl_804C1D10;
extern f32 lbl_804C1D14;

static const u32 sSoundNameOffsets[] = {0x130, 0x14E};

/**
 * @brief Binds the button's animation to its panes and starts its sounds
 */
extern "C" void fn_801D0334(UnkButton* pButton) {
    pButton->mState = 5;
    pButton->mpLayout->unbindAllAnmObj();

    RPSysLytAnmObj* pAnm = pButton->mAnm[3];

    nw4r::lyt::Pane* pPane =
        pButton->mpLayout->findPane((const char*)(lbl_80383ED0 + 0xE0));
    RPSysLayout::bindAnmObjToPane(pAnm, pPane, true);
    pAnm->mFrameCtrl.mFrame = lbl_804C1D10;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mUpdateRate = lbl_804C1D14;
    pAnm->mFrameCtrl.mPlayMode = 0;

    pPane = pButton->mpLayout->findPane((const char*)(lbl_80383ED0 + 0xF1));
    RPSysLayout::bindAnmObjToPane(pAnm, pPane, true);
    pAnm->mFrameCtrl.mFrame = lbl_804C1D10;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mUpdateRate = lbl_804C1D14;
    pAnm->mFrameCtrl.mPlayMode = 0;

    pPane = pButton->mpLayout->findPane((const char*)(lbl_80383ED0 + 0xC4));
    RPSysLayout::bindAnmObjToPane(pAnm, pPane, true);
    pAnm->mFrameCtrl.mFrame = lbl_804C1D10;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mUpdateRate = lbl_804C1D14;
    pAnm->mFrameCtrl.mPlayMode = 0;

    pPane = pButton->mpLayout->findPane((const char*)(lbl_80383ED0 + 0x102));
    RPSysLayout::bindAnmObjToPane(pAnm, pPane, true);
    pAnm->mFrameCtrl.mFrame = lbl_804C1D10;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mUpdateRate = lbl_804C1D14;
    pAnm->mFrameCtrl.mPlayMode = 0;

    pPane = pButton->mpLayout->findPane((const char*)(lbl_80383ED0 + 0x112));
    RPSysLayout::bindAnmObjToPane(pAnm, pPane, true);
    pAnm->mFrameCtrl.mFrame = lbl_804C1D10;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mUpdateRate = lbl_804C1D14;
    pAnm->mFrameCtrl.mPlayMode = 0;

    pPane = pButton->mpLayout->findPane((const char*)(lbl_80383ED0 + 0x122));
    RPSysLayout::bindAnmObjToPane(pAnm, pPane, true);
    pAnm->mFrameCtrl.mFrame = lbl_804C1D10;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
    pAnm->mFrameCtrl.mUpdateRate = lbl_804C1D14;
    pAnm->mFrameCtrl.mPlayMode = 0;

    RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
    for (u32 i = 0; i < 2; i++) {
        const char* pName = (const char*)(lbl_80383ED0 + sSoundNameOffsets[i]);
        u32 id = pSnd->changeNameToIdRP(pName);

        if (((RPSndAudioMgrVt*)pSnd)->V43((u8*)pSnd->getSystemSeHandle(), id)) {
            pSnd->setRemote(1);
        }
    }
}
