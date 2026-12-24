#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <egg/gfxe/eggScreen.h>

// Extern Data
//! @brief Resource file names for this scene
//! @brief Default value returned when the object at 0xAC is not ready
extern f32 lbl_804BDC30;
//! @brief Current game mode
extern s32 lbl_804BDC0C;
//! @brief Current state of the box scene
extern u8 lbl_804BF615;

// Extern Functions
//! @brief Tests whether the object at 0xAC is ready
extern "C" int fn_802CE2D0(void* pObj);
extern "C" void fn_802EBEC8(void* pObj);
extern "C" void fn_802EBF18(void* pObj);
extern "C" void fn_802EBECC(void* pObj);
extern "C" void fn_802ED8C8(void* pObj);
extern "C" void fn_802F5818(void* pObj);
extern "C" void fn_802F6E80(void* pObj);
extern "C" void fn_802F6D0C(void* pObj);
extern "C" void fn_8030673C(void* pObj);
extern "C" int fn_802DFA40(void* pObj);
extern "C" void fn_802CA990(RPBoxScene* pScene, int mode);
extern "C" void* fn_802CA950(const char* pName);

//! @brief Pointer to the boxing scene
extern "C" void* lbl_804BF958;

//! @brief Releases the effects of the object at 0xA4
extern "C" void fn_802EDB50(void* pObj);
extern "C" void fn_802EDAAC(void* pObj);
extern "C" void fn_802F59CC(void* pObj);
extern "C" void fn_802EC618(void* pObj);
extern "C" void fn_802F70E8(void* pObj);
extern "C" void fn_803068A0(void* pObj);

//! @brief Releases the object the scene holds at 0xA4
extern "C" void fn_802EC8D4(void* pObj);

/**
 * @brief Shuts the scene down and clears the current scene pointer
 */
void RPBoxScene::OnExit() {
    mp9C->vf08();
    mpAC->vf07();
    fn_802EC8D4(mpA4);

    lbl_804BF958 = NULL;
}

// Extern Data for fn_802CB344

extern "C" void fn_801AF454(void* pRenderer);
extern "C" void fn_801AF58C(void* pRenderer, u32 index, void* pObj);
extern "C" void fn_801AF628(void* pRenderer, u8 index, void* pArg,
                            EGG::Screen* pScreen);

/**
 * @brief Object operated on by fn_802CB344
 */
struct Unk802CB344 {
    u8 pad00[0xB8];              // at 0x0
    RPGrpView* mpB8[8];          // at 0xB8
    RPGrpScreen* mpD8[8];        // at 0xD8
};

extern "C" void fn_802CB344(Unk802CB344* pObj) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    for (s32 i = 0; i < 8; i++) {
        RPGrpScreen* pScreen = new RPGrpScreen();
        pObj->mpD8[i] = pScreen;
        pScreen->SetNearZ(1.0f);
        pScreen->SetFarZ(10000.0f);

        switch (i) {
        case 0:
            pScreen->SetPositionX(0.0f);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(512.0f);
            pScreen->SetSizeY(256.0f);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            pScreen->SetNearZ(0.0f);
            pScreen->SetVpSizeAbsolute();
            break;
        case 1:
            pScreen->SetPositionX(0.0f);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(128.0f);
            pScreen->SetSizeY(64.0f);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            pScreen->SetVpSizeAbsolute();
            break;
        default: {
            f32 width;
            f32 height = EGG::Screen::GetSizeYMax();
            width = EGG::Screen::GetSizeXMax();
            pScreen->SetPositionX(0.0f);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(width);
            pScreen->SetSizeY(height);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            break;
        }
        }
    }

    for (s32 i = 0; i < 5; i++) {
        fn_801AF628(pRenderer, (u8)i, NULL, pObj->mpD8[i]);
    }

    fn_801AF58C(pRenderer, 5, pObj->mpD8[5]);
    fn_801AF58C(pRenderer, 6, pObj->mpD8[6]);
    fn_801AF58C(pRenderer, 7, pObj->mpD8[7]);
    fn_801AF454(pRenderer);

    pObj->mpB8[0] = pRenderer->GetView(0);
    pObj->mpB8[1] = pRenderer->GetView(1);
    pObj->mpB8[2] = pRenderer->GetView(2);
    pObj->mpB8[3] = pRenderer->GetView(3);
    pObj->mpB8[4] = pRenderer->GetView(4);
    pObj->mpB8[5] = pRenderer->GetView(5);
    pObj->mpB8[6] = pRenderer->GetView(6);
    pObj->mpB8[7] = pRenderer->GetView(7);

    for (s32 i = 0; i < 5; i++) {
        pObj->mpB8[i]->SetDrawScene(0);
        pObj->mpB8[i]->SetFlags(0x20);
    }

    pObj->mpB8[0]->SetProjType(static_cast<RPGrpView::EProjType>(1));
    pObj->mpB8[0]->ClearFlags(RPGrpView::EFlag_SysDraw);
    pObj->mpB8[1]->ClearFlags(RPGrpView::EFlag_9);
}

/**
 * @brief Initialises the effects and sub-objects of the boxing scene
 */
void RPBoxScene::OnLoadResource() {
    void* pBreff = fn_802CA950("Effect/sports_boxing.breff");

    getEffectCreator()->setEffectResource(
        pBreff, fn_802CA950("Effect/sports_boxing.breft"));
    getEffectCreator()->createSlowSystem();
    fn_802EDB50(mpA4);
    mpAC->vf02();
    mp9C->vf02();
}

/**
 * @brief Sets up the screens and sub-objects of the boxing scene
 */
void RPBoxScene::OnReset() {
    RPGrpDrawPathManager* pPathMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    pPathMgr->GetDrawPathXluSnap()->GetXluSnap()->BYTE_0x7D = 0xFF;
    pPathMgr->GetDrawPathShadowTexture()->GetShadowTextureManager()->Reset();

    for (s32 i = 0; i < 8; i++) {
        EGG::Screen* pScreen = mpScreens[i];

        switch (i) {
        case 3:
        case 5: {
            EGG::Screen::TVMode tvMode = EGG::Screen::GetTVMode();
            u32 height = EGG::Screen::GetSizeYMax(tvMode);
            u32 width = EGG::Screen::GetSizeXMax(tvMode);
            f32 sizeX;
            f32 sizeY;
            sizeY = (f32)(u16)height;
            sizeX = (f32)(u16)(width >> 1);
            pScreen->SetPositionX(0.0f);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(sizeX);
            pScreen->SetSizeY(sizeY);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            break;
        }

        case 4:
        case 6: {
            EGG::Screen::TVMode tvMode = EGG::Screen::GetTVMode();
            u32 height = EGG::Screen::GetSizeYMax(tvMode);
            u32 width = EGG::Screen::GetSizeXMax(tvMode);
            f32 sizeX;
            f32 sizeY;
            sizeY = (f32)(u16)height;
            sizeX = (f32)(u16)(width >> 1);
            f32 posX = (f32)(s16)(width >> 1);
            pScreen->SetPositionX(posX);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(sizeX);
            pScreen->SetSizeY(sizeY);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            break;
        }
        }
    }

    fn_802EDAAC(mpA4);
    fn_802F59CC(mpA8);
    mpAC->vf03();
    mp9C->vf03();
    fn_802EC618(mpA0);
    fn_802F70E8(mpB0);
    fn_803068A0(mpB4);

    m100 &= ~8;

    s32 state = mpAC->m0;
    if (!(state != 2 && state != 3 && state != 4)) {
        m100 |= 8;
    }

    m104 = 0;
    m108 = 0;
}

/**
 * @brief Runs one frame of this scene
 */
void RPBoxScene::OnCalculate() {
    f32 frameRate;

    mp9C->vf04();
    mpAC->vf04();
    fn_802F5818(mpA8);
    fn_802EBF18(mpA0);
    fn_802F6E80(mpB0);

    if (fn_802CE2D0(mpAC) != 0) {
        frameRate = mpB0->mShakeStep;
    } else {
        frameRate = lbl_804BDC30;
    }
    getEffectCreator()->setFrameRate(frameRate);

    mp9C->vf05();
    mpAC->vf05();
    mp9C->vf06();
    fn_802F6D0C(mpB0);
    mp9C->vf07();
    fn_8030673C(mpB4);
    fn_802EBECC(mpA0);
    fn_802ED8C8(mpA4);
    mpAC->vf06();

    if (mpA0->mState == 3) {
        mpViews[7]->SetDrawScene(6);
        mpViews[5]->SetDrawScene(0xFF);
        mpViews[6]->SetDrawScene(0xFF);
    } else {
        mpViews[7]->SetDrawScene(0xFF);
        mpViews[5]->SetDrawScene(6);
        mpViews[6]->SetDrawScene(7);
    }

    if (mpAC->m4 == 0) {
        m100 |= 0x20;
    } else {
        m100 &= ~0x20;
    }

    bool flag = false;
    if (!(m100 & 8) && (m104 & 1) == 1 &&
        fn_802DFA40(mp9C->unk40C) != 0) {
        flag = true;
    }

    if (flag) {
        mpViews[1]->SetFlags(RPGrpView::EFlag_SysCalc);
    } else {
        mpViews[1]->ClearFlags(RPGrpView::EFlag_SysCalc);
    }

    m104++;
    m108++;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802CAD10() {}

/**
 * @brief Tests whether the low bit of 0x104 is clear
 *
 * @param pScene Scene
 */
extern "C" u32 fn_802CAD00(RPBoxScene* pScene) {
    return (pScene->m104 & 1) ^ 1;
}

/**
 * @brief Gets the frame value of the sandbag
 *
 * @param pScene Scene
 */
extern "C" f32 fn_802CACB8(RPBoxScene* pScene) {
    f32 value;

    if (fn_802CE2D0(pScene->mpAC) != 0) {
        value = pScene->mpB0->mShakeStep;
    } else {
        value = lbl_804BDC30;
    }

    return value;
}

/**
 * @brief Updates the state and sub-objects of this scene
 */
void RPBoxScene::OnUserDraw() {
    if (lbl_804BDC0C == 1) {
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

        switch (lbl_804BF615) {
        case 0:
        case 1:
            fn_802CA990(this, 2);
            break;
        case 2:
        case 3:
        case 4:
            if (m100 & 8) {
                fn_802CA990(this, 1);
            } else if (m100 & 0x20) {
                fn_802CA990(this, 3);
            } else {
                fn_802CA990(this, 0);
            }
            break;
        }
    }

    mp9C->vf11();
    mpAC->vf08();
    fn_802EBEC8(mpA0);
}

/**
 * @brief Sets the draw path state of this scene
 *
 * @param pScene Scene
 * @param mode Draw mode
 */
extern "C" void fn_802CA990(RPBoxScene* pScene, int mode) {
    RPGrpDrawPathManager* pMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    pMgr->GetDrawPathXluSnap()->GetXluSnap()->BYTE_0x7C |= 4;

    switch (mode) {
    case 0:
        pMgr->GetDrawPathShadowTexture()->On();
        if (pScene->mFC == 1) {
            pMgr->GetDrawPathXluSnap()->On();
        } else {
            pMgr->GetDrawPathXluSnap()->Off();
        }
        pMgr->GetDrawPathBloom()->On();
        if (pScene->mpB0->mState.mState == EUnk802F6CD8State_Shake) {
            pMgr->GetDrawPathDOF()->On();
        } else {
            pMgr->GetDrawPathDOF()->Off();
        }
        break;

    case 1:
        pMgr->GetDrawPathShadowTexture()->On();
        if (pScene->mFC == 1) {
            pMgr->GetDrawPathXluSnap()->On();
        } else {
            pMgr->GetDrawPathXluSnap()->Off();
        }
        pMgr->GetDrawPathBloom()->On();
        pMgr->GetDrawPathDOF()->Off();
        break;

    case 2:
        pMgr->GetDrawPathShadowTexture()->Off();
        pMgr->GetDrawPathXluSnap()->Off();
        pMgr->GetDrawPathBloom()->Off();
        pMgr->GetDrawPathDOF()->Off();
        break;

    case 3:
        pMgr->GetDrawPathShadowTexture()->On();
        pMgr->GetDrawPathXluSnap()->Off();
        pMgr->GetDrawPathBloom()->On();
        pMgr->GetDrawPathDOF()->Off();
        break;
    }
}

/**
 * @brief Loads a file from this scene's common archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA950(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameCommonArchive(-1, NULL), pName, NULL);
}

/**
 * @brief Loads a file from this scene's stage archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA910(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive("MainGame.carc"), pName, NULL);
}

/**
 * @brief Loads a file from this scene's stage archive
 *
 * @param pName File name
 */
extern "C" void* fn_802CA8D0(const char* pName) {
    return RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameStageArchive("MainGame.carc"), pName, NULL);
}
