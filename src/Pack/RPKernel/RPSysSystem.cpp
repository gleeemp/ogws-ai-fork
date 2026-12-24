#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPUtility.h>

#include <egg/core.h>
#include <egg/gfxe.h>

#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/VI.h>
#include <revolution/WPAD.h>

extern "C" void fn_801B0004(u8 r, u8 g, u8 b);
extern "C" void fn_801B004C(u16 width, u16 height);
extern "C" void* fn_8019A658(EGG::Heap* pHeap);
extern "C" void fn_801E74B0();
extern "C" void fn_801AFCE8(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF6C0(RPGrpRenderer* pRenderer);

//! Button sequence that opens the exception screen
static const u16 scExceptionPadInfo[] = {
    WPAD_BUTTON_HOME, WPAD_BUTTON_A,     WPAD_BUTTON_B,    WPAD_BUTTON_1,
    WPAD_BUTTON_2,    WPAD_BUTTON_MINUS, WPAD_BUTTON_PLUS, 0};

// Pooled strings of this unit, in retail order: "gameConfig.ini", then
// "timeStamp.txt" at +0xF and "Now Loading" at +0x1D.
extern "C" const char lbl_803820C8[] = "gameConfig.ini\0" "timeStamp.txt\0" "Now Loading\0";








RPSysConfigData RPSysSystem::sConfigData(0);

void RPSysSystem::initialize() {
    void* heap2Start;
    void* end1;
    void* start2;
    void* end2;
    void* alloc1;

    EGG::BaseSystem::configure(&sConfigData);
    DVDInit();

    //! The below is pretty much ripped from EGG::ConfigurationData::initMemory.
    //! The order of some items has changed, which is why it is not just
    //! inlined.

    void* mem1Lo = OSGetMEM1ArenaLo();
    void* mem1Hi = OSGetMEM1ArenaHi();
    void* mem2Lo = OSGetMEM2ArenaLo();
    void* mem2Hi = OSGetMEM2ArenaHi();
    alloc1 = OSInitAlloc(mem1Lo, mem1Hi, 2);
    mem2Lo = OSInitAlloc(mem2Lo, mem2Hi, 2);
    void* start1 =
        reinterpret_cast<void*>((reinterpret_cast<u32>(alloc1) + 31) & ~31);
    end1 = reinterpret_cast<void*>(reinterpret_cast<u32>(mem1Hi) & ~31);
    start2 =
        reinterpret_cast<void*>((reinterpret_cast<u32>(mem2Lo) + 31) & ~31);
    sConfigData.mCodeEnd = start1;
    sConfigData.mCodeStart =
        static_cast<OSBootInfo*>(OSPhysicalToCached(OS_PHYS_BOOT_INFO));
    sConfigData.mMem1Start = start1;
    sConfigData.mMem1End = end1;
    sConfigData.mMem2Start = start2;
    end2 = reinterpret_cast<void*>(reinterpret_cast<u32>(mem2Hi) & ~31);
    sConfigData.mMem2End = end2;
    sConfigData.mMemorySize =
        static_cast<OSBootInfo*>(sConfigData.mCodeStart)->physMemSize;
    OSSetMEM1ArenaLo(end1);
    OSSetMEM1ArenaHi(end1);
    OSSetMEM2ArenaLo(end2);
    OSSetMEM2ArenaHi(end2);
    EGG::Heap::initialize();
    heap2Start = sConfigData.mMem2Start;
    u32 heap2Size =
        static_cast<u8*>(sConfigData.mMem2End) - static_cast<u8*>(heap2Start);
    sConfigData.mRootHeapMem1 = EGG::ExpHeap::create(
        sConfigData.mMem1Start,
        static_cast<u8*>(sConfigData.mMem1End) -
            static_cast<u8*>(sConfigData.mMem1Start),
        0);
    sConfigData.mRootHeapMem2 = EGG::ExpHeap::create(heap2Start, heap2Size, 0);
    sConfigData.mRootHeapDebug = NULL; // unlike initMemory, this is hardcoded
    sConfigData.mSystemHeap =
        EGG::ExpHeap::create(0x600000, sConfigData.getRootHeapMem1(), 0);
    sConfigData.mSystemHeap->becomeCurrentHeap();
    EGG::GraphicsFifo::create(0x80000, NULL);
    setupTVMode();
    setupRenderMode();

    sConfigData.mVideo = new EGG::Video(spRenderModeObj);
    sConfigData.mXfbMgr = new EGG::XfbManager;
    int i = 0;
    do {
        sConfigData.mXfbMgr->attach(new EGG::Xfb(sConfigData.getRootHeapMem2()));
    } while (++i < 2);
    sConfigData.mDisplay = new EGG::AsyncDisplay(1);
    EGG::Thread::initialize();
    sConfigData.mParentThread = new EGG::Thread(OSGetCurrentThread(), 4);
    sConfigData.mPerfView = new EGG::ProcessMeter(true);

    EGG::DvdFile::initialize();
    EGG::Exception::create(64, 32, 4, NULL);
    EGG::Exception::setPadInfo(scExceptionPadInfo);
    sConfigData.getRootHeapMem2()->becomeCurrentHeap();
}

void RPSysSystem::create() {
    //! Requires different code for rev 0. Doesn't match there.
    spInstance = new (sConfigData.mSystemHeap) RPSysSystem;
}

void RPSysSystem::setup() {
    mpResourceHeap = EGG::FrmHeap::create(0x1800000, sConfigData.getRootHeapMem2(), 0);
    mpAssertHeap = EGG::ExpHeap::create(0x100, sConfigData.getRootHeapMem2(), 0);
    mpAssertHeap->disableAllocation();
    mpReserveHeap = EGG::ExpHeap::create(0x80000, sConfigData.getRootHeapMem1(), 0);
    createFromSystemHeap();
    createEffectWork();
    RPSysSaveDataMgr::CreateInstance(sConfigData.getRootHeapMem2());
    RPSysHomeMenuMgr::CreateInstance(sConfigData.getRootHeapMem2());
    RPSysNWC24Manager::initialize();
    fn_801E74B0();
    VISetTrapFilter(TRUE);
    VISetTrapFilter(FALSE);
    sConfigData.mPerfView->setVisible(false);
    RPUtlRandom::initialize();
    fn_801B0004(0xFF, 0xFF, 0xFF);
    EGG::SceneManager::setHeapOptionFlg(1);
    RPSysFontManager::instance()->LoadRomFont();
    u8 soundMode = SCGetSoundMode();
    RPSndAudioMgr::instance()->setOutputMode(soundMode);
    RPSysCoreController::applySetting();
    waitRenderModeChange();
    RPSysSceneCreator::instance()->changeSceneAfterFade(0, false);
    OSSetResetCallback(softResetCallBack);
    OSSetPowerCallback(shutdownSystemCallBack);
}

void RPSysSystem::mainLoop() {
    while (TRUE) {
        sConfigData.mDisplay->beginFrame();
        sConfigData.mPerfView->measureBeginFrame();
        RP_GET_INSTANCE(RPSysDvdStatus)->update();
        fn_801AFCE8(RP_GET_INSTANCE(RPSysSceneMgr)
                        ->getCurrentSceneRP()
                        ->mpRenderer);
        sConfigData.mDisplay->beginRender();
        sConfigData.mPerfView->measureBeginRender();
        RP_GET_INSTANCE(RPSysSceneMgr)->draw();
        sConfigData.mPerfView->draw();
        sConfigData.mPerfView->measureEndRender();
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->beginFrame();
        RP_GET_INSTANCE(RPSysSceneMgr)->calc();
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->endFrame();
        RP_GET_INSTANCE(RPSndAudioMgr)->calc();
        RP_GET_INSTANCE(RPSysDvdStatus)->draw();
        RP_GET_INSTANCE(RPSysHomeMenuMgr)->drawBanIcon();
        fn_801AF6C0(RP_GET_INSTANCE(RPSysSceneMgr)
                        ->getCurrentSceneRP()
                        ->mpRenderer);
        sConfigData.mDisplay->endRender();
        sConfigData.mDisplay->endFrame();
        sConfigData.mPerfView->measureEndFrame();
    }
}

void RPSysSystem::loadFrameWork(bool hide) {
    EGG_GET_INSTANCE(EGG::CoreControllerMgr)->endFrame();
    RP_GET_INSTANCE(RPSysDvdStatus)->draw();
    RP_GET_INSTANCE(RPSysHomeMenuMgr)->drawBanIcon();
    sConfigData.mDisplay->endRender();
    sConfigData.mDisplay->endFrame();
    sConfigData.mDisplay->beginFrame();
    RP_GET_INSTANCE(RPSysDvdStatus)->update();
    sConfigData.mDisplay->beginRender();
    if (hide) {
        RP_GET_INSTANCE(RPSysSceneMgr)->drawMgrFader();
    } else {
        RPGrpRenderer::Begin();
        RPSysTextWriter::instance()->Begin();
        RPSysTextWriter::instance()->SetDrawFlag(0);
        RPSysTextWriter::instance()->SetScale(1.5f, 1.5f);
        RPSysTextWriter::instance()->SetTextColor(nw4r::ut::Color(0xFFFFFFFF));
        RPSysTextWriter::instance()->Printf(10.0f, 410.0f,
                                            lbl_803820C8 + 0x1D);
        RPSysTextWriter::instance()->End();
        RPGrpRenderer::End();
        RP_GET_INSTANCE(RPSysSceneMgr)->drawSceneFader();
    }
    EGG_GET_INSTANCE(EGG::CoreControllerMgr)->beginFrame();
    mLoadCount += mFrameRate;
    if (RP_GET_INSTANCE(RPSysSceneMgr)->isShutDownReserved()) {
        systemShutDown();
    }
}

void RPSysSystem::setupTVMode() {
    int i;

    VIInit();
    for (i = 0; i < 60; i++) {
        if (SCCheckStatus() == SC_STATUS_OK) {
            break;
        }
        VIWaitForRetrace();
    }
    if (SCGetAspectRatio() == SC_ASPECT_WIDE) {
        EGG::Screen::SetTVMode(EGG::Screen::TV_MODE_WIDE);
    } else {
        EGG::Screen::SetTVMode(EGG::Screen::TV_MODE_STD);
    }
}

void RPSysSystem::setupRenderMode() {
    if (VIGetDTVStatus() == 1 && (u8)SCGetProgressiveMode() == 1) {
        sRenderModeFormat = RPSysRenderMode::EFormat_NtscProg;
    } else {
        sRenderModeFormat = RPSysRenderMode::EFormat_Ntsc;
    }

    GXRenderModeObj* pModeObj = RPSysRenderMode::getRenderMode(sRenderModeFormat);
    bool wide = EGG::Screen::GetTVMode() == 1;
    spRenderModeObj = pModeObj;
    RPSysRenderMode::adjust(&pModeObj->viXOrigin, &pModeObj->viWidth,
                            sRenderModeFormat, wide);

    u32 fmt = sRenderModeFormat;

    if (fmt == RPSysRenderMode::EFormat_NtscProg ||
        fmt == RPSysRenderMode::EFormat_PalProg) {
        if ((u32)VIGetScanMode() == 2) {
            sRenderModeWaitStart = 0;
        } else {
            sRenderModeWaitStart =
                (u32)(OSGetTime() / (s64)((*(u32*)0x800000F8 >> 2) / 1000));
        }
    } else if (fmt == RPSysRenderMode::EFormat_Pal60) {
        if ((u32)VIGetTvFormat() == 5) {
            sRenderModeWaitStart = 0;
        } else {
            sRenderModeWaitStart =
                (u32)(OSGetTime() / (s64)((*(u32*)0x800000F8 >> 2) / 1000));
        }
    } else {
        sRenderModeWaitStart = 0;
    }
}

u8 RPSysSystem::getFrameRate() const {
    return mFrameRate;
}

extern "C" f32 fn_801835C0(RPSysSystem* pSystem) {
    (void)pSystem;
    return RPSysSystem::sConfigData.mDisplay->getTimeScale();
}

u16 RPSysSystem::getFBWidth() const {
    return spRenderModeObj->fbWidth;
}

u16 RPSysSystem::getFBHeight() const {
    return spRenderModeObj->efbHeight;
}

void RPSysSystem::setDisplayClearColor(const nw4r::ut::Color& color) {
    sConfigData.mDisplay->setClearColor(color);
}

RPSysSceneCreator::ESceneID RPSysSystem::getBootScene() {
#if defined(PACK_SPORTS)
    return RPSysSceneCreator::ESceneID_RPSportsPackTitleScene;
#elif defined(PACK_PARTY)
    return RPSysSceneCreator::ESceneID_RPPartyPackTitleScene;
#endif
}

void RPSysSystem::destroyHeap(EGG::Heap* pHeap) {
    pHeap->destroy();
}

RPTime32 RPSysSystem::getCalendarTime32() {
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    return time.min | ((time.hour << 6 | time.mday << 11) |
                        (time.year << 20 | time.month << 16));
}

RPTime16 RPSysSystem::getCalendarTime16() {
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    return (time.year - 2000) << 9 | time.month << 5 | time.mday;
}

void RPSysSystem::getCalendarTime(const RPTime32* pTime32, u32& rYear,
                                  u32& rMon, u32& rMDay, u32& rHour,
                                  u32& rMin) {
    if (pTime32 != NULL) {
        rYear = *pTime32 >> 20;
        rMon = ((*pTime32 >> 16) & 0xF) + 1;
        rMDay = (*pTime32 >> 11) & 0x1F;
        rHour = (*pTime32 >> 6) & 0x1F;
        rMin = *pTime32 & 0x3F;
    } else {
        OSCalendarTime time;
        OSTicksToCalendarTime(OSGetTime(), &time);
        rYear = time.year;
        rMon = time.month + 1;
        rMDay = time.mday;
        rHour = time.hour;
        rMin = time.min;
    }
}

void RPSysSystem::getCalendarTime(const RPTime16* pTime16, u32& rYear,
                                  u32& rMon, u32& rMDay) {
    if (pTime16 != NULL) {
        rYear = ((*pTime16 >> 9) & 0x7F) + 2000;
        rMon = ((*pTime16 >> 5) & 0xF) + 1;
        rMDay = *pTime16 & 0x1F;
    } else {
        OSCalendarTime time;
        OSTicksToCalendarTime(OSGetTime(), &time);
        rYear = time.year;
        rMon = time.month + 1;
        rMDay = time.mday;
    }
}

void RPSysSystem::startLoadCount() {
    mLoadCount = 0;
}

bool RPSysSystem::isLoadCountEnd() const {
    return mLoadCount > 300;
}

void RPSysSystem::createTimeStamp() {
    EGG::DvdRipper::loadToMainRAM(lbl_803820C8 + 0xF,
                                  (u8*)mpTimeStampString, NULL,
                                  EGG::DvdRipper::ALLOC_DIR_HEAD, 0, NULL, NULL);
}

void RPSysSystem::systemShutDown() {
    RPSysCoreController::stopMotorAll();
    VISetBlack(TRUE);

    s32 count = 0;
    bool ready;

    do {
        ready = false;
        VIFlush();
        VIWaitForRetrace();

        if (count < 10) {
            if (RP_GET_INSTANCE(RPSysSaveDataMgr)->isNandAccessFinish() &&
                RP_GET_INSTANCE(RPSndAudioMgr)->isShutDownFinish()) {
                ready = true;
            }
        } else if (!mpNandThread->isTaskExist()) {
            ready = true;
        }
    } while (!ready && ++count < 300);

    if (RP_GET_INSTANCE(RPSysSceneMgr)->isShutDownReserved()) {
        RPSysCoreController::shutdownSystem(false);
        OSShutdownSystem();
    } else {
        RPSysCoreController::shutdownSystem(true);
        OSReturnToMenu();
    }
}

/**
 * @brief Turns screen dimming on or off
 *
 * @param dim Whether to dim the screen
 */
void RPSysSystem::setDimming(BOOL dim) {
    VIEnableDimming(dim);
}

/**
 * @brief Gets the thread for asynchronous NAND operations
 */
EGG::TaskThread* RPSysSystem::getNandThread() {
    return mpNandThread;
}

/**
 * @brief Gets the thread for asynchronous disc operations
 */
EGG::TaskThread* RPSysSystem::getDvdThread() {
    return mpDvdThread;
}

/**
 * @brief Gets the thread for asynchronous WiiConnect24 operations
 */
EGG::TaskThread* RPSysSystem::getWc24Thread() {
    return mpWc24Thread;
}

OSMessage RPSysSystem::getNandEndMessage() const {
    return (OSMessage)&mNandEndMessage;
}

OSMessage RPSysSystem::getDvdEndMessage() const {
    return (OSMessage)&mDvdEndMessage;
}

const char* RPSysSystem::getTimeStampString() {
    return mpTimeStampString;
}

RPSysSystem::~RPSysSystem() {}

/**
 * @brief Constructor
 */

RPSysSystem::RPSysSystem() : mEffectWorkSize(0) {
    mpResourceHeap = NULL;
    mpReserveHeap = NULL;
    mpAssertHeap = NULL;
    HEAP_0x14 = NULL;
    mpCurrentHeap = NULL;
    OSInitMutex(&mCurrentHeapMutex);
    mpNandThread = NULL;
    mpDvdThread = NULL;
    mpWc24Thread = NULL;
    mNandEndMessage = FOURCC('n', 'a', 'n', 'd');
    mDvdEndMessage = FOURCC('d', 'i', 's', 'k');  // "disk"
    mWc24EndMessage = FOURCC('w', 'c', '2', '4'); // "wc24"
    mFrameRate = 1;
    sConfigData.mDisplay->setFrameRate(mFrameRate);
    mLoadCount = 0;
    mpTimeStampString = NULL;
    mFrameTime = (f32)mFrameRate / 60.0f;
}

void RPSysSystem::createFromSystemHeap() {
    EGG::Heap* pHeap = sConfigData.mSystemHeap;
    OSLockMutex(&mCurrentHeapMutex);
    mpCurrentHeap = EGG::Heap::getCurrentHeap();
    pHeap->becomeCurrentHeap();
    RPSysGameConfig::CreateInstance(sConfigData.mSystemHeap);
    RPSysHostIOSocketManager::CreateInstance();
    RPSysCoreController::initialize();
    sConfigData.mSceneMgr = RPSysSceneMgr::CreateInstance(sConfigData.mSystemHeap);
    RP_GET_INSTANCE(RPSysSceneMgr)
        ->setCreator(RPSysSceneCreator::CreateInstance(sConfigData.mSystemHeap));
    RPSysProjectLocal::CreateInstance(sConfigData.mSystemHeap);
    setupLocalSettings();
    RPSysDvdStatus::CreateInstance(sConfigData.mSystemHeap);
    fn_801B004C(spRenderModeObj->fbWidth, spRenderModeObj->efbHeight);
    RPSysResourceManager::CreateInstance();
    RPSysFontManager::CreateInstance();
    RPSysTextWriter::CreateInstance();
    RPSysTagProcessor::CreateInstance();
    RPSysWideTextWriter::Initialize();
    RPSysLayout::initialize();
    RPSysPauseMgr::createInstance(sConfigData.mSystemHeap);
    RPSysPlayerMgr::CreateInstance(sConfigData.mSystemHeap);
    RPSysQueuedScene::CreateInstance(sConfigData.mSystemHeap);
    RPSysEffectMgr::CreateInstance(sConfigData.mSystemHeap);
    RPSysKokeshiManager::CreateInstance();
    fn_8019A658(sConfigData.mSystemHeap);
    RPSysSystemWinMgr::CreateInstance(sConfigData.mSystemHeap);
    sConfigData.mAudioMgr = RPSndAudioMgr::CreateInstance(sConfigData.mSystemHeap);
    RPSndSpeakerMgr::CreateInstance(sConfigData.mSystemHeap);
    RPSysCursorDrawMgr::CreateInstance(sConfigData.mSystemHeap);
    mpNandThread = EGG::TaskThread::create(64, 18, 0x4000, NULL);
    mpDvdThread = EGG::TaskThread::create(64, 19, 0x4000, NULL);
    mpWc24Thread = EGG::TaskThread::create(64, 20, 0x4000, NULL);
    OSMessageQueue* pQueue = EGG::TaskThread::createTaskEndMessageQueue(64, NULL);
    mpNandThread->setEndMessageQueue(pQueue);
    mpDvdThread->setEndMessageQueue(pQueue);
    mpWc24Thread->setEndMessageQueue(pQueue);
    mpTimeStampString = static_cast<char*>(EGG::Heap::alloc(128, 32, NULL));
    mpCurrentHeap->becomeCurrentHeap();
    mpCurrentHeap = NULL;
    OSUnlockMutex(&mCurrentHeapMutex);
}

void RPSysSystem::createEffectWork() {
    EGG::Heap* pHeap = sConfigData.getRootHeapMem1();
    OSLockMutex(&mCurrentHeapMutex);
    mpCurrentHeap = EGG::Heap::getCurrentHeap();
    pHeap->becomeCurrentHeap();
    EGG::ExpAudioMgr::ExpAudioMgrArg soundArg;
    soundArg.pHeap = sConfigData.getRootHeapMem1();
    soundArg.soundHeapSize = 0xB00000;
    RPSndAudioMgr::instance()->initialize(&soundArg);
    RPSysEffectMgr::EffectArg effectArg;
    effectArg.pHeap = NULL;
    effectArg.maxEffect = 100;
    effectArg.maxEmitter = 250;
    effectArg.maxParticleManager = 250;
    effectArg.maxParticle = 1500;
    effectArg.pHeap = sConfigData.getRootHeapMem1();
    mEffectWorkSize = RPSysEffectMgr::instance()->createMemoryManager(&effectArg);
    RPSysEffectMgr::instance()->setCreator(
        new (effectArg.pHeap) RPSysEffectCreator(1), 1);
    RPSysEffectMgr::instance()->setCreator(
        new (effectArg.pHeap) RPSysEffectCreator(2), 2);
    mpCurrentHeap->becomeCurrentHeap();
    mpCurrentHeap = NULL;
    OSUnlockMutex(&mCurrentHeapMutex);
}

void RPSysSystem::setupLocalSettings() {
    u8 sysLanguage = SCGetLanguage();

    if (sysLanguage == SC_LANG_EN) {
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLocale(RPSysProjectLocal::EArea_USA);
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLanguage(RPSysProjectLocal::EArea_USA);
    } else if (sysLanguage == SC_LANG_FR) {
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLocale(RPSysProjectLocal::EArea_USA);
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLanguage(RPSysProjectLocal::EArea_France);
    } else if (sysLanguage == SC_LANG_SP) {
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLocale(RPSysProjectLocal::EArea_USA);
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLanguage(RPSysProjectLocal::EArea_Spain);
    }
    //! Requires ifdef for non Americas versions
    else {
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLocale(RPSysProjectLocal::EArea_USA);
        RP_GET_INSTANCE(RPSysProjectLocal)
            ->setLanguage(RPSysProjectLocal::EArea_USA);
    }
}

void RPSysSystem::waitRenderModeChange() {
    if (sRenderModeWaitStart != 0) {
        VISetBlack(TRUE);

        u32 waitEnd = sRenderModeWaitStart + 1600;

        for (int i = 0; i < 100; i++) {
            u32 ms = (u32)(OSGetTime() /
                           (s64)((*(u32*)0x800000F8 >> 2) / 1000));

            if (ms > waitEnd) {
                break;
            }
            VIFlush();
            VIWaitForRetrace();
        }
    }
}

void RPSysSystem::setCallBack() {
    OSSetResetCallback(softResetCallBack);
    OSSetPowerCallback(shutdownSystemCallBack);
}

/**
 * @brief Controls whether the game restarts or returns to the Wii Menu upon a
 * soft reset.
 */
void RPSysSystem::softResetCallBack() {
    if (RP_GET_INSTANCE(RPSysDvdStatus)->isErrorOccured()) {
        RP_GET_INSTANCE(RPSysSceneMgr)->returnToMenu(FALSE);

    } else {
        VIEnableDimming(FALSE);

        if (RP_GET_INSTANCE(RPSysSceneMgr)->isNormalState() &&
            !RP_GET_INSTANCE(RPSysHomeMenuMgr)->softReset()) {

            RP_GET_INSTANCE(RPSysSceneMgr)->softReset(FALSE);
        }
    }
}

void RPSysSystem::shutdownSystemCallBack() {
    RP_GET_INSTANCE(RPSysSceneMgr)->shutdownSystem(FALSE);
}

RPSysSystem* RPSysSystem::spInstance;
GXRenderModeObj* RPSysSystem::spRenderModeObj;
RPSysRenderMode::EFormat RPSysSystem::sRenderModeFormat;
u32 RPSysSystem::sRenderModeWaitStart;
