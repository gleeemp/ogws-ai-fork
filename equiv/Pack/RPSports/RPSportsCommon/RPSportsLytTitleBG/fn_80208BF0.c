// Behaviour-equivalent tier: the title background's date save, as the unit's own C writes it.
#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>
#include <Pack/RPSports/RPSportsCommon/Unk8020A110.h>

// Declarations of data defined in this unit
extern "C" void* lbl_804BF708;

// Declarations of functions defined in other units
extern "C" void fn_801E740C(void* pObj, void* pVecA, void* pVecB);
extern "C" void fn_801E73E8(void* pObj, u16 value, u32 index);

/**
 * @brief Player object held by this unit's object
 */
struct Unk80209320_Player {
    u8 pad_00[0x10];                         // at 0x0
    RPSportsPlayerData* mpSportsPlayerData;  // at 0x10
};

/**
 * @brief Saves a physical date pair and the player data
 *
 * @param pVecA First date vector
 * @param pVecB Second date vector
 * @param arg2 Whether to save asynchronously
 */
extern "C" void fn_80208BF0(void* pVecA, void* pVecB, s32 arg2) {
    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();
    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)pMgr->getPlayer(0)).mpSportsPlayerData;
    void* pObj = lbl_804BF708;

    fn_801E740C(pObj, pVecA, pVecB);
    for (s32 i = 0; i < 3; i++) {
        fn_801E73E8(pObj, 0, i);
    }

    pData->setPhysicalBeginLastDate(RPSysSystem::instance()->getCalendarTime16());
    pMgr->saveAllData();

    RPSysSaveDataMgr* pSaveDataMgr = RPSysSaveDataMgr::instance();
    if (arg2 != 0) {
        pSaveDataMgr->saveAsync();
    } else {
        pSaveDataMgr->savePackFileSync();
    }
}
