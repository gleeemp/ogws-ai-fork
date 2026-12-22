// Behaviour-equivalent tier: fills a record set with a player's best scores
// for the record's sport.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8268.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>
#include <Pack/RPSystem/RPSysPlayer.h>

// Functions defined in other units
extern "C" void fn_80206A10(void* pThis, s32 index, u32 value);
extern "C" void fn_80206AE8(void* pThis, void* pArg, void* pData);

// Data defined in this unit
extern "C" Unk801FE230Sys* lbl_804BF708;

/**
 * @brief Record set fn_801F7308 fills in
 */
struct Unk801F7308Record {
    u8 pad_00[0x4]; // at 0x0
    s32 unk_04;     // at 0x4
    u32 unk_08;     // at 0x8
    s32 unk_0C;     // at 0xC
};

/**
 * @brief Gets the best score of the specified sport's training games
 *
 * @param pData Player data
 * @param game Training game ID
 * @param sport Sport ID
 */
static u16 getTrainingBest(const RPSportsPlayerData* pData,
                           RPSportsPlayerData::EGame game, u32 sport) {
    u16 best = 0;

    switch (sport) {
    case RPSportsPlayerData::ESport_Tns:
        best = pData->getTnsTrainingBest(game);
        break;
    case RPSportsPlayerData::ESport_Gol:
        best = pData->getGolTrainingBest(game);
        break;
    // TODO(fork): retail reads boxing scores at sport 3 and bowling ones at 4,
    // the other way round from RPSportsPlayerData::ESport.
    case RPSportsPlayerData::ESport_Bow:
        best = pData->getBoxTrainingBest(game);
        break;
    case RPSportsPlayerData::ESport_Box:
        best = pData->getBowTrainingBest(game);
        break;
    }

    return best;
}

/**
 * @brief Fills a record set with a player's best scores
 *
 * @param pThis Record set to fill
 * @param pArg Copy template
 * @param value Player data
 */
extern "C" void fn_801F7308(Unk801F7308Record* pThis, Unk801F8268* pArg,
                            RPSportsPlayerData* value) {
    s32 index = lbl_804BF708->mOffset;

    fn_80206AE8(pThis, pArg, value);

    pThis->unk_04 = pArg->mSport;
    pThis->unk_08 = 0;
    pThis->unk_0C = index;

    switch (pArg->mSport) {
    case RPSportsPlayerData::ESport_Bsb:
        switch (index) {
        case 0:
            fn_80206A10(pThis, 0, value->getBsbHomerunRunsBest());
            fn_80206A10(pThis, 1, value->getBsbHomerunDistBest());
            break;

        case 1:
            fn_80206A10(pThis, 0, value->getBsbUchiwakeBest());
            break;

        case 2:
            fn_80206A10(pThis, 0, value->getBsbRenzokuBest());
            break;
        }
        break;

    case RPSportsPlayerData::ESport_Bow:
        fn_80206A10(pThis, 0,
                    getTrainingBest(value, (RPSportsPlayerData::EGame)index,
                                    pArg->mSport));
        fn_80206A10(pThis, 1, (u32)pArg->mpUnk20);
        fn_80206A10(pThis, 2, pArg->mUnk24);
        break;

    default:
        fn_80206A10(pThis, 0,
                    getTrainingBest(value, (RPSportsPlayerData::EGame)index,
                                    pArg->mSport));
        break;
    }
}
