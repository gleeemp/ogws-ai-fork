#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>
#include <Pack/RPSystem.h>

extern "C" void fn_801A1DAC(RPSysPauseMenu* pMenu);
extern "C" u8 fn_801A16BC(RPSysPauseMenu* pMenu);

extern RPSportsBaseScene* lbl_804BF730;

//! 0.0f of the input history: loaded from memory, so defined after the code
extern const f32 lbl_804C1570;

//! Unidentified global used to select the scene to return to
struct UnkPauseGlobal {
    u8 pad_00[0x8]; // at 0x00
    s32 unk08;      // at 0x08
};

extern UnkPauseGlobal* lbl_804BF708;

RPSysPauseMgr* RPSysPauseMgr::spInstance = NULL;

extern "C" void fn_8018CCD4(RPSysPauseMgr* pMgr);

/**
 * @brief Creates the pause manager singleton
 *
 * @param pHeap Heap to allocate from
 */
RPSysPauseMgr* RPSysPauseMgr::createInstance(EGG::Heap* pHeap) {
    if (spInstance == NULL) {
        spInstance = new (pHeap) RPSysPauseMgr(pHeap);
        return spInstance;
    }
    return NULL;
}

extern "C" void fn_8018D418(RPSysPauseMgr* pMgr) {
    fn_801A1DAC(pMgr->getPauseMenu());
}

/**
 * @brief Initializes the pause manager
 */
void RPSysPauseMgr::init() {
    mPause = FALSE;
    mUNK_0x0C = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 30; j++) {
            mFloats_0x10[i][j] = lbl_804C1570;
        }
    }
}

/**
 * @brief Constructor
 *
 * @param pHeap Heap to allocate from
 */
inline RPSysPauseMgr::RPSysPauseMgr(EGG::Heap* pHeap) : mpParentHeap(pHeap) {
    mPause = FALSE;
    mPauseMenu = new RPSysPauseMenu();

    init();
}

/**
 * @brief Updates the pause manager state
 */
void RPSysPauseMgr::calc() {
    for (int i = 0; i < RP_GET_INSTANCE(RPSysPlayerMgr)->getRemoteNum(); i++) {
        mFloats_0x10[i][mUNK_0x0C] = EGG_GET_INSTANCE(EGG::CoreControllerMgr)
                                         ->getNthController(i)
                                         ->getCoreStatus()
                                         ->acc_speed;
    }

    mUNK_0x0C++;
    if (mUNK_0x0C >= 30) {
        mUNK_0x0C = 0;
    }

    if (isPause()) {
        if (!RP_GET_INSTANCE(RPSysSceneMgr)
                 ->getCurrentSceneRP()
                 ->isSceneChangeEnable()) {
            return;
        }

        switch (fn_801A16BC(mPauseMenu)) {
        case 0:
            RP_GET_INSTANCE(RPSysSceneMgr)
                ->getCurrentSceneRP()
                ->pauseCallBack(false);
            RP_GET_INSTANCE(RPSndAudioMgr)->exitPause();
            mPause &= ~1;
            break;

        case 1:
            RP_GET_INSTANCE(RPSysSceneMgr)
                ->getCurrentSceneRP()
                ->pauseCallBack(false);
            RP_GET_INSTANCE(RPSndAudioMgr)->exitPause();

            s32 mode = lbl_804BF708->unk08;
            s32 sceneID = RP_GET_INSTANCE(RPSysSceneMgr)->getCurrentSceneID();

            if (mode == 2 && sceneID == 5) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(14, false);

            } else {
                RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
            }
            break;

        case 2:
            RP_GET_INSTANCE(RPSysSceneMgr)
                ->getCurrentSceneRP()
                ->pauseCallBack(false);
            RP_GET_INSTANCE(RPSndAudioMgr)->exitPause();

            if (lbl_804BF708->unk08 == 0) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(10, false);

            } else {
                RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
            }
            break;
        }

    } else {
        fn_8018CCD4(this);
    }
}

void RPSysPauseMgr::draw() {
    if (isPause()) {
        mPauseMenu->draw();
    }
}

BOOL fn_8018CF28(RPSysPauseMgr* pMgr, int idx) {
    for (int i = 0; i < 30; i++) {
        if (pMgr->mFloats_0x10[idx][i] > 0.2f) {
            return FALSE;
        }
    }
    return TRUE;
}

/**
 * @brief Enters the pause menu when a player presses the Plus button
 *
 * @param pMgr Pause manager
 */
extern "C" void fn_8018CCD4(RPSysPauseMgr* pMgr) {
    if (!RP_GET_INSTANCE(RPSysSceneMgr)
             ->getCurrentSceneRP()
             ->isSceneChangeEnable()) {
        return;
    }

    s32 player = -1;
    s32 channel = -1;
    s32 i;
    s32 chan;

    for (i = 0; i < RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayerNum();
         i++) {
        chan = RP_GET_INSTANCE(RPSysPlayerMgr)->getChannel(i);
        if (RP_GET_CORE_CTRL(chan)->isCoreBaseDevice() &&
            (RP_GET_CORE_CTRL(chan)->getCoreStatus()->getTrigger() &
             EGG::cCORE_BUTTON_PLUS) != 0) {
            player = i;
            channel = chan;
            break;
        }
    }

    if (player < 0) {
        return;
    }
    if (channel < 0) {
        return;
    }

    if (RPSysSceneCreator::instance()->getExitType(
            RP_GET_INSTANCE(RPSysSceneMgr)->getCurrentSceneID()) !=
        RPSysSceneCreator::EExitType_Standard) {
        return;
    }

    BOOL canPause;
    if (lbl_804BF730 != NULL && lbl_804BF730->unk58 == 0) {
        canPause = FALSE;
    } else {
        canPause = fn_8018CF28(pMgr, channel);
    }

    if (canPause) {
        RP_GET_INSTANCE(RPSysSceneMgr)
            ->getCurrentSceneRP()
            ->pauseCallBack(true);
        RPSysCoreController::stopMotorAll();
        RP_GET_INSTANCE(RPSndAudioMgr)->enterPause();
        pMgr->mPause |= 1;
        fn_801A1A5C(pMgr->mPauseMenu);
        pMgr->mPauseMenu->mUNK_0x80 = player;
        RP_GET_INSTANCE(RPSndAudioMgr)->startPauseSe(
            "RP_COM_GAME_SE_PAUSE_01_CTSP", "RP_COM_GAME_SE_PAUSE_01_TVSP", true, player);
    }
}

/**
 * @brief Destructor
 */
RPSysPauseMgr::~RPSysPauseMgr() {
    delete mPauseMenu;
}

const f32 lbl_804C1570 = 0.0f;
