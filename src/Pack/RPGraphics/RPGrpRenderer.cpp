#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>

#include <egg/core.h>

//! Current game state
extern "C" s32 lbl_804BDC0C;

//! Current draw list state
extern "C" u8 lbl_804BF628;

extern "C" void __dl__FPv(void* pBlock);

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
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B01F8(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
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

extern "C" void* __nw__FUl(u32 size);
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
    RPGrpRenderer* pRenderer = (RPGrpRenderer*)__nw__FUl(0xA0);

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

        RPGrpModelManager* pManager = (RPGrpModelManager*)__nw__FUl(0x38);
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

