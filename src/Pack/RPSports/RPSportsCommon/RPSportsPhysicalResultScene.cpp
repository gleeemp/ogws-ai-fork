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
//! Scene whose interface object the Sports Pack effect creator belongs to
void* lbl_804BF728;

/**
 * @brief Destructor
 */
RPSportsPhysicalResultScene::~RPSportsPhysicalResultScene() {}

/**
 * @brief Builds this scene's model scenes, screens and interface objects
 */
// TODO(fork): 98.5% layout/types: the placeholder RPUtlLytBase member of
// Unk803C36C8 gets an extra vptr store at 0xA4 that retail does not have
// (retail calls the cursor builder directly); the member is really a
// non-polymorphic cursor view, but retyping it breaks fn_80211834, which is
// outside this batch. Everything else is byte-identical.
void RPSportsPhysicalResultScene::Configure() {
    lbl_804BF728 = this;

    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 2, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF628(pRenderer, 2, NULL, mpScreen);
    fn_801AF58C(pRenderer, 1, mpScreen);
    fn_801AF58C(pRenderer, 3, mpScreen);

    mpAccessor = RPSysLytResAccessor::create(NULL);

    pRenderer->GetView(2)->SetDrawScene(2);
    pRenderer->GetView(2)->SetProjType(RPGrpView::EProjType_Ortho);

    mpUnk44 = new Unk803C36C8();
    mpUnk44->unk08();

    mpMenuBgModel = new RPSportsMenuBgModel(0, 0, 1);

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
 * @brief Loads this scene's resources
 */
void RPSportsPhysicalResultScene::LoadResource() {
    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    mpUnk44->unk0C(pCommon, pLocal,
                   RPSysResourceManager::instance()->mpStaticLocalArchive);
    fn_801D59B8(mpMenuBgModel, 0);
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pLocal, "menuCommon.arc", NULL);
    pAccessor->mountArchive(pFile, NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor, "menuBg_00.brlyt");
}

/**
 * @brief Resets this scene
 */
void RPSportsPhysicalResultScene::Reset() {
    mpUnk44->unk10(mpScreen);
    fn_80211480(mpUnk44);
    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();
    fn_801D5888(mpMenuBgModel);
    setFadeFrame(0x3C);
}

/**
 * @brief Updates this scene
 */
void RPSportsPhysicalResultScene::Calculate() {
    mpLayout->calc();
    fn_8021013C(mpUnk44);
    mpUnk44->unk14();
    if (fn_8021146C(mpUnk44)) {
        RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
    }
    fn_801D57E4(mpMenuBgModel);
}

/**
 * @brief Draws this scene and handles its input
 */
void RPSportsPhysicalResultScene::UserDraw() {
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        mpLayout->draw();
        mpUnk44->unk18();
    }
    if (fn_801CEA8C() == 2 && fn_801CEA94() == 6) {
        fn_8020F808(mpUnk44);
    }
    if (fn_801CEA8C() == 3 && fn_801CEA94() == 5) {
        fn_8020F7C0(mpUnk44);
    }
    if (fn_801CEA8C() == 4 && fn_801CEA94() == 5) {
        fn_8020F81C(mpUnk44);
    }
}

/**
 * @brief Exits this scene
 */
void RPSportsPhysicalResultScene::Exit() {
    mpUnk44->unk1C();
}
