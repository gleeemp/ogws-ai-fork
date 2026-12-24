#include <Pack/types_pack.h>
#include <egg/gfxe/eggScreen.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelMisc.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Functions
extern "C" RPGrpFogManager* fn_801ADE80(RPGrpModelManager* pMgr, u8 no);
extern "C" RPGrpLightManager* fn_801ADE90(RPGrpModelManager* pMgr, u8 no);
extern "C" void fn_801AE1B4(void* pMgr, int a, int b, int c, int d, int e);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void* fn_801C15D4(void* pObj, const char* pName, int arg);
extern "C" void fn_801C48F4(RPUtlBaseSequence* pObj,
                            RPUtlSequenceStateBase* pState);
extern "C" BOOL fn_801C4914(RPUtlBaseSequence* pObj);
extern "C" void fn_801DAABC(void* pObj, void* pArg);
extern "C" void fn_801DABE8(void* pObj, void* pArg);
extern "C" void fn_802328F4(void* pObj, void* pArg);

// Extern Data
extern u8 lbl_804A4830[];
extern u8 lbl_804BF615;
extern u32 lbl_804BDC0C;
extern void* lbl_804BF698;
extern RPGrpView* spCurrentView__13RPGrpRenderer;

static GXColor sShadowColor = {0, 0, 30, 64};
static const char* sLightName = "environment/scene_Light.plight";
static const char* sLightMapName = "environment/scene_Lm.plmap";
static const char* sBloomName = "environment/scene_Bloom.pblm";
static const char* sModelMiscName = "environment/scene_ModelMisc.pmmisc";
static const char* sSceneName = "Environment/G3D/scene.brres";
//! Frames the window screen takes to open
static f32 sOpenTime = 20.0f;
//! Frames the window screen takes to close
static f32 sCloseTime = 20.0f;

//! The environment of the scene
RPBsbEnvironment* lbl_804BF840;

/**
 * @brief Creates the environment
 */
extern "C" void fn_80285678() {
    lbl_804BF840 = new RPBsbEnvironment();
}

/**
 * @brief Destroys the environment
 */
extern "C" void fn_80285634() {
    delete lbl_804BF840;
    lbl_804BF840 = NULL;
}

/**
 * @brief Constructor
 */
RPBsbEnvironment::RPBsbEnvironment()
    : mUnkA0(0), mFrame(0.0f), mScreenNo(0), mUnkAC(1) {
    mpCamera0 = mpCamera1 = NULL;
    mpScreens[0] = mpScreens[1] = mpScreens[2] = NULL;

    mIdleState.set(this, &RPBsbEnvironment::enterIdle,
                   &RPBsbEnvironment::calcIdle);
    mOpenState.set(this, &RPBsbEnvironment::enterOpen,
                   &RPBsbEnvironment::calcOpen);
    mCloseState.set(this, &RPBsbEnvironment::enterClose,
                    &RPBsbEnvironment::calcClose);
}

/**
 * @brief Destructor
 */
RPBsbEnvironment::~RPBsbEnvironment() {}

/**
 * @brief Creates the cameras and the screens and gives them to the renderer
 */
// TODO(fork): 98.33% registers: this and pModelMgr hold r29/r30 here, r30/r29
// in retail; five local forms measured, none moves them.
void RPBsbEnvironment::create() {
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, 0x6b, 2, 0, 0);

    RPGrpDrawPathManager* pPath = pModelMgr->GetDrawPathManager(0);
    pPath->GetDrawPathSV()->GetDrawPathShadowVolume()->SetColor(sShadowColor);

    mpCamera0 = new RPGrpCamera();
    mpCamera1 = new RPGrpCamera();
    mpCamera0->SetCameraType(RPGrpCamera::ECameraType_LookAt);
    mpCamera1->SetCameraType(RPGrpCamera::ECameraType_LookAt);

    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpScreen* pScreen0 = new RPGrpScreen();
    mpScreens[0] = pScreen0;
    pScreen0->SetNearZ(1.0f);

    RPGrpScreen* pScreen1 = new RPGrpScreen();
    mpScreens[1] = pScreen1;
    pScreen1->SetNearZ(1.0f);
    mpScreens[1]->SetFarZ(10000.0f);

    RPGrpScreen* pScreen2 = new RPGrpScreen();
    mpScreens[2] = pScreen2;
    pScreen2->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF628(pRenderer, 2, mpCamera0, mpScreens[0]);
    fn_801AF628(pRenderer, 0, mpCamera1, mpScreens[1]);
    fn_801AF628(pRenderer, 4, NULL, NULL);
    fn_801AF58C(pRenderer, 3, NULL);
    fn_801AF58C(pRenderer, 1, NULL);
    fn_801AF58C(pRenderer, 5, mpScreens[2]);
    fn_801AF454(pRenderer);

    pRenderer->GetView(2)->SetFlags(RPGrpView::EFlag_FillBufferColor);
    GXColor clearColor = {0, 255, 0, 255};
    pRenderer->GetView(2)->SetClearColor(clearColor);
    pRenderer->GetView(4)->DisableFlags(RPGrpView::EFlag_SysCalc);

    pRenderer = RPGrpRenderer::GetCurrent();
    pRenderer->GetView(2)->SetSysCalc(true);
    pRenderer->GetView(3)->SetSysCalc(true);
    pRenderer->GetView(0)->SetSysCalc(false);
    pRenderer->GetView(1)->SetSysCalc(false);

    EGG::Screen* pScreen = mpScreens[0];
    u32 width;
    u32 height;
    height = EGG::Screen::GetSizeYMax();
    width = EGG::Screen::GetSizeXMax();

    pScreen->SetPositionX((f32)(s16)((s16)(width / 2) - width / 2));
    pScreen->SetPositionY((f32)(s16)((s16)(height / 2) - height / 2));
    pScreen->SetSizeX((f32)width);
    pScreen->SetSizeY((f32)height);
}

/**
 * @brief Loads the lights, the fog and the effects of the scene
 */
void RPBsbEnvironment::init() {
    void* pResMgr = lbl_804BF698;
    void* pModelMgr = RPGrpModelManager::GetCurrent();
    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();

    RPGrpLightManager* pLightMgr = fn_801ADE90((RPGrpModelManager*)pModelMgr, 0);
    RPGrpHandle handle =
        pModelResMgr->CreateData(RPGrpModelResManager::Type_ResFile,
                                 fn_801C15D4(pResMgr, sSceneName, 0), 0);
    pLightMgr->LoadScnLight(handle, "BBLScene", 0.0f, -1);
    fn_801ADE80((RPGrpModelManager*)pModelMgr, 0)
        ->LoadScnFog(handle, "BBLScene", 0.0f);

    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x10);
    fn_801DABE8(pLightMgr, fn_801C15D4(pResMgr, sLightName, 0));

    void* pBinary = fn_801C15D4(pResMgr, sLightMapName, 0);
    fn_801DAABC(((RPGrpModelManager*)pModelMgr)
                    ->GetDrawPathManager(0)
                    ->GetDrawPathLightMap()
                    ->GetLightTextureManager(),
                pBinary);

    nw4r::math::VEC3 pos(-10000.0f, 10000.0f, 0.0f);
    EGG::LightObject* pLight = pLightMgr->GetLightSet(0);
    pLight->SetPos(pos.x, pos.y, pos.z);
    pLight->CalcDirDist();

    pBinary = fn_801C15D4(pResMgr, sBloomName, 0);
    fn_802328F4((u8*)((RPGrpModelManager*)pModelMgr)
                        ->GetDrawPathManager(0)
                        ->GetDrawPathBloom()
                        ->GetBloom() +
                    0x7c,
                pBinary);

    RPGrpModelMisc* pModelMisc =
        ((RPGrpModelManager*)pModelMgr)->GetModelMisc();
    pModelMisc->SetBinary(fn_801C15D4(pResMgr, sModelMiscName, 0));
}

/**
 * @brief Goes back to the start state
 */
void RPBsbEnvironment::reset() {
    fn_801C4914(this);
}

/**
 * @brief Updates the sequence and the cameras
 */
int RPBsbEnvironment::calc() {
    update();
    mpCamera0->CalcMatrix();
    mpCamera1->CalcMatrix();
    return 0;
}

/**
 * @brief Turns the effects of the current view on or off
 */
int RPBsbEnvironment::draw() {
    u8 kind = lbl_804BF615;
    RPGrpView* pView = spCurrentView__13RPGrpRenderer;
    s32 mode = lbl_804BDC0C;
    RPGrpDrawPathManager* pPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    u8* pTbl = lbl_804A4830;
    if (kind == pTbl[0x10]) {
        switch (mode) {
        case 1:
            if (mUnkAC != 0) {
                pPath->GetDrawPathBloom()->On();
                pPath->GetDrawPathShadowTexture()->On();
                pPath->GetDrawPathSV()->On();
                pView->EnableFlags(0x220);
            } else {
                pPath->GetDrawPathBloom()->Off();
                pPath->GetDrawPathShadowTexture()->Off();
                pPath->GetDrawPathSV()->Off();
                pView->DisableFlags(0x20);
                pView->DisableFlags(0x200);
            }
            break;
        }
    } else if (kind == pTbl[0x11]) {
        switch (mode) {
        case 1:
            pPath->GetDrawPathBloom()->Off();
            pPath->GetDrawPathShadowTexture()->Off();
            pPath->GetDrawPathSV()->Off();
            pView->DisableFlags(0x20);
            pView->DisableFlags(0x200);
            break;
        }
    }
    return 0;
}

/**
 * @brief Removes the environment from the object list
 */
void RPBsbEnvironment::VF_0x24() {
    fn_801BFD20(&static_cast<Unk803C17F8&>(*this));
}

void RPBsbEnvironment::resetScreens() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    pRenderer->GetView(2)->SetSysCalc(true);
    pRenderer->GetView(3)->SetSysCalc(true);
    pRenderer->GetView(0)->SetSysCalc(true);
    pRenderer->GetView(1)->SetSysCalc(false);

    EGG::Screen* pScreen = mpScreens[0];
    u32 width;
    u32 height;
    height = EGG::Screen::GetSizeYMax();
    width = EGG::Screen::GetSizeXMax();

    pScreen->SetPositionX((f32)(s16)((s16)(width / 2) - width / 2));
    pScreen->SetPositionY((f32)(s16)((s16)(height / 2) - height / 2));
    pScreen->SetSizeX((f32)width);
    pScreen->SetSizeY((f32)height);

    pScreen = mpScreens[1];
    u16 smallWidth = 128;
    u16 smallHeight = 64;
    pScreen->SetPositionX(0.0f);
    pScreen->SetPositionY(0.0f);
    pScreen->SetSizeX((f32)smallWidth);
    pScreen->SetSizeY((f32)smallHeight);
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetVpSizeAbsolute();
}

/**
 * @brief Render targets of the environment and their order
 *
 * TODO(fork): placeholder name; no symbol in the binary names this type. The
 * four pointers are the two cameras and the two screens the environment holds,
 * and the bytes are indices into them.
 */
struct RPBsbRenderTargets {
    RPGrpCamera* mpCamera0; // at 0x0
    RPGrpCamera* mpCamera1; // at 0x4
    RPGrpScreen* mpScreen0; // at 0x8
    RPGrpScreen* mpScreen1; // at 0xC
    u8 unk10;  // at 0x10
    u8 unk11;  // at 0x11
    u8 unk12;  // at 0x12
    u8 unk13;  // at 0x13
    u8 unk14;  // at 0x14
};

/**
 * @brief Gets the render targets of the environment
 */
extern "C" void fn_80284870(RPBsbRenderTargets* pDst, RPBsbEnvironment* pSrc) {
    pDst->unk14 = 0;
    pDst->mpCamera0 = 0;
    pDst->mpScreen0 = 0;
    pDst->unk10 = 0;
    pDst->unk12 = 0;
    pDst->mpCamera1 = 0;
    pDst->mpScreen1 = 0;
    pDst->unk11 = 0;
    pDst->unk13 = 0;

    pDst->mpCamera0 = pSrc->mpCamera0;
    pDst->mpScreen0 = pSrc->mpScreens[0];
    pDst->mpCamera1 = pSrc->mpCamera1;
    pDst->mpScreen1 = pSrc->mpScreens[1];

    pDst->unk10 = 2;
    pDst->unk12 = 3;
    pDst->unk11 = 0;
    pDst->unk13 = 1;
    pDst->unk14 = 5;
}

/**
 * @brief Goes on to the idle state at once
 */
void RPBsbEnvironment::calcStart() {
    fn_801C48F4(this, &mIdleState);
}

void RPBsbEnvironment::enterIdle() {}

void RPBsbEnvironment::calcIdle() {}

/**
 * @brief Starts to move the window screen up
 */
void RPBsbEnvironment::enterOpen() {
    EGG::Screen* pScreen = mpScreens[mScreenNo];
    u16 height = pScreen->GetSize().y;
    u16 width = pScreen->GetSize().x;
    s16 y = pScreen->GetPosition().y;
    s16 x = pScreen->GetPosition().x;
    mCurrent.width = width;
    mCurrent.centerX = x + width / 2;
    mCurrent.centerY = y + height / 2;
    mCurrent.height = height;

    u16 prevHeight = pScreen->GetSize().y;
    u16 prevWidth = pScreen->GetSize().x;
    s16 prevY = pScreen->GetPosition().y;
    s16 prevX = pScreen->GetPosition().x;
    mPrevious.centerX = prevX + prevWidth / 2;
    mPrevious.centerY = (s16)(prevY - 140) + prevHeight / 2;
    mPrevious.width = prevWidth;
    mPrevious.height = prevHeight;
    mFrame = 0.0f;
}

/**
 * @brief Interpolates a screen centre between two keyframes
 *
 * TODO(fork): fabricated helper name; the call sites inline it.
 */
static inline s16 LerpCenter(s16 current, s16 previous, f32 ratio) {
    return (s16)(current + (previous - current) * ratio);
}

/**
 * @brief Interpolates a screen size between two keyframes
 *
 * TODO(fork): fabricated helper name; the call sites inline it.
 */
static inline u16 LerpSize(u16 current, u16 previous, f32 ratio) {
    return (u16)(current + (previous - current) * ratio);
}

/**
 * @brief Interpolates the stored screen rectangle toward its previous one
 *
 * @param rCurrent Current screen rectangle
 * @param rPrevious Previous screen rectangle
 * @param ratio Interpolation ratio
 * @return Interpolated screen rectangle
 *
 * TODO(fork): fabricated helper name and form; the call sites inline it.
 */
static inline RPBsbScreenRect LerpScreenRect(const RPBsbScreenRect& rCurrent,
                                             const RPBsbScreenRect& rPrevious,
                                             f32 ratio) {
    RPBsbScreenRect rect;
    rect.centerX = LerpCenter(rCurrent.centerX, rPrevious.centerX, ratio);
    rect.centerY = LerpCenter(rCurrent.centerY, rPrevious.centerY, ratio);
    rect.width = LerpSize(rCurrent.width, rPrevious.width, ratio);
    rect.height = LerpSize(rCurrent.height, rPrevious.height, ratio);
    return rect;
}

/**
 * @brief Puts a screen where a rectangle is
 *
 * TODO(fork): fabricated helper name and form; the call sites inline it.
 */
static inline void ApplyScreenRect(EGG::Screen* pScreen,
                                   const RPBsbScreenRect& rRect) {
    s16 x = rRect.centerX - rRect.width / 2;
    s16 y = rRect.centerY - rRect.height / 2;
    u16 width = rRect.width;
    u16 height = rRect.height;
    pScreen->SetPositionX(x);
    pScreen->SetPositionY(y);
    pScreen->SetSizeX(width);
    pScreen->SetSizeY(height);
}

/**
 * @brief Moves the window screen up
 */
void RPBsbEnvironment::calcOpen() {
    f32 ratio = mFrame / sOpenTime;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    RPBsbScreenRect rect = LerpScreenRect(mCurrent, mPrevious, ratio);
    ApplyScreenRect(mpScreens[mScreenNo], rect);
    f32 step = 1.0f;
    mFrame = mFrame + step;
    if (mFrame > sOpenTime) {
        mFrame = sOpenTime;
        RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
        pRenderer->GetView(2)->SetSysCalc(true);
        pRenderer->GetView(3)->SetSysCalc(true);
        pRenderer->GetView(0)->SetSysCalc(false);
        pRenderer->GetView(1)->SetSysCalc(false);
    }
}

/**
 * @brief Starts to move the window screen back
 */
void RPBsbEnvironment::enterClose() {
    EGG::Screen* pScreen = mpScreens[mScreenNo];
    mPrevious = mCurrent;
    u16 height = pScreen->GetSize().y;
    u16 width = pScreen->GetSize().x;
    s16 y = pScreen->GetPosition().y;
    s16 x = pScreen->GetPosition().x;
    mCurrent.width = width;
    mCurrent.centerX = x + width / 2;
    mCurrent.centerY = y + height / 2;
    mCurrent.height = height;
    mFrame = 0.0f;
}

/**
 * @brief Moves the window screen back
 */
void RPBsbEnvironment::calcClose() {
    f32 ratio = mFrame / sCloseTime;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    RPBsbScreenRect rect = LerpScreenRect(mCurrent, mPrevious, ratio);
    ApplyScreenRect(mpScreens[mScreenNo], rect);

    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    pRenderer->GetView(2)->SetSysCalc(true);
    pRenderer->GetView(3)->SetSysCalc(true);
    pRenderer->GetView(0)->SetSysCalc(true);
    pRenderer->GetView(1)->SetSysCalc(false);

    f32 step = 1.0f;
    mFrame = mFrame + step;
    if (mFrame > sCloseTime) {
        fn_801C48F4(this, &mIdleState);
    }
}

void RPBsbEnvironment::setViews(int isMain, int isSub) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    if (isMain != 0) {
        pRenderer->GetView(2)->SetSysCalc(true);
        pRenderer->GetView(3)->SetSysCalc(true);
    } else {
        pRenderer->GetView(2)->SetSysCalc(false);
        pRenderer->GetView(3)->SetSysCalc(false);
    }
    if (isSub != 0) {
        pRenderer->GetView(0)->SetSysCalc(true);
        pRenderer->GetView(1)->SetSysCalc(false);
    } else {
        pRenderer->GetView(0)->SetSysCalc(false);
        pRenderer->GetView(1)->SetSysCalc(false);
    }
}
