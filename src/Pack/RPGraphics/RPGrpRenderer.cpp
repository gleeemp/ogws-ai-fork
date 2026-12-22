#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>

#include <Pack/RPKernel/RPSysEffectMgr.h>

#include <egg/core.h>
#include <egg/gfxe.h>

//! Current game state
u32 lbl_804A44F8[4];
u8 lbl_804BF614;
u8 lbl_804BF615;
s32 lbl_804BDC0C = 12;

//! Current draw list state
extern "C" u8 lbl_804BF628;


void RPGrpRenderer::StartDebugDraw() {
    EGG::Matrix34f mtx;

    RPGrpScreen clone(RPGrpScreen::GetRootScreen());
    clone.SetNearZ(0.0f);
    clone.SetFarZ(1.0f);
    clone.SetProjectionType(EGG::Frustum::PROJ_ORTHO);
    clone.SetProjectionGX();

    nw4r::math::MTX34Identity(&mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXLoadNrmMtxImm(mtx, GX_PNMTX0);
}

extern "C" void* fn_801B01B8(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B01F8(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Global object registered by fn_801B0238
 */
struct T2386GlobalObject {
    void* mpVtbl; // at 0x0
    u8 unk4;      // at 0x4
};

T2386GlobalObject lbl_804BF608;

extern u32 lbl_803BA4D0[];
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

extern "C" void fn_801B0238() {
    lbl_804BF608.mpVtbl = lbl_803BA4D0;
    lbl_804BF608.unk4 = 1;
    __register_global_object(&lbl_804BF608, (void*)fn_801B01F8, lbl_804A44F8);
}

extern "C" u16 lbl_804C1878;
extern "C" u16 lbl_804C187A;

extern "C" char lbl_80383708[];

extern "C" const char* lbl_804BD4A0;
extern "C" const char* lbl_804BD4A8;
extern "C" const char* lbl_804BD4F0;
extern "C" const char* lbl_804BD4B4;
extern "C" const char* lbl_804BD4B8;

extern "C" char lbl_803BA4F0[];
extern "C" char lbl_803BA500[];
extern "C" char lbl_803BA510[];
extern "C" char lbl_803BA520[];
extern "C" char lbl_803BA530[];
extern "C" char lbl_803BA540[];
extern "C" char lbl_803BA550[];
extern "C" char lbl_803BA560[];
extern "C" char lbl_803BA570[];
extern "C" char lbl_803BA580[];

extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" void fn_801ADEB0();

extern "C" void fn_801B004C(u16 width, u16 height) {
    EGG::GfxEngine::initialize(width, height, NULL);

    EGG::StateGX::s_pixFormat = GX_PF_RGBA6_Z24;
    EGG::StateGX::s_flag |= EGG::StateGX::cFlag_EnableCache;

    nw4r::g3d::G3dInit(false);

    const char* pName;

    pName = &lbl_80383708[0x0];
    if (pName == NULL) {
        system_halt(lbl_803BA580, 0x2E, lbl_803BA570);
    }
    lbl_804BD4A0 = pName;

    pName = &lbl_80383708[0x5];
    if (pName == NULL) {
        system_halt(lbl_803BA560, 0x2E, lbl_803BA550);
    }
    lbl_804BD4A8 = pName;

    pName = &lbl_80383708[0xC];
    if (pName == NULL) {
        system_halt(lbl_803BA540, 0x2E, lbl_803BA530);
    }
    lbl_804BD4F0 = pName;

    pName = &lbl_80383708[0x12];
    if (pName == NULL) {
        system_halt(lbl_803BA520, 0x2E, lbl_803BA510);
    }
    lbl_804BD4B4 = pName;

    pName = &lbl_80383708[0x18];
    if (pName == NULL) {
        system_halt(lbl_803BA500, 0x2E, lbl_803BA4F0);
    }
    lbl_804BD4B8 = pName;

    RPGrpCamera::Initialize();

    u16 maxX[2];
    maxX[0] = lbl_804C1878;
    maxX[1] = lbl_804C187A;

    u16 maxY[2];
    maxY[0] = height;
    maxY[1] = height;

    RPGrpScreen::Initialize(maxX, maxY);
    fn_801ADEB0();
}

extern "C" nw4r::ut::Color lbl_804BDC08;

extern "C" void fn_801ADEC8(RPGrpModelManager* pManager);
extern "C" void fn_801ADF78(RPGrpModelManager* pManager);
extern "C" void fn_801AE21C(RPGrpModelManager* pManager);

extern "C" void fn_801AF6C0(RPGrpRenderer* pRenderer) {
    lbl_804BDC0C = 4;
    IRPGrpDrawObject* pObj = pRenderer->GetDrawList();
    while (pObj != NULL) {
        pObj->UserDraw();
        pObj = pObj->GetNext();
    }
}

extern "C" void fn_801AFCE8(RPGrpRenderer* pRenderer) {
    fn_801ADF78(pRenderer->GetModelManager());
    lbl_804BDC0C = 0;
    IRPGrpDrawObject* pObj = pRenderer->GetDrawList();
    while (pObj != NULL) {
        pObj->UserDraw();
        pObj = pObj->GetNext();
    }
}

extern "C" void fn_801B0004(u8 r, u8 g, u8 b) {
    lbl_804BDC08.r = r;
    lbl_804BDC08.g = g;
    lbl_804BDC08.b = b;
    lbl_804BDC08.a = 0;
    u32 color = lbl_804BDC08;
    RPSysSystem::instance()->setDisplayClearColor(color);
}

extern "C" void fn_801AE160(RPGrpModelScene** pScenes);
extern "C" void fn_801AE21C(RPGrpModelManager* pManager);
extern "C" void fn_801ADFD0(RPGrpModelManager* pManager);
extern "C" void fn_801AE070(RPGrpModelManager* pManager);

extern "C" s32 lbl_803836F0[];
extern nw4r::math::MTX34 lbl_804A4508;
extern "C" void fn_801AF1D4() {}

// fabricated: inlined draw step helper
static inline void DrawObjectsForStep(s32 step) {
    lbl_804BDC0C = step;
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpRenderer::GetCurrentView()->PrepareDrawGX();
    for (IRPGrpDrawObject* pObject = pRenderer->GetDrawList();
         pObject != NULL; pObject = pObject->GetNext()) {
        pObject->UserDraw();
    }
}

// fabricated: inlined draw effects helper
static inline void DrawEffects() {
    RPGrpView* pView = RPGrpRenderer::GetCurrentView();
    EGG::StateGX::AutoColorUpdate colorUpdate(true);
    EGG::StateGX::AutoAlphaUpdate alphaUpdate(false);
    EGG::StateGX::AutoDither dither(true);

    RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
    u8 drawScene = pView->GetDrawScene();

    if (pView->TestFlags(0x20)) {
        const EGG::Screen::DataEfb& rDataEfb = pScreen->GetDataEfb();

        RPSysEffectMgr::EfbTexData texData;
        texData.format = GX_TF_RGB565;
        texData.width = rDataEfb.vp.width / 2.0f;
        texData.height = rDataEfb.vp.height / 2.0f;

        EGG::TextureBuffer* pTexture = EGG::TextureBuffer::alloc(
            texData.width, texData.height, GX_TF_RGB565);
        pTexture->capture(rDataEfb.vp.x, rDataEfb.vp.y, true);

        RPSysEffectMgr::instance()->setCaptureEfb(pTexture->getBuffer(),
                                                  texData);
        pTexture->free();
        RPSysEffectMgr::instance()->draw(lbl_804A4508, drawScene, 0);
    }

    RPSysEffectMgr::instance()->draw(lbl_804A4508, drawScene, 0x10);
}

extern "C" void fn_801AF1D8(T2386GlobalObject* pThis, u16 drawType) {
    s32 state = lbl_803836F0[drawType];
    if (state != 0xD) {
        DrawObjectsForStep(state);
    }

    if (drawType == 5 && pThis->unk4 != 0) {
        DrawEffects();
    }
}

extern "C" void fn_801AF454(RPGrpRenderer* pRenderer) {
    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        if (pRenderer->GetModelManager()->GetModelScene((u8)i) != NULL) {
            RPGrpDrawPathManager* pPath =
                pRenderer->GetModelManager()->GetDrawPathManager(i);
            pPath->SetScnProc((EGG::IScnProc*)&lbl_804BF608);
        }
    }

    RPGrpView* pLast = NULL;
    for (int i = 0; i < RPGrpRenderer::MAX_VIEW; i++) {
        RPGrpView* pDrawView = pRenderer->GetView(i);
        if (pDrawView != NULL) {
            if (pLast != NULL) {
                pLast->SetNext(pDrawView);
            } else {
                pRenderer->SetViewList(pDrawView);
            }
            pLast = pDrawView;
        }
    }
    if (pLast != NULL) {
        pLast->SetNext(NULL);
    }

    pRenderer->OrUnk2(1);
}

extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen) {
    RPGrpViewRender2D* pView = new RPGrpViewRender2D(viewNo);

    pView->Configure();
    pView->AttachScreen(pScreen);
    pView->SetDrawScene(0xFF);
    pRenderer->SetView(viewNo, pView);
}

extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpCamera* pCamera, RPGrpScreen* pScreen) {
    RPGrpViewRender3D* pView = new RPGrpViewRender3D(viewNo);

    pView->Configure();
    pView->AttachCamera(pCamera);
    pView->AttachScreen(pScreen);
    pRenderer->SetView(viewNo, pView);
}

extern "C" RPGrpCamera* lbl_804BF620;
nw4r::math::MTX34 lbl_804A4508;

extern "C" void fn_801ADF18(RPGrpModelManager* pManager);

void RPGrpRenderer::Rendering() {
    spCurrent = this;
    lbl_804BF614++;
    fn_801AE21C(mpModelManager);
    lbl_804BF628 = 8;
    lbl_804BF615 = MAX_VIEW;
    PSMTXIdentity(lbl_804A4508);
    spCurrentScreen = NULL;
    spCurrentView = NULL;

    for (RPGrpView* pView = mpViewList; pView != NULL; pView = pView->GetNext()) {
        if (!pView->IsSysCalc()) {
            continue;
        }

        spCurrentView = pView;
        lbl_804BF615 = pView->GetViewNo();
        lbl_804BF620 = pView->GetEnableCamera();
        spCurrentScreen = pView->GetEnableScreen();
        PSMTXCopy(lbl_804BF620->GetSavedCameraMatrix(), lbl_804A4508);
        EGG::DrawGX::SetCameraMtx(lbl_804A4508);

        lbl_804BF608.unk4 = pView->TestFlags(RPGrpView::EFlag_9);
        EGG::StateGX::GXSetColorUpdate_(true);
        EGG::StateGX::GXSetAlphaUpdate_(false);

        lbl_804BDC0C = 1;
        UserDrawObjects();
        pView->PrepareDraw();

        lbl_804BDC0C = 2;
        spCurrentView->PrepareDrawGX();
        UserDrawObjects();
        pView->Draw();

        if (pView->GetType() == RPGrpView::EType_Render2D && pView->IsSysDraw()) {
            EGG::StateGX::resetGX();
            RPSysLayout::drawInit();

            lbl_804BDC0C = 5;
            spCurrentView->PrepareDrawGX();
            UserDrawObjects();

            u8 drawScene = pView->GetDrawScene();
            if (drawScene != 0xFF) {
                EGG::Screen screen(*spCurrentScreen);
                screen.SetNearZ(-10000.0f);
                screen.SetFarZ(10000.0f);
                screen.SetProjectionType(EGG::Frustum::PROJ_ORTHO);
                screen.SetProjectionGX();

                EGG::StateGX::AutoDither dither(true);
                EGG::StateGX::AutoAlphaUpdate alphaUpdate(false);

                if (pView->TestFlags(0x20)) {
                    const EGG::Screen::DataEfb& rDataEfb =
                        spCurrentScreen->GetDataEfb();

                    RPSysEffectMgr::EfbTexData texData;
                    texData.format = GX_TF_RGB565;
                    texData.width = rDataEfb.vp.width / 2.0f;
                    texData.height = rDataEfb.vp.height / 2.0f;

                    EGG::TextureBuffer* pTexture = EGG::TextureBuffer::alloc(
                        texData.width, texData.height, GX_TF_RGB565);

                    pTexture->capture(rDataEfb.vp.x, rDataEfb.vp.y, true);
                    RPSysEffectMgr::instance()->setCaptureEfb(
                        pTexture->getBuffer(), texData);
                    pTexture->free();

                    RPSysEffectMgr::instance()->draw(lbl_804A4508, drawScene,
                                                     0x30);
                }

                RPSysEffectMgr::instance()->draw(lbl_804A4508, drawScene, 0x20);
            }
        }

        lbl_804BDC0C = 3;
        spCurrentView->PrepareDrawGX();
        UserDrawObjects();
    }

    fn_801ADF18(mpModelManager);

    nw4r::math::MTX34 mtx;
    PSMTXIdentity(mtx);
    EGG::DrawGX::SetCameraMtx(mtx);

    unk2 |= 2;
    lbl_804BDC0C = 0xB;
}

void RPGrpRenderer::AppendDrawObject(IRPGrpDrawObject* pObject) {
    if (mpDrawTail != NULL) {
        mpDrawTail->SetNext(pObject);
        mpDrawTail = pObject;
    } else {
        mpDrawTail = pObject;
        mpDrawList = pObject;
    }
}

void RPGrpRenderer::BecomeCurrent() {
    spCurrent = this;
    fn_801AE21C(mpModelManager);
    lbl_804BF628 = 8;
}

void RPGrpRenderer::Destruct() {
    fn_801ADEC8(mpModelManager);
}

void RPGrpRenderer::End() {
    lbl_804BDC0C = 0xC;
}

void RPGrpRenderer::PreCalculate() {
    fn_801AE160((RPGrpModelScene**)mpModelManager);
}

void RPGrpRenderer::PostCalculate() {
    u16 flags = mFlags;
    mpModelManager->SetPause(!(flags & 1));
    fn_801AE070(mpModelManager);

    if (mpDrawTail != NULL) {
        mpDrawTail->SetNext(NULL);
    }

    for (RPGrpView* pView = mpViewList; pView != NULL; pView = pView->GetNext()) {
        pView->Calc();
    }
}

void RPGrpView::PrepareDrawGX() {
    SetProjectionGX();
}

extern "C" void fn_801AF40C() {
    EGG::StateGX::resetGX();
    RPSysLayout::drawInit();
}

void RPGrpRenderer::CalculateInPause() {
    fn_801ADFD0(mpModelManager);

    for (RPGrpView* pView = mpViewList; pView != NULL; pView = pView->GetNext()) {
        pView->Calc();
    }
}

extern u8 lbl_803BA4E4[];
extern u8 lbl_804C1888;
extern u8 lbl_804C1889;
extern u8 lbl_804C188A;
extern u8 lbl_804C188B;

RPGrpRenderer* RPGrpRenderer::Construct(EGG::Allocator* pAllocator, u16 id) {
    RPGrpRenderer* pRenderer = (RPGrpRenderer*)::operator new(0xA0);

    if (pRenderer != NULL) {
        pRenderer->unk9C = lbl_803BA4E4;
        pRenderer->mId = id;
        pRenderer->unk2 = 0;
        pRenderer->mFlags = 1;
        pRenderer->unk6 = lbl_804C1888;
        pRenderer->unk7 = lbl_804C1889;
        pRenderer->unk8 = lbl_804C188A;
        pRenderer->unk9 = lbl_804C188B;
        pRenderer->mpViewList = NULL;

        RPGrpModelManager* pManager = (RPGrpModelManager*)::operator new(0x38);
        if (pManager != NULL) {
            pManager = (RPGrpModelManager*)fn_801AE250(pManager, pAllocator,
                                                       pAllocator);
        }
        pRenderer->mpModelManager = pManager;

        for (int i = 0; i < MAX_VIEW; i++) {
            pRenderer->mpDrawViews[i] = NULL;
        }

        pRenderer->mpDrawTail = NULL;
        pRenderer->mpDrawList = NULL;
    }

    spCurrent = pRenderer;
    fn_801AE21C(pRenderer->mpModelManager);
    lbl_804BF628 = 8;
    lbl_804BDC0C = 0xC;
    return pRenderer;
}

extern "C" f32 fn_801835C0(RPSysSystem* pSystem);

void RPGrpRenderer::Begin() {
    lbl_804BF614 = 0;
    lbl_804BDC0C = 0xB;
    spCurrentScreen = &RPGrpScreen::GetRootScreen();
    EGG::GfxEngine::beginDraw();
    EGG::StateGX::setModifyRatio(fn_801835C0(RPSysSystem::instance()));
}
