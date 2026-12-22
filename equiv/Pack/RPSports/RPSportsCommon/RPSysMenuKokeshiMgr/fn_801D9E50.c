// Behaviour-equivalent tier: orders the Kokeshi avatar models of the sports menu. Models are sorted by
// their save slot's debut time (party or sports data, by the pack), the sort stops at the first slot
// with no debut time, and from there the models flagged in their material word are moved to the back.
#include <types.h>

#include <Pack/RPSystem/RPPartyPlayerData.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

/**
 * @brief Kokeshi avatar model, as this function reads it
 */
struct KokeshiModel {
    u8 pad_0x0[0x10];   // at 0x0
    u16 mID;            // at 0x10
    u8 pad_0x12[0x8A];  // at 0x12
    u32 mFlags9C;       // at 0x9C
};

/**
 * @brief Sports menu Kokeshi avatar manager, as seen by this function
 */
struct RPSysMenuKokeshiMgr {
    u8 pad_0x0[0x53];   // at 0x0
    u8 mCount;          // at 0x53
    u8 pad_0x54[0x48];  // at 0x54
    u8** mpModels;      // at 0x9C
};

extern "C" void fn_801D944C(RPSysMenuKokeshiMgr* pThis);
extern "C" void fn_801D9314(RPSysMenuKokeshiMgr* pThis);

/**
 * @brief Sorts the models by the sports debut time of their save slots, earliest first
 */
static void sortSportsByDebut(RPSysMenuKokeshiMgr* pThis) {
    for (s32 i = 0; i < pThis->mCount - 1; i++) {
        for (s32 j = i + 1; j < pThis->mCount; j++) {
            u8** models = pThis->mpModels;
            u16 idI = ((KokeshiModel*)models[i])->mID;
            u16 idJ = ((KokeshiModel*)models[j])->mID;

            RPSportsPlayerData dataI = RPSysSaveDataMgr::instance()->getSportsPlayerData(idI);
            u32 timeI = dataI.getDebutTime();
            RPSportsPlayerData dataJ = RPSysSaveDataMgr::instance()->getSportsPlayerData(idJ);

            if (timeI < dataJ.getDebutTime()) {
                u8* tmp = pThis->mpModels[i];
                pThis->mpModels[i] = pThis->mpModels[j];
                pThis->mpModels[j] = tmp;
            }
        }
    }
}

/**
 * @brief Sorts the models by the party debut time of their save slots, earliest first
 */
static void sortPartyByDebut(RPSysMenuKokeshiMgr* pThis) {
    for (s32 i = 0; i < pThis->mCount - 1; i++) {
        for (s32 j = i + 1; j < pThis->mCount; j++) {
            u8** models = pThis->mpModels;
            u16 idI = ((KokeshiModel*)models[i])->mID;
            u16 idJ = ((KokeshiModel*)models[j])->mID;

            RPPartyPlayerData dataI = RPSysSaveDataMgr::instance()->getPartyPlayerData(idI);
            u32 timeI = dataI.getDebutTime();
            RPPartyPlayerData dataJ = RPSysSaveDataMgr::instance()->getPartyPlayerData(idJ);

            if (timeI < dataJ.getDebutTime()) {
                u8* tmp = pThis->mpModels[i];
                pThis->mpModels[i] = pThis->mpModels[j];
                pThis->mpModels[j] = tmp;
            }
        }
    }
}

/**
 * @brief Sorts the Kokeshi avatar models of the menu and moves the flagged ones back
 *
 * @param pThis Menu
 */
extern "C" void fn_801D9E50(RPSysMenuKokeshiMgr* pThis) {
    s32 found = 0;

    if (RPSysProjectLocal::instance()->getPack() == 0) {
        fn_801D944C(pThis);
        sortSportsByDebut(pThis);

        for (s32 i = 0; i < pThis->mCount; i++) {
            RPSportsPlayerData data = RPSysSaveDataMgr::instance()->getSportsPlayerData(
                ((KokeshiModel*)pThis->mpModels[i])->mID);

            if (data.getDebutTime() == 0) {
                found = i;
                break;
            }
        }
    } else {
        fn_801D9314(pThis);
        sortPartyByDebut(pThis);

        for (s32 i = 0; i < pThis->mCount; i++) {
            RPPartyPlayerData data = RPSysSaveDataMgr::instance()->getPartyPlayerData(
                ((KokeshiModel*)pThis->mpModels[i])->mID);

            if (data.getDebutTime() == 0) {
                found = i;
                break;
            }
        }
    }

    for (s32 i = found; i < pThis->mCount - 1; i++) {
        if ((((KokeshiModel*)pThis->mpModels[i])->mFlags9C & 0x20000) == 0) {
            for (s32 j = i + 1; j < pThis->mCount; j++) {
                if ((((KokeshiModel*)pThis->mpModels[j])->mFlags9C & 0x20000) != 0) {
                    u8* tmp = pThis->mpModels[i];
                    pThis->mpModels[i] = pThis->mpModels[j];
                    pThis->mpModels[j] = tmp;
                }
            }
        }
    }
}
