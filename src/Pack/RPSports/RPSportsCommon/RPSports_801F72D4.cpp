#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>

extern "C" {
// Extern Functions
void fn_801F7308(void* pThis, void* pArg, u32 value);

// Extern Data
void* lbl_804BF730;
wchar_t lbl_804BF738[4];
}

/**
 * @brief Object operated on by this unit
 */
struct Unk801F72D4 {
    u8 pad_0x00[0x4];               // offset 0x0, size 0x4
    u32 sport;                     // offset 0x4, size 0x4
    u8 pad_0x08[0x18 - 0x8];        // offset 0x8, size 0x10
    RPSportsPlayerData* pData;     // offset 0x18, size 0x4
};

/**
 * @brief Gets a message text, or the empty string if the value is out of range
 *
 * @param value Value to test
 */
extern "C" const wchar_t* fn_801F72D4(f32 value) {
    if (value >= 1000.0f) {
        RPSysMessage* pMsg = *(RPSysMessage**)((u8*)lbl_804BF730 + 0x60);

        if (pMsg != NULL) {
            return pMsg->GetMsg(0x74E0, 0);
        }
    }

    return lbl_804BF738;
}

/**
 * @brief Entry of the player data arrays
 */
struct Unk801F7558Entry {
    u8 pad_00[0x8];                     // at 0x0
    void* mpPlayer;                     // at 0x8
    u32 unk_0C;                         // at 0xC
    s32 mIndex;                         // at 0x10
    u8 pad_14[0x18 - 0x14];              // at 0x14
    RPSportsPlayerData* mpData;         // at 0x18
    RPSportsPlayerData* mpDefaultData;  // at 0x1C
};

/**
 * @brief Player object, as seen by this unit
 */
struct Unk801F7558Player {
    u8 pad_00[0x10];                        // at 0x0
    RPSportsPlayerData* mpSportsPlayerData; // at 0x10
};

/**
 * @brief Copies a player's data into an entry, or sets up its default data
 *
 * @param pEntry Entry to update
 * @param pPlayer Player to copy, or NULL
 * @param index Index stored in the entry
 */
extern "C" void fn_801F7558(Unk801F7558Entry* pEntry, void* pPlayer, s32 index) {
    if (pPlayer != NULL) {
        pEntry->mpPlayer = pPlayer;

        RPSportsPlayerData* pData = new RPSportsPlayerData();
        pEntry->mpData = pData;
        *pData = *((Unk801F7558Player*)pEntry->mpPlayer)->mpSportsPlayerData;
    } else {
        pEntry->mpDefaultData = new RPSportsPlayerData();
        pEntry->mpDefaultData->reset();
    }

    pEntry->mIndex = index;
}

/**
 * @brief Gets the best Golf score on the specified course
 *
 * @param pObj Object
 * @param course Golf course ID
 */
extern "C" s8 fn_801F7AB0(Unk801F72D4* pObj, RPSportsPlayerData::ECourse course) {
    return pObj->pData->getGolStandardBest(course);
}

/**
 * @brief Gets the best Bowling score
 *
 * @param pObj Object
 */
extern "C" u16 fn_801F7AB8(Unk801F72D4* pObj) {
    return pObj->pData->getBowStandardBest();
}

/**
 * @brief Forwards to the training best setter
 *
 * @param pThis Object
 * @param pArg Object holding the player data
 */
extern "C" void fn_801F7AC0(void* pThis, Unk801F72D4* pArg) {
    fn_801F7308(pThis, pArg, (u32)pArg->pData);
}

/**
 * @brief Tests whether the player's skill level in the current sport is maxed
 *
 * @param pObj Object
 */
extern "C" bool fn_801F7AC8(Unk801F72D4* pObj) {
    return pObj->pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->sport) >= 1000.0f;
}
