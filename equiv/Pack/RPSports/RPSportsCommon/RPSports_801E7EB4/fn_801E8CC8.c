// Behaviour-equivalent tier: the player-select layout's reset - the two state
// objects, the layout's animation unbinding, and each entry's reset, with the
// six animation objects' frame controls rewound to their start frame.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

#include <Pack/RPKernel/RPSysFrameCtrl.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

extern "C" void fn_801E9404(RPSportsLogoModelCallback* p, s32 value);
extern "C" f32 lbl_804C1F48;

extern "C" void fn_801E8CC8(Unk801E7EB4Layout* p) {
    fn_801E9404(p->mpUnk08, 0);
    for (s32 i = 0; i < 2; i++) {
        fn_801E9404(p->mpStates[i], 2);
    }

    const s16 zero = 0;
    const f32 frame = lbl_804C1F48;
    p->mpUnk24[0]->mFrameCtrl.mFrame = p->mpUnk24[0]->mFrameCtrl.mStartFrame;
    p->mpUnk24[0]->mFrameCtrl.mFlags = zero;
    p->mpUnk24[0]->mFrameCtrl.mIsEnabled = zero;
    p->mpUnk24[0]->mFrameCtrl.mFrame = frame;
    p->mpUnk24[1]->mFrameCtrl.mFrame = p->mpUnk24[1]->mFrameCtrl.mStartFrame;
    p->mpUnk24[1]->mFrameCtrl.mFlags = zero;
    p->mpUnk24[1]->mFrameCtrl.mIsEnabled = zero;
    p->mpUnk24[1]->mFrameCtrl.mFrame = frame;
    p->mpUnk2C[0][0]->mFrameCtrl.mFrame = p->mpUnk2C[0][0]->mFrameCtrl.mStartFrame;
    p->mpUnk2C[0][0]->mFrameCtrl.mFlags = zero;
    p->mpUnk2C[0][0]->mFrameCtrl.mIsEnabled = zero;
    p->mpUnk2C[0][0]->mFrameCtrl.mFrame = frame;
    p->mpUnk2C[0][1]->mFrameCtrl.mFrame = p->mpUnk2C[0][1]->mFrameCtrl.mStartFrame;
    p->mpUnk2C[0][1]->mFrameCtrl.mFlags = zero;
    p->mpUnk2C[0][1]->mFrameCtrl.mIsEnabled = zero;
    p->mpUnk2C[0][1]->mFrameCtrl.mFrame = frame;
    p->mpUnk2C[1][0]->mFrameCtrl.mFrame = p->mpUnk2C[1][0]->mFrameCtrl.mStartFrame;
    p->mpUnk2C[1][0]->mFrameCtrl.mFlags = zero;
    p->mpUnk2C[1][0]->mFrameCtrl.mIsEnabled = zero;
    p->mpUnk2C[1][0]->mFrameCtrl.mFrame = frame;
    p->mpUnk2C[1][1]->mFrameCtrl.mFrame = p->mpUnk2C[1][1]->mFrameCtrl.mStartFrame;
    p->mpUnk2C[1][1]->mFrameCtrl.mFlags = zero;
    p->mpUnk2C[1][1]->mFrameCtrl.mIsEnabled = zero;
    p->mpUnk2C[1][1]->mFrameCtrl.mFrame = frame;

    p->mpLayout->unbindAllAnmObj();
    for (s32 i = 0; i < 2; i++) {
        p->mpUnk3C[i]->UnbindAllAnimation(true);
    }

    p->mUnk1C = -1;
    for (s32 i = 0; i < 4; i++) {
        p->mpEntries[i]->unk0C();
    }
}
