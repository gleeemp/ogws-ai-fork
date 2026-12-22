#include <types.h>

#include <Pack/RPSports/RPSportsCommon/Unk801F6EBC.h>
#include <Pack/RPSystem.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C2E28[];

// Declarations of functions defined in other units
extern "C" void fn_801F7558(void* pEntry, void* pPlayer, s32 idx);
extern "C" void fn_801F8684(void* pEntry);
extern "C" void fn_801F86C4(void* pEntry);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);

/**
 * @brief Object fn_801F7150 awards a medal on
 * @details Reads a player data pointer at 0x1C and writes five medal flags at
 * 0x34, so it is not the 0x10-byte table object.
 * TODO(fork): placeholder name and offsets; the class is not recovered yet.
 */
struct Unk801F7150Obj {
    u32* mpVtbl;                  // at 0x0
    u32 mUnk04;                   // at 0x4
    Unk801F6EBC_Entry* mpEntry08; // at 0x8
    Unk801F6EBC_Entry* mpEntry0C; // at 0xC
    char unk10[0x1C - 0x10];      // at 0x10
    void* mpData1C;               // at 0x1C
    char unk20[0x34 - 0x20];      // at 0x20
    u8 mMedals34[5];              // at 0x34
};

static u8 checkTrainingMedals(RPSportsPlayerData* pData, s32 level);

/**
 * @brief Awards a training medal and updates the medal flags
 *
 * @param pObj Object
 * @param medal Medal to award
 * @param sport Sport
 * @param game Game
 */
// TODO(fork): 79.40% registers: the inlined medal scan keeps a different callee-saved set.
extern "C" void fn_801F7150(Unk801F7150Obj* pObj, u8 medal,
                            RPSportsPlayerData::ESport sport,
                            RPSportsPlayerData::EGame game) {
    RPSportsPlayerData* pData;
    if (pObj->mpEntry08 != NULL) {
        pData = *(RPSportsPlayerData**)((u8*)pObj->mpEntry08 + 0x10);
    } else {
        pData = (RPSportsPlayerData*)pObj->mpData1C;
    }

    u8 medals[5];
    for (s32 i = 0; i < 5; i++) {
        medals[i] = checkTrainingMedals(pData, i);
    }

    pData->setTrainingMedal(medal, sport, game);

    for (s32 i = 0; i < 5; i++) {
        if (medals[i] == 0) {
            pObj->mMedals34[i] = checkTrainingMedals(pData, i) ? 1 : 0;
        } else {
            pObj->mMedals34[i] = 0;
        }
    }
}

/**
 * @brief Constructs this unit's object
 *
 * @param pObj Object to construct
 */
extern "C" Unk801F6EBC* fn_801F704C(Unk801F6EBC* pObj) {
    pObj->mUnk04 = 0;
    // TODO(fork): the constructor is not recovered yet, so its vtable is
    // stored by hand.
    *(void**)pObj = lbl_803C2E28;
    pObj->mpEntry08 = NULL;
    pObj->mpEntry0C = NULL;

    pObj->mpEntry08 = (Unk801F6EBC_Entry*)__construct_new_array(
        new u8[0x100], (void*)fn_801F86C4, (void*)fn_801F8684, 0x3C, 4);

    pObj->mpEntry0C = (Unk801F6EBC_Entry*)__construct_new_array(
        new u8[0x100], (void*)fn_801F86C4, (void*)fn_801F8684, 0x3C, 4);

    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();
    s32 playerNum = pMgr->getPlayerNum();

    for (s32 i = 0; i < 4; i++) {
        if (i < playerNum) {
            fn_801F7558(&pObj->mpEntry08[i], (void*)&pMgr->getPlayer(i), i);
        } else {
            fn_801F7558(&pObj->mpEntry08[i], NULL, i);
        }

        fn_801F7558(&pObj->mpEntry0C[i], NULL, i);
    }

    return pObj;
}

/**
 * @brief Tests whether a player has at least the given medal in every sport
 *
 * @param pData Player data
 * @param level Medal level
 * @return Whether every sport and game reaches the level
 */
static u8 checkTrainingMedals(RPSportsPlayerData* pData, s32 level) {
    for (s32 sport = 0; sport < 5; sport++) {
        for (s32 game = 0; game < 3; game++) {
            if (pData->getTrainingMedal((RPSportsPlayerData::ESport)sport,
                                        (RPSportsPlayerData::EGame)game) < level) {
                return 0;
            }
        }
    }

    return 1;
}

/**
 * @brief Frees an object if requested
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_801F700C(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Calls a function on every entry of the first array
 *
 * @param pObj Object holding the array
 */
extern "C" void fn_801F6FA4(Unk801F6EBC* pObj) {
    for (int i = 0; i < 4; i++) {
        pObj->mpEntry08[i].VF_0x0C();
    }
}

/**
 * @brief Calls a function on every entry of the first array
 *
 * @param pObj Object holding the array
 */
extern "C" void fn_801F6F3C(Unk801F6EBC* pObj) {
    for (int i = 0; i < 4; i++) {
        pObj->mpEntry08[i].VF_0x10();
    }
}

/**
 * @brief Gets an entry of the first array
 *
 * @param pObj Object holding the array
 * @param idx Entry index
 */
extern "C" Unk801F6EBC_Entry* fn_801F6F2C(Unk801F6EBC* pObj, s32 idx) {
    return &pObj->mpEntry08[idx];
}

/**
 * @brief Gets an entry of the second array
 *
 * @param pObj Object holding the array
 * @param idx Entry index
 */
extern "C" Unk801F6EBC_Entry* fn_801F6F1C(Unk801F6EBC* pObj, s32 idx) {
    return &pObj->mpEntry0C[idx];
}

/**
 * @brief Sets a value in every entry of both arrays
 *
 * @param pObj Object to set up
 * @param value Value to write
 */
extern "C" void fn_801F6ED4(Unk801F6EBC* pObj, u32 value) {
    pObj->mUnk04 = value;

    pObj->mpEntry08[0].mUnkValue = value;
    pObj->mpEntry0C[0].mUnkValue = value;
    pObj->mpEntry08[1].mUnkValue = value;
    pObj->mpEntry0C[1].mUnkValue = value;
    pObj->mpEntry08[2].mUnkValue = value;
    pObj->mpEntry0C[2].mUnkValue = value;
    pObj->mpEntry08[3].mUnkValue = value;
    pObj->mpEntry0C[3].mUnkValue = value;
}

/**
 * @brief Saves all player data
 */
extern "C" void fn_801F6ECC() {
    RPSysPlayerMgr::instance()->saveAllData();
}

/**
 * @brief Saves the save data asynchronously
 */
extern "C" bool fn_801F6EC4() {
    return RPSysSaveDataMgr::instance()->saveAsync();
}

/**
 * @brief Tests whether the save data manager finished its async work
 */
extern "C" bool fn_801F6EBC() {
    return RPSysSaveDataMgr::instance()->isAsyncFinish();
}
