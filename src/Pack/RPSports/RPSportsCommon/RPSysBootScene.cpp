#include <Pack/RPAudio.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>
#include <nw4r/ut.h>

#include <revolution/OS.h>

#define nullptr 0

//! @brief Strap strings: the warning text, the sound archive, the archive and
//! the layout and animation names of every language, in one pool
extern "C" const char lbl_80384560[0x170] = "ストラップ警告画面\0"
                                            "rp_Health_sound.brsar\0"
                                            "strap.arc\0"
                                            "strap_00_U.brlyt\0"
                                            "strap_00_U.brlan\0"
                                            "strap_00_J.brlyt\0"
                                            "strap_00_J.brlan\0"
                                            "strap_00_F.brlyt\0"
                                            "strap_00_F.brlan\0"
                                            "strap_00_S_US.brlyt\0"
                                            "strap_00_S_US.brlan\0"
                                            "strap_00_G.brlyt\0"
                                            "strap_00_G.brlan\0"
                                            "strap_00_I.brlyt\0"
                                            "strap_00_I.brlan\0"
                                            "strap_00_S.brlyt\0"
                                            "strap_00_S.brlan\0"
                                            "strap_00_D.brlyt\0"
                                            "strap_00_D.brlan\0"
                                            "strap_00_E.brlyt\0"
                                            "strap_00_E.brlan";

//! @brief Compressed strap archive
extern "C" u8 lbl_80355280[];

//! @brief Unknown flag
extern "C" u8 lbl_804BF615;
//! @brief Unknown state
extern "C" int lbl_804BDC0C;
//! @brief Whether the boot scene runs its asynchronous task
extern "C" u8 lbl_804BDC60 = 1;

//! @brief Unknown objects
extern "C" void* lbl_804BF560;

//! @brief Undecompiled functions
extern "C" void fn_8018D418(RPSysPauseMgr* pMgr);
extern "C" void fn_8019A268(void* pObj);
extern "C" void fn_801A3AD8(void* pObj);
extern "C" void fn_801B0004(u8 r, u8 g, u8 b);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, int idx,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);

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
 * @brief Core controller manager, as laid out in memory
 */
struct UnkCoreControllerMgr {
    u8 pad_00[0x60]; // at 0x0
    u32 field_0x60;  // at 0x60
};

extern "C" UnkCoreControllerMgr* spInstance__22RPSysCoreControllerMgr;

//! @brief Undecompiled functions of this unit
extern "C" void fn_801D2C80(RPSysBootScene* pScene);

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
 * @brief Destroys the boot scene
 */
RPSysBootScene::~RPSysBootScene() {}

/**
 * @brief Sets up the boot scene
 */
void RPSysBootScene::Configure() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpScreen* pScreen = new RPGrpScreen();

    if (((UnkScreen*)pScreen)->field_04 != 0) {
        ((UnkScreen*)pScreen)->field_34 |= 1;
        ((UnkScreen*)pScreen)->field_04 = 0;
    }

    fn_801AF58C(pRenderer, 1, pScreen);
    fn_801AF454(pRenderer);

    mState = 0;
    mTimer = 0;
    mpProjectLocal = RPSysProjectLocal::instance();
    mpLayout = nullptr;
    mpAnmObj = nullptr;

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

    switch (((UnkProjectLocal*)mpProjectLocal)->region) {
    case RPSysProjectLocal::ERegion_NTSC_J: {
        pLayoutName = lbl_80384560 + 0x55;
        pAnmName = lbl_80384560 + 0x66;
        break;
    }

    case RPSysProjectLocal::ERegion_NTSC_U: {
        switch (((UnkProjectLocal*)mpProjectLocal)->language) {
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
        switch (((UnkProjectLocal*)mpProjectLocal)->language) {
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

    mpLayout = RPSysLayout::create(nullptr, pAccessor, pLayoutName);
    mpAnmObj = mpLayout->createAnmObj(nullptr, pAccessor, pAnmName);

    mpLayout->bindAnmObj(mpAnmObj);

    ((UnkLytAnmObj*)mpAnmObj)->playMode = 0;
    ((UnkLytAnmObj*)mpAnmObj)->isEnabled = 0;

    if (lbl_804BDC60 != 0) {
        setTaskAsync();
    }
}

/**
 * @brief Loads the boot scene's sound archive
 */
void RPSysBootScene::LoadResource() {
    if (((UnkProjectLocal*)mpProjectLocal)->pack !=
        RPSysSceneCreator::EPackID_HealthPack) {
        return;
    }

    RPSndAudioMgr::instance()->attachArchive(lbl_80384560 + 0x13, true,
                                             nullptr);
}

/**
 * @brief Restarts the boot scene
 */
void RPSysBootScene::Reset() {
    fn_801B0004(0xFF, 0xFF, 0xFF);
    setFadeFrame(30);

    if (((UnkProjectLocal*)mpProjectLocal)->pack ==
        RPSysSceneCreator::EPackID_HealthPack) {
        nw4r::ut::Color color = nw4r::ut::Color::BLACK;
        setFadeColor(color);

        ((UnkHomeMenuMgr*)RPSysHomeMenuMgr::instance())->isDisabled = true;
    } else {
        nw4r::ut::Color color = nw4r::ut::Color::ELEMENT_MAX;
        setFadeColor(color);
    }

    mState = 0;
    mTimer = 0;

    if (mpLayout != nullptr) {
        mpLayout->reset();
    }
}

/**
 * @brief Waits for the scene's asynchronous task and leaves the scene
 *
 * @param pScene Boot scene
 */
extern "C" void fn_801D2C80(RPSysBootScene* pScene) {
    bool isTaskFinish =
        lbl_804BDC60 != 0 ? pScene->isTaskAsyncFinish() : true;

    if (pScene->mTimer < 1200) {
        pScene->mTimer++;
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

    if (pScene->mTimer >= 1200) {
        isStart = true;
    }

    if (!isStart) {
        return;
    }

    RPSysSceneCreator::ESceneID bootSceneID =
        RPSysSystem::instance()->getBootScene();

    if (RPSysSceneCreator::instance()->changeSceneAfterFade(bootSceneID,
                                                            false)) {
        pScene->mState = 3;
        pScene->mTimer = 0;
    }
}

/**
 * @brief Updates the boot scene's state
 */
void RPSysBootScene::Calculate() {
    if (mpLayout != nullptr) {
        mpLayout->calc();
    }

    switch (mState) {
    case 0: {
        if (!isSceneDisplay()) {
            break;
        }

        mState = 1;
        mTimer = 0;

        nw4r::ut::Color color = nw4r::ut::Color::ELEMENT_MAX;
        setFadeColor(color);

        UnkLytAnmObj* pAnmObj = (UnkLytAnmObj*)mpAnmObj;
        pAnmObj->frame = (f32)pAnmObj->startFrame;
        pAnmObj->flags = 0;
        pAnmObj->isEnabled = 1;
        break;
    }

    case 1: {
        if (++mTimer >= 60) {
            mState = 2;
            mTimer = 0;
        }
        break;
    }

    case 2: {
        fn_801D2C80(this);
        break;
    }

    case 3: {
        lbl_804BDC60 = 0;
        break;
    }
    }
}

/**
 * @brief Draws the boot scene's layout
 */
void RPSysBootScene::UserDraw() {
    if (lbl_804BF615 != 1) {
        return;
    }

    if (lbl_804BDC0C != 5) {
        return;
    }

    switch (((UnkProjectLocal*)RPSysProjectLocal::instance())->pack) {
    case RPSysSceneCreator::EPackID_SportsPack:
    case RPSysSceneCreator::EPackID_PartyPack: {
        if (mpLayout != nullptr) {
            mpLayout->draw();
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
 * @brief Prepares the scene for its exit
 */
void RPSysBootScene::Exit() {
    fn_801B0004(0, 0, 0);

    if (((UnkProjectLocal*)mpProjectLocal)->pack !=
        RPSysSceneCreator::EPackID_HealthPack) {
        spInstance__22RPSysCoreControllerMgr->field_0x60 = 0;
    }
}

/**
 * @brief Loads the resources every scene needs, on the DVD thread
 */
void RPSysBootScene::taskAsync() {
    RPSysResourceManager* pResourceMgr = RPSysResourceManager::instance();

    pResourceMgr->LoadStaticArchives();

    RPSysSystem::instance()->createTimeStamp();
    fn_8019A268(lbl_804BF560);
    fn_801A3AD8(RPSysSystemWinMgr::instance());

    RPSysKokeshiManager::instance()->LoadStaticResource();
    RPSysEffectMgr::instance()->LoadResource();

    fn_8018D418(RPSysPauseMgr::instance());

    RPSysHomeMenuMgr::instance()->initHomeButtonInfo();
    RPSysSaveDataMgr::instance()->initBanner();

    pResourceMgr->LoadCacheArchives();
}
