// Behaviour-equivalent tier: bumps the training play count of this unit's
// sport, stamping the first play date when the count was zero.
#include <types.h>

#include <Pack/RPSystem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>

// Declarations of data defined in this unit
extern "C" Unk801E7290* lbl_804BF708;

struct Unk801F7B80 {
    u8 pad_00[0x4];                          // at 0x0
    s32 mSport;                              // at 0x4
    RPSysPlayer* mpPlayer;                   // at 0x8
    u8 pad_0C[0x1C - 0xC];                    // at 0xC
    RPSportsPlayerData* mpDefaultData;        // at 0x1C
};

//! Gets the player data used by this unit's object
#define GET_PLAYER_DATA(p)                                                     \
    ((p)->mpPlayer != NULL ? (p)->mpPlayer->getSportsPlayerData()              \
                           : (p)->mpDefaultData)

/**
 * @brief Updates the training play count of a sport
 */
extern "C" void fn_801F803C(Unk801F7B80* pObj) {
    u16 count = GET_PLAYER_DATA(pObj)->getTrainingPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport, lbl_804BF708->mGame);

    if (count == 0) {
        u16 date = RPSysSystem::instance()->getCalendarTime16();
        GET_PLAYER_DATA(pObj)->setTrainingFirstDate(
            date, (RPSportsPlayerData::ESport)pObj->mSport,
            lbl_804BF708->mGame);
    }

    if (count < 0xFFFF) {
        count++;
    }

    GET_PLAYER_DATA(pObj)->setTrainingPlayCount(
        count, (RPSportsPlayerData::ESport)pObj->mSport, lbl_804BF708->mGame);
}
