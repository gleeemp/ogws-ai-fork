#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F9150.h>

// Extern Functions
extern "C" void fn_801F6A74(RPSportsMainScene* pObj);
extern "C" void* fn_801F6E50(void* pObj, int flags);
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
extern "C" void* fn_801EAA34(void* pObj, int a1, int a2);
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);

// Extern Functions
extern "C" void fn_801D59B8(RP_DEBUG_STUB_1* pObj, int arg);
extern "C" void fn_801EA90C(RP_DEBUG_STUB_1* pObj, EGG::Archive* pArchive);
extern "C" char lbl_803884D0[];

/**
 * @brief Virtual object behind the menu frame
 */
class Unk801F6BECIface {
public:
    virtual void unk08(void* pArg); // at 0x8
};

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801F6EB4(void* pObj, int flags) {
    ((void (*)(void*, int))fn_801F6E50)((char*)pObj - 0x24, flags);
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801F6EAC(void* pObj) {
    ((void (*)(void*))fn_801F6A74)((char*)pObj - 0x24);
}

/**
 * @brief Deleting destructor
 *
 * @param pObj Scene
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_801F6E50(void* pObj, int flags) {
    if (pObj) {
        if (pObj) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Creates this scene's objects
 *
 * @param pObj Scene
 */
extern "C" void fn_801F6CE4(RPSportsMainScene* pObj) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    pObj->mpUnk4C = NULL;

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 1, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pObj->mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF58C(pRenderer, 1, pObj->mpScreen);

    pObj->mpUnk48 = new RPSportsMenuBgModel(0, 0, 0);

    void* pUnk = ::operator new(0x28);
    if (pUnk != NULL) {
        pUnk = fn_801EAA34(pUnk, 2, 1);
    }
    pObj->mpUnk4C = (RP_DEBUG_STUB_1*)pUnk;

    fn_801FABB0();
    lbl_804BF748->VF_0x0C();

    pUnk = ::operator new(0x288);
    if (pUnk != NULL) {
        pUnk = fn_801D8654(pUnk, 0);
    }
    pObj->mpMenuFrame = (RPSysLytMenuFrame*)pUnk;

    fn_801AF454(pRenderer);
}

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
extern "C" void fn_801F6BEC(RPSportsMainScene* pObj) {
    fn_801D59B8(pObj->mpUnk48, 0);

    EGG::Archive* pCommon = RPSysResourceManager::LoadGameCommonArchive(-1, NULL);
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);

    lbl_804BF748->VF_0x10(
        pLocal, RPSysResourceManager::instance()->mpStaticLocalArchive);

    fn_801EA90C(pObj->mpUnk4C, pCommon);

    // TODO(fork): RPSysLytMenuFrame is still declared with a `mpVTable` member
    // rather than virtuals, so the slot 0x8 call stays untyped.
    ((Unk801F6BECIface*)pObj->mpMenuFrame)->unk08(pLocal);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    void* pFile = RPSysResourceManager::GetFileFromArchive(pLocal, lbl_803884D0,
                                                           NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_803884D0 + 0xF);
}

/**
 * @brief Starts this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801F6B6C(RPSportsMainScene* pObj) {
    fn_801D5888(pObj->mpUnk48);
    fn_801EA890(pObj->mpUnk4C);
    fn_801F96B4(lbl_804BF748, pObj->mpScreen);
    lbl_804BF748->VF_0x14(pObj->mpMenuFrame);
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
extern "C" void fn_801F6AD4(RPSportsMainScene* pObj) {
    nw4r::math::VEC2 pos;

    fn_801D57E4(pObj->mpUnk48);
    fn_801D7960(&pos, pObj->mpMenuFrame);
    fn_801EA7CC(pObj->mpUnk4C, &pos);
    fn_801EA7EC(pObj->mpUnk4C);
    pObj->mpLayout->calc();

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
extern "C" void fn_801F6A74(RPSportsMainScene* pObj) {
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->mpLayout->draw();
        lbl_804BF748->VF_0x1C();
    }
}

/**
 * @brief Calls a virtual function and a helper
 */
extern "C" void fn_801F6A40() {
    lbl_804BF748->VF_0x20();
    fn_801FAB6C();
}
