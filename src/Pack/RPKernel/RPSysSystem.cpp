#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <egg/core.h>
#include <egg/gfxe.h>

#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/VI.h>

void RPSysSystem::initialize() {
    EGG::BaseSystem::configure((EGG::ConfigurationData*)&sConfigData);
    DVDInit();

    //! The below is pretty much ripped from EGG::ConfigurationData::initMemory.
    //! The order of some items has changed, which is why it is not just
    //! inlined.

    void* pMem1Lo = OSGetMEM1ArenaLo();
    void* pMem1Hi = OSGetMEM1ArenaHi();
    void* pMem2Lo = OSGetMEM2ArenaLo();
    void* pMem2Hi = OSGetMEM2ArenaHi();

    void* pMem1Arena = OSInitAlloc(pMem1Lo, pMem1Hi, 2);
    void* pMem2Arena = OSInitAlloc(pMem2Lo, pMem2Hi, 2);

    sConfigData.mCodeEnd = ROUND_UP_PTR(pMem1Arena, 32);
    sConfigData.mCodeStart =
        static_cast<OSBootInfo*>(OSPhysicalToCached(OS_PHYS_BOOT_INFO));
    sConfigData.mMem1Start = ROUND_UP_PTR(pMem1Arena, 32);
    sConfigData.mMem1End = ROUND_DOWN_PTR(pMem1Hi, 32);
    sConfigData.mMem2Start = ROUND_UP_PTR(pMem2Arena, 32);
    sConfigData.mMem2End = ROUND_DOWN_PTR(pMem2Hi, 32);
    sConfigData.mMemSize = sConfigData.mCodeStart->physMemSize;

    OSSetMEM1ArenaLo(pMem1Arena);
    OSSetMEM1ArenaHi(pMem1Arena);
    OSSetMEM2ArenaLo(pMem2Arena);
    OSSetMEM2ArenaHi(pMem2Arena);

    EGG::Heap::initialize();
    u32 heapSizeMem1 = nw4r::ut::GetOffsetFromPtr(sConfigData.mMem1Start,
                                                  sConfigData.mMem1End);
    sConfigData.mRootHeapMem1 = EGG::ExpHeap::create(pMem1Lo, heapSizeMem1);
    u32 heapSizeMem2 = nw4r::ut::GetOffsetFromPtr(sConfigData.mMem2Start,
                                                  sConfigData.mMem2End);
    sConfigData.mRootHeapMem2 = EGG::ExpHeap::create(pMem2Lo, heapSizeMem2);
    sConfigData.mRootHeapDebug = NULL; // unlike initMemory, this is hardcoded
    sConfigData.mSystemHeap = EGG::ExpHeap::create(
        sConfigData.mSystemHeapSize, sConfigData.mRootHeapMem1, 0);
    sConfigData.mSystemHeap->becomeCurrentHeap();
    EGG::GraphicsFifo::create(0x80000u, NULL);
    setupTVMode();
    setupRenderMode();

    EGG::DvdFile::initialize();
    EGG::Exception::create(64, 32, 4, 0);
    // EGG::Exception::setPadInfo(pointer); pointer needs to be defined
    sConfigData.mRootHeapMem2->becomeCurrentHeap();
}

void RPSysSystem::create() {
    //! Requires different code for rev 0. Doesn't match there.
    spInstance = new (sConfigData.GetSystemHeap()) RPSysSystem;
}

extern "C" void fn_801AFCE8(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF6C0(RPGrpRenderer* pRenderer);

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

RPSysSceneCreator::ESceneID RPSysSystem::getBootScene() {
#if defined(PACK_SPORTS)
    return RPSysSceneCreator::ESceneID_RPSportsPackTitleScene;
#elif defined(PACK_PARTY)
    return RPSysSceneCreator::ESceneID_RPPartyPackTitleScene;
#endif
}

void RPSysSystem::startLoadCount() {
    mLoadCount = 0;
}

const char* RPSysSystem::getTimeStampString() {
    return mpTimeStampString;
}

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
    sConfigData.GetDisplay()->setFrameRate(mFrameRate);
    mLoadCount = 0;
    mpTimeStampString = NULL;
    mFrameTime = (f32)mFrameRate / 60.0f;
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
 * @brief Gets the thread for asynchronous WiiConnect24 operations
 */
EGG::TaskThread* RPSysSystem::getWc24Thread() {
    return mpWc24Thread;
}

/**
 * @brief Gets the thread for asynchronous disc operations
 */
EGG::TaskThread* RPSysSystem::getDvdThread() {
    return mpDvdThread;
}

OSMessage RPSysSystem::getNandEndMessage() const {
    return (OSMessage)&mNandEndMessage;
}

OSMessage RPSysSystem::getDvdEndMessage() const {
    return (OSMessage)&mDvdEndMessage;
}

u16 RPSysSystem::getFBWidth() const {
    return spRenderModeObj->fbWidth;
}

u16 RPSysSystem::getFBHeight() const {
    return spRenderModeObj->efbHeight;
}

u8 RPSysSystem::getFrameRate() const {
    return mFrameRate;
}

void RPSysSystem::destroyHeap(EGG::Heap* pHeap) {
    pHeap->destroy();
}

EGG::Video* RPSysConfigData::GetVideo() {
    return mVideo;
}

EGG::Heap* RPSysConfigData::GetSystemHeap() {
    return mSystemHeap;
}

EGG::Display* RPSysConfigData::GetDisplay() {
    return mDisplay;
}

EGG::XfbManager* RPSysConfigData::GetXfbMgr() {
    return mXfbMgr;
}

EGG::PerformanceView* RPSysConfigData::GetPerfView() {
    return mPerfView;
}

EGG::SceneManager* RPSysConfigData::GetSceneMgr() {
    return mSceneMgr;
}

EGG::IAudioMgr* RPSysConfigData::GetAudioMgr() {
    return mAudioMgr;
}

bool RPSysSystem::isLoadCountEnd() const {
    return mLoadCount > 300;
}

void RPSysSystem::createTimeStamp() {
    EGG::DvdRipper::loadToMainRAM("timeStamp.txt", (u8*)mpTimeStampString,
                                  NULL, EGG::DvdRipper::ALLOC_DIR_HEAD);
}

void RPSysSystem::setDisplayClearColor(const nw4r::ut::Color& color) {
    sConfigData.GetDisplay()->setClearColor(color);
}

void RPSysSystem::setCallBack() {
    OSSetResetCallback(softResetCallBack);
    OSSetPowerCallback(shutdownSystemCallBack);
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

RPSysSystem::~RPSysSystem() {}

RPTime16 RPSysSystem::getCalendarTime16() {
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    return (time.year - 2000) << 9 | time.month << 5 | time.mday;
}

RPTime32 RPSysSystem::getCalendarTime32() {
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    return time.min | ((time.hour << 6 | time.mday << 11) |
                        (time.year << 20 | time.month << 16));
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

extern "C" u8 sConfigData__11RPSysSystem[];
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern "C" u8 __vt__Q23EGG17ConfigurationData[];
extern "C" u8 lbl_803B9584[];

extern "C" f32 fn_801835C0(RPSysSystem* pSystem) {
    (void)pSystem;
    u8* pDisplay = *(u8**)(sConfigData__11RPSysSystem + 0x40);
    return *(f32*)(pDisplay + 0x64);
}

extern "C" void fn_80183E80() {
    *(void**)sConfigData__11RPSysSystem = __vt__Q23EGG17ConfigurationData;
    *(u32*)(sConfigData__11RPSysSystem + 0x34) = 0;
    *(void**)sConfigData__11RPSysSystem = lbl_803B9584;
}

extern "C" u32 sRenderModeFormat__11RPSysSystem;

extern "C" void fn_80182C5C(void) {
    if (sRenderModeFormat__11RPSysSystem != 0) {
        VISetBlack(TRUE);

        u32 waitEnd = sRenderModeFormat__11RPSysSystem + 1600;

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

extern "C" u32 lbl_804BF4C0;
extern "C" u8* lbl_804BF4BC;
extern "C" u8* const spRenderModeTable__15RPSysRenderMode[];
extern "C" u32 sTVMode__Q23EGG6Screen;
extern "C" void adjust__15RPSysRenderModeFPUsPUsQ215RPSysRenderMode7EFormatb(
    u16* pOriginX, u16* pWidth, RPSysRenderMode::EFormat format, bool wide);

extern "C" void setupRenderMode__11RPSysSystemFv(void) {
    if (VIGetDTVStatus() == 1 && (u8)SCGetProgressiveMode() == 1) {
        lbl_804BF4C0 = RPSysRenderMode::EFormat_NtscProg;
    } else {
        lbl_804BF4C0 = RPSysRenderMode::EFormat_Ntsc;
    }

    GXRenderModeObj* pModeObj = (GXRenderModeObj*)spRenderModeTable__15RPSysRenderMode
        [lbl_804BF4C0];
    bool wide = sTVMode__Q23EGG6Screen == 1;
    lbl_804BF4BC = (u8*)pModeObj;
    adjust__15RPSysRenderModeFPUsPUsQ215RPSysRenderMode7EFormatb(
        &pModeObj->viXOrigin, &pModeObj->viWidth,
        (RPSysRenderMode::EFormat)lbl_804BF4C0, wide);

    u32 fmt = lbl_804BF4C0;

    if (fmt == RPSysRenderMode::EFormat_NtscProg ||
        fmt == RPSysRenderMode::EFormat_PalProg) {
        if ((u32)VIGetScanMode() == 2) {
            sRenderModeFormat__11RPSysSystem = 0;
        } else {
            sRenderModeFormat__11RPSysSystem =
                (u32)(OSGetTime() / (s64)((*(u32*)0x800000F8 >> 2) / 1000));
        }
    } else if (fmt == RPSysRenderMode::EFormat_Pal60) {
        if ((u32)VIGetTvFormat() == 5) {
            sRenderModeFormat__11RPSysSystem = 0;
        } else {
            sRenderModeFormat__11RPSysSystem =
                (u32)(OSGetTime() / (s64)((*(u32*)0x800000F8 >> 2) / 1000));
        }
    } else {
        sRenderModeFormat__11RPSysSystem = 0;
    }
}
