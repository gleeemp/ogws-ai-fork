#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>
#include <Pack/RPSystem.h>

extern "C" void fn_801A1DAC(RPSysPauseMenu* pMenu);
extern "C" void fn_8018CCD4(RPSysPauseMgr* pMgr);
extern "C" u8 fn_801A16BC(RPSysPauseMenu* pMenu);

//! Unidentified global used to select the scene to return to
struct UnkPauseGlobal {
    u8 pad_00[0x8]; // at 0x00
    s32 unk08;      // at 0x08
};

extern UnkPauseGlobal* lbl_804BF708;

RP_SINGLETON_IMPL_EX(RPSysPauseMgr);

void RPSysPauseMgr::draw() {
    if (isPause()) {
        mPauseMenu->draw();
    }
}

extern "C" void fn_8018D418(RPSysPauseMgr* pMgr) {
    fn_801A1DAC(pMgr->getPauseMenu());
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

/**
 * @brief Initializes the pause manager
 */
void RPSysPauseMgr::init() {
    mPause = FALSE;
    mUNK_0x0C = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 30; j++) {
            mFloats_0x10[i][j] = 0.0f;
        }
    }
}

/**
 * @brief Constructor
 *
 * @param pHeap Heap to allocate from
 */
RPSysPauseMgr::RPSysPauseMgr(EGG::Heap* pHeap) : mpParentHeap(pHeap) {
    mPause = FALSE;
    mPauseMenu = new RPSysPauseMenu();

    init();
}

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

/**
 * @brief Destructor
 */
RPSysPauseMgr::~RPSysPauseMgr() {
    //TODO(texline): delete mPauseMenu (it does not have a singleton)
}

extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801A0BE0(void* pObj, int flag);
extern "C" u32 lbl_803B9978[];

extern "C" void* fn_8018CC6C(void* pThis, int freeFlag) {
    if (pThis != NULL) {
        *(u32**)pThis = lbl_803B9978;
        fn_801A0BE0(*(void**)((u8*)pThis + 0x1F0), 1);
        if (freeFlag > 0) {
            __dl__FPv(pThis);
        }
    }
    return pThis;
}
