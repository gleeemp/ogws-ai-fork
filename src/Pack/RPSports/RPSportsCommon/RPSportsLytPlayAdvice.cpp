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

#include <egg/gfxe.h>

// Declarations of functions defined in other units
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" s32 fn_801EA678(RPSportsLogoModelCallback* pState, s32 state);
extern "C" void fn_801EB5E0(RPSportsLogoModelCallback* pState, s32 state);

// Declarations of data defined in other units
extern "C" const char lbl_80387510[];
extern "C" Unk801E7EB4Obj* lbl_804BF710;

/**
 * @brief Unused
 */
extern "C" void fn_801EAF84() {}

/**
 * @brief Plays the advice sound effects and restarts the blink animation once
 *
 * @param pThis Advice layout
 */
// TODO(fork): 81% registers: the sound inline keeps the label base where retail
// keeps the label string, and retail hoists the base load into the prologue.
extern "C" void fn_801EAE50(Unk801E7EB4Advice* pThis) {
    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80387510 + 0x9C,
                                                       pThis->mUnk24);
    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80387510 + 0xB7,
                                                       pThis->mUnk24);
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
