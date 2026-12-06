#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

// Declarations of data defined in this unit
extern "C" void* lbl_804BF730;

// Layout resource strings, in the retail object's order
extern "C" const char lbl_80388500[];
extern "C" const char lbl_8038850A[];
extern "C" const char lbl_80388514[];
extern "C" const char lbl_8038851E[];
extern "C" const char lbl_803885B8[];

extern "C" const char* const lbl_803884F0[4] = {
    lbl_80388500, lbl_8038850A, lbl_80388514, lbl_8038851E};

extern "C" const char lbl_80388500[] = "T_game_00";
extern "C" const char lbl_8038850A[] = "T_game_01";
extern "C" const char lbl_80388514[] = "T_game_02";
extern "C" const char lbl_8038851E[] =
    "T_game_03\0"
    "SE_TR_Common_Sports_Game_End\0"
    "SE_TR_Common_Sports_Game_Start\0"
    "spGameStart.arc\0"
    "spGameStart_00.brlyt\0"
    "spGameStart_00_inoutText_00.brlan\0"
    "N_tex_00\0\0\0\0";
extern "C" const char lbl_803885B8[] = "cpuData.bin";

// Declarations of functions defined in other units
extern "C" bool fn_801F6EBC(void* pObj);
extern "C" bool fn_801F6EC4(void* pObj);
extern "C" void fn_801F6ECC(void* pObj);
extern "C" void fn_801F6ED4(void* pObj, u32 value);
extern "C" void* fn_801F6F1C(void* pObj, s32 idx);
extern "C" void fn_801F7D58(void* pThis, void* pEntry);
extern "C" void* __nwa__(u32 size);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);

/**
 * @brief Entry of the array held by the database object of this unit
 */
struct Unk801F8750Entry {
    u8* mpData; // at 0x0
    u32 mIndex; // at 0x4
};

/**
 * @brief Database object of this unit
 */
struct Unk801F8750DB {
    u8* mpFile;                      // at 0x0
    Unk801F8750Entry* mpEntries;      // at 0x4
    RPSysMiddleDB* mpMiddleDB;        // at 0x8
};

/**
 * @brief Layout object of this unit
 */
struct Unk801F8750Lyt {
    RPSysMessage* mpMessage;          // at 0x0
    RPSysLayout* mpLayout;            // at 0x4
    RPSysLytAnmObj* mpAnmObj;         // at 0x8
    nw4r::lyt::Pane* mpPane;          // at 0xC
    RPSysLytTextBox* mpTextBox[4];    // at 0x10
    u32 mUnk20;                      // at 0x20
    s32 mUnk24;                      // at 0x24
    u32 mUnk28;                      // at 0x28
};

/**
 * @brief Does nothing
 */
extern "C" void fn_801F8D6C() {}

/**
 * @brief Gets the layout object's field at 0x4
 */
extern "C" u32 fn_801F8DEC(Unk801F8750DB* pObj) {
    return (u32)pObj->mpEntries;
}

/**
 * @brief Gets the number of entries in the array
 */
extern "C" u32 fn_801F8E04() {
    return 0x3C;
}

/**
 * @brief Sets the middle database of the object
 */
extern "C" void fn_801F90D0(Unk801F8750DB* pObj, RPSysMiddleDB* pDB) {
    pObj->mpMiddleDB = pDB;
}

/**
 * @brief Tests whether the save data manager finished its async work
 */
extern "C" bool fn_801F9090(Unk801F8750DB* pObj) {
    return fn_801F6EBC(pObj->mpEntries);
}

/**
 * @brief Sets a value in every player data entry
 */
extern "C" void fn_801F90D8(Unk801F8750DB* pObj, u32 value) {
    fn_801F6ED4(pObj->mpEntries, value);
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8D84(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE {
    return *(u32*)(pEntry->mpData + 0x10);
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8D90(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE {
    return *(u32*)(pEntry->mpData + 0x8);
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8D9C(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE {
    return *(u32*)(pEntry->mpData + 0x24);
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8DA8(Unk801F8750Entry* pEntry) {
    return *(u32*)(pEntry->mpData + 0xC);
}

/**
 * @brief Gets half of a field of the data pointed to by an entry
 */
extern "C" s32 fn_801F8DB4(Unk801F8750Entry* pEntry) {
    return *(s32*)(pEntry->mpData + 0x4) >> 1;
}

/**
 * @brief Gets the low bit of a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8DC4(Unk801F8750Entry* pEntry) {
    return *(u32*)(pEntry->mpData + 0x4) & 1;
}

/**
 * @brief Gets a field of the object pointed to by an entry
 */
extern "C" u32 fn_801F8DD4(Unk801F8750Entry* pEntry) {
    return *(u32*)pEntry->mpData;
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8DE0(Unk801F8750Entry* pEntry) {
    return *(u32*)(pEntry->mpData + 0x20);
}

/**
 * @brief Constructs an entry
 */
extern "C" void fn_801F8DF4(Unk801F8750Entry* pEntry) {
    pEntry->mpData = NULL;
    pEntry->mIndex = 0;
}

/**
 * @brief Gets the address of an entry
 */
extern "C" Unk801F8750Entry* fn_801F8F5C(Unk801F8750DB* pObj, s32 idx) {
    return &pObj->mpEntries[idx];
}

/**
 * @brief Gets a message text
 */
extern "C" const wchar_t* fn_801F8D70(Unk801F8750Lyt* pObj) {
    RPSysMessage* pMsg = *(RPSysMessage**)((u8*)lbl_804BF730 + 0x60);
    return pMsg->GetMsg(0x4A38, *(u32*)((u8*)pObj + 4));
}

/**
 * @brief Draws the layout if it is active
 */
extern "C" void fn_801F8B1C(Unk801F8750Lyt* pObj) {
    if (pObj->mUnk20 != 0) {
        pObj->mpLayout->draw();
    }
}

/**
 * @brief Saves the player data
 */
extern "C" void fn_801F9098(Unk801F8750DB* pObj) {
    fn_801F6ECC(pObj->mpEntries);
    fn_801F6EC4(pObj->mpEntries);
}

/**
 * @brief Resets the layout state
 */
extern "C" void fn_801F8C2C(Unk801F8750Lyt* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mUnk20 = 0;
    pObj->mUnk24 = 0;
}

/**
 * @brief Finds the entry whose data field 0x10 has the specified value
 *
 * @param pObj Database object
 * @param value Value to find
 */
extern "C" Unk801F8750Entry* fn_801F8E0C(Unk801F8750DB* pObj, s32 value) {
    Unk801F8750Entry* pEntry = &pObj->mpEntries[0x3B];

    do {
        if ((s32)fn_801F8D84(pEntry) == value) {
            return pEntry;
        }

        pEntry--;
    } while (pEntry >= pObj->mpEntries);

    return NULL;
}

/**
 * @brief Finds the entry whose data field 0x8 has the specified value
 *
 * @param pObj Database object
 * @param value Value to find
 */
extern "C" Unk801F8750Entry* fn_801F8E7C(Unk801F8750DB* pObj, s32 value) {
    Unk801F8750Entry* pEntry = &pObj->mpEntries[0x3B];

    do {
        if ((s32)fn_801F8D90(pEntry) == value) {
            return pEntry;
        }

        pEntry--;
    } while (pEntry >= pObj->mpEntries);

    return NULL;
}

/**
 * @brief Finds the entry whose data field 0x24 has the specified value
 *
 * @param pObj Database object
 * @param value Value to find
 */
extern "C" Unk801F8750Entry* fn_801F8EEC(Unk801F8750DB* pObj, s32 value) {
    Unk801F8750Entry* pEntry = &pObj->mpEntries[0x3B];

    do {
        if ((s32)fn_801F8D9C(pEntry) == value) {
            return pEntry;
        }

        pEntry--;
    } while (pEntry >= pObj->mpEntries);

    return NULL;
}

/**
 * @brief Loads the CPU data file and fills the entry array
 *
 * @param pObj Database object
 * @param pArchive Archive holding the file
 */
extern "C" void fn_801F8F6C(Unk801F8750DB* pObj, EGG::Archive* pArchive) {
    pObj->mpFile = (u8*)RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_803885B8, NULL);

    s32 i = 0x3B;

    for (;;) {
        pObj->mpEntries[i].mpData = pObj->mpFile + i * 0x28;
        pObj->mpEntries[i].mIndex = i;

        if (--i < 0) {
            break;
        }
    }
}

/**
 * @brief Constructs the database object
 *
 * @param pObj Database object to construct
 * @return Constructed object
 */
extern "C" Unk801F8750DB* fn_801F8FE4(Unk801F8750DB* pObj) {
    pObj->mpFile = NULL;
    pObj->mpEntries = (Unk801F8750Entry*)__construct_new_array(
        __nwa__(0x1F0), (void*)fn_801F8DF4, NULL, 8, 0x3C);

    RPSysAppMiiManager* pMiiManager = (RPSysAppMiiManager*)*(void**)(
        (u8*)RPSysResourceManager::instance() + 0x38);

    RPSysMiddleDBGenInfo info;
    info.SetType(RFLMiddleDBType_UserSet);
    info.SetSize(0x3C);
    info.SetMiiManager(pMiiManager);

    pObj->mpMiddleDB = new RPSysMiddleDB(&info);

    return pObj;
}

/**
 * @brief Sets the entry selected by the index on the layout
 *
 * @param pThis Layout object
 * @param pArg Object holding the entry array
 * @param idx Entry index, or a negative player data index
 */
extern "C" void fn_801F90E0(void* pThis, u8* pArg, s32 idx) {
    Unk801F8750Entry* pEntry;

    if (idx < 0) {
        pEntry = (Unk801F8750Entry*)fn_801F6F1C(*(void**)(pArg + 4),
                                                *(s32*)(pArg + 8));
    } else {
        if (RPSysPlayerMgr::instance()->getPlayerNum() <= idx) {
            idx = 0;
        }

        pEntry = (Unk801F8750Entry*)fn_801F6F1C(*(void**)(pArg + 4), idx);
    }

    fn_801F7D58(pThis, pEntry);
}




/**
 * @brief Creates the layout of this unit
 *
 * @param pObj Layout object
 * @param pArchive Archive holding the layout files
 * @param pMessage Message holder
 */
extern "C" void fn_801F8C68(Unk801F8750Lyt* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage) {
    pObj->mpMessage = pMessage;

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80388500 + 0x64, NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_80388500 + 0x74);
    pObj->mpAnmObj = pObj->mpLayout->createAnmObj(
        NULL, pAccessor, lbl_80388500 + 0x89);
    pObj->mpPane = pObj->mpLayout->findPane(lbl_80388500 + 0xAB);

    const char* names[4];
    const char* const* ppName = lbl_803884F0;

    for (s32 i = 0; i < 4; i++) {
        names[i] = *ppName++;
    }

    for (s32 i = 3; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(names[i]);
    }
}
struct Unk801F8750FrameCtrl {
    u8 mPlayMode;    // at 0x0
    u8 mFlags;       // at 0x1
    s16 mIsEnabled;  // at 0x2
    s16 mStartFrame; // at 0x4
    s16 mEndFrame;   // at 0x6
    s16 mLoopFrame;  // at 0x8
    f32 mUpdateRate; // at 0xC
    f32 mFrame;      // at 0x10
};

struct Unk801F8750Anm {
    void* mpAnimTrans;                  // at 0x0
    Unk801F8750FrameCtrl mFrameCtrl;     // at 0x4
};

extern "C" void fn_801F8750(Unk801F8750Lyt* pObj) {
    pObj->mpTextBox[0]->setMessage(pObj->mpMessage, 0x7152, 1, 0);
    pObj->mpTextBox[1]->setMessage(pObj->mpMessage, 0x7152, 1, 0);
    pObj->mpTextBox[2]->setMessage(pObj->mpMessage, 0x7152, 1, 0);
    pObj->mpTextBox[3]->setMessage(pObj->mpMessage, 0x7152, 1, 0);

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    Unk801F8750Anm* pAnm = (Unk801F8750Anm*)pObj->mpAnmObj;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;

    pObj->mUnk20 = 1;

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pLabel = (const char*)lbl_80388500 + 0x28;
    pAudio->startSystemSe(pLabel);
}

extern "C" void fn_801F8890(Unk801F8750Lyt* pObj, u32 value) {
    pObj->mUnk28 = value;
    pObj->mUnk24 = 0x5A;

    pObj->mpTextBox[0]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[1]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[2]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[3]->setMessage(pObj->mpMessage, 0x7152, 0, 0);

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    Unk801F8750Anm* pAnm = (Unk801F8750Anm*)pObj->mpAnmObj;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;

    pObj->mUnk20 = 1;

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pLabel = (const char*)lbl_80388500 + 0x45;
    pAudio->startSystemSe(pLabel);
}

extern "C" void fn_801F89DC(Unk801F8750Lyt* pObj) {
    pObj->mpTextBox[0]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[1]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[2]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[3]->setMessage(pObj->mpMessage, 0x7152, 0, 0);

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    Unk801F8750Anm* pAnm = (Unk801F8750Anm*)pObj->mpAnmObj;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;

    pObj->mUnk20 = 1;

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pLabel = (const char*)lbl_80388500 + 0x45;
    pAudio->startSystemSe(pLabel);
}


/**
 * @brief Advances the layout and starts the stream sound it plays
 */
extern "C" void fn_801F8B34(Unk801F8750Lyt* pObj) {
    if (pObj->mUnk20 == 0) {
        return;
    }

    pObj->mpLayout->calc();

    if (((Unk801F8750Anm*)pObj->mpAnmObj)->mFrameCtrl.mFlags & 1) {
        pObj->mUnk20 = 0;
    }

    if (pObj->mUnk24 <= 0) {
        return;
    }

    if (--pObj->mUnk24 != 0) {
        return;
    }

    RPSndAudioMgr::instance()->startStream(pObj->mUnk28);
}