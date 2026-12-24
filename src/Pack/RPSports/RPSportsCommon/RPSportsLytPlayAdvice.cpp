#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <egg/gfxe.h>

// Declarations of functions defined in other units
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" s32 fn_801EA678(RPSportsLogoModelCallback* pState, s32 state);
extern "C" void fn_801EB5BC(void* pSel, s32 state);
extern "C" void fn_801EB5E0(void* pSel, s32 state);
extern "C" void fn_801EB5F4(void* pSel);

// Declarations of data defined in other units
extern "C" const char lbl_80387510[];
extern "C" Unk801E7EB4Obj* lbl_804BF710;

/**
 * @brief Layout animation controller, as seen by this unit
 */
struct RPSportsFrameCtrl {
    u8 mPlayMode;    // at 0x0
    u8 mFlags;       // at 0x1
    s16 mIsEnabled;  // at 0x2
    s16 mStartFrame; // at 0x4
    s16 mEndFrame;   // at 0x6
    s16 mLoopFrame;  // at 0x8
    f32 mUpdateRate; // at 0xC
    f32 mFrame;      // at 0x10
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSportsLytAnm {
    void* mpAnimTrans;            // at 0x0
    RPSportsFrameCtrl mFrameCtrl; // at 0x4
};

/**
 * @brief Animation selector of the layout, as seen by this unit
 */
struct RPSportsAnmSel {
    u32 field_0x00; // at 0x0
    u32 field_0x04; // at 0x4
    u32 field_0x08; // at 0x8
    u32 field_0x0C; // at 0xC
    u8 field_0x10;  // at 0x10
    u8 field_0x11;  // at 0x11
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801EAF88 {
    u8 pad_00[0x8];             // at 0x0
    RPSportsAnmSel* pAnmSel;    // at 0x8
    u8 pad_0C[0x4];             // at 0xC
    RPSysLayout* pLayout;       // at 0x10
    RPSysLytAnmObj* pAnmObj0;   // at 0x14
    RPSysLytAnmObj* pAnmObj1;   // at 0x18
    RPSysLytAnmObj* pAnmObj2;   // at 0x1C
    RPSysLytAnmObj* pAnmObj3;   // at 0x20
};

/**
 * @brief Resets the controller of one animation to the start of its range
 *
 * @param pAnmObj Animation object
 */
static void ResetAnmFrame(RPSysLytAnmObj* pAnmObj) {
    RPSportsFrameCtrl* pFrameCtrl = &((RPSportsLytAnm*)pAnmObj)->mFrameCtrl;

    pFrameCtrl->mFrame = (f32)pFrameCtrl->mStartFrame;
    pFrameCtrl->mFlags = 0;
}

/**
 * @brief Stops the controller of one animation
 *
 * @param pAnmObj Animation object
 */
static void StopAnmFrame(RPSysLytAnmObj* pAnmObj) {
    ((RPSportsLytAnm*)pAnmObj)->mFrameCtrl.mIsEnabled = 0;
}

/**
 * @brief Moves the controller of one animation to the specified frame
 *
 * @param pAnmObj Animation object
 * @param frame Frame to move to
 */
static void SetAnmFrame(RPSysLytAnmObj* pAnmObj, f32 frame) {
    ((RPSportsLytAnm*)pAnmObj)->mFrameCtrl.mFrame = frame;
}

/**
 * @brief Stops every animation of the layout and rewinds them
 *
 * @param pObj Object
 */
extern "C" void fn_801EB1A0(Unk801EAF88* pObj) {
    fn_801EB5BC(pObj->pAnmSel, 0);

    ResetAnmFrame(pObj->pAnmObj0);
    StopAnmFrame(pObj->pAnmObj0);
    SetAnmFrame(pObj->pAnmObj0, 0.0f);
    ResetAnmFrame(pObj->pAnmObj1);
    StopAnmFrame(pObj->pAnmObj1);
    SetAnmFrame(pObj->pAnmObj1, 0.0f);
    ResetAnmFrame(pObj->pAnmObj2);
    StopAnmFrame(pObj->pAnmObj2);
    SetAnmFrame(pObj->pAnmObj2, 0.0f);
    ResetAnmFrame(pObj->pAnmObj3);
    StopAnmFrame(pObj->pAnmObj3);
    SetAnmFrame(pObj->pAnmObj3, 0.0f);

    pObj->pLayout->unbindAllAnmObj();

    ((RPSportsLytAnm*)pObj->pAnmObj2)->mFrameCtrl.mPlayMode =
        RPSysFrameCtrl::EPlayMode_Loop;
}

/**
 * @brief Updates the animation selector and recalculates the layout
 *
 * @param pObj Object
 */
extern "C" void fn_801EB158(Unk801EAF88* pObj) {
    fn_801EB5F4(pObj->pAnmSel);

    if (pObj->pAnmSel->field_0x00 != 0) {
        pObj->pLayout->calc();
    }
}

/**
 * @brief Plays the first animation of the layout from its first frame
 *
 * @param pObj Object
 */
extern "C" void fn_801EB0E4(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm;

    pObj->pLayout->unbindAllAnmObj();
    pObj->pLayout->bindAnmObj(pObj->pAnmObj0);

    pAnm = (RPSportsLytAnm*)pObj->pAnmObj0;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Switches the animation selector to its second state once the first
 * animation has finished and the save data is written
 *
 * @param pObj Object
 */
extern "C" void fn_801EB090(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm = (RPSportsLytAnm*)pObj->pAnmObj0;

    if ((pAnm->mFrameCtrl.mFlags & 1) != 0 &&
        RPSysSaveDataMgr::instance()->isAsyncFinish()) {
        fn_801EB5E0(pObj->pAnmSel, 2);
    }
}

/**
 * @brief Plays the second animation of the layout from its first frame
 *
 * @param pObj Object
 */
extern "C" void fn_801EB01C(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm;

    pObj->pLayout->unbindAllAnmObj();
    pObj->pLayout->bindAnmObj(pObj->pAnmObj1);

    pAnm = (RPSportsLytAnm*)pObj->pAnmObj1;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Switches the animation selector to its third state when the second
 * animation has finished
 *
 * @param pObj Object
 */
extern "C" void fn_801EAFFC(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm = (RPSportsLytAnm*)pObj->pAnmObj1;

    if (pAnm->mFrameCtrl.mFlags & 1) {
        fn_801EB5E0(pObj->pAnmSel, 3);
    }
}

/**
 * @brief Plays the third animation of the layout from its first frame
 *
 * @param pObj Object
 */
extern "C" void fn_801EAF88(Unk801EAF88* pObj) {
    RPSportsLytAnm* pAnm;

    pObj->pLayout->unbindAllAnmObj();
    pObj->pLayout->bindAnmObj(pObj->pAnmObj2);

    pAnm = (RPSportsLytAnm*)pObj->pAnmObj2;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Unused
 */
extern "C" void fn_801EAF84() {}

/**
 * @brief Plays the advice sound effects and restarts the blink animation once
 *
 * @param pThis Advice layout
 */
extern "C" void fn_801EAE50(Unk801E7EB4Advice* pThis) {
    const char* pLabel = lbl_80387510 + 0x9C;
    RPSndAudioMgr::instance()->startSystemSeWithRemote(pLabel, pThis->mUnk24);
    const char* pLabel2 = lbl_80387510 + 0xB7;
    RPSndAudioMgr::instance()->startSystemSeWithRemote(pLabel2, pThis->mUnk24);
    pThis->mpAnmObj[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
}

/**
 * @brief Starts the transition once the button blink animation has finished
 *
 * @param pThis Advice layout
 */
extern "C" void fn_801EAE18(Unk801E7EB4Advice* pThis) {
    if (!pThis->mpAnmObj[2]->isFinished()) {
        return;
    }

    if (pThis->mUnk0C != 0) {
        fn_801EB5E0(pThis->mpUnk08, 5);
    } else {
        fn_801EB5E0(pThis->mpUnk08, 6);
    }
}

/**
 * @brief Rebinds the leave animation and rewinds it to its first frame
 *
 * @param pThis Advice layout
 */
extern "C" void fn_801EADA4(Unk801E7EB4Advice* pThis) {
    pThis->mpLayout->unbindAllAnmObj();
    pThis->mpLayout->bindAnmObj(pThis->mpAnmObj[3]);

    pThis->mpAnmObj[3]->restart();
}

/**
 * @brief Leaves the advice when its animation has finished
 *
 * @param pThis Advice layout
 */
extern "C" void fn_801EAD84(Unk801E7EB4Advice* pThis) {
    if (!pThis->mpAnmObj[3]->isFinished()) {
        return;
    }

    fn_801EB5E0(pThis->mpUnk08, 6);
}

/**
 * @brief Draws the layout when the advice state shows it
 *
 * @param pThis Advice layout
 */
extern "C" void fn_801EAD68(Unk801E7EB4Advice* pThis) {
    if (pThis->mpUnk08->m0 == 0) {
        return;
    }

    pThis->mpLayout->draw();
}

/**
 * @brief Shows the advice message for the given state
 *
 * @param pThis Advice layout
 * @param value Value selecting the message
 * @param unk0C Value stored at offset 0xC
 */
extern "C" void fn_801EAC58(Unk801E7EB4Advice* pThis, s32 value, u8 unk0C) {
    if (!fn_801EA678(pThis->mpUnk08, 0)) {
        return;
    }

    RPSysMessage* pMessage = lbl_804BF710->mpUnk74;
    RPSysLytTextBox* pTextBox =
        pThis->mpLayout->findTextBox(lbl_80387510 + 0x7A);
    RPSysLytPicture* pPicture1 =
        pThis->mpLayout->findPicture(lbl_80387510 + 0x86);
    RPSysLytPicture* pPicture2 =
        pThis->mpLayout->findPicture(lbl_80387510 + 0x91);

    if (value == 0) {
        pTextBox->setMessage(pMessage, 0x385, 0, 0);
        pPicture1->SetVisible(true);
        pPicture2->SetVisible(false);
    } else {
        pTextBox->setMessage(pMessage, 0x384, 0, 0);
        pPicture1->SetVisible(false);
        pPicture2->SetVisible(true);
    }

    pThis->mUnk0C = unk0C;
    fn_801EB5E0(pThis->mpUnk08, 1);
}

/**
 * @brief Activates the advice layout when it is available
 *
 * @param pThis Advice layout
 * @param value Sound advice value to play
 *
 * @return Whether the layout was activated
 */
extern "C" s32 fn_801EABF4(Unk801E7EB4Advice* pThis, s32 value) {
    if (!fn_801EA678(pThis->mpUnk08, 3)) {
        return 0;
    }

    pThis->mUnk24 = value;
    fn_801EB5E0(pThis->mpUnk08, 4);

    return 1;
}

/**
 * @brief Destructor
 */
Unk801E7EB4Model::~Unk801E7EB4Model() {}

/**
 * @brief Constructor
 *
 * @param viewNo Render view the model draws to
 * @param drawScene Model scene of the view and the model
 */
Unk801E7EB4Model::Unk801E7EB4Model(u8 viewNo, u8 drawScene) {
    mViewNo = viewNo;
    mDrawScene = drawScene;
    mpModel = NULL;

    RPGrpCamera* pCamera = new RPGrpCamera();
    mpCamera = pCamera;
    pCamera->mCameraType = RPGrpCamera::ECameraType_LookAt;

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetFovy(10.0f);

    fn_801AF628(RPGrpRenderer::GetCurrent(), viewNo, mpCamera, pScreen);
    RPGrpRenderer::GetCurrent()
        ->GetView(mViewNo)
        ->SetFlags(RPGrpView::EFlag_FillBufferTexture);
    RPGrpRenderer::GetCurrent()->GetView(viewNo)->SetDrawScene(drawScene);
}
