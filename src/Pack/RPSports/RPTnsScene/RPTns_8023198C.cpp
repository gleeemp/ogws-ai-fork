#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/types_pack.h>
#include <egg/gfxe/eggDrawGX.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80222B40.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B0A4.h>
#include <decomp/decomp.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232A84.h>

// Declarations of functions defined in other units
extern "C" void fn_8022880C(Unk803C42D0* pObj);
extern "C" void fn_80228A9C(Unk803C42D0* pObj);
extern "C" void fn_80228B30(Unk803C42D0* pObj);

extern "C" void fn_8022CAF0(void* pObj);
extern "C" void fn_80220D88(void* pObj);
extern "C" void fn_80232BDC(void* pObj);
extern "C" void fn_8022CA70(void* pObj);
extern "C" void fn_80232CE4(void* pObj);
extern "C" void fn_8023F6FC(void* pObj);
extern "C" void fn_80232C60(void* pObj);

// Globals of the scene's draw/audio state (defined in RPGolMain.cpp)
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;

//! Colour the scene's debug quad is drawn in
static const GXColor sQuadColor = {0, 0, 0, 0xFF};

//! Object at lbl_804BF768 + 0x14, as fn_8023198C sees it
struct Unk8023198CMgr {
    u8 pad_00[0x8];            // at 0x0
    EGG::Screen* mpScreens[4]; // at 0x8
    void* mpMtxObjs[2];        // at 0x18
    s32 mUnk20;                // at 0x20
};

//! Object reached through Unk8023198CMgr::mpMtxObjs
struct Unk8023198CMtxObj {
    u8 pad_00[0x8];  // at 0x0
    f32 (*mpMtx)[4]; // at 0x8
};

//! Matrix source of one view entry, as fn_80231B58 sees it
struct Unk80231B58Entry {
    u8 unk00[0x8]; // at 0x0
    Mtx* pMtx;     // at 0x8
};

//! The view matrices and frustums of one scene, as fn_80231B58 sees it
struct Unk80231B58 {
    u8 unk00[0x8];               // at 0x0
    EGG::Frustum* pFrustum[4];   // at 0x8
    Unk80231B58Entry* pEntry[4]; // at 0x18
};

extern "C" RPGrpLightManager* fn_801ADE90(RPGrpModelManager* pMgr, u8 no);
extern "C" void fn_801DABE8(void* pObj, u32 arg);
extern "C" RPGrpFogManager* fn_801ADE80(RPGrpModelManager* pMgr, u8 no);
extern "C" void fn_801DAABC(u32 arg0, u32 arg1);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);

extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);

extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);

extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);

extern "C" void fn_801BE514(u32 drawGroup);
extern "C" Unk802356E4At770* lbl_804BF770;

extern "C" void fn_802328F4(EGG::IBinary<EGG::DrawPathBloom>* pBinary,
                            const void* pFile);

/**
 * @brief Gives the stage model and its path the files of the current mode
 *
 * @param pObj Scene resources
 */
// fabricated
static inline void SetStageModel(TnsSceneObj* pObj) {
    u32 index = 0;
    if (*(s32*)((u8*)lbl_804BF770 + 0x20) == 1) {
        index = 2;
    }

    RPGrpModelManager* pMgr = RPGrpModelManager::GetCurrent();
    void* pModel = fn_801ADE90(pMgr, 0);
    u8* pDrawPath = (u8*)pMgr->GetDrawPathManager(0);
    u8* pEntry = *(u8**)(pDrawPath + 0x18);
    fn_801DABE8(pModel, (u32)pObj->mSlots[index].mpModelData);
    fn_801DAABC(*(u32*)(pEntry + 0xC), (u32)pObj->mSlots[index].mpPathData);
}

/**
 * @brief Checks the type name of the binary and passes it on
 *
 * TODO(fork): stand-in for the out-of-line EGG::IBinary<EGG::DrawPathBloom>
 * copy retail keeps in this unit; the class's own SetBinary cannot be
 * specialized here (the compiler refuses the redefinition), so the body is
 * written once, with the real types.
 */
extern "C" void fn_802328F4(EGG::IBinary<EGG::DrawPathBloom>* pBinary,
                            const void* pFile) {
    if (pFile == NULL) {
        system_halt("eggIBinary.h", 0x56, "bin");
    }

    const EGG::IBinary<EGG::DrawPathBloom>::Bin* pBin =
        (const EGG::IBinary<EGG::DrawPathBloom>::Bin*)pFile;

    if (pBinary->GetBinaryType()[0] != pBin->magic[0] ||
        pBinary->GetBinaryType()[1] != pBin->magic[1] ||
        pBinary->GetBinaryType()[2] != pBin->magic[2] ||
        pBinary->GetBinaryType()[3] != pBin->magic[3]) {
        system_halt("eggIBinary.h", 0x5D, "Not for this class.");
    }

    pBinary->SetBinaryInner(*pBin);
}

/**
 * @brief Destructor of the node whose vtable lbl_803C4658 holds it
 */
Unk803C4658::~Unk803C4658() {}

/**
 * @brief Builds the scene's five screens and its two scene objects
 */
Unk803C4658::Unk803C4658() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();

    fn_801BE514(0);

    u16 width = EGG::Screen::GetSizeXMax();
    u16 height = EGG::Screen::GetSizeYMax();
    s32 halfW = width >> 1;
    s32 halfH = height >> 1;

    mpScreens[0] = new RPGrpScreen(0.0f, 0.0f, (f32)width,
                                   (f32)height);
    mpScreens[0]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    mpScreens[1] = new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[1]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    mpScreens[2] = new RPGrpScreen(0.0f, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[2]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    mpScreens[3] = new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[3]->SetCanvasMode(EGG::Frustum::CANVAS_LU);

    mpScreens[4] = new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[4]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AE1B4(pModelMgr, 0, (void*)0x63, (void*)2, NULL, NULL);
    fn_801AE1B4(pModelMgr, 1, (void*)1, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 2, (void*)1, (void*)1, NULL, NULL);

    mpUnk18 = new Unk803C42D0(0);

    mpUnk1C = new Unk803C42D0(1);

    fn_801AF628(pRenderer, 0, mpUnk18->mpCamera, mpScreens[1]);
    fn_801AF628(pRenderer, 1, mpUnk1C->mpCamera, mpScreens[2]);
    fn_801AF628(pRenderer, 2, mpUnk18->mpCamera, mpScreens[1]);
    pRenderer->GetView(2)->SetDrawScene(1);
    fn_801AF628(pRenderer, 3, mpUnk1C->mpCamera, mpScreens[2]);
    pRenderer->GetView(3)->SetDrawScene(2);
    fn_801AF58C(pRenderer, 6, mpScreens[3]);
    fn_801AF58C(pRenderer, 8, mpScreens[3]);
    fn_801AF58C(pRenderer, 4, mpScreens[1]);
    fn_801AF58C(pRenderer, 5, mpScreens[2]);
    fn_801AF58C(pRenderer, 7, mpScreens[4]);
    pRenderer->GetView(7)->SetDrawScene(0);
    fn_801AF454(pRenderer);

    mpUnk18->mUnk3C = (s32)pRenderer->GetView(0);
    mpUnk1C->mUnk3C = (s32)pRenderer->GetView(1);
    mUnk20 = 0;
}

/**
 * @brief Initializes the scene's model, light and fog resources
 */
extern "C" void fn_80232248(TnsSceneObj* pObj) {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();

    void* pData = pResMgr->getFile("G3D/scene.brres", 0);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pData);

    RPGrpModelManager* pMgr = RPGrpModelManager::GetCurrent();
    fn_801ADE90(pMgr, 0)->LoadScnLight(handle, "TNSScene");

    fn_801ADE80(pMgr, 0)->LoadScnFog(handle, "TNSScene");

    pObj->mSlots[0].mpModelData = pResMgr->getFile("environment/scene_Light.plight", 0);
    pObj->mSlots[0].mpPathData = pResMgr->getFile("environment/scene_Lm.plmap", 0);
    pObj->mSlots[1].mpModelData = pResMgr->getFile("environment/scene_Light_select.plight", 0);
    pObj->mSlots[1].mpPathData = pResMgr->getFile("environment/scene_Lm_select.plmap", 0);
    pObj->mSlots[2].mpModelData = pResMgr->getFile("environment/scene_Light_b.plight", 0);
    pObj->mSlots[2].mpPathData = pResMgr->getFile("environment/scene_Lm_b.plmap", 0);

    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x20);

    SetStageModel(pObj);
}

/**
 * @brief Points one of the scene's slots at the current model
 *
 * @param pObj Scene object
 * @param index Slot index
 */
extern "C" void fn_802321A0(TnsSceneObj* pObj, s32 index) {
    RPGrpModelManager* pMgr;
    void* pModel;
    RPGrpDrawPathManager* pDrawPath;
    RPGrpDrawPathLightMap* pLightMap;

    if (index == 0 && lbl_804BF770->mUnk20 == 1) {
        index = 2;
    }

    pMgr = RPGrpModelManager::GetCurrent();
    pModel = fn_801ADE90(pMgr, 0);
    pDrawPath = pMgr->GetDrawPathManager(0);
    pLightMap = pDrawPath->GetDrawPathLightMap();
    fn_801DABE8(pModel, (u32)pObj->mSlots[index].mpModelData);
    fn_801DAABC((u32)pLightMap->GetLightTextureManager(), (u32)pObj->mSlots[index].mpPathData);
}

/**
 * @brief Loads the bloom binary of the scene and hands it to its draw path
 */
extern "C" void fn_80232118() {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    const char* pName = lbl_804BF770->mUnk20 == 1
                            ? "environment/scene_Bloom_b.pblm"
                            : "environment/scene_Bloom.pblm";

    RPGrpDrawPathBloom* pBloomPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)
            ->GetDrawPathBloom();
    void* pFile = pResMgr->getFile(pName, 0);

    // The conversion goes through a reference: one from the pointer checks it for null, which retail does not
    EGG::IBinary<EGG::DrawPathBloom>& rBinary = *pBloomPath->GetBloom();
    ((void (*)(EGG::IBinary<EGG::DrawPathBloom>*, const void*))fn_802328F4)(
        &rBinary, pFile);
}

/**
 * @brief Turns the depth of field of the scene off
 *
 * @param pObj Scene node
 */
extern "C" void fn_802320C0(Unk803C4658* pObj) {
    fn_80228B30(pObj->mpUnk18);
    fn_80228B30(pObj->mpUnk1C);

    RPGrpModelManager::GetCurrent()
        ->GetDrawPathManager(0)
        ->GetDrawPathDOF()
        ->Off();
}

/**
 * @brief Updates the second pair of objects of the unit
 *
 * @param pObj Scene node
 */
extern "C" void fn_80232088(Unk803C4658* pObj) {
    fn_80228A9C(pObj->mpUnk18);
    fn_80228A9C(pObj->mpUnk1C);
}

/**
 * @brief Updates the first pair of objects of the unit
 *
 * @param pObj Scene node
 */
extern "C" void fn_80232050(Unk803C4658* pObj) {
    fn_8022880C(pObj->mpUnk18);
    fn_8022880C(pObj->mpUnk1C);
}

/**
 * @brief Selects the screen sizes used while a scene change is prepared
 *
 * @param pObj Scene node holding the five screens
 * @param arg Non-zero for the half-size layout, zero for the full-size one
 */
extern "C" void fn_80231E30(Unk803C4658* pObj, s32 arg) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    pObj->mUnk20 = arg;

    if (arg != 0) {
        pRenderer->GetView(1)->SetFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(5)->SetFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(3)->SetFlags(RPGrpView::EFlag_SysCalc);

        s32 width = (s32)(EGG::Screen::GetSizeXMax() * 0.5f);
        pObj->mpScreens[1]->SetSizeX((f32)(u16)width);
        pObj->mpScreens[2]->SetSizeX((f32)(u16)width);
    } else {
        pRenderer->GetView(1)->ClearFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(5)->ClearFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(3)->ClearFlags(RPGrpView::EFlag_SysCalc);

        u16 maxWidth = EGG::Screen::GetSizeXMax();
        pObj->mpScreens[1]->SetSizeX((f32)maxWidth);
    }
}

/**
 * @brief Drives the scene's debug quad and its audio objects from the game state
 *
 * @param pObj Scene node
 */
extern "C" void fn_80231C54(Unk803C4658* pObj) {
    Unk803C3870* pMgr = lbl_804BF768;

    switch (lbl_804BF615) {
    case 0:
    case 1:
        switch (lbl_804BDC0C) {
        case 6:
            fn_8022CAF0(pMgr->mpUnk1C);
            fn_80220D88(pMgr->mppSndObject);
            fn_80232BDC(pMgr->mpUnk28);
            fn_8022CA70(pMgr->mpUnk1C);
            fn_80232CE4(pMgr->mpUnk28);
            break;
        case 7:
            break;
        }
        break;
    case 6:
        switch (lbl_804BDC0C) {
        case 3:
            if (pObj->mUnk20 != 0) {
                f32 height = pObj->mpScreens[3]->GetSize().y;
                f32 width = pObj->mpScreens[3]->GetSize().x;
                s32 h;
                s32 half;
                half = (s32)(0.5f * (u16)width);
                h = (s32)height;

                pObj->mpScreens[3]->BeginDrawQuad();

                pObj->mpScreens[3]->DrawQuad((f32)half - 1.0f,
                                            0.0f,
                                            1.0f + (f32)half,
                                            (f32)(h & 0xFFFF), sQuadColor);
                EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                          EGG::DrawGX::ZMODE_XLU);
            }
            break;
        }
        break;
    case 7:
        switch (lbl_804BDC0C) {
        case 3:
            break;
        case 5:
            fn_8023F6FC(pMgr->mpUnk30);
            fn_80232C60(pMgr->mpUnk28);
            break;
        }
        break;
    case 8:
        break;
    }
}

/**
 * @brief Projects a view-space point to the canvas of one view
 *
 * @param pObj Object
 * @param index View index
 * @param pSrc Point in view space
 * @param pDst Point in canvas space
 */
// TODO(fork): 98.17% registers: the 0.5 constant and the canvas x
// share two float registers in the other order; every instruction
// and operand matches.
extern "C" void fn_80231B58(Unk80231B58* pObj, u32 index,
                            const EGG::Vector3f* pSrc, EGG::Vector3f* pDst) {
    EGG::Vector3f viewPos;

    PSMTXMultVec(*pObj->pEntry[index]->pMtx, (const Vec*)pSrc,
                 (Vec*)&viewPos);
    pObj->pFrustum[index]->GetViewToScreen(pDst, viewPos);
    pObj->pFrustum[index]->ConvertToNormalCC(pDst->x, pDst->y, &pDst->x,
                                             &pDst->y);
}

/**
 * @brief Projects a point of one of the scene's screens onto the screen
 *
 * @param pMgr Manager holding the screens
 * @param index Screen index
 * @param pSrc Point in view space
 * @param pDst Point in screen space
 *
 * @return Whether the point is inside the screen
 */
extern "C" s32 fn_8023198C(Unk8023198CMgr* pMgr, s32 index,
                           const EGG::Vector3f* pSrc, EGG::Vector3f* pDst) {
    EGG::Vector3f screen;
    EGG::Vector3f vec;

    PSMTXMultVec(((Unk8023198CMtxObj*)pMgr->mpMtxObjs[index])->mpMtx,
                 (const Vec*)pSrc, (Vec*)&vec);
    EGG::Screen*& rpScreen = pMgr->mpScreens[index];
    rpScreen->GetViewToScreen(&screen, vec);

    if (!RPGrpRenderer::GetCurrent()->GetView((u8)index)->IsSysCalc()) {
        return 0;
    }

    f32 halfW = 0.5f * (f32)rpScreen->GetWidth();
    f32 halfH = 0.5f * (f32)rpScreen->GetHeight();

    if (screen.z < 0.0f) {
        return 0;
    }

    if (pMgr->mUnk20 != 0) {
        if (index == 0) {
            if (screen.x > halfW) {
                return 0;
            }
        } else if (screen.x < -halfW) {
            return 0;
        }
    }

    s16 screenX = (s16)rpScreen->GetPosition().x;
    s16 screenY = (s16)rpScreen->GetPosition().y;
    f32 posX = screenX;
    f32 posY = screenY;

    pDst->x = screen.x + (posX + halfW);
    pDst->y = screen.y + (posY - halfH);
    pDst->z = screen.z;

    return 1;
}
