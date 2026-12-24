#include <Pack/RPGraphics.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalPreviewScene/RPSportsPhysicalPreviewScene.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C34B8.h>
#include <Pack/types_pack.h>

// Declarations of data defined in other units
extern "C" Unk801ED7D8Sys* lbl_804BF708;

// Declarations of functions defined in other units
extern "C" u8 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801D57E4(RPSportsMenuBgModel* pObj);
extern "C" void fn_801D5888(RPSportsMenuBgModel* pObj);
extern "C" void fn_801D59B8(RPSportsMenuBgModel* pObj, EGG::Archive* pArchive);
extern "C" void fn_80206030(Unk803C34B8* pObj, u32 index);
extern "C" void fn_80205E98(Unk803C34B8* pObj, s32 index);
extern "C" bool fn_80205E84(Unk803C34B8* pObj);
extern "C" void fn_80205D10(Unk803C34B8* pObj);

//! Gets the preview slot index of the current selection
extern "C" int fn_801ED930(void*);

/**
 * @brief Destructor
 */
RPSportsPhysicalPreviewScene::~RPSportsPhysicalPreviewScene() {}

/**
 * @brief Creates this scene's objects
 */
void RPSportsPhysicalPreviewScene::Configure() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    pResMgr->CreateResourceList(0x100);
    fn_801AE1B4(RPGrpModelManager::GetCurrent(), 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(pRenderer, 1, mpScreen);

    mpMenu = new Unk803C34B8();
    mpMenu->createAccessor();

    mpMenuBgModel = new RPSportsMenuBgModel(0, 0, 1);

    fn_801AF454(pRenderer);

    Unk801ED7D8Sys* p = lbl_804BF708;
    u32 idx = p->mUnkB0;
    p->mUnk04 = p->mUnkB4[idx];
    idx = p->mUnkB0;
    p->mUnk0C = p->mUnkC0[idx];
    idx = p->mUnkB0 + 1;
    p->mUnkB0 = idx;
    mUnk44 = idx;
}

/**
 * @brief Loads this scene's resources
 */
void RPSportsPhysicalPreviewScene::LoadResource() {
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);

    mpMenu->create(pLocal, RPSysResourceManager::instance()->mpStaticLocalArchive);

    fn_801D59B8(mpMenuBgModel, NULL);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pLocal, "menuCommon.arc" /* "menuCommon.arc" */, NULL);
    pAccessor->mountArchive(pFile, NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor,
                                   "menuBg_00.brlyt" /* "menuBg_00.brlyt" */);
}

/**
 * @brief Sets up the preview menu and starts its stream sound
 */
void RPSportsPhysicalPreviewScene::Reset() {
    mpMenu->init();
    fn_801D5888(mpMenuBgModel);

    int index = fn_801ED930(this);
    fn_80206030(mpMenu, mUnk44 - 1);
    fn_80205E98(mpMenu, index);

    mState = 1;
    mpWinMgr = RPSysSystemWinMgr::instance();

    if (lbl_804BF708->mUnkB0 != 1) {
        switch (index / 3) {
        case 0:
            RPSndAudioMgr::instance()->startStream(
                "STRM_Measurement_Tns" /* "STRM_Measurement_Tns" */);
            break;
        case 1:
            RPSndAudioMgr::instance()->startStream(
                "STRM_Measurement_Bsb" /* "STRM_Measurement_Bsb" */);
            break;
        case 2:
            RPSndAudioMgr::instance()->startStream(
                "STRM_Measurement_Bow" /* "STRM_Measurement_Bow" */);
            break;
        case 3:
            RPSndAudioMgr::instance()->startStream(
                "STRM_Measurement_Gol" /* "STRM_Measurement_Gol" */);
            break;
        case 4:
            RPSndAudioMgr::instance()->startStream(
                "STRM_Measurement_Box" /* "STRM_Measurement_Box" */);
            break;
        }
    } else {
        RPSndAudioMgr::instance()->startStream(
            "STRM_Measurement_Start" /* "STRM_Measurement_Start" */);
    }
}

/**
 * @brief Gets the preview slot index from the current selection
 * @return Slot index, or 0 when out of range
 */
extern "C" int fn_801ED930(void*) {
    Unk801ED7D8Sys* p = lbl_804BF708;
    int row = 0;
    int col = 0;

    s32 value = p->mUnk04;
    if (value == 0) {
        row = 1;
    } else if (value == 1) {
        row = 0;
    } else if (value == 2) {
        row = 3;
    } else if (value == 3) {
        row = 4;
    } else if (value == 4) {
        row = 2;
    }

    value = p->mUnk0C;
    if (value == 0) {
        col = 0;
    } else if (value == 1) {
        col = 1;
    } else if (value == 2) {
        col = 2;
    }

    int idx = col + row * 3;
    if (idx >= 0 && idx < 0xF) {
        return idx;
    }
    return 0;
}

/**
 * @brief Updates this scene
 */
void RPSportsPhysicalPreviewScene::Calculate() {
    fn_801D57E4(mpMenuBgModel);
    mpLayout->calc();

    s32 state = mState;
    if (state == 2) {
        mState = 6;
    } else if (state == 3) {
        return;
    } else if (state == 4) {
        return;
    } else if (state == 5) {
        return;
    } else if (state == 6) {
        s32 scene = RPSysSceneCreator::instance()->getSceneID(
            (RPSysSceneCreator::ESportID)lbl_804BF708->mUnk04);
        RPSysSceneCreator::instance()->changeSceneAfterFade(scene, false);
    } else {
        if (fn_80205E84(mpMenu)) {
            RPSysSceneCreator::instance()->getSceneID(
                (RPSysSceneCreator::ESportID)lbl_804BF708->mUnk04);
            RPSysSceneCreator::instance()->changeSceneAfterFade(2, false);
        } else {
            mpMenu->calc();
            fn_80205D10(mpMenu);
        }
    }
}

/**
 * @brief Draws the preview when the current scene is active
 */
void RPSportsPhysicalPreviewScene::UserDraw() {
    if ((u8)fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        mpLayout->draw();

        mpMenu->draw();
    }
}

/**
 * @brief Dispatches the menu object at 0x48
 */
void RPSportsPhysicalPreviewScene::Exit() {
    mpMenu->unk1C();
}
