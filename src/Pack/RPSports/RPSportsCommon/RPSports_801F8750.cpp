#include <types.h>

#include <Pack/RPKernel/RPSysMiddleDB.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8750.h>

// Declarations of data defined in this unit
extern "C" RPSportsBaseScene* lbl_804BF730;

// Layout resource strings: one pool, which the name table and the code reach by
// offset (retail packs them, so a symbol per string would pad them apart)
extern "C" const char lbl_80388500[];
extern "C" const char lbl_803885B8[];

extern "C" const char* const lbl_803884F0[4] = {
    lbl_80388500, lbl_80388500 + 0x0A, lbl_80388500 + 0x14, lbl_80388500 + 0x1E};

extern "C" const char lbl_80388500[] =
    "T_game_00\0"
    "T_game_01\0"
    "T_game_02\0"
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
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);

// Declarations of functions defined in this unit
extern "C" void fn_801F8D6C();
extern "C" u32 fn_801F8DEC(Unk801F8750DB* pObj);
extern "C" u32 fn_801F8E04();
extern "C" void fn_801F90D0(Unk801F8750DB* pObj, RPSysMiddleDB* pDB);
extern "C" bool fn_801F9090(Unk801F8750DB* pObj);
extern "C" void fn_801F90D8(Unk801F8750DB* pObj, u32 value);
extern "C" u32 fn_801F8D84(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE;
extern "C" u32 fn_801F8D90(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE;
extern "C" u32 fn_801F8D9C(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE;
extern "C" u32 fn_801F8DA8(Unk801F8750Entry* pEntry);
extern "C" s32 fn_801F8DB4(Unk801F8750Entry* pEntry);
extern "C" u32 fn_801F8DC4(Unk801F8750Entry* pEntry);
extern "C" u32 fn_801F8DD4(Unk801F8750Entry* pEntry);
extern "C" u32 fn_801F8DE0(Unk801F8750Entry* pEntry);
extern "C" void fn_801F8DF4(Unk801F8750Entry* pEntry);
extern "C" Unk801F8750Entry* fn_801F8F5C(Unk801F8750DB* pObj, s32 idx);
extern "C" const wchar_t* fn_801F8D70(Unk801F8750Entry* pEntry);
extern "C" void fn_801F8B1C(Unk801F8750Lyt* pObj);
extern "C" void fn_801F9098(Unk801F8750DB* pObj);
extern "C" void fn_801F8C2C(Unk801F8750Lyt* pObj);
extern "C" Unk801F8750Entry* fn_801F8E0C(Unk801F8750DB* pObj, s32 value);
extern "C" Unk801F8750Entry* fn_801F8E7C(Unk801F8750DB* pObj, s32 value);
extern "C" Unk801F8750Entry* fn_801F8EEC(Unk801F8750DB* pObj, s32 value);
extern "C" void fn_801F8F6C(Unk801F8750DB* pObj, EGG::Archive* pArchive);
extern "C" Unk801F8750DB* fn_801F8FE4(Unk801F8750DB* pObj);
extern "C" void fn_801F90E0(void* pThis, u8* pArg, s32 idx);
extern "C" void fn_801F8C68(Unk801F8750Lyt* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage);
extern "C" void fn_801F8750(Unk801F8750Lyt* pObj);
extern "C" void fn_801F8890(Unk801F8750Lyt* pObj, u32 value);
extern "C" void fn_801F89DC(Unk801F8750Lyt* pObj);
extern "C" void fn_801F8B34(Unk801F8750Lyt* pObj);
/**
 * @brief Sets the entry selected by the index on the layout
 *
 * @param pThis Layout object
 * @param pArg Object holding the entry array
 * @param idx Entry index, or a negative player data index
 */
// TODO(fork): pArg's class is not identified: its 0x4 is the object fn_801F6F1C indexes and its 0x8 an index.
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
 * @brief Sets a value in every player data entry
 */
extern "C" void fn_801F90D8(Unk801F8750DB* pObj, u32 value) {
    fn_801F6ED4(pObj->mpEntries, value);
}

/**
 * @brief Sets the middle database of the object
 */
extern "C" void fn_801F90D0(Unk801F8750DB* pObj, RPSysMiddleDB* pDB) {
    pObj->mpMiddleDB = pDB;
}

/**
 * @brief Saves the player data
 */
extern "C" void fn_801F9098(Unk801F8750DB* pObj) {
    fn_801F6ECC(pObj->mpEntries);
    fn_801F6EC4(pObj->mpEntries);
}

/**
 * @brief Tests whether the save data manager finished its async work
 */
extern "C" bool fn_801F9090(Unk801F8750DB* pObj) {
    return fn_801F6EBC(pObj->mpEntries);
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
        new u8[0x1F0], (void*)fn_801F8DF4, NULL, sizeof(Unk801F8750Entry), 0x3C);

    RPSysAppMiiManager* pMiiManager =
        RPSysResourceManager::instance()->GetAppMiiManager();

    RPSysMiddleDBGenInfo info;
    info.SetType(RFLMiddleDBType_UserSet);
    info.SetSize(0x3C);
    info.SetMiiManager(pMiiManager);

    pObj->mpMiddleDB = new RPSysMiddleDB(&info);

    return pObj;
}

/**
 * @brief Loads the CPU data file and fills the entry array
 *
 * @param pObj Database object
 * @param pArchive Archive holding the file
 */
extern "C" void fn_801F8F6C(Unk801F8750DB* pObj, EGG::Archive* pArchive) {
    pObj->mpFile = (Unk801F8750CpuData*)RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_803885B8, NULL);

    s32 i = 0x3B;

    for (;;) {
        pObj->mpEntries[i].mpData = &pObj->mpFile[i];
        pObj->mpEntries[i].mIndex = i;

        if (--i < 0) {
            break;
        }
    }
}

/**
 * @brief Gets the address of an entry
 */
extern "C" Unk801F8750Entry* fn_801F8F5C(Unk801F8750DB* pObj, s32 idx) {
    return &pObj->mpEntries[idx];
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
 * @brief Gets the number of entries in the array
 */
extern "C" u32 fn_801F8E04() {
    return 0x3C;
}

/**
 * @brief Constructs an entry
 */
extern "C" void fn_801F8DF4(Unk801F8750Entry* pEntry) {
    pEntry->mpData = NULL;
    pEntry->mIndex = 0;
}

/**
 * @brief Gets the layout object's field at 0x4
 */
extern "C" u32 fn_801F8DEC(Unk801F8750DB* pObj) {
    return (u32)pObj->mpEntries;
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8DE0(Unk801F8750Entry* pEntry) {
    return pEntry->mpData->mUnk20;
}

/**
 * @brief Gets a field of the object pointed to by an entry
 */
extern "C" u32 fn_801F8DD4(Unk801F8750Entry* pEntry) {
    return pEntry->mpData->mUnk00;
}

/**
 * @brief Gets the low bit of a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8DC4(Unk801F8750Entry* pEntry) {
    return pEntry->mpData->mUnk04 & 1;
}

/**
 * @brief Gets half of a field of the data pointed to by an entry
 */
extern "C" s32 fn_801F8DB4(Unk801F8750Entry* pEntry) {
    return pEntry->mpData->mUnk04 >> 1;
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8DA8(Unk801F8750Entry* pEntry) {
    return pEntry->mpData->mUnk0C;
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8D9C(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE {
    return pEntry->mpData->mUnk24;
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8D90(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE {
    return pEntry->mpData->mUnk08;
}

/**
 * @brief Gets a field of the data pointed to by an entry
 */
extern "C" u32 fn_801F8D84(Unk801F8750Entry* pEntry) DECOMP_DONT_INLINE {
    return pEntry->mpData->mUnk10;
}

/**
 * @brief Gets a message text
 */
extern "C" const wchar_t* fn_801F8D70(Unk801F8750Entry* pEntry) {
    return lbl_804BF730->mpMessage->GetMsg(0x4A38, pEntry->mIndex);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801F8D6C() {}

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
/**
 * @brief Resets the layout state
 */
extern "C" void fn_801F8C2C(Unk801F8750Lyt* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mIsPlaying = 0;
    pObj->mStreamCountdown = 0;
}

/**
 * @brief Advances the layout and starts the stream sound it plays
 */
extern "C" void fn_801F8B34(Unk801F8750Lyt* pObj) {
    if (pObj->mIsPlaying == 0) {
        return;
    }

    pObj->mpLayout->calc();

    if (pObj->mpAnmObj->isFinished()) {
        pObj->mIsPlaying = 0;
    }

    if (pObj->mStreamCountdown <= 0) {
        return;
    }

    if (--pObj->mStreamCountdown != 0) {
        return;
    }

    RPSndAudioMgr::instance()->startStream(pObj->mStreamSoundId);
}/**
 * @brief Draws the layout if it is active
 */
extern "C" void fn_801F8B1C(Unk801F8750Lyt* pObj) {
    if (pObj->mIsPlaying != 0) {
        pObj->mpLayout->draw();
    }
}

extern "C" void fn_801F89DC(Unk801F8750Lyt* pObj) {
    pObj->mpTextBox[0]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[1]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[2]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[3]->setMessage(pObj->mpMessage, 0x7152, 0, 0);

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    pObj->mpAnmObj->restart();

    pObj->mIsPlaying = 1;

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pLabel = (const char*)lbl_80388500 + 0x45;
    pAudio->startSystemSe(pLabel);
}


extern "C" void fn_801F8890(Unk801F8750Lyt* pObj, u32 value) {
    pObj->mStreamSoundId = value;
    pObj->mStreamCountdown = 0x5A;

    pObj->mpTextBox[0]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[1]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[2]->setMessage(pObj->mpMessage, 0x7152, 0, 0);
    pObj->mpTextBox[3]->setMessage(pObj->mpMessage, 0x7152, 0, 0);

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    pObj->mpAnmObj->restart();

    pObj->mIsPlaying = 1;

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pLabel = (const char*)lbl_80388500 + 0x45;
    pAudio->startSystemSe(pLabel);
}

extern "C" void fn_801F8750(Unk801F8750Lyt* pObj) {
    pObj->mpTextBox[0]->setMessage(pObj->mpMessage, 0x7152, 1, 0);
    pObj->mpTextBox[1]->setMessage(pObj->mpMessage, 0x7152, 1, 0);
    pObj->mpTextBox[2]->setMessage(pObj->mpMessage, 0x7152, 1, 0);
    pObj->mpTextBox[3]->setMessage(pObj->mpMessage, 0x7152, 1, 0);

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj, pObj->mpPane, true);

    pObj->mpAnmObj->restart();

    pObj->mIsPlaying = 1;

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    const char* pLabel = (const char*)lbl_80388500 + 0x28;
    pAudio->startSystemSe(pLabel);
}
