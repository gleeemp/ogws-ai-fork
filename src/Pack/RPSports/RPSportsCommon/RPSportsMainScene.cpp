#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F9150.h>

// Extern Functions
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int flag);
extern "C" void fn_801FAB6C();
extern "C" void fn_801FABB0();
extern "C" Unk801F9150Obj* lbl_804BF748;
extern "C" u8 fn_801CEA8C();
extern "C" int fn_801CEA94();
extern "C" void fn_801D57E4(RP_DEBUG_STUB_1* pObj);
extern "C" void fn_801D5888(RP_DEBUG_STUB_1* pObj);
extern "C" void fn_801D7960(nw4r::math::VEC2* pOut, RPSysLytMenuFrame* pObj);
extern "C" void fn_801EA7CC(RP_DEBUG_STUB_1* pObj, const nw4r::math::VEC2* pPos);
extern "C" void fn_801EA7EC(RP_DEBUG_STUB_1* pObj);
extern "C" int fn_801F96FC(Unk801F9150Obj* pObj);
extern "C" long fn_801F96BC(Unk801F9150Obj* pObj);
extern "C" void fn_801F96B4(Unk801F9150Obj* pObj, RPGrpScreen* pScreen);
extern "C" Unk801E7290* lbl_804BF708;
extern "C" void fn_801E72D0(Unk801E7290* pObj);
extern "C" void fn_801EA890(RP_DEBUG_STUB_1* pObj);
extern "C" void* fn_801D8654(void* pObj, int arg);
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);

// Extern Functions
extern "C" void fn_801D59B8(RP_DEBUG_STUB_1* pObj, int arg);
extern "C" void fn_801EA90C(RP_DEBUG_STUB_1* pObj, EGG::Archive* pArchive);

/**
 * @brief Virtual object behind the menu frame
 */
class Unk801F6BECIface {
public:
    virtual void unk08(void* pArg); // at 0x8
};

/**
 * @brief Destructor
 */
RPSportsMainScene::~RPSportsMainScene() {}

/**
 * @brief Creates this scene's objects
 *
 * @param pObj Scene
 */
void RPSportsMainScene::Configure() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    mpUnk4C = NULL;

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 1, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF58C(pRenderer, 1, mpScreen);

    mpUnk48 = new RPSportsMenuBgModel(0, 0, 0);

    mpUnk4C = new Unk801E7EB4Model(2, 1);

    fn_801FABB0();
    lbl_804BF748->VF_0x0C();

    void* pUnk = ::operator new(0x288);
    if (pUnk != NULL) {
        pUnk = fn_801D8654(pUnk, 0);
    }
    mpMenuFrame = (RPSysLytMenuFrame*)pUnk;

    fn_801AF454(pRenderer);
}

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
void RPSportsMainScene::LoadResource() {
    fn_801D59B8(mpUnk48, 0);

    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);

    lbl_804BF748->VF_0x10(
        pLocal, RPSysResourceManager::instance()->mpStaticLocalArchive);

    fn_801EA90C(mpUnk4C, pCommon);

    // TODO(fork): RPSysLytMenuFrame is still declared with a `mpVTable` member
    // rather than virtuals, so the slot 0x8 call stays untyped.
    ((Unk801F6BECIface*)mpMenuFrame)->unk08(pLocal);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    void* pFile = RPSysResourceManager::GetFileFromArchive(pLocal, "menuCommon.arc",
                                                           NULL);
    pAccessor->mountArchive(pFile, NULL);

    mpLayout = RPSysLayout::create(NULL, pAccessor, "menuBg_00.brlyt");
}

/**
 * @brief Starts this scene
 *
 * @param pObj Scene
 */
void RPSportsMainScene::Reset() {
    fn_801D5888(mpUnk48);
    fn_801EA890(mpUnk4C);
    fn_801F96B4(lbl_804BF748, mpScreen);
    lbl_804BF748->VF_0x14(mpMenuFrame);
    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();
    fn_801E72D0(lbl_804BF708);
    lbl_804BF708->field_0x8 = 2;
}

/**
 * @brief Updates this scene
 *
 * @param pObj Scene
 */
void RPSportsMainScene::Calculate() {
    nw4r::math::VEC2 pos;

    fn_801D57E4(mpUnk48);
    fn_801D7960(&pos, mpMenuFrame);
    fn_801EA7CC(mpUnk4C, &pos);
    fn_801EA7EC(mpUnk4C);
    mpLayout->calc();

    if (fn_801F96FC(lbl_804BF748)) {
        long id = fn_801F96BC(lbl_804BF748);
        RPSysSceneCreator::instance()->changeSceneAfterFade(id, false);
    } else {
        lbl_804BF748->VF_0x18();
    }
}

/**
 * @brief Draws the layout when this scene is active
 *
 * @param pObj Scene
 */
void RPSportsMainScene::UserDraw() {
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        mpLayout->draw();
        lbl_804BF748->VF_0x1C();
    }
}

/**
 * @brief Calls a virtual function and a helper
 */
void RPSportsMainScene::Exit() {
    lbl_804BF748->VF_0x20();
    fn_801FAB6C();
}
