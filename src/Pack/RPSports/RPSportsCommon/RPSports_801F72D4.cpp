#include <types.h>
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8268.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <Pack/RPSystem/RPSportsPlayerData.h>
#include <Pack/RPSystem/RPSysPlayer.h>
#include <Pack/RPSystem.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

struct Unk801F8268;
extern "C" void fn_801F7B08(Unk801F8268* pObj, u16 value) DECOMP_DONT_INLINE;

struct Unk801F7308Record;

extern "C" {
// Extern Functions
void fn_801F7308(Unk801F7308Record* pThis, Unk801F8268* pArg,
                 RPSportsPlayerData* value);
void fn_80206A10(void* pThis, s32 index, u32 value);
void fn_80206AE8(void* pThis, void* pArg, void* pData);
void fn_801F7150(void* pArg0, void* pArg1, s32 sport, s32 game);
u32 fn_80206A20(void* pStream, s32 idx);
void* fn_80206A30(void* pStream, s32 freeFlag);

// Extern Data
extern u32 lbl_803C34D8[];
extern u8 lbl_803C2E40[];
Unk801FE230Sys* lbl_804BF708;
RPSportsBaseScene* lbl_804BF730;
wchar_t lbl_804BF738[4];
}

/**
 * @brief Record set fn_801F7308 fills in
 *
 * TODO(fork): placeholder name and layout; 0x4 is copied from the copy
 * template, 0x8 is cleared and 0xC holds the context's record index.
 */
struct Unk801F7308Record {
    u8 pad_00[0x4]; // at 0x0
    s32 unk_04;     // at 0x4
    u32 unk_08;     // at 0x8
    s32 unk_0C;     // at 0xC
};

/**
 * @brief Object driven by this unit
 * @details The player entry fn_801F7B08 and RPSports_801F8268.cpp work on, as
 * far as this unit reads it: 0x8 is the RPSysPlayer the entry belongs to, 0x1C
 * its fallback data and 0x2A the per-record bytes fn_801F7D74 writes.
 * TODO(fork): RPSports_801F8268.h declares the whole entry; this unit keeps
 * its own view because that header types 0x20 as a pointer and this unit
 * stores the replay word fn_80206A20 returns there.
 */
struct Unk801F7B80 {
    u8 pad_00[0x4];                          // at 0x0
    s32 mSport;                              // at 0x4
    RPSysPlayer* mpPlayer;                    // at 0x8
    u8 pad_0C[0x1C - 0xC];                    // at 0xC
    RPSportsPlayerData* mpDefaultData;        // at 0x1C
    u32 mUnk20;                              // at 0x20
    u32 mUnk24;                              // at 0x24
    u8 pad_28[0x2A - 0x28];                   // at 0x28
    u8 mUnk2A[0x39 - 0x2A];                   // at 0x2A
    u8 mUnk39;                               // at 0x39
};

//! Gets the player data used by this unit's object
#define GET_PLAYER_DATA(p)                                                     \
    ((p)->mpPlayer != NULL ? (p)->mpPlayer->getSportsPlayerData()              \
                           : (p)->mpDefaultData)

static RPSportsPlayerData* GetPlayerData(Unk801F8268* pObj);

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
    case RPSportsPlayerData::ESport_Bsb:
        break;
    case RPSportsPlayerData::ESport_Tns:
        best = pData->getTnsTrainingBest(game);
        break;
    case RPSportsPlayerData::ESport_Gol:
        best = pData->getGolTrainingBest(game);
        break;
    // The sport ids of the bow and box scores are swapped in the data, as in
    // fn_801F7B08: sport 3 holds the boxing scores and sport 4 the bowling ones.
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
 * @brief Gets the pointer held at 0x20
 *
 * @param pObj Object
 */
extern "C" u8* fn_801F8748(Unk801F8268* pObj) {
    return pObj->mpUnk20;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" void fn_801F86C4(Unk801F8268* pObj) {
    pObj->mSport = 0;
    pObj->mpVTable = lbl_803C2E40;
    pObj->mpPlayer = NULL;
    pObj->mpIcon = NULL;
    pObj->mIndex = 0;
    pObj->mUnk14 = 0;
    pObj->mpData = NULL;
    pObj->mpDefaultData = NULL;
    pObj->mUnk28 = 0;
    pObj->mUnk29 = 0;
    pObj->mUnk39 = 0;
    pObj->mUnk3A = 0;
    pObj->mpUnk20 = NULL;
    pObj->mUnk24 = 0;
    pObj->mUnk2A[0] = 0;
    pObj->mUnk2A[1] = 0;
    pObj->mUnk2A[2] = 0;
    pObj->mUnk2A[3] = 0;
    pObj->mUnk2A[4] = 0;
    pObj->mUnk2A[5] = 0;
    pObj->mUnk2A[6] = 0;
    pObj->mUnk2A[7] = 0;
    pObj->mUnk2A[8] = 0;
    pObj->mUnk2A[9] = 0;
    pObj->mUnk2A[10] = 0;
    pObj->mUnk2A[11] = 0;
    pObj->mUnk2A[12] = 0;
    pObj->mUnk2A[13] = 0;
    pObj->mUnk2A[14] = 0;
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" void* fn_801F8684(void* pObj, int deleteFlag) {
    if (pObj != NULL && deleteFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Creates the icon of the player
 *
 * @param pObj Object
 */
extern "C" void fn_801F8558(Unk801F8268* pObj) {
    Unk801FE230Sys* pMgr = lbl_804BF708;
    RPSysKokeshiGenInfo info;
    GXColor bgColor = EGG::DrawGX::BLACK;
    GXColor edgeColor = EGG::DrawGX::BLACK;

    info.SetIconWidth(0x80);
    info.SetIconHeight(0x80);
    info.SetIconMipMap(true);
    info.SetIconBGType((RFLIconBGType)1);
    info.SetIconBGColor(bgColor);
    info.SetIconEdgeColor(edgeColor);
    info.SetIconEdgeWidth(3);

    if (pMgr->mState == 2) {
        info.SetIconEdge(true);
        info.SetIconView((RPSysKokeshiManager::IconView)0);
    } else {
        info.SetIconView((RPSysKokeshiManager::IconView)2);
        info.SetIconEdge(false);
    }

    info.SetGenType((RPSysKokeshiManager::GenType)0);
    info.SetPlayerNo(pObj->mIndex);
    pObj->mpIcon = new RPSysKokeshiIcon(&info);
}

/**
 * @brief Updates the icon object
 *
 * @param pObj Object
 */
extern "C" void fn_801F8540(Unk801F8268* pObj) {
    pObj->mpIcon->LoadResource(NULL);
}

/**
 * @brief Gets the additional info of the icon
 *
 * @param pObj Object
 */
extern "C" RFLAdditionalInfo* fn_801F8534(Unk801F8268* pObj) {
    return pObj->mpIcon->GetAdditionalInfo();
}

/**
 * @brief Gets the message about the player's skill level
 *
 * @param pObj Object
 */
extern "C" const char* fn_801F84C0(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    if (pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->mSport) >=
        1000.0f) {
        RPSysMessage* pMsg = lbl_804BF730->mpMessage;
        if (pMsg != NULL) {
            return (const char*)pMsg->GetMsg(0x74E0, 0);
        }
    }

    return (const char*)lbl_804BF738;
}

/**
 * @brief Gets the icon object
 *
 * @param pObj Object
 */
extern "C" RPSysKokeshiIcon* fn_801F84B8(Unk801F8268* pObj) {
    return pObj->mpIcon;
}

/**
 * @brief Gets the player's primary hand
 *
 * @param pObj Object
 */
extern "C" RPSportsPlayerData::EHand fn_801F8494(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    return pData->getHandPrimary((RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Gets the player's secondary hand
 *
 * @param pObj Object
 */
extern "C" RPSportsPlayerData::EHand fn_801F8470(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    return pData->getHandSecondary(
        (RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Tests whether the player's skill level reached the threshold
 *
 * @param pObj Object
 */
extern "C" bool fn_801F841C(Unk801F8268* pObj) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);

    return pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->mSport) >=
           1000.0f;
}

/**
 * @brief Gets the skill level of the player, with the pending graph bonus
 *
 * @param pObj Object
 * @param count Number of pending graph points
 */
extern "C" f32 fn_801F8360(Unk801F8268* pObj, s32 count) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);
    f32 level = pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->mSport);

    if (count > 0) {
        s16 point =
            pData->getSkillGraphPoint((RPSportsPlayerData::ESport)pObj->mSport,
                                      count - 1);
        f32 scaled = 0.1f * (f32)point;
        level = level + scaled;
    }

    return level;
}

/**
 * @brief Updates the skill graph of the player data to a new skill level
 *
 * @param pObj Object
 * @param skill New skill level
 */
extern "C" void fn_801F8268(Unk801F8268* pObj, f32 skill) {
    RPSportsPlayerData* pData = GetPlayerData(pObj);
    f32 level = pData->getSkillLevel((RPSportsPlayerData::ESport)pObj->mSport);
    s32 skillScore = (s32)(10.0f * skill);
    s32 levelScore = (s32)(10.0f * level);
    s16 delta = (s16)(levelScore - skillScore);

    s32 index = 0x30;
    for (s32 i = 0; i < 0x30; i++, index--) {
        s16 point =
            pData->getSkillGraphPoint((RPSportsPlayerData::ESport)pObj->mSport,
                                      index - 1);
        pData->setSkillGraphPoint((s16)(delta + point),
                                  (RPSportsPlayerData::ESport)pObj->mSport,
                                  index);
    }

    pData->setSkillGraphPoint(delta,
                              (RPSportsPlayerData::ESport)pObj->mSport, index);
    pData->setSkillLevel((RPSportsPlayerData::ESport)pObj->mSport, skill);
}

/**
 * @brief Gets the first standard date of a sport
 */
extern "C" RPTime16 fn_801F8244(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getStandardFirstDate(
        (RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Gets the first training date of a sport
 */
extern "C" RPTime16 fn_801F8218(Unk801F7B80* pObj) {
    RPSportsPlayerData::EGame game = (RPSportsPlayerData::EGame)lbl_804BF708->mOffset;
    return GET_PLAYER_DATA(pObj)->getTrainingFirstDate(
        (RPSportsPlayerData::ESport)pObj->mSport, game);
}

/**
 * @brief Updates the standard play count of a sport
 */
extern "C" void fn_801F813C(Unk801F7B80* pObj, u16 add) {
    u16 count = GET_PLAYER_DATA(pObj)->getStandardPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport);

    if (count == 0) {
        u16 date = RPSysSystem::instance()->getCalendarTime16();
        GET_PLAYER_DATA(pObj)->setStandardFirstDate(
            date, (RPSportsPlayerData::ESport)pObj->mSport);
    }

    if (count + add <= 0xFFFF) {
        count += add;
    }

    GET_PLAYER_DATA(pObj)->setStandardPlayCount(
        count, (RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Gets the standard play count of a sport
 */
extern "C" u16 fn_801F8118(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getStandardPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Updates the training play count of a sport
 */
extern "C" void fn_801F803C(Unk801F7B80* pObj) {
    RPSportsPlayerData::EGame game = (RPSportsPlayerData::EGame)lbl_804BF708->mOffset;
    u16 count = GET_PLAYER_DATA(pObj)->getTrainingPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport, game);

    if (count == 0) {
        u16 date = RPSysSystem::instance()->getCalendarTime16();
        game = (RPSportsPlayerData::EGame)lbl_804BF708->mOffset;
        GET_PLAYER_DATA(pObj)->setTrainingFirstDate(
            date, (RPSportsPlayerData::ESport)pObj->mSport, game);
    }

    if (count < 0xFFFF) {
        count++;
    }

    game = (RPSportsPlayerData::EGame)lbl_804BF708->mOffset;
    GET_PLAYER_DATA(pObj)->setTrainingPlayCount(
        count, (RPSportsPlayerData::ESport)pObj->mSport, game);
}

/**
 * @brief Gets the training play count of a sport
 */
extern "C" u16 fn_801F8010(Unk801F7B80* pObj) {
    RPSportsPlayerData::EGame game = (RPSportsPlayerData::EGame)lbl_804BF708->mOffset;
    return GET_PLAYER_DATA(pObj)->getTrainingPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport, game);
}

/**
 * @brief Gets the training medal of a sport
 */
extern "C" u8 fn_801F7FE4(Unk801F7B80* pObj) {
    RPSportsPlayerData::EGame game = (RPSportsPlayerData::EGame)lbl_804BF708->mOffset;
    return GET_PLAYER_DATA(pObj)->getTrainingMedal(
        (RPSportsPlayerData::ESport)pObj->mSport, game);
}

/**
 * @brief Loads something for a sport
 */
extern "C" void fn_801F7FD4(Unk801F7B80* pObj, void* pArg) {
    fn_801F7150(pObj, pArg, pObj->mSport, lbl_804BF708->mOffset);
}

/**
 * @brief Tests whether the champion of a sport was defeated
 */
extern "C" bool fn_801F7FB0(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->isDefeatChampion((RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Updates the champion flag of this unit's object
 */
extern "C" void fn_801F7F34(Unk801F7B80* pObj) {
    RPSportsPlayerData* pData = GET_PLAYER_DATA(pObj);

    if (!pData->isDefeatChampion((RPSportsPlayerData::ESport)pObj->mSport)) {
        pObj->mUnk39 = 1;
    } else {
        pObj->mUnk39 = 0;
    }

    pData->setDefeatChampion((RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Gets the Tennis CPU difficulty
 */
extern "C" f32 fn_801F7F18(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getTnsDifficulty();
}

/**
 * @brief Sets the Tennis CPU difficulty
 */
extern "C" void fn_801F7EFC(Unk801F7B80* pObj, f32 difficulty) {
    GET_PLAYER_DATA(pObj)->setTnsDifficulty(difficulty);
}

/**
 * @brief Gets the Tennis player success factor
 */
extern "C" f32 fn_801F7EE0(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getTnsSuccess();
}

/**
 * @brief Sets the Tennis player success factor
 */
extern "C" void fn_801F7EC4(Unk801F7B80* pObj, f32 success) {
    GET_PLAYER_DATA(pObj)->setTnsSuccess(success);
}

/**
 * @brief Gets the best Hitting Home Runs count
 */
extern "C" u8 fn_801F7EA8(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBsbHomerunRunsBest();
}

/**
 * @brief Gets the best Swing Control score
 */
extern "C" u8 fn_801F7E8C(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBsbUchiwakeBest();
}

/**
 * @brief Gets the best Batting Practice score
 */
extern "C" u8 fn_801F7E70(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBsbRenzokuBest();
}

/**
 * @brief Gets the best Bowling score
 */
extern "C" u16 fn_801F7E54(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBowStandardBest();
}

/**
 * @brief Sets the best Bowling score
 */
extern "C" void fn_801F7E38(Unk801F7B80* pObj, u16 score) {
    GET_PLAYER_DATA(pObj)->setBowStandardBest(score);
}

/**
 * @brief Gets the number of perfect Bowling games
 */
extern "C" u8 fn_801F7E1C(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBowPerfectCount();
}

/**
 * @brief Sets the number of perfect Bowling games
 */
extern "C" void fn_801F7E00(Unk801F7B80* pObj, u8 count) {
    GET_PLAYER_DATA(pObj)->setBowPerfectCount(count);
}

/**
 * @brief Gets the best Golf score on a course
 */
extern "C" s8 fn_801F7DE4(Unk801F7B80* pObj,
                          RPSportsPlayerData::ECourse course) {
    return GET_PLAYER_DATA(pObj)->getGolStandardBest(course);
}

/**
 * @brief Sets the best Golf score on a course
 */
extern "C" void fn_801F7DC4(Unk801F7B80* pObj, s8 score,
                           RPSportsPlayerData::ECourse course) {
    GET_PLAYER_DATA(pObj)->setGolStandardBest(score, course);
}

/**
 * @brief Gets the Golf hole-in-one count
 */
extern "C" u8 fn_801F7DA8(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getGolAceCount();
}

/**
 * @brief Sets the Golf hole-in-one count
 */
extern "C" void fn_801F7D8C(Unk801F7B80* pObj, u8 value) {
    GET_PLAYER_DATA(pObj)->setGolAceCount(value);
}

/**
 * @brief Gets a byte from this unit's object
 */
extern "C" u8 fn_801F7D80(Unk801F7B80* pObj, s32 idx) {
    return pObj->mUnk2A[idx];
}

/**
 * @brief Sets a byte in this unit's object
 */
extern "C" void fn_801F7D74(Unk801F7B80* pObj, s32 idx, u8 value) {
    pObj->mUnk2A[idx] = value;
}

/**
 * @brief Loads the player data of a sport into an output object
 */
extern "C" void fn_801F7D58(Unk801F7308Record* pOut, Unk801F7B80* pObj) {
    fn_801F7308(pOut, (Unk801F8268*)pObj, GET_PLAYER_DATA(pObj));
}

// TODO(fork): 90.55% registers: the body matches; the key's vtable address lands in r6 where retail
// keeps it in r12, which interleaves the 0x20-byte key copy (retail: all loads, then all stores).
/**
 * @brief Stores the player data of a sport from a key entry
 */
extern "C" void fn_801F7B80(Unk801F7B80* pObj, Unk80206A70* pEntry) {
    Unk80206A70 key;
    key.mKey = pEntry->mKey;
    key.mpVtbl = lbl_803C34D8;

    s32 game = lbl_804BF708->mOffset;
    switch (pObj->mSport) {
    case 0:
        switch (game) {
        case 0: {
            u8 runs = fn_80206A20(&key, 0);
            GET_PLAYER_DATA(pObj)->setBsbHomerunRunsBest(runs);
            u16 dist = fn_80206A20(&key, 1);
            GET_PLAYER_DATA(pObj)->setBsbHomerunDistBest(dist);
            break;
        }
        case 1: {
            u8 score = fn_80206A20(&key, 0);
            GET_PLAYER_DATA(pObj)->setBsbUchiwakeBest(score);
            break;
        }
        case 2: {
            u8 score = fn_80206A20(&key, 0);
            GET_PLAYER_DATA(pObj)->setBsbRenzokuBest(score);
            break;
        }
        }
        break;
    case 3: {
        u16 value = fn_80206A20(&key, 0);
        fn_801F7B08((Unk801F8268*)pObj, value);
        pObj->mUnk20 = fn_80206A20(&key, 1);
        pObj->mUnk24 = fn_80206A20(&key, 2);
        break;
    }
    default: {
        u16 value = fn_80206A20(&key, 0);
        fn_801F7B08((Unk801F8268*)pObj, value);
        break;
    }
    }
    fn_80206A30(&key, -1);
}

/**
 * @brief Gets the player data for the object's sport
 *
 * @param pObj Object
 */
static RPSportsPlayerData* GetPlayerData(Unk801F8268* pObj) {
    if (pObj->mpPlayer != NULL) {
        return pObj->mpPlayer->getSportsPlayerData();
    }

    return pObj->mpDefaultData;
}

/**
 * @brief Sets the training best score of the current sport
 *
 * @param pObj Object
 * @param value Best score
 */
extern "C" void fn_801F7B08(Unk801F8268* pObj, u16 value) {
    s32 index = lbl_804BF708->mOffset;
    RPSportsPlayerData* pData = pObj->mpPlayer != NULL
        ? pObj->mpPlayer->getSportsPlayerData() : pObj->mpDefaultData;

    switch (pObj->mSport) {
    case RPSportsPlayerData::ESport_Bsb:
        break;
    case RPSportsPlayerData::ESport_Tns:
        pData->setTnsTrainingBest((u8)value, (RPSportsPlayerData::EGame)index);
        break;
    case RPSportsPlayerData::ESport_Gol:
        pData->setGolTrainingBest(value, (RPSportsPlayerData::EGame)index);
        break;
    // TODO(fork): the bytes take the boxing scores at sport 3 and the bowling ones at 4, the
    // other way round from RPSportsPlayerData::ESport, which has bowling at 3 and boxing at 4.
    case RPSportsPlayerData::ESport_Bow:
        pData->setBoxTrainingBest(value, (RPSportsPlayerData::EGame)index);
        break;
    case RPSportsPlayerData::ESport_Box:
        pData->setBowTrainingBest(value, (RPSportsPlayerData::EGame)index);
        break;
    }
}

/**
 * @brief Tests whether the player's skill level in the current sport is maxed
 *
 * @param pObj Object
 */
extern "C" bool fn_801F7AC8(Unk801F8268* pObj) {
    return pObj->mpData->getSkillLevel((RPSportsPlayerData::ESport)pObj->mSport) >=
           1000.0f;
}

/**
 * @brief Forwards to the training best setter
 *
 * @param pThis Record set to fill
 * @param pArg Object holding the player data
 */
extern "C" void fn_801F7AC0(Unk801F7308Record* pThis, Unk801F8268* pArg) {
    fn_801F7308(pThis, pArg, pArg->mpData);
}

/**
 * @brief Gets the best Bowling score
 *
 * @param pObj Object
 */
extern "C" u16 fn_801F7AB8(Unk801F8268* pObj) {
    return pObj->mpData->getBowStandardBest();
}

/**
 * @brief Gets the best Golf score on the specified course
 *
 * @param pObj Object
 * @param course Golf course ID
 */
extern "C" s8 fn_801F7AB0(Unk801F8268* pObj, RPSportsPlayerData::ECourse course) {
    return pObj->mpData->getGolStandardBest(course);
}

/**
 * @brief Copies a player's data into an entry, or sets up its default data
 *
 * @param pEntry Entry to update
 * @param pPlayer Player to copy, or NULL
 * @param index Index stored in the entry
 */
extern "C" void fn_801F7558(Unk801F8268* pEntry, RPSysPlayer* pPlayer,
                            s32 index) {
    if (pPlayer != NULL) {
        pEntry->mpPlayer = pPlayer;

        RPSportsPlayerData* pData = new RPSportsPlayerData();
        pEntry->mpData = pData;
        *pData = *pEntry->mpPlayer->getSportsPlayerData();
    } else {
        pEntry->mpDefaultData = new RPSportsPlayerData();
        pEntry->mpDefaultData->reset();
    }

    pEntry->mIndex = index;
}

/**
 * @brief Fills a record set with a player's best scores
 *
 * TODO(fork): 82.87% registers: the whole listing is written, but the switch
 * value lands in r3 where retail keeps it in r5 and the schedule follows. The
 * three-value branch is the boxing one and the sport switch inside it is the
 * inlined getTrainingBest, so the bytes put boxing at sport 3 and bowling at 4,
 * the other way round from RPSportsPlayerData::ESport.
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
            u8 runs = value->getBsbHomerunRunsBest();
            fn_80206A10(pThis, 0, runs);
            u16 dist = value->getBsbHomerunDistBest();
            fn_80206A10(pThis, 1, dist);
            break;

        case 1:
            u8 uchiwake = value->getBsbUchiwakeBest();
            fn_80206A10(pThis, 0, uchiwake);
            break;

        case 2:
            u8 renzoku = value->getBsbRenzokuBest();
            fn_80206A10(pThis, 0, renzoku);
            break;
        }
        break;

    case RPSportsPlayerData::ESport_Bow:
        fn_80206A10(pThis, 0,
                    getTrainingBest(value,
                                    (RPSportsPlayerData::EGame)lbl_804BF708->mOffset,
                                    pArg->mSport));
        fn_80206A10(pThis, 1, (u32)pArg->mpUnk20);
        fn_80206A10(pThis, 2, pArg->mUnk24);
        break;

    default:
        fn_80206A10(pThis, 0,
                    getTrainingBest(value,
                                    (RPSportsPlayerData::EGame)lbl_804BF708->mOffset,
                                    pArg->mSport));
        break;
    }
};

/**
 * @brief Gets a message text, or the empty string if the value is out of range
 *
 * @param value Value to test
 */
extern "C" const wchar_t* fn_801F72D4(f32 value) {
    if (value >= 1000.0f) {
        RPSysMessage* pMsg = lbl_804BF730->mpMessage;

        if (pMsg != NULL) {
            return pMsg->GetMsg(0x74E0, 0);
        }
    }

    return lbl_804BF738;
}
