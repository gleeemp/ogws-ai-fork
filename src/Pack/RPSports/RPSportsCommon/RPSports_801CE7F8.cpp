#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

// Declarations of functions defined in other units
extern "C" void __ct__17RPSysNWC24ManagerFPQ23EGG4Heap(RPSysNWC24Manager* pMgr,
                                                       EGG::Heap* pHeap);
extern "C" void __dt__17RPSysNWC24ManagerFv(RPSysNWC24Manager* pMgr,
                                            int freeFlag);
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801CEAF4(RPSysNWC24Manager* pMgr, const wchar_t* pAltName,
                            const wchar_t* pMsg, RPTime16 date,
                            const RPSysAvatar* pAvatar, s32 game, int argc,
                            va_list argv);

// Declarations of data defined in this unit
extern u8 lbl_804BF615;
extern u32 lbl_804BDC0C;
extern u16 lbl_804C1CD0[4];
extern void* lbl_803C1CA0[];

/**
 * @brief Animation controller, as seen by this unit
 */
struct RPSysFrameCtrlView {
    u8 mPlayMode;    // offset 0x0, size 0x1
    u8 mFlags;       // offset 0x1, size 0x1
    s16 mIsEnabled;  // offset 0x2, size 0x2
    s16 mStartFrame; // offset 0x4, size 0x2
    s16 mEndFrame;   // offset 0x6, size 0x2
    s16 mLoopFrame;  // offset 0x8, size 0x2
    f32 mUpdateRate; // offset 0xC, size 0x4
    f32 mFrame;      // offset 0x10, size 0x4
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSysLytAnmObjView {
    u8 pad_00[0x4];            // offset 0x0, size 0x4
    RPSysFrameCtrlView mCtrl;  // offset 0x4, size 0x14
};

/**
 * @brief Player object, as seen by this unit
 */
struct RPSysPlayerView {
    u8 pad_00[0x10];                    // offset 0x0, size 0x10
    RPSportsPlayerData* pSportsPlayerData; // offset 0x10, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801CE7F8 {
    u8 pad_00[0x4];              // offset 0x0, size 0x4
    u8 field_0x04;               // offset 0x4, size 0x1
    u8 pad_05[0x7];              // offset 0x5, size 0x7
    RPSysLayout* pLayout;        // offset 0xC, size 0x4
    RPSysLytAnmObj* pAnmObjIn;   // offset 0x10, size 0x4
    RPSysLytAnmObj* pAnmObjOut;  // offset 0x14, size 0x4
    RPSysLytTextBox* pTextBox0;  // offset 0x18, size 0x4
    RPSysLytTextBox* pTextBox1;  // offset 0x1C, size 0x4
    s32 field_0x20;              // offset 0x20, size 0x4
};

/**
 * @brief Object operated on by the WiiConnect24 derived class of this unit
 */
struct Unk801CECD4 {
    u8 pad_00[0x8]; // offset 0x0, size 0x8
    void** pVtbl;   // offset 0x8, size 0x4
};

/**
 * @brief Gets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801CE7F8(Unk801CE7F8* pObj) {
    return pObj->field_0x20 == 0;
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CE808(Unk801CE7F8* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Plays the requested animation of the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CE810(Unk801CE7F8* pObj) {
    if (pObj->field_0x20 == 0 || pObj->field_0x20 == 3) {
        if (pObj->field_0x04 != 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObjIn);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObjIn;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x20 = 1;
        }
    }

    if ((u32)(pObj->field_0x20 - 1) <= 1) {
        if (pObj->field_0x04 == 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObjOut);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObjOut;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x20 = 3;
        }
    }

    if (pObj->field_0x20 == 1) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObjIn;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x20 = 2;
        }
    }

    if (pObj->field_0x20 == 3) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObjOut;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x20 = 0;
        }
    }

    pObj->pLayout->calc();
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CE968(Unk801CE7F8* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x20 = 0;
}

/**
 * @brief Creates the layout of this object
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder for the text boxes
 */
extern "C" void fn_801CE9A8(Unk801CE7F8* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "challenge_00.brlyt");
    pObj->pAnmObjIn = pObj->pLayout->createAnmObj(
        NULL, pAccessor, "challenge_00_in_00.brlan");
    pObj->pAnmObjOut = pObj->pLayout->createAnmObj(
        NULL, pAccessor, "challenge_00_out_00.brlan");
    pObj->pTextBox0 = pObj->pLayout->findTextBox("T_challenge_00");
    pObj->pTextBox1 = pObj->pLayout->findTextBox("T_challenge_01");

    pObj->pTextBox0->setMessage(pMessage, 0x6608, 0, 0);
    pObj->pTextBox1->setMessage(pMessage, 0x6608, 0, 0);
}

/**
 * @brief Gets the flag of this unit's global
 */
extern "C" u8 fn_801CEA8C() {
    return lbl_804BF615;
}

/**
 * @brief Gets the word of this unit's global
 */
extern "C" u32 fn_801CEA94() {
    return lbl_804BDC0C;
}

/**
 * @brief Marks the player data at the specified index as played
 * @details The first parameter is not read by this function
 *
 * @param playerNo Player index
 */
extern "C" void fn_801CEA9C(Unk801CE7F8*, s32 playerNo) {
    ((const RPSysPlayerView&)RPSysPlayerMgr::instance()->getPlayer(playerNo))
        .pSportsPlayerData->setFirstPlay();
}

/**
 * @brief Tests whether the player data at the specified index was played
 * @details The first parameter is not read by this function
 *
 * @param playerNo Player index
 */
extern "C" bool fn_801CEAC8(Unk801CE7F8*, s32 playerNo) {
    return ((const RPSysPlayerView&)RPSysPlayerMgr::instance()
                ->getPlayer(playerNo))
        .pSportsPlayerData->isFirstPlay();
}

/**
 * @brief Commits a training result mail and updates the fitness test data
 *
 * @param pMgr WiiConnect24 manager
 * @param pAltName Mail letter alt name
 * @param pMsg Mail letter message
 * @param date Mail letter send date
 * @param pAvatar Mii avatar to include
 * @param game Training game ID
 * @param argc Number of message format arguments
 * @param argv Message format arguments
 */
extern "C" void fn_801CEAF4(RPSysNWC24Manager* pMgr, const wchar_t* pAltName,
                            const wchar_t* pMsg, RPTime16 date,
                            const RPSysAvatar* pAvatar, s32 game, int argc,
                            va_list argv) {
    RPSysSaveDataMgr* pSaveDataMgr = RPSysSaveDataMgr::instance();
    RPSportsSystemData data = pSaveDataMgr->getSportsSystemData();

    u8 count;
    if (date == data.getPhysicalEndLastDate()) {
        count = data.getPhysicalEndCount();
    } else {
        count = 0;
    }

    bool success = false;
    if (lbl_804C1CD0[game] > count || game == 2) {
        success = pMgr->commitMail(pAltName, pMsg, date, pAvatar, argc, argv);
    }

    if (count < 0xFF && success) {
        data.setPhysicalEndLastDate(date);
        data.setPhysicalEndCount(count + 1);

        pSaveDataMgr->setSportsSystemData(data);
    }
}

/**
 * @brief Commits a training result mail, variadic
 *
 * @param pMgr WiiConnect24 manager
 * @param pAltName Mail letter alt name
 * @param pMsg Mail letter message
 * @param date Mail letter send date
 * @param pAvatar Mii avatar to include
 * @param game Training game ID
 * @param argc Number of message format arguments
 * @param ... Message format arguments
 */
extern "C" void fn_801CEBF0(RPSysNWC24Manager* pMgr, const wchar_t* pAltName,
                            const wchar_t* pMsg, RPTime16 date,
                            const RPSysAvatar* pAvatar, s32 game, int argc,
                            ...) {
    std::va_list list;
    va_start(list, argc);

    fn_801CEAF4(pMgr, pAltName, pMsg, date, pAvatar, game, argc, list);

    va_end(list);
}

/**
 * @brief Destructor of the WiiConnect24 derived class of this unit
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801CEC7C(Unk801CECD4* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__17RPSysNWC24ManagerFv((RPSysNWC24Manager*)pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor of the WiiConnect24 derived class of this unit
 *
 * @param pObj Unknown object
 * @param pHeap Heap to use for allocations
 */
extern "C" Unk801CECD4* fn_801CECD4(Unk801CECD4* pObj, EGG::Heap* pHeap) {
    __ct__17RPSysNWC24ManagerFPQ23EGG4Heap((RPSysNWC24Manager*)pObj, pHeap);

    pObj->pVtbl = lbl_803C1CA0;

    return pObj;
}
