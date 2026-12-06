#include <Pack/RPAudio.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>
#include <nw4r/ut.h>

#include <revolution/OS.h>

#define nullptr 0

//! @brief Strap string table
extern "C" char lbl_80384560[];
//! @brief Compressed strap archive
extern "C" u8 lbl_80355280[];

//! @brief Unknown flag
extern "C" u8 lbl_804BF615;
//! @brief Unknown state
extern "C" int lbl_804BDC0C;
//! @brief Whether the boot scene runs its asynchronous task
extern "C" u8 lbl_804BDC60;

//! @brief Unknown objects
extern "C" void* lbl_804BF560;
extern "C" void* lbl_804BF5A0;

//! @brief Undecompiled functions
extern "C" void fn_801832C8(RPSysSystem* pSystem);
extern "C" void fn_8018D418(RPSysPauseMgr* pMgr);
extern "C" void fn_8019A268(void* pObj);
extern "C" void fn_801A3AD8(void* pObj);
extern "C" void fn_801B0004(u8 r, u8 g, u8 b);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, int idx,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* __dt__Q23EGG5SceneFv(EGG::Scene* pScene, int freeFlag);

/**
 * @brief Runtime project localization, as laid out in memory
 */
struct UnkProjectLocal {
    u8 pad_00[0x8];                  // at 0x0
    s32 region;                      // at 0x8
    RPSysSceneCreator::EPackID pack; // at 0xC
    s32 locale;                      // at 0x10
    s32 language;                    // at 0x14
};

/**
 * @brief HOME Menu manager, as laid out in memory
 */
struct UnkHomeMenuMgr {
    u8 pad_00[0x9];  // at 0x0
    bool isDisabled; // at 0x9
};

/**
 * @brief Object operated on by this unit
 */
struct UnkBootScene {
    u8 pad_00[0x44];                  // at 0x0
    UnkProjectLocal* pProjectLocal;   // at 0x44
    RPSysLayout* pLayout;             // at 0x48
    RPSysLytAnmObj* pAnmObj;          // at 0x4C
    s32 state;                        // at 0x50
    s32 timer;                        // at 0x54
};

/**
 * @brief Core controller manager, as laid out in memory
 */
struct UnkCoreControllerMgr {
    u8 pad_00[0x60]; // at 0x0
    u32 field_0x60;  // at 0x60
};

extern "C" UnkCoreControllerMgr* spInstance__22RPSysCoreControllerMgr;

//! @brief Undecompiled functions of this unit
extern "C" void fn_801D2C80(UnkBootScene* pScene);

//! @brief Functions of this unit
extern "C" void* fn_801D30D4(UnkBootScene* pScene,
                             int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Screen, as laid out in memory
 */
struct UnkScreen {
    u8 pad_00[0x4];  // at 0x0
    u32 field_04;    // at 0x4
    u8 pad_08[0x2C]; // at 0x8
    u16 field_34;    // at 0x34
};

/**
 * @brief Layout animation object, as laid out in memory
 */
struct UnkLytAnmObj {
    u8 pad_00[0x4]; // at 0x0
    u8 playMode;    // at 0x4
    u8 flags;       // at 0x5
    s16 isEnabled;  // at 0x6
    s16 startFrame; // at 0x8
    u8 pad_0A[0xA]; // at 0xA
    f32 frame;      // at 0x14
};

/**
 * @brief Loads the resources every scene needs
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D29D8(UnkBootScene* /* pScene */) {
    RPSysResourceManager* pResourceMgr = RPSysResourceManager::instance();

    pResourceMgr->LoadStaticArchives();

    fn_801832C8(RPSysSystem::instance());
    fn_8019A268(lbl_804BF560);
    fn_801A3AD8(lbl_804BF5A0);

    RPSysKokeshiManager::instance()->LoadStaticResource();
    RPSysEffectMgr::instance()->LoadResource();

    fn_8018D418(RPSysPauseMgr::instance());

    RPSysHomeMenuMgr::instance()->initHomeButtonInfo();
    RPSysSaveDataMgr::instance()->initBanner();

    pResourceMgr->LoadCacheArchives();
}

/**
 * @brief Prepares the scene for its exit
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2A50(UnkBootScene* pScene) {
    fn_801B0004(0, 0, 0);

    if (pScene->pProjectLocal->pack != RPSysSceneCreator::EPackID_HealthPack) {
        spInstance__22RPSysCoreControllerMgr->field_0x60 = 0;
    }
}

/**
 * @brief Draws the boot scene's layout
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2AA4(UnkBootScene* pScene) {
    if (lbl_804BF615 != 1) {
        return;
    }

    if (lbl_804BDC0C != 5) {
        return;
    }

    switch (((UnkProjectLocal*)RPSysProjectLocal::instance())->pack) {
    case RPSysSceneCreator::EPackID_SportsPack:
    case RPSysSceneCreator::EPackID_PartyPack: {
        if (pScene->pLayout != nullptr) {
            pScene->pLayout->draw();
        }
        break;
    }

    default: {
        RPSysTextWriter::instance()->Begin();

        RPSysTextWriter::instance()->SetDrawFlag(0);
        RPSysTextWriter::instance()->SetScale(1.5f, 1.5f);

        nw4r::ut::Color color = nw4r::ut::Color::BLACK;
        RPSysTextWriter::instance()->SetTextColor(color);

        RPSysTextWriter::instance()->PrintfZeroCenter(-0.4f, 0.0f,
                                                      lbl_80384560);

        RPSysTextWriter::instance()->End();
        break;
    }
    }
}

/**
 * @brief Updates the boot scene's state
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2B64(UnkBootScene* pScene) {
    if (pScene->pLayout != nullptr) {
        pScene->pLayout->calc();
    }

    switch (pScene->state) {
    case 0: {
        if (!((RPSysScene*)pScene)->isSceneDisplay()) {
            break;
        }

        pScene->state = 1;
        pScene->timer = 0;

        nw4r::ut::Color color = nw4r::ut::Color::ELEMENT_MAX;
        ((RPSysScene*)pScene)->setFadeColor(color);

        UnkLytAnmObj* pAnmObj = (UnkLytAnmObj*)pScene->pAnmObj;
        pAnmObj->frame = (f32)pAnmObj->startFrame;
        pAnmObj->flags = 0;
        pAnmObj->isEnabled = 1;
        break;
    }

    case 1: {
        if (++pScene->timer >= 60) {
            pScene->state = 2;
            pScene->timer = 0;
        }
        break;
    }

    case 2: {
        fn_801D2C80(pScene);
        break;
    }

    case 3: {
        lbl_804BDC60 = 0;
        break;
    }
    }
}

/**
 * @brief Waits for the scene's asynchronous task and leaves the scene
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2C80(UnkBootScene* pScene) {
    bool isTaskFinish = lbl_804BDC60 != 0
                            ? ((RPSysScene*)pScene)->isTaskAsyncFinish()
                            : true;

    if (pScene->timer < 1200) {
        pScene->timer++;
    }

    if (!isTaskFinish) {
        return;
    }

    bool isStart = false;

    for (int i = 0; i < 4; i++) {
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(i);

        if (pController->getCoreStatus()->trig & 0x1F1F) {
            isStart = true;
            break;
        }
    }

    if (pScene->timer >= 1200) {
        isStart = true;
    }

    if (!isStart) {
        return;
    }

    RPSysSceneCreator::ESceneID bootSceneID =
        RPSysSystem::instance()->getBootScene();

    if (RPSysSceneCreator::instance()->changeSceneAfterFade(bootSceneID,
                                                            false)) {
        pScene->state = 3;
        pScene->timer = 0;
    }
}

/**
 * @brief Restarts the boot scene
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2D68(UnkBootScene* pScene) {
    fn_801B0004(0xFF, 0xFF, 0xFF);
    ((RPSysScene*)pScene)->setFadeFrame(30);

    if (pScene->pProjectLocal->pack == RPSysSceneCreator::EPackID_HealthPack) {
        nw4r::ut::Color color = nw4r::ut::Color::BLACK;
        ((RPSysScene*)pScene)->setFadeColor(color);

        ((UnkHomeMenuMgr*)RPSysHomeMenuMgr::instance())->isDisabled = true;
    } else {
        nw4r::ut::Color color = nw4r::ut::Color::ELEMENT_MAX;
        ((RPSysScene*)pScene)->setFadeColor(color);
    }

    pScene->state = 0;
    pScene->timer = 0;

    if (pScene->pLayout != nullptr) {
        pScene->pLayout->reset();
    }
}

/**
 * @brief Sets up the boot scene
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2E40(UnkBootScene* pScene) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpScreen* pScreen = new RPGrpScreen();

    if (((UnkScreen*)pScreen)->field_04 != 0) {
        ((UnkScreen*)pScreen)->field_34 |= 1;
        ((UnkScreen*)pScreen)->field_04 = 0;
    }

    fn_801AF58C(pRenderer, 1, pScreen);
    fn_801AF454(pRenderer);

    pScene->state = 0;
    pScene->timer = 0;
    pScene->pProjectLocal =
        (UnkProjectLocal*)RPSysProjectLocal::instance();
    pScene->pLayout = nullptr;
    pScene->pAnmObj = nullptr;

    s32 expandSize = EGG::Decomp::getExpandSize(lbl_80355280);
    u8* pExpandData = new (32) u8[expandSize];

    EGG::Decomp::decode(lbl_80355280, pExpandData);
    DCFlushRange(pExpandData, expandSize);

    EGG::Archive* pArchive = EGG::Archive::mount(pExpandData, nullptr, 4);
    void* pFile = pArchive->getFile(lbl_80384560 + 0x29, nullptr);

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(nullptr);
    pAccessor->mountArchive(pFile, nullptr);

    const char* pLayoutName = lbl_80384560 + 0x33;
    const char* pAnmName = lbl_80384560 + 0x44;

    switch (pScene->pProjectLocal->region) {
    case RPSysProjectLocal::ERegion_NTSC_J: {
        pLayoutName = lbl_80384560 + 0x55;
        pAnmName = lbl_80384560 + 0x66;
        break;
    }

    case RPSysProjectLocal::ERegion_NTSC_U: {
        switch (pScene->pProjectLocal->language) {
        case RPSysProjectLocal::EArea_France: {
            pLayoutName = lbl_80384560 + 0x77;
            pAnmName = lbl_80384560 + 0x88;
            break;
        }

        case RPSysProjectLocal::EArea_Spain: {
            pLayoutName = lbl_80384560 + 0x99;
            pAnmName = lbl_80384560 + 0xAD;
            break;
        }

        default: {
            pLayoutName = lbl_80384560 + 0x33;
            pAnmName = lbl_80384560 + 0x44;
            break;
        }
        }
        break;
    }

    case RPSysProjectLocal::ERegion_PAL: {
        switch (pScene->pProjectLocal->language) {
        case RPSysProjectLocal::EArea_France: {
            pLayoutName = lbl_80384560 + 0x77;
            pAnmName = lbl_80384560 + 0x88;
            break;
        }

        case RPSysProjectLocal::EArea_Germany: {
            pLayoutName = lbl_80384560 + 0xC1;
            pAnmName = lbl_80384560 + 0xD2;
            break;
        }

        case RPSysProjectLocal::EArea_Italy: {
            pLayoutName = lbl_80384560 + 0xE3;
            pAnmName = lbl_80384560 + 0xF4;
            break;
        }

        case RPSysProjectLocal::EArea_Spain: {
            pLayoutName = lbl_80384560 + 0x105;
            pAnmName = lbl_80384560 + 0x116;
            break;
        }

        case RPSysProjectLocal::EArea_Netherlands: {
            pLayoutName = lbl_80384560 + 0x127;
            pAnmName = lbl_80384560 + 0x138;
            break;
        }

        default: {
            pLayoutName = lbl_80384560 + 0x149;
            pAnmName = lbl_80384560 + 0x15A;
            break;
        }
        }
        break;
    }
    }

    pScene->pLayout = RPSysLayout::create(nullptr, pAccessor, pLayoutName);
    pScene->pAnmObj =
        pScene->pLayout->createAnmObj(nullptr, pAccessor, pAnmName);

    pScene->pLayout->bindAnmObj(pScene->pAnmObj);

    ((UnkLytAnmObj*)pScene->pAnmObj)->playMode = 0;
    ((UnkLytAnmObj*)pScene->pAnmObj)->isEnabled = 0;

    if (lbl_804BDC60 != 0) {
        ((RPSysScene*)pScene)->setTaskAsync();
    }
}

/**
 * @brief Loads the boot scene's sound archive
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2E10(UnkBootScene* pScene) {
    if (pScene->pProjectLocal->pack != RPSysSceneCreator::EPackID_HealthPack) {
        return;
    }

    RPSndAudioMgr::instance()->attachArchive(lbl_80384560 + 0x13, true,
                                             nullptr);
}

/**
 * @brief Destroys and optionally frees the specified boot scene
 *
 * @param pScene Boot scene to destroy
 * @param freeFlag Whether the scene should be freed
 * @return Destroyed scene
 */
extern "C" void* fn_801D30D4(UnkBootScene* pScene,
                             int freeFlag) DECOMP_DONT_INLINE {
    if (pScene != nullptr) {
        if (pScene != nullptr) {
            __dt__Q23EGG5SceneFv((EGG::Scene*)pScene, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pScene);
        }
    }

    return pScene;
}

/**
 * @brief Draws the boot scene's layout
 *
 * @param pDrawObject Drawing interface of the boot scene
 */
extern "C" void fn_801D3130(u8* pDrawObject) {
    fn_801D2AA4((UnkBootScene*)(pDrawObject - 0x24));
}

/**
 * @brief Destroys and optionally frees the specified boot scene
 *
 * @param pDrawObject Drawing interface of the boot scene
 * @param freeFlag Whether the scene should be freed
 * @return Destroyed scene
 */
extern "C" void* fn_801D3138(u8* pDrawObject, int freeFlag) {
    return fn_801D30D4((UnkBootScene*)(pDrawObject - 0x24), freeFlag);
}
