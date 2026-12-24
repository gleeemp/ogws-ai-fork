#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalMenuScene/RPSportsPhysicalMenuScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSysLytMenuFrame.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C3470.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Functions
extern "C" void fn_801ECC00(RPSportsPhysicalMenuScene* pObj);

// Extern Functions
extern "C" void fn_8020489C(Unk803C3470* pObj);
extern "C" u8 fn_801CEA8C();
extern "C" int fn_801CEA94();
extern "C" void fn_80204268(Unk803C3470* pObj);
extern "C" void fn_80204254(Unk803C3470* pObj);
extern "C" void fn_8020427C(Unk803C3470* pObj);
extern "C" bool fn_80205504(Unk803C3470* pObj);
extern "C" bool fn_80205518(Unk803C3470* pObj);
extern "C" void fn_801D57E4(RPSportsMenuBgModel* pObj);

// Extern Functions
extern "C" void fn_801E72D0(void* pObj);
extern "C" void fn_801D5888(RPSportsMenuBgModel* pObj);
extern "C" void fn_8020552C(Unk803C3470* pObj);

// Extern Data
extern "C" char lbl_80387880[];

/**
 * @brief State object reset by the scene's Reset hook
 */
struct Unk804BF708 {
    u8 pad_00[0x4]; // at 0x0
    u32 unk4;       // at 0x4
    u32 unk8;       // at 0x8
};

extern "C" Unk804BF708* lbl_804BF708;

// Extern Functions
extern "C" void fn_801D59B8(RPSportsMenuBgModel* pObj, int arg);
extern "C" char lbl_80387880[];

// Extern Functions
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* fn_801D8654(void* pObj, int arg);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" u8 lbl_803C3470[];

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801ED250(void* pObj) {
    ((void (*)(void*))fn_801ECC00)((char*)pObj - 0x24);
}

/**
 * @brief Destructor
 */
RPSportsPhysicalMenuScene::~RPSportsPhysicalMenuScene() {}

/**
 * @brief Configures this scene
 *
 * @param pScene Scene
 */
extern "C" void fn_801ECFD4(RPSportsPhysicalMenuScene* pScene) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 2, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScene->mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF628(pRenderer, 2, NULL, pScene->mpScreen);
    fn_801AF58C(pRenderer, 1, pScene->mpScreen);
    fn_801AF58C(pRenderer, 3, pScene->mpScreen);

    pScene->mpAccessor = RPSysLytResAccessor::create(NULL);

    pRenderer->GetView(2)->SetDrawScene(2);
    pRenderer->GetView(2)->SetProjType(RPGrpView::EProjType_Ortho);

    void* pObj = ::operator new(0x288);
    if (pObj != NULL) {
        pObj = fn_801D8654(pObj, 0);
    }
    pScene->mpMenuFrame = (RPSysLytMenuFrame*)pObj;

    // TODO(fork): the 0x340-byte object is built in place here because its
    // constructor has not been recovered yet.
    pObj = ::operator new(0x340);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C3470;
        fn_801C9C8C((u8*)pObj + 0xA8);
    }
    pScene->mpMenu = (Unk803C3470*)pObj;
    pScene->mpMenu->create();

    pScene->mpMenuBgModel = new RPSportsMenuBgModel(0, 0, 1);

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 4, pScreen);

    RPGrpRenderer::GetCurrent()->GetView(4)->SetDrawScene(4);

    fn_801AF454(pRenderer);
}

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
extern "C" void fn_801ECEF0(RPSportsPhysicalMenuScene* pObj) {
    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    pObj->mpMenu->loadResource(
        pCommon, pLocal, RPSysResourceManager::instance()->mpStaticLocalArchive);
    pObj->mpMenu->mpMenuFrame = pObj->mpMenuFrame;
    fn_801D59B8(pObj->mpMenuBgModel, 0);
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pLocal, "menuCommon.arc", NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "menuBg_00.brlyt");
}

/**
 * @brief Re-initializes this scene
 *
 * @param pScene Scene
 */
extern "C" void fn_801ECD64(RPSportsPhysicalMenuScene* pScene) {
    Unk804BF708* pUnk = lbl_804BF708;
    fn_801E72D0(pUnk);
    pUnk->unk8 = 1;

    pScene->mpMenu->reset(pScene->mpScreen);
    pScene->mpMenu->mpMenuFrame = pScene->mpMenuFrame;
    fn_8020552C(pScene->mpMenu);

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    fn_801D5888(pScene->mpMenuBgModel);

    RPSndAudioMgr::instance()->startStream("STRM_Measurement_Start");
}

/**
 * @brief Updates this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ECCCC(RPSportsPhysicalMenuScene* pObj) {
    pObj->mpLayout->calc();
    fn_8020489C(pObj->mpMenu);
    pObj->mpMenu->calc();
    if (fn_80205504(pObj->mpMenu)) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(
            RPSysSceneCreator::ESceneID_RPSportsPhysicalPreviewScene, false);
    } else if (fn_80205518(pObj->mpMenu)) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(
            RPSysSceneCreator::ESceneID_RPSportsMainScene, false);
    }
    fn_801D57E4(pObj->mpMenuBgModel);
}

/**
 * @brief Draws and handles input for this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ECC00(RPSportsPhysicalMenuScene* pObj) {
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->mpLayout->draw();
        pObj->mpMenu->draw();
    }
    if (fn_801CEA8C() == 2 && fn_801CEA94() == 6) {
        fn_80204268(pObj->mpMenu);
    }
    if (fn_801CEA8C() == 3 && fn_801CEA94() == 5) {
        fn_80204254(pObj->mpMenu);
    }
    if (fn_801CEA8C() == 4 && fn_801CEA94() == 5) {
        fn_8020427C(pObj->mpMenu);
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_801ECBFC() {}
