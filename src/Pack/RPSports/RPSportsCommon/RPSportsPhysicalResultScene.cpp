#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020F96C.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Functions
extern "C" u8 fn_801CEA8C();
extern "C" int fn_801CEA94();
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void fn_801ED274(RPSportsPhysicalResultScene* pObj);
extern "C" void fn_801D57E4(RPSportsMenuBgModel* pObj);
extern "C" void fn_801D5888(RPSportsMenuBgModel* pObj);
extern "C" void fn_801D59B8(RPSportsMenuBgModel* pObj, int arg);
extern "C" void fn_8020F808(Unk803C36C8* pObj);
extern "C" void fn_8020F7C0(Unk803C36C8* pObj);
extern "C" void fn_8020F81C(Unk803C36C8* pObj);
extern "C" void fn_8021013C(Unk803C36C8* pObj);
extern "C" int fn_8021146C(Unk803C36C8* pObj);
extern "C" void fn_80211480(Unk803C36C8* pObj);

// Extern Data
extern "C" char lbl_803878B8[];
extern "C" void* lbl_804BF728;

/**
 * @brief Exits this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED260(RPSportsPhysicalResultScene* pObj) {
    pObj->mpUnk44->unk1C();
}

/**
 * @brief Draws this scene and handles its input
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED274(RPSportsPhysicalResultScene* pObj) {
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->mpLayout->draw();
        pObj->mpUnk44->unk18();
    }
    if (fn_801CEA8C() == 2 && fn_801CEA94() == 6) {
        fn_8020F808(pObj->mpUnk44);
    }
    if (fn_801CEA8C() == 3 && fn_801CEA94() == 5) {
        fn_8020F7C0(pObj->mpUnk44);
    }
    if (fn_801CEA8C() == 4 && fn_801CEA94() == 5) {
        fn_8020F81C(pObj->mpUnk44);
    }
}

/**
 * @brief Updates this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED340(RPSportsPhysicalResultScene* pObj) {
    pObj->mpLayout->calc();
    fn_8021013C(pObj->mpUnk44);
    pObj->mpUnk44->unk14();
    if (fn_8021146C(pObj->mpUnk44)) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
    }
    fn_801D57E4(pObj->mpMenuBgModel);
}

/**
 * @brief Resets this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED3B4(RPSportsPhysicalResultScene* pObj) {
    pObj->mpUnk44->unk10(pObj->mpScreen);
    fn_80211480(pObj->mpUnk44);
    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();
    fn_801D5888(pObj->mpMenuBgModel);
    pObj->setFadeFrame(0x3C);
}

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED420(RPSportsPhysicalResultScene* pObj) {
    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    pObj->mpUnk44->unk0C(pCommon, pLocal,
                         RPSysResourceManager::instance()->mpStaticLocalArchive);
    fn_801D59B8(pObj->mpMenuBgModel, 0);
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pLocal, lbl_803878B8, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_803878B8 + 0xF);
}

/**
 * @brief Builds this scene's model scenes, screens and interface objects
 *
 * @param pObj Scene
 */
// TODO(fork): 98.5% layout/types: the placeholder RPUtlLytBase member of
// Unk803C36C8 gets an extra vptr store at 0xA4 that retail does not have
// (retail calls the cursor builder directly); the member is really a
// non-polymorphic cursor view, but retyping it breaks fn_80211834, which is
// outside this batch. Everything else is byte-identical.
extern "C" void fn_801ED4F8(RPSportsPhysicalResultScene* pObj) {
    lbl_804BF728 = pObj;

    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 2, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pObj->mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF628(pRenderer, 2, NULL, pObj->mpScreen);
    fn_801AF58C(pRenderer, 1, pObj->mpScreen);
    fn_801AF58C(pRenderer, 3, pObj->mpScreen);

    pObj->mpAccessor = RPSysLytResAccessor::create(NULL);

    pRenderer->GetView(2)->SetDrawScene(2);
    pRenderer->GetView(2)->SetProjType(RPGrpView::EProjType_Ortho);

    pObj->mpUnk44 = new Unk803C36C8();
    pObj->mpUnk44->unk08();

    pObj->mpMenuBgModel = new RPSportsMenuBgModel(0, 0, 1);

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 4, pScreen);
    RPGrpRenderer::GetCurrent()->GetView(4)->SetDrawScene(4);

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 5, pScreen);
    RPGrpRenderer::GetCurrent()->GetView(5)->SetDrawScene(5);

    fn_801AF454(pRenderer);
}

/**
 * @brief Destructor
 */
RPSportsPhysicalResultScene::~RPSportsPhysicalResultScene() {}

/**
 * @brief Adjusts the scene pointer and forwards it
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED7C8(void* pObj) {
    ((void (*)(void*))fn_801ED274)((char*)pObj - 0x24);
}
