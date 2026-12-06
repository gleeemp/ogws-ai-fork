#include <types.h>

#include <Pack/RPSystem.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C34D8[];
extern "C" u8* lbl_804BF708;

// Declarations of functions defined in other units
extern "C" void fn_801F7150(void* pArg0, void* pArg1, s32 sport, s32 game);
extern "C" void fn_801F7308(void* pOut, void* pIn, void* pData);
extern "C" void fn_801F7B08(void* pThis, u16 value);
extern "C" u32 fn_80206A20(void* pStream, s32 idx);
extern "C" void* fn_80206A30(void* pStream, s32 freeFlag);

/**
 * @brief Player object held by this unit's object
 */
struct Unk801F7B80_Player {
    u8 pad_00[0x10];                              // at 0x0
    RPSportsPlayerData* mpSportsPlayerData;       // at 0x10
};

/**
 * @brief Object driven by this unit
 */
struct Unk801F7B80 {
    u8 pad_00[0x4];                          // at 0x0
    s32 mSport;                              // at 0x4
    Unk801F7B80_Player* mpPlayer;             // at 0x8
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
    ((p)->mpPlayer != NULL ? (p)->mpPlayer->mpSportsPlayerData                 \
                           : (p)->mpDefaultData)

/**
 * @brief Loads the player data of a sport into an output object
 */
extern "C" void fn_801F7D58(void* pOut, Unk801F7B80* pObj) {
    fn_801F7308(pOut, pObj, GET_PLAYER_DATA(pObj));
}

/**
 * @brief Sets a byte in this unit's object
 */
extern "C" void fn_801F7D74(Unk801F7B80* pObj, s32 idx, u8 value) {
    pObj->mUnk2A[idx] = value;
}

/**
 * @brief Gets a byte from this unit's object
 */
extern "C" u8 fn_801F7D80(Unk801F7B80* pObj, s32 idx) {
    return pObj->mUnk2A[idx];
}

/**
 * @brief Sets the Golf hole-in-one count
 */
extern "C" void fn_801F7D8C(Unk801F7B80* pObj, u8 value) {
    GET_PLAYER_DATA(pObj)->setGolAceCount(value);
}

/**
 * @brief Gets the Golf hole-in-one count
 */
extern "C" u8 fn_801F7DA8(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getGolAceCount();
}

/**
 * @brief Sets the best Golf score on a course
 */
extern "C" void fn_801F7DC4(Unk801F7B80* pObj, s8 score,
                           RPSportsPlayerData::ECourse course) {
    GET_PLAYER_DATA(pObj)->setGolStandardBest(score, course);
}

/**
 * @brief Gets the best Golf score on a course
 */
extern "C" s8 fn_801F7DE4(Unk801F7B80* pObj,
                          RPSportsPlayerData::ECourse course) {
    return GET_PLAYER_DATA(pObj)->getGolStandardBest(course);
}

/**
 * @brief Sets the number of perfect Bowling games
 */
extern "C" void fn_801F7E00(Unk801F7B80* pObj, u8 count) {
    GET_PLAYER_DATA(pObj)->setBowPerfectCount(count);
}

/**
 * @brief Gets the number of perfect Bowling games
 */
extern "C" u8 fn_801F7E1C(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBowPerfectCount();
}

/**
 * @brief Sets the best Bowling score
 */
extern "C" void fn_801F7E38(Unk801F7B80* pObj, u16 score) {
    GET_PLAYER_DATA(pObj)->setBowStandardBest(score);
}

/**
 * @brief Gets the best Bowling score
 */
extern "C" u16 fn_801F7E54(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBowStandardBest();
}

/**
 * @brief Gets the best Batting Practice score
 */
extern "C" u8 fn_801F7E70(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBsbRenzokuBest();
}

/**
 * @brief Gets the best Swing Control score
 */
extern "C" u8 fn_801F7E8C(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBsbUchiwakeBest();
}

/**
 * @brief Gets the best Hitting Home Runs count
 */
extern "C" u8 fn_801F7EA8(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getBsbHomerunRunsBest();
}

/**
 * @brief Sets the Tennis player success factor
 */
extern "C" void fn_801F7EC4(Unk801F7B80* pObj, f32 success) {
    GET_PLAYER_DATA(pObj)->setTnsSuccess(success);
}

/**
 * @brief Gets the Tennis player success factor
 */
extern "C" f32 fn_801F7EE0(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getTnsSuccess();
}

/**
 * @brief Sets the Tennis CPU difficulty
 */
extern "C" void fn_801F7EFC(Unk801F7B80* pObj, f32 difficulty) {
    GET_PLAYER_DATA(pObj)->setTnsDifficulty(difficulty);
}

/**
 * @brief Gets the Tennis CPU difficulty
 */
extern "C" f32 fn_801F7F18(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getTnsDifficulty();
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
 * @brief Tests whether the champion of a sport was defeated
 */
extern "C" bool fn_801F7FB0(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->isDefeatChampion((RPSportsPlayerData::ESport)pObj->mSport);
}

/**
 * @brief Loads something for a sport
 */
extern "C" void fn_801F7FD4(Unk801F7B80* pObj, void* pArg) {
    fn_801F7150(pObj, pArg, pObj->mSport, *(u32*)(lbl_804BF708 + 0xC));
}

/**
 * @brief Gets the training medal of a sport
 */
extern "C" u8 fn_801F7FE4(Unk801F7B80* pObj) {
    s32 game = *(u32*)(lbl_804BF708 + 0xC);
    return GET_PLAYER_DATA(pObj)->getTrainingMedal(
        (RPSportsPlayerData::ESport)pObj->mSport,
        (RPSportsPlayerData::EGame)game);
}

/**
 * @brief Gets the training play count of a sport
 */
extern "C" u16 fn_801F8010(Unk801F7B80* pObj) {
    s32 game = *(u32*)(lbl_804BF708 + 0xC);
    return GET_PLAYER_DATA(pObj)->getTrainingPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport,
        (RPSportsPlayerData::EGame)game);
}

/**
 * @brief Updates the training play count of a sport
 */
// TODO(fork): 81.76% registers: game in a local costs one callee-saved register and a 0x20 frame
// (retail reloads lbl_804BF708 at each call, 0x10 frame); expanded at each call the frame is right but 74.36%.
extern "C" void fn_801F803C(Unk801F7B80* pObj) {
    const s32 game = *(u32*)(lbl_804BF708 + 0xC);
    u16 count = GET_PLAYER_DATA(pObj)->getTrainingPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport,
        (RPSportsPlayerData::EGame)game);

    if (count == 0) {
        u16 date = RPSysSystem::instance()->getCalendarTime16();
        GET_PLAYER_DATA(pObj)->setTrainingFirstDate(
            date, (RPSportsPlayerData::ESport)pObj->mSport,
            (RPSportsPlayerData::EGame)game);
    }

    if (count < 0xFFFF) {
        count++;
    }

    GET_PLAYER_DATA(pObj)->setTrainingPlayCount(
        count, (RPSportsPlayerData::ESport)pObj->mSport,
        (RPSportsPlayerData::EGame)game);
}

/**
 * @brief Gets the standard play count of a sport
 */
extern "C" u16 fn_801F8118(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getStandardPlayCount(
        (RPSportsPlayerData::ESport)pObj->mSport);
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
 * @brief Gets the first training date of a sport
 */
extern "C" RPTime16 fn_801F8218(Unk801F7B80* pObj) {
    const s32 game = *(u32*)(lbl_804BF708 + 0xC);
    return GET_PLAYER_DATA(pObj)->getTrainingFirstDate(
        (RPSportsPlayerData::ESport)pObj->mSport,
        (RPSportsPlayerData::EGame)game);
}

/**
 * @brief Gets the first standard date of a sport
 */
extern "C" RPTime16 fn_801F8244(Unk801F7B80* pObj) {
    return GET_PLAYER_DATA(pObj)->getStandardFirstDate(
        (RPSportsPlayerData::ESport)pObj->mSport);
}
