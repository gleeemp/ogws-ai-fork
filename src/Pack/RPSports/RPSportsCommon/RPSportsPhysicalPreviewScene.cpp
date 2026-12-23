#include <Pack/RPGraphics.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPhysicalPreviewScene/RPSportsPhysicalPreviewScene.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C34B8.h>
#include <Pack/types_pack.h>

// Declarations of data defined in other units
extern "C" Unk801ED7D8Sys* lbl_804BF708;
extern "C" char lbl_803878D8[];

// Declarations of functions defined in other units
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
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

//! Destructor of the main object of this unit
extern "C" void* fn_801EE2E8(RPSportsPhysicalPreviewScene* pObj, int freeFlag);

//! Destructor of the second object of this unit
extern "C" void fn_801ED7EC(RPSportsPhysicalPreviewScene* pObj);

/**
 * @brief Destructor at the secondary base offset
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801EE34C(u8* pObj, int freeFlag) {
    void* (*pDtor)(RPSportsPhysicalPreviewScene*, int) = fn_801EE2E8;
    return pDtor((RPSportsPhysicalPreviewScene*)(pObj - 0x24), freeFlag);
}

/**
 * @brief Destructor at the secondary base offset
 *
 * @param pObj Object
 */
extern "C" void fn_801EE344(u8* pObj) {
    void (*pDraw)(RPSportsPhysicalPreviewScene*) = fn_801ED7EC;
    pDraw((RPSportsPhysicalPreviewScene*)(pObj - 0x24));
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801EE2E8(RPSportsPhysicalPreviewScene* pObj,
                            int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            // TODO(fork): R13 kept, retail's generated deleting destructor
            // calls the base D0 with flag 0; an explicit destructor call
            // (p->~T(), qualified or not) passes -1.
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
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
extern "C" void fn_801EE18C(RPSportsPhysicalPreviewScene* pObj) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    pResMgr->CreateResourceList(0x100);
    fn_801AE1B4(RPGrpModelManager::GetCurrent(), 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pObj->mpScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(pRenderer, 1, pObj->mpScreen);

    pObj->mpMenu = new Unk803C34B8();
    pObj->mpMenu->createAccessor();

    pObj->mpMenuBgModel = new RPSportsMenuBgModel(0, 0, 1);

    fn_801AF454(pRenderer);

    Unk801ED7D8Sys* p = lbl_804BF708;
    u32 idx = p->mUnkB0;
    p->mUnk04 = p->mUnkB4[idx];
    idx = p->mUnkB0;
    p->mUnk0C = p->mUnkC0[idx];
    idx = p->mUnkB0 + 1;
    p->mUnkB0 = idx;
    pObj->mUnk44 = idx;
}

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Scene
 */
extern "C" void fn_801EE0C8(RPSportsPhysicalPreviewScene* pObj) {
    EGG::Archive* pLocal = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);

    pObj->mpMenu->create(
        pLocal, RPSysResourceManager::instance()->mpStaticLocalArchive);

    fn_801D59B8(pObj->mpMenuBgModel, NULL);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pLocal, lbl_803878D8 + 0x80 /* "menuCommon.arc" */, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(
        NULL, pAccessor, lbl_803878D8 + 0x8F /* "menuBg_00.brlyt" */);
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
 * @brief Sets up the preview menu and starts its stream sound
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED9DC(RPSportsPhysicalPreviewScene* pObj) {
    pObj->mpMenu->init();
    fn_801D5888(pObj->mpMenuBgModel);

    int index = fn_801ED930(pObj);
    fn_80206030(pObj->mpMenu, pObj->mUnk44 - 1);
    fn_80205E98(pObj->mpMenu, index);

    pObj->mState = 1;
    pObj->mpWinMgr = RPSysSystemWinMgr::instance();

    if (lbl_804BF708->mUnkB0 != 1) {
        switch (index / 3) {
        case 0:
            RPSndAudioMgr::instance()->startStream(
                lbl_803878D8 + 0x00 /* "STRM_Measurement_Tns" */);
            break;
        case 1:
            RPSndAudioMgr::instance()->startStream(
                lbl_803878D8 + 0x15 /* "STRM_Measurement_Bsb" */);
            break;
        case 2:
            RPSndAudioMgr::instance()->startStream(
                lbl_803878D8 + 0x2A /* "STRM_Measurement_Bow" */);
            break;
        case 3:
            RPSndAudioMgr::instance()->startStream(
                lbl_803878D8 + 0x3F /* "STRM_Measurement_Gol" */);
            break;
        case 4:
            RPSndAudioMgr::instance()->startStream(
                lbl_803878D8 + 0x54 /* "STRM_Measurement_Box" */);
            break;
        }
    } else {
        RPSndAudioMgr::instance()->startStream(
            lbl_803878D8 + 0x69 /* "STRM_Measurement_Start" */);
    }
}

/**
 * @brief Updates this scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED84C(RPSportsPhysicalPreviewScene* pObj) {
    fn_801D57E4(pObj->mpMenuBgModel);
    pObj->mpLayout->calc();

    s32 state = pObj->mState;
    if (state == 2) {
        pObj->mState = 6;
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
        if (fn_80205E84(pObj->mpMenu)) {
            RPSysSceneCreator::instance()->getSceneID(
                (RPSysSceneCreator::ESportID)lbl_804BF708->mUnk04);
            RPSysSceneCreator::instance()->changeSceneAfterFade(2, false);
        } else {
            pObj->mpMenu->calc();
            fn_80205D10(pObj->mpMenu);
        }
    }
}

/**
 * @brief Draws the preview when the current scene is active
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED7EC(RPSportsPhysicalPreviewScene* pObj) {
    if ((u8)fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->mpLayout->draw();

        pObj->mpMenu->draw();
    }
}

/**
 * @brief Dispatches the menu object at 0x48
 *
 * @param pObj Scene
 */
extern "C" void fn_801ED7D8(RPSportsPhysicalPreviewScene* pObj) {
    pObj->mpMenu->unk1C();
}
