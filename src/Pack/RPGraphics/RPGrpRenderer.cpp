#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>

#include <egg/core.h>

//! Current game state
extern "C" s32 lbl_804BDC0C;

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

extern "C" T2386GlobalObject lbl_804BF608;

extern u32 lbl_803BA4D0[];
extern u32 lbl_804A44F8[];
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

extern "C" void fn_801AF6C0(void* pRenderer) {
    lbl_804BDC0C = 4;
    IRPGrpDrawObject* pObj = *(IRPGrpDrawObject**)((u8*)pRenderer + 0xC);
    while (pObj != NULL) {
        pObj->UserDraw();
        pObj = *(IRPGrpDrawObject**)((u8*)pObj + 0);
    }
}

extern "C" void fn_801AFCE8(void* pRenderer) {
    fn_801ADF78(*(RPGrpModelManager**)((u8*)pRenderer + 0x98));
    lbl_804BDC0C = 0;
    IRPGrpDrawObject* pObj = *(IRPGrpDrawObject**)((u8*)pRenderer + 0xC);
    while (pObj != NULL) {
        pObj->UserDraw();
        pObj = *(IRPGrpDrawObject**)((u8*)pObj + 0);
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

extern "C" void fn_801AF1D4() {}

/**
 * @brief Field view of RPGrpRenderer used by fn_801AF454
 */
struct T2368RendererView {
    char pad0[0xC];
    IRPGrpDrawObject* mpDrawList;                    // at 0xC
    IRPGrpDrawObject* mpDrawTail;                    // at 0x10
    RPGrpView* mpDrawViews[RPGrpRenderer::MAX_VIEW]; // at 0x14
    RPGrpView* mpViewList;                           // at 0x94
    RPGrpModelManager* mpModelManager;               // at 0x98
};

/**
 * @brief Field view of RPGrpView used by fn_801AF454
 */
struct T2368ViewNext {
    char pad0[0x14];
    RPGrpView* mpNext; // at 0x14
};

extern "C" void fn_801AF454(RPGrpRenderer* pRenderer) {
    T2368RendererView* pView = (T2368RendererView*)pRenderer;

    for (int i = 0; i < RPGrpModelManager::MAX_SCENE; i++) {
        if (pView->mpModelManager->GetModelScene((u8)i) != NULL) {
            RPGrpDrawPathManager* pPath =
                pView->mpModelManager->GetDrawPathManager(i);
            *(EGG::IScnProc**)((u8*)pPath + 0x14) = (EGG::IScnProc*)&lbl_804BF608;
        }
    }

    RPGrpView* pLast = NULL;
    for (int i = 0; i < RPGrpRenderer::MAX_VIEW; i++) {
        RPGrpView* pDrawView = pView->mpDrawViews[i];
        if (pDrawView != NULL) {
            if (pLast != NULL) {
                ((T2368ViewNext*)pLast)->mpNext = pDrawView;
            } else {
                pView->mpViewList = pDrawView;
            }
            pLast = pDrawView;
        }
    }
    if (pLast != NULL) {
        ((T2368ViewNext*)pLast)->mpNext = NULL;
    }

    *(u16*)((u8*)pRenderer + 0x2) |= 1;
}

extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen) {
    RPGrpViewRender2D* pView = new RPGrpViewRender2D(viewNo);

    pView->Configure();
    pView->AttachScreen(pScreen);
    pView->SetDrawScene(0xFF);
    ((T2368RendererView*)pRenderer)->mpDrawViews[viewNo] = pView;
}

extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpCamera* pCamera, RPGrpScreen* pScreen) {
    RPGrpViewRender3D* pView = new RPGrpViewRender3D(viewNo);

    pView->Configure();
    pView->AttachCamera(pCamera);
    pView->AttachScreen(pScreen);
    ((T2368RendererView*)pRenderer)->mpDrawViews[viewNo] = pView;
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
    u16 flags = *(u16*)((u8*)this + 4);
    *(bool*)((u8*)mpModelManager + 0x2C) = !(flags & 1);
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

extern "C" void* spCurrent__13RPGrpRenderer;

extern u8 lbl_803BA4E4[];
extern u8 lbl_804C1888;
extern u8 lbl_804C1889;
extern u8 lbl_804C188A;
extern u8 lbl_804C188B;

/**
 * @brief Field view of the head of RPGrpRenderer used by Construct
 */
struct T2102RendererHead {
    u16 mId;        // at 0x0
    u16 unk2;       // at 0x2
    u16 mFlags;     // at 0x4
    u8 unk6;        // at 0x6
    u8 unk7;        // at 0x7
    u8 unk8;        // at 0x8
    u8 unk9;        // at 0x9
};

RPGrpRenderer* RPGrpRenderer::Construct(EGG::Allocator* pAllocator, u16 id) {
    RPGrpRenderer* pRenderer = (RPGrpRenderer*)::operator new(0xA0);

    if (pRenderer != NULL) {
        T2102RendererHead* pHead = (T2102RendererHead*)pRenderer;

        *(u8**)((u8*)pRenderer + 0x9C) = lbl_803BA4E4;
        pHead->mId = id;
        pHead->unk2 = 0;
        pHead->mFlags = 1;
        pHead->unk6 = lbl_804C1888;
        pHead->unk7 = lbl_804C1889;
        pHead->unk8 = lbl_804C188A;
        pHead->unk9 = lbl_804C188B;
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

extern "C" u8 lbl_804BF614;

extern "C" f32 fn_801835C0(RPSysSystem* pSystem);

void RPGrpRenderer::Begin() {
    lbl_804BF614 = 0;
    lbl_804BDC0C = 0xB;
    spCurrentScreen = &RPGrpScreen::GetRootScreen();
    EGG::GfxEngine::beginDraw();
    EGG::StateGX::setModifyRatio(fn_801835C0(RPSysSystem::instance()));
}
