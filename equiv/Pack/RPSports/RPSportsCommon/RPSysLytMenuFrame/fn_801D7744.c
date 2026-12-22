// Behaviour-equivalent tier: restarts the cursor animation of the menu frame,
// binds it to the cursor pane, and when the frame's controller index is valid,
// plays the cursor sound at the bound pane's position and rumbles the pad.
#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPSportsCommon/RPSysLytMenuFrame.h>

#include <egg/gfxe/eggScreen.h>

extern "C" void fn_801D0D10(f32* pDst, u8* pSrc);
extern "C" f32 lbl_804C1DCC;
extern "C" f32 lbl_804C1DD0;
extern "C" u8 lbl_80384B40[];
extern "C" const char* lbl_804BDC74;

extern "C" void fn_801D7744(RPSysLytMenuFrame* pObj) {
    nw4r::lyt::Pane* pPane = pObj->mpLayout->findPane(lbl_804BDC74);
    pPane->UnbindAllAnimation(true);
    RPSysLayout::bindAnmObjToPane(pObj->mAnmObjs[4], pPane, true);
    pObj->mAnmObjs[4]->play((s16)pObj->mAnmObjs[4]->getFrame());
    RPSysLytAnmObj* pAnm = pObj->mAnmObjs[4];
    pAnm->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pAnm->setRate(lbl_804C1DCC);
    pObj->mUnk34 = 1;
    if ((s32)pObj->mUnk30 >= 0 && (s32)pObj->mUnk30 < 4) {
        f32 pos[2];
        fn_801D0D10(pos, (u8*)pObj->mpBoundPanes[0]);
        pos[0] = pos[0] / (f32)(u32)((EGG::Screen::GetSizeXMax() >> 1) & 0xFFFF);
        pos[1] = pos[1] / (f32)(u32)((EGG::Screen::GetSizeYMax() >> 1) & 0xFFFF);
        RPSndAudioMgr::instance()->startPointCursorSe(
            (const char*)(lbl_80384B40 + 0x32B),
            *(const nw4r::math::VEC2*)pos, lbl_804C1DD0, 0);
        RP_GET_CORE_CTRL(pObj->mUnk30)
            ->rumble(RPSysCoreController::ERumblePattern_Cursor);
    }
}
