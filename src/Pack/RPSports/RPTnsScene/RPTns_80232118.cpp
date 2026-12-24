#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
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
#include <Pack/types_pack.h>

#include <decomp/decomp.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232A84.h>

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
extern "C" char lbl_8038B6E8[];
extern "C" Unk802356E4At770* lbl_804BF770;
extern "C" void fn_802328F4(EGG::IBinary<EGG::DrawPathBloom>* pBinary,
                            const void* pFile);

// fabricated: selects between the two bloom resource names stored at lbl_8038B6E8
static const char* nameFor(const char* pBase, s32 mode) {
    if (mode == 1) {
        return pBase;
    }
    return pBase + 0x1F;
}

/**
 * @brief Loads the bloom binary of the scene and hands it to its draw path
 */
extern "C" void fn_80232118() {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    const char* pName = nameFor(lbl_8038B6E8, lbl_804BF770->mUnk20);

    RPGrpDrawPathBloom* pBloomPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)
            ->GetDrawPathBloom();
    void* pFile = pResMgr->getFile(pName, 0);

    // The bloom's binary interface is the draw path's second base, at 0x7C;
    // TODO(fork): R4 kept, the base conversion that says so emits the null
    // check retail does not have, and only this cast reproduces the bytes.
    EGG::IBinary<EGG::DrawPathBloom>* pBinary =
        (EGG::IBinary<EGG::DrawPathBloom>*)((u8*)pBloomPath->GetBloom() + 0x7C);

    ((void (*)(EGG::IBinary<EGG::DrawPathBloom>*, const void*))fn_802328F4)(
        pBinary, pFile);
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
 * @brief Initializes the scene's model, light and fog resources
 */
extern "C" void fn_80232248(TnsSceneObj* pObj) {
    const char* pBase = lbl_8038B6E8;
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();

    void* pData = pResMgr->getFile(pBase + 0x3C, 0);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pData);

    RPGrpModelManager* pMgr = RPGrpModelManager::GetCurrent();
    fn_801ADE90(pMgr, 0)->LoadScnLight(handle, pBase + 0x4C);

    fn_801ADE80(pMgr, 0)->LoadScnFog(handle, pBase + 0x4C);

    pObj->mSlots[0].mpModelData = pResMgr->getFile(pBase + 0x55, 0);
    pObj->mSlots[0].mpPathData = pResMgr->getFile(pBase + 0x74, 0);
    pObj->mSlots[1].mpModelData = pResMgr->getFile(pBase + 0x8F, 0);
    pObj->mSlots[1].mpPathData = pResMgr->getFile(pBase + 0xB5, 0);
    pObj->mSlots[2].mpModelData = pResMgr->getFile(pBase + 0xD7, 0);
    pObj->mSlots[2].mpPathData = pResMgr->getFile(pBase + 0xF8, 0);

    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x20);

    SetStageModel(pObj);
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
        system_halt(lbl_8038B6E8 + 0x115, 0x56, lbl_8038B6E8 + 0x122);
    }

    const EGG::IBinary<EGG::DrawPathBloom>::Bin* pBin =
        (const EGG::IBinary<EGG::DrawPathBloom>::Bin*)pFile;

    if (pBinary->GetBinaryType()[0] != pBin->magic[0] ||
        pBinary->GetBinaryType()[1] != pBin->magic[1] ||
        pBinary->GetBinaryType()[2] != pBin->magic[2] ||
        pBinary->GetBinaryType()[3] != pBin->magic[3]) {
        system_halt(lbl_8038B6E8 + 0x115, 0x5D, lbl_8038B6E8 + 0x126);
    }

    pBinary->SetBinaryInner(*pBin);
}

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
 * @brief Destructor of the node whose vtable lbl_803C4658 holds it
 */
Unk803C4658::~Unk803C4658() {}
