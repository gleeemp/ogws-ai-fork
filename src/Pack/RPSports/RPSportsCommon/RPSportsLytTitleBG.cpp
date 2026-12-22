#include <types.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene/RPSportsPackTitleScene.h>
#include <Pack/RPSports/RPSportsCommon/Unk8020A110.h>

/**
 * @brief Entry of this unit's lookup tables
 */
struct Unk80208744_Entry {
    s32 field_0x0;  // at 0x0
    s32 field_0x4;  // at 0x4
    s32 field_0x8;  // at 0x8
};

/**
 * @brief Lookup tables held by this unit
 */
struct Unk80208744_Tables {
    Unk80208744_Entry* pEntries0;  // at 0x0
    Unk80208744_Entry* pEntries1;  // at 0x4
    Unk80208744_Entry* pEntries2;  // at 0x8
};

/**
 * @brief Indices of the three entries picked for one random group
 */
struct Unk802098D4_Index {
    u16 field_0x0;  // at 0x0
    u16 field_0x2;  // at 0x2
    u16 field_0x4;  // at 0x4
};

// Declarations of data defined in this unit
extern "C" const char lbl_8038A5A8[];
extern "C" u8 lbl_803C34F8[];
extern "C" const u16 lbl_804C2210[4];
extern "C" const u16 lbl_804C2218[4];
extern "C" Unk802098D4_Index lbl_8038A584[6];
extern "C" Unk80208744_Tables lbl_803C34E8;

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" RPSportsPackTitleScene* lbl_804BF718;
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF760;
extern "C" f32 lbl_8038A490[5][3];
extern "C" f32 lbl_804C2228;
extern "C" f32 lbl_804C222C;
extern "C" const f32 lbl_804C2230;
extern "C" const f32 lbl_804C2234;
extern "C" const f32 lbl_804C2238;
extern "C" const f32 lbl_804C223C;
extern "C" const f32 lbl_804C2240;
extern "C" const f32 lbl_804C2244;
extern "C" f32 lbl_804A4770[];
extern "C" f32 lbl_804A47AC[];
extern "C" const f32 lbl_804C2280;

// Declarations of functions defined in this unit
extern "C" s32 fn_80208744(s32 arg0, s32 arg1);
extern "C" void fn_80208814(u32 arg0, s32 arg1);
extern "C" void fn_80208BF0(void* pVecA, void* pVecB, s32 arg2);

// Declarations of functions defined in other units
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                            s32 arg4, s32 arg5, s32 arg6);
extern "C" void fn_801BE444(void* pThis);
extern "C" void fn_801E73BC(void* pObj, u32* pValueA, u32* pValueB, u32 slot);
extern "C" u16 fn_801E73D8(void* pObj, u32 index);
extern "C" u8 fn_801E73F8(void* pObj, u32 index, u32 offset);
extern "C" void fn_801E73E8(void* pObj, u16 value, u32 index);
extern "C" void fn_801E740C(void* pObj, void* pVecA, void* pVecB);
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void fn_801BE514(u32 drawGroup);
extern "C" void fn_8020B120(void* pArg);
extern "C" s32 fn_8020943C(u32 arg);
extern "C" void fn_80211CB4(void* pObj, void* pRecord);

/**
 * @brief Player object held by this unit's object
 */
struct Unk80209320_Player {
    u8 pad_00[0x10];                         // at 0x0
    RPSportsPlayerData* mpSportsPlayerData;  // at 0x10
};

/**
 * @brief Looks up a pair in the three tables
 */
extern "C" s32 fn_80208744(s32 arg0, s32 arg1) {
    for (s32 i = 0; i < lbl_804C2210[0]; i++) {
        if (lbl_803C34E8.pEntries0[i].field_0x0 == arg0 &&
            lbl_803C34E8.pEntries0[i].field_0x4 == arg1) {
            return 0;
        }
    }

    s32 count = lbl_804C2210[1];
    Unk80208744_Entry* pEntries = lbl_803C34E8.pEntries1;
    for (s32 i = 0; i < count; i++) {
        if (pEntries[i].field_0x0 == arg0 && pEntries[i].field_0x4 == arg1) {
            return 1;
        }
    }

    pEntries = lbl_803C34E8.pEntries2;
    for (s32 i = 0; i < count; i++) {
        if (pEntries[i].field_0x0 == arg0 && pEntries[i].field_0x4 == arg1) {
            return 2;
        }
    }
    return 0;
}

/**
 * @brief Record saved with the physical test result
 */
struct Unk80208814Record {
    u32 mRankNew;              // at 0x0
    u32 mRankPrev;             // at 0x4
    u16 mEndFirstDate;         // at 0x8
    RPTime16 mBeginLastDate;   // at 0xA
    u32 mEndCount;             // at 0xC
    u32 mArg0;                 // at 0x10
};

/**
 * @brief Records a completed physical test in the first player's data
 *
 * @param arg0 Value stored in the saved record
 * @param arg1 Whether to save asynchronously
 */
// TODO(fork): 98.87% registers: the callee-saved allocation is shifted by one
// (arg0/arg1 in r25/r26 where retail has r24/r25, endCount in r23 where
// retail has r22); every shape tried for the local set compiles to the same
// bytes, so the shift is left for a stronger tier.
extern "C" void fn_80208814(u32 arg0, s32 arg1) {
    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();
    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)pMgr->getPlayer(0)).mpSportsPlayerData;
    void* pObj = lbl_804BF708;
    u32 valueA;
    u32 valueB;
    RPTime16 beginDate = pData->getPhysicalBeginLastDate();
    u16 endCount = pData->getPhysicalEndCount();

    if (endCount == 0) {
        pData->setPhysicalEndFirstDate(beginDate);
    }

    if (endCount < 0xFFFF) {
        pData->setPhysicalEndCount(endCount + 1);
    }

    u16 sumStats = 0;

    if (pData->getPhysicalEndLastDate() != 0) {
        sumStats = 0;
        for (s32 i = 0; i < 3; i++) {
            sumStats += pData->getPhysicalStat((RPSportsPlayerData::EStat)i);
        }

        RPTime16 date = beginDate;
        s32 insertIdx = 0x5A;
        s32 i = 0x5A;

        do {
            if (pData->getPhysicalDateHistory(i) < date) {
                date = pData->getPhysicalDateHistory(i);
                insertIdx = i;
            }
        } while (--i >= 0);

        u16 sumHistory = pData->getPhysicalStatSumHistory(0x5A);
        RPTime16 dateHistory = pData->getPhysicalDateHistory(0x5A);
        pData->setPhysicalStatSumHistory(sumHistory, insertIdx);
        pData->setPhysicalDateHistory(dateHistory, insertIdx);

        i = 0x59;
        do {
            u16 statSum = pData->getPhysicalStatSumHistory(i);
            RPTime16 histDate = pData->getPhysicalDateHistory(i);
            pData->setPhysicalStatSumHistory(statSum, i + 1);
            pData->setPhysicalDateHistory(histDate, i + 1);
        } while (--i >= 0);

        pData->setPhysicalStatSumHistory((u16)sumStats, 0);
        pData->setPhysicalDateHistory(pData->getPhysicalEndLastDate(), 0);
    }

    for (s32 i = 0; i < 3; i++) {
        fn_801E73BC(pObj, &valueA, &valueB, i);
        u32 b = valueB;
        u32 a = valueA;
        u16 stat = fn_801E73D8(pObj, i);
        s32 value = (s32)((f32)stat * lbl_8038A490[a][b]);

        if ((u16)value > 1000) {
            value = 1000;
        }

        pData->setPhysicalStat((u16)value, (RPSportsPlayerData::EStat)i);
    }

    for (s32 i = 0; i < 3; i++) {
        fn_801E73BC(pObj, &valueA, &valueB, i);
        pData->setPhysicalEvent(fn_801E73F8(pObj, valueA, valueB), i);
    }

    u16 total = 0;
    for (s32 i = 0; i < 3; i++) {
        total += pData->getPhysicalStat((RPSportsPlayerData::EStat)i);
    }

    for (s32 i = 0; i < 3; i++) {
        fn_801E73BC(pObj, &valueA, &valueB, i);
        if (pData->getPhysicalStatSumBest((RPSportsPlayerData::ESport)valueA,
                                          (RPSportsPlayerData::EGame)valueB) <
            total) {
            pData->setPhysicalStatSumBest(
                total, (RPSportsPlayerData::ESport)valueA,
                (RPSportsPlayerData::EGame)valueB);
        }
    }

    Unk80208814Record record;
    record.mRankNew = (u8)fn_8020943C((u16)total);

    if (pData->getPhysicalEndLastDate() != 0) {
        record.mRankPrev = (u8)fn_8020943C((u16)sumStats);
    } else {
        record.mRankPrev = record.mRankNew;
    }

    record.mEndFirstDate = pData->getPhysicalEndFirstDate();
    record.mBeginLastDate = beginDate;
    record.mEndCount = pData->getPhysicalEndCount();
    record.mArg0 = arg0;

    pData->setPhysicalEndLastDate(beginDate);
    pData->setPhysicalBeginLastDate(0);

    fn_80211CB4(lbl_804BF760, &record);

    pMgr->saveAllData();

    RPSysSaveDataMgr* pSaveDataMgr = RPSysSaveDataMgr::instance();
    if (arg1 != 0) {
        pSaveDataMgr->saveAsync();
    } else {
        pSaveDataMgr->savePackFileSync();
    }
}

/**
 * @brief Picks a random training entry not yet played this test
 *
 * @param[out] pOut Entry picked
 * @param count Number of entries to pick from
 * @param defaultIdx Entry copied when no test was completed
 * @param pTable Entries to pick from
 * @param flag Whether a played event is acceptable
 */
// TODO(fork): 99.60% registers: only the temp registers of the final entry
// copy differ (entry in r3, fields in r0/r4/r5 instead of r5, r4/r3/r0).
extern "C" void fn_80208CA0(Unk80208744_Entry* pOut, u32 count, u16 defaultIdx,
                            Unk80208744_Entry* pTable, s32 flag) {
    Unk80208744_Entry* pEntry;
    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
            .mpSportsPlayerData;
    void* pObj = lbl_804BF708;
    u16 idx = 0;
    s32 result = 0;

    if (pData->getPhysicalEndCount() == 0) {
        result = 0;
    } else {
        u32 tries = 0;
        bool found;

        do {
            idx = (u16)RPUtlRandom::getU32(count);
            pEntry = &pTable[idx];

            if (pData->getTrainingPlayCount(
                    (RPSportsPlayerData::ESport)pEntry->field_0x0,
                    (RPSportsPlayerData::EGame)pEntry->field_0x4) != 0) {
                u8 event =
                    fn_801E73F8(pObj, pEntry->field_0x0, pEntry->field_0x4);
                found = false;

                for (u32 i = 0; i < 3; i++) {
                    if (pData->getPhysicalEvent((u8)i) == event) {
                        found = true;
                        break;
                    }
                }

                if (!found &&
                    (flag != 0 || pEntry->field_0x0 != 3)) {
                    result = 1;
                    break;
                }
            }

            tries++;
        } while (tries < 30);
    }

    if (result == 0) {
        idx = defaultIdx;
    }

    s32 field0 = pTable[idx].field_0x0;
    s32 field4 = pTable[idx].field_0x4;
    s32 field8 = pTable[idx].field_0x8;
    pOut->field_0x0 = field0;
    pOut->field_0x4 = field4;
    pOut->field_0x8 = field8;
}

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

/**
 * @brief Converts a date to a spaced half-width string
 *
 * @param year Year
 * @param month Month
 * @param day Day
 * @param[out] pBuffer String buffer
 * @param maxLen Buffer length
 * @param yearSize Number of digits to use when expressing the year
 */
extern "C" void fn_80208E64(u32 year, u32 month, u32 day, wchar_t* pBuffer,
                           u32 /* maxLen */, s32 yearSize) {
    RPSysProjectLocal::EArea locale =
        RP_GET_INSTANCE(RPSysProjectLocal)->getLocale();

    s32 index = 0;

    switch (locale) {
    // YY / MM / DD
    case RPSysProjectLocal::EArea_Japan: {
        pBuffer[yearSize] = L' ';
        pBuffer[yearSize + 1] = L'/';
        pBuffer[yearSize + 2] = L' ';
        pBuffer[yearSize + 5] = L' ';
        pBuffer[yearSize + 6] = L'/';
        pBuffer[yearSize + 7] = L' ';
        break;
    }

    // DD . MM . YY
    case RPSysProjectLocal::EArea_Germany: {
        pBuffer[2] = L' ';
        pBuffer[3] = L'.';
        pBuffer[4] = L' ';
        pBuffer[7] = L' ';
        pBuffer[8] = L'.';
        pBuffer[9] = L' ';
        break;
    }

    // MM / DD / YY
    default: {
        pBuffer[2] = L' ';
        pBuffer[3] = L'/';
        pBuffer[4] = L' ';
        pBuffer[7] = L' ';
        pBuffer[8] = L'/';
        pBuffer[9] = L' ';
        break;
    }
    }

    switch (locale) {
    // YY / MM / DD
    case RPSysProjectLocal::EArea_Japan: {
        index = 0;
        break;
    }

    // MM / DD / YY or DD . MM . YY
    default: {
        index = 10;
        break;
    }
    }

    if (yearSize == 4) {
        s32 yearIdx = index;
        pBuffer[yearIdx] = L'0' + year / 1000;
        pBuffer[++yearIdx] = L'0' + (year % 1000) / 100;

        index += 2;
    }

    pBuffer[index] = L'0' + (year % 100) / 10;
    pBuffer[++index] = L'0' + year % 10;

    switch (locale) {
    // YY / MM / DD
    case RPSysProjectLocal::EArea_Japan: {
        index = yearSize + 3;
        break;
    }

    // MM / DD / YY
    case RPSysProjectLocal::EArea_USA: {
        index = 0;
        break;
    }

    // DD . MM . YY
    default: {
        index = 5;
        break;
    }
    }

    pBuffer[index] = L'0' + month / 10;
    pBuffer[++index] = L'0' + month % 10;

    switch (locale) {
    // YY / MM / DD
    case RPSysProjectLocal::EArea_Japan: {
        index = yearSize + 8;
        break;
    }

    // MM / DD / YY
    case RPSysProjectLocal::EArea_USA: {
        index = 5;
        break;
    }

    // DD . MM . YY
    default: {
        index = 0;
        break;
    }
    }

    pBuffer[index] = L'0' + day / 10;
    pBuffer[++index] = L'0' + day % 10;

    pBuffer[yearSize + 10] = L'\0';
}

/**
 * @brief Tests whether the first player has no physical activity data
 */
extern "C" bool fn_80209094() {
    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
            .mpSportsPlayerData;
    if (pData->getPhysicalEndCount() == 0 &&
        pData->getPhysicalBeginLastDate() == 0) {
        return true;
    }
    return false;
}

/**
 * @brief Gets the first player's stat for a physical event
 */
extern "C" u16 fn_802090F4(s32 arg) {
    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
            .mpSportsPlayerData;
    if (pData->getPhysicalEndLastDate() != 0) {
        for (s32 i = 0; i < 3; i++) {
            u8 event = pData->getPhysicalEvent(i);
            if (arg == fn_80208744(event / 3, event % 3)) {
                return pData->getPhysicalStat((RPSportsPlayerData::EStat)i);
            }
        }
    }
    return 0;
}

/**
 * @brief Gets the first player's scaled stat for a physical event
 *
 * @param arg Physical event index
 */
extern "C" s32 fn_802091B0(s32 arg) {
    u32 valueA;
    u32 valueB;
    void* pObj = lbl_804BF708;

    for (s32 i = 0; i < 3; i++) {
        fn_801E73BC(pObj, &valueA, &valueB, i);
        if (arg == fn_80208744(valueA, valueB)) {
            u32 a = valueA;
            u32 b = valueB;
            u16 stat = fn_801E73D8(pObj, i);
            s32 value = (s32)((f32)stat * lbl_8038A490[a][b]);
            if ((u16)value > 1000) {
                return 1000;
            }
            return value;
        }
    }
    return 0;
}

/**
 * @brief Converts a year/month pair into a day of month
 */
extern "C" u8 fn_80209294(s32 year, s32 month) {
    OSCalendarTime time;
    time.sec = 0;
    time.min = 0;
    time.hour = 0;
    time.mday = 1;
    time.month = month;
    time.year = year;
    if (month > 11) {
        time.month = month - 12;
        time.year = year + 1;
    }
    time.wday = 0;
    time.yday = 0;
    time.msec = 0;
    time.usec = 0;

    OSTicksToCalendarTime(OSCalendarTimeToTicks(&time) - 1, &time);
    return time.mday;
}

/**
 * @brief Converts a raw value into a rank
 *
 * @param arg Raw value
 */
extern "C" s32 fn_8020943C(u32 arg) {
    f32 sum = lbl_804C2228;
    for (s32 i = 0; i < 5; i++) {
        for (s32 j = 0; j < 3; j++) {
            sum += lbl_8038A490[i][j];
        }
    }
    sum /= lbl_804C222C;

    u16 rank = (u16)(s32)((f32)arg / sum);
    if (rank >= 0x708) {
        return 0x14;
    }
    if (rank >= 0x4B0) {
        return (s32)(lbl_804C2234 * (f32)(rank - 0x4B0) + lbl_804C2230);
    }
    if (rank >= 0x384) {
        return (s32)(lbl_804C223C * (f32)(rank - 0x384) + lbl_804C2238);
    }
    if (rank >= 0x12C) {
        return (s32)(lbl_804C2244 * (f32)(rank - 0x12C) + lbl_804C2240);
    }
    return 0x50;
}

/**
 * @brief Tests whether a date is unseen in the first player's history
 *
 * @param date Date to look for
 */
extern "C" bool fn_80209388(u32 date) {
    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
            .mpSportsPlayerData;
    u16 last = pData->getPhysicalBeginLastDate();
    if (last == date) {
        return false;
    }
    last = pData->getPhysicalEndLastDate();
    if (last == date) {
        return false;
    }
    for (s32 i = 0; i < 0x5B; i++) {
        last = pData->getPhysicalDateHistory(i);
        if (last == date) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Gets the last physical begin date of the first player
 */
extern "C" u16 fn_80209320() {
    return ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
        .mpSportsPlayerData->getPhysicalBeginLastDate();
}

/**
 * @brief Gets the last physical end date of the first player
 */
extern "C" u16 fn_80209350() {
    return ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
        .mpSportsPlayerData->getPhysicalEndLastDate();
}

/**
 * @brief Gets the current calendar time
 */
extern "C" u16 fn_80209380() {
    return RPSysSystem::instance()->getCalendarTime16();
}

/**
 * @brief Tests whether the save data manager finished its async work
 */
extern "C" bool fn_802095C8() {
    return RPSysSaveDataMgr::instance()->isAsyncFinish();
}

/**
 * @brief Tail-call helper with a fixed argument
 */
extern "C" void fn_802095D0(u32 arg0) {
    fn_80208814(arg0, 1);
}

/**
 * @brief Tail-call helper with a fixed argument
 */
extern "C" void fn_802095D8(u32 arg0, u32 arg1) {
    fn_80208BF0((void*)arg0, (void*)arg1, 1);
}

/**
 * @brief Builds the current calendar time from a 16-bit time
 */
extern "C" OSCalendarTime fn_802095E0(u16 arg1) {
    u16 time16 = arg1;
    u32 year = 0;
    u32 mon = 0;
    u32 mday = 0;
    RPSysSystem::instance()->getCalendarTime(&time16, year, mon, mday);

    OSCalendarTime time;
    time.sec = 0;
    time.min = 0;
    time.hour = 0;
    time.mday = mday;
    time.month = mon - 1;
    time.year = year;
    time.wday = 0;
    time.yday = 0;
    time.msec = 0;
    time.usec = 0;

    OSTicksToCalendarTime(OSCalendarTimeToTicks(&time), &time);
    return time;
}

/**
 * @brief Collects the fitness records of one month into a list
 *
 * @param date Date to collect for
 * @param monthOffset Number of months before the date's month
 * @param[out] pOut List: count, then date/sum pairs
 */
extern "C" void fn_802096D4(u16 date, s32 monthOffset, u16* pOut) {
    pOut[0] = 0;

    RPSportsPlayerData* pData =
        ((const Unk80209320_Player&)RPSysPlayerMgr::instance()->getPlayer(0))
            .mpSportsPlayerData;

    OSCalendarTime time = fn_802095E0(date);
    s32 year = time.year;
    s32 month = time.month - monthOffset;
    OSCalendarTime compareTime;

    if (month < 0) {
        month += 12;
        year--;
    }

    RPTime16 last = pData->getPhysicalEndLastDate();
    if (last != 0 && date >= last) {
        compareTime = fn_802095E0(last);
        if (year == compareTime.year && month == compareTime.month) {
            u16 sum = 0;
            for (s32 i = 0; i < 3; i++) {
                sum += pData->getPhysicalStat((RPSportsPlayerData::EStat)i);
            }

            u16* pEntry = pOut + pOut[0] * 2;
            pEntry[1] = last;
            pEntry[2] = sum;
            pOut[0]++;
        }
    }

    for (s32 i = 0; i < 0x5B; i++) {
        RPTime16 history = pData->getPhysicalDateHistory(i);
        if (history != 0 && date >= history) {
            compareTime = fn_802095E0(history);
            if (year == compareTime.year && month == compareTime.month) {
                u16 sum = pData->getPhysicalStatSumHistory(i);
                u16* pEntry = pOut + pOut[0] * 2;
                pEntry[1] = history;
                pEntry[2] = sum;
                pOut[0]++;
                if ((s32)pOut[0] >= 0x1F) {
                    break;
                }
            }
        }
    }
}

/**
 * @brief Inner layout object for fn_80209A58
 */
struct Unk80209A58_Inner;

typedef f32 (*Unk80209A58_Fn)(Unk80209A58_Inner*, s32, s32);

struct Unk80209A58_Table {
    u8 pad_00[0x58];       // at 0x0
    Unk80209A58_Fn pFn;    // at 0x58
};

struct Unk80209A58_Inner {
    u8 pad_00[0x68];              // at 0x0
    Unk80209A58_Table* pTable;    // at 0x68
};

/**
 * @brief Middle object for fn_80209A58
 */
struct Unk80209A58_Mid {
    u8 pad_00[0x2C];              // at 0x0
    Unk80209A58_Inner* pInner;    // at 0x2C
};

/**
 * @brief Object tested by fn_80209A58
 */
struct Unk80209A58_Outer {
    u8 pad_00[0x4];   // at 0x0
    Unk80209A58_Mid* pMid; // at 0x4
    u8 pad_08[0x3C];  // at 0x8
    u32 field_0x44;   // at 0x44
};

/**
 * @brief Tests the callback result against a threshold
 */
extern "C" bool fn_80209A58(Unk80209A58_Outer* pObj) {
    if (pObj->field_0x44 != 0) {
        return true;
    }

    Unk80209A58_Inner* pInner = pObj->pMid->pInner;
    return pInner->pTable->pFn(pInner, 0, 0) >= 49.0f;
}

/**
 * @brief Animation interface reached through the title background
 * @details Its virtual slots are the model animation operations observed at
 * the call sites; the vptr sits after the unknown 0x68-byte prefix.
 */
class Unk80209ABC_Inner {
public:
    u8 pad_00[0x68]; // at 0x0

    virtual void Configure(); // at 0x8
    virtual void Regist(s32 anm, u16 idx, u32 handle); // at 0xC
    virtual void RegistFromResFile(s32 anm, u16 idx, u32 handle,
                                   const char* pName); // at 0x10
    virtual void RegistFromResFile(s32 anm, u16 idx, u32 handle,
                                   u32 id); // at 0x14
    virtual s16 SetBlendAnm(s32 anm, u8 arg, u16 idx); // at 0x18
    virtual s16 RemoveBlendAnm(s32 anm, u8, u8); // at 0x1C
    virtual void SetBlendWeight(s32 anm, u8, f32 weight, u8); // at 0x20
    virtual s16 GetBlendAnm(s32, u8, u8); // at 0x24
    virtual f32 GetBlendWeight(s32, u8, u8); // at 0x28
    virtual void ReBindChrAnmNode(u16, u16, s32); // at 0x2C
    virtual void ReleaseChrAnmNode(u16, u16, s32); // at 0x30
    virtual bool StartNoBlend(s32 anm, u16 idx, f32 frame = 0.0f); // at 0x34
    virtual bool StartBlend(s32 anm, u16 idx, f32 weight = 0.0f,
                            f32 frame = 0.0f); // at 0x38
    virtual bool Cancel(s32 anm, u16 idx); // at 0x3C
    virtual bool Start(s32 anm, u16 idx, f32 frame = 0.0f); // at 0x40
    virtual f32 VF_0x44(); // at 0x44
    virtual f32 VF_0x48(); // at 0x48
    virtual s32 GetNumFrame(s32 anm, u16 idx) const; // at 0x4C
    virtual s32 GetAnmPlayPolicy(s32 anm, u16 idx) const; // at 0x50
    virtual void SetFrame(s32 anm, u16 idx, f32 frame); // at 0x54
    virtual f32 GetFrame(s32 anm, u16 idx) const; // at 0x58
    virtual void SetUpdateRate(s32 anm, u16 idx, f32 rate); // at 0x5C
};

/**
 * @brief Middle object of the title background
 */
struct Unk80209ABC_Mid {
    u8 pad_00[0x2C];               // at 0x0
    Unk80209ABC_Inner* pInner;     // at 0x2C
};

/**
 * @brief Title background object
 */
struct Unk80209ABC_Obj {
    u8 pad_00[0x4];                // at 0x0
    Unk80209ABC_Mid* pMid;         // at 0x4
    u8 pad_08[0x3C];               // at 0x8
    s32 field_0x44;                // at 0x44
};

//! Small-data constants

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_801BE348(void* pObj);

/**
 * @brief Starts the title background's animations
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209ABC(Unk80209ABC_Obj* pObj) {
    Unk80209ABC_Inner* pInner = pObj->pMid->pInner;

    pInner->Start(0, 0, 0.0f);
    pInner->Start(1, 0, 0.0f);
    pInner->Start(3, 0, 0.0f);
    pInner->Start(2, 0, 0.0f);

    pInner->SetUpdateRate(0, 0, 1.0f);
    pInner->SetUpdateRate(1, 0, 1.0f);
    pInner->SetUpdateRate(3, 0, 1.0f);
    pInner->SetUpdateRate(2, 0, 1.0f);
}

/**
 * @brief Updates the title background's animation state
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209BE8(Unk80209ABC_Obj* pObj) {
    switch (pObj->field_0x44) {
    case 0: {
        Unk80209ABC_Inner* pInner = pObj->pMid->pInner;
        f32 frame = pInner->GetFrame(0, 0);
        if (frame >= (f32)pInner->GetNumFrame(0, 0)) {
            pObj->field_0x44 = 1;

            Unk80209ABC_Inner* pStart = pObj->pMid->pInner;
            pStart->Start(0, 1, 0.0f);
            pStart->Start(1, 1, 0.0f);
            pStart->Start(3, 1, 0.0f);
            pStart->Start(2, 1, 0.0f);
        }
        break;
    }
    case 1:
    default:
        break;
    }

    fn_801BE348(pObj);
    fn_801BE340(pObj);
}

/**
 * @brief Resets the title background's animations
 *
 * @param pObj Title background object
 */
extern "C" void fn_80209D50(Unk80209ABC_Obj* pObj) {
    Unk80209ABC_Inner* pInner = pObj->pMid->pInner;

    pInner->Cancel(0, 1);
    pInner->Cancel(1, 1);
    pInner->Cancel(3, 1);
    pInner->Cancel(2, 1);

    pInner->Start(0, 0, 0.0f);
    pInner->Start(1, 0, 0.0f);
    pInner->Start(3, 0, 0.0f);
    pInner->Start(2, 0, 0.0f);

    pInner->SetUpdateRate(0, 0, 0.0f);
    pInner->SetUpdateRate(1, 0, 0.0f);
    pInner->SetUpdateRate(3, 0, 0.0f);
    pInner->SetUpdateRate(2, 0, 0.0f);

    pObj->field_0x44 = 0;
}

/**
 * @brief Title background object used by fn_80209F00
 */
struct Unk80209F00_Obj {
    char unk0[0x4 - 0x0]; // at 0x0
    RPGrpModel* pModel;   // at 0x4
};

/**
 * @brief Loads the title background's model resources
 *
 * @param pObj Title background object
 */
// TODO(fork): 93.58% layout/types: retail calls the 0x10 virtual with a fifth,
// defaulted-zero argument, so each of the eight sites opens with a `li r8, 0`.
// Widening RPGrpModelAnm::RegistFromResFile in its two headers reaches 100.00%
// but the two definitions in RPGrpModelAnmImplement.cpp must take the
// parameter too, and that unit is outside this one's file set.
extern "C" void fn_80209F00(Unk80209F00_Obj* pObj) {
    void* pFile = RPUtlGameResourceMgr::instance()->getFile(lbl_8038A5A8, 1);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    fn_801BE3CC(pObj, handle, lbl_8038A5A8 + 0x18, 1, -1, 0, 0);

    RPGrpModelAnm* pAnm = pObj->pModel->GetModelAnm();

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 1, handle,
                            lbl_8038A5A8 + 0x26);

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Clr, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 1, handle,
                            lbl_8038A5A8 + 0x26);

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 1, handle,
                            lbl_8038A5A8 + 0x26);

    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 2);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 0, handle,
                            lbl_8038A5A8 + 0x18);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexPat, 1, handle,
                            lbl_8038A5A8 + 0x26);
}

/**
 * @brief Tests whether any of the first three fields is 3
 */
extern "C" s32 fn_80209890(s32* pFields) {
    for (s32 i = 0; i < 3; i++) {
        if (pFields[i] == 3) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Picks one entry from each of the three tables
 *
 * @param[out] pOut0 First output array
 * @param[out] pOut1 Second output array
 * @param flag Whether a played event is acceptable
 */
// TODO(fork): 77.49% layout/types: retail materializes each picked entry in
// one shared stack slot after the output stores; our inlined picker gets a
// separate slot per assignment.
static inline Unk80208744_Entry PickEntry(u32 count, u16 defaultIdx,
                                          Unk80208744_Entry* pTable,
                                          s32 flag) {
    Unk80208744_Entry tmp;
    fn_80208CA0(&tmp, count, defaultIdx, pTable, flag);
    return tmp;
}

extern "C" void fn_802098D4(u32* pOut0, u32* pOut1, s32 flag) {
    Unk80208744_Entry entry;
    u16 index = RPUtlRandom::getU32(6);

    entry = PickEntry(lbl_804C2210[0], lbl_804C2218[0],
                      lbl_803C34E8.pEntries0, flag);
    Unk802098D4_Index* pIndex = &lbl_8038A584[index];
    pOut0[pIndex->field_0x0] = entry.field_0x0;
    pOut1[pIndex->field_0x0] = entry.field_0x4;

    entry = PickEntry(lbl_804C2210[1], lbl_804C2218[1],
                      lbl_803C34E8.pEntries1, flag);
    pOut0[pIndex->field_0x2] = entry.field_0x0;
    pOut1[pIndex->field_0x2] = entry.field_0x4;

    entry = PickEntry(lbl_804C2210[2], lbl_804C2218[2],
                      lbl_803C34E8.pEntries2, flag);
    pOut0[pIndex->field_0x4] = entry.field_0x0;
    pOut1[pIndex->field_0x4] = entry.field_0x4;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8020A110(void* pThis) {
    fn_801BE444(pThis);
    *(void**)pThis = lbl_803C34F8;
    return pThis;
}

/**
 * @brief Destructor
 */
Unk8020A110::~Unk8020A110() {}

/**
 * @brief Checks the title screen state
 */
extern "C" void fn_8020A1A8() {
    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 5) {
            fn_8020B120(lbl_804BF718->mpUnk94);
        }
        return;
    case 0:
    default:
        return;
    }
}

/**
 * @brief Part of the title background seen by fn_8020A1D8
 */
struct Unk8020A1D8_Sub {
    u8 unk00[0xC];                // at 0x0
    f32 field_0xC;                // at 0xC
    u8 unk10[0x28 - 0x10];         // at 0x10
    nw4r::math::VEC3 mScale;       // at 0x28
};

/**
 * @brief Title background object used by fn_8020A1D8
 */
struct Unk8020A1D8_Obj {
    u8 pad_00[0x4];                  // at 0x0
    RPGrpCamera* pCamera;            // at 0x4
    Unk8020A1D8_Sub* pScreen;         // at 0x8
};

/**
 * @brief Sets up the title background's camera and screen scale
 *
 * @param pObj Title background object
 */
extern "C" void fn_8020A1D8(Unk8020A1D8_Obj* pObj) {
    nw4r::math::VEC3 trans = *(nw4r::math::VEC3*)lbl_804A4770;
    nw4r::math::MTX33 rot = *(nw4r::math::MTX33*)lbl_804A47AC;
    nw4r::math::MTX34 mtx;
    trans.z = 100.0f;

    fn_801BE098(&mtx, &trans, &rot);

    PSMTXCopy((const f32 (*)[4])mtx, (f32 (*)[4])pObj->pCamera->mDirectWorldMtx);
    pObj->pCamera->CalcMatrix();

    f32 scale = 45.6f / (f32)(u16)(s32)pObj->pScreen->field_0xC;
    pObj->pScreen->mScale = nw4r::math::VEC3(scale, scale, scale);
}

/**
 * @brief Empty function
 */
extern "C" void fn_8020A2F4() {}

/**
 * @brief Title background object
 */
class Unk803C3508 : public RP_DEBUG_STUB_2 {
public:
    Unk803C3508();
    virtual ~Unk803C3508(); // at 0x8

    RPGrpCamera* pCamera;  // at 0x4
    RPGrpScreen* pScreen;  // at 0x8
};

Unk803C3508::Unk803C3508() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();

    fn_801BE514(0);

    u16 width = EGG::Screen::GetSizeXMax();
    u16 height = EGG::Screen::GetSizeYMax();
    s32 halfW = width >> 1;
    s32 halfH = height >> 1;

    RPGrpScreen* pScreen1 = new RPGrpScreen(lbl_804C2280, lbl_804C2280,
                                            (f32)width, (f32)height);
    pScreen1->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    RPGrpScreen* pScreen2 =
        new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width, (f32)height,
                        pScreen1);
    pScreen2->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    RPGrpScreen* pScreen3 =
        new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width, (f32)height,
                        pScreen1);
    pScreen = pScreen3;
    pScreen3->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);

    RPGrpCamera* pCamera = new RPGrpCamera();
    this->pCamera = pCamera;
    pCamera->SetCameraType(RPGrpCamera::ECameraType_Direct);

    fn_801AF628(pRenderer, 0, this->pCamera, pScreen);
    pRenderer->GetView(0)->SetProjType(RPGrpView::EProjType_Ortho);
    fn_801AF58C(pRenderer, 1, pScreen2);
    fn_801AF454(pRenderer);

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x80);
}

/**
 * @brief Destructor
 */
Unk803C3508::~Unk803C3508() {}

/**
 * @brief Object passed to fn_8020A5F0 (fabricated)
 */
struct Unk8020A5F0 {
    RPSysLayout* mpLayout;          // at 0x0
    RPSysLytAnmObj* mpAnmObj04;     // at 0x4
    RPSysLytAnmObj* mpAnmObj08;     // at 0x8
    RPSysLytAnmObj* mpAnmObj0C;     // at 0xC
    RPSysLytAnmObj* mpAnmObj10;     // at 0x10
    RPSysLytAnmObj* mpAnmObj14;     // at 0x14
    RPSysLytAnmObj* mpAnmObj18;     // at 0x18
    RPSysLytAnmObj* mpAnmObj1C;     // at 0x1C
    nw4r::lyt::Pane* mpPane20;      // at 0x20
    nw4r::lyt::Pane* mpPane24;      // at 0x24
    nw4r::lyt::Pane* mpPane28;      // at 0x28
    nw4r::lyt::Pane* mpPane2C;      // at 0x2C
    nw4r::lyt::Pane* mpPane30;      // at 0x30
    nw4r::lyt::Pane* mpPane34;      // at 0x34
    char unk38[0x3C - 0x38];        // at 0x38
    s32 mState;                     // at 0x3C
    void* field_0x40;               // at 0x40
    void* field_0x44;               // at 0x44
    void* field_0x48;               // at 0x48
    void* field_0x4C;               // at 0x4C
};

// Declarations of data used by fn_8020A5F0
extern "C" const char lbl_8038A624[];
extern "C" const f32 lbl_804C22A8;

// TODO(fork): 83.98% other: body drafted from the retail listing; the sound section's
// branch shape is not yet matched.

/**
 * @brief Sound manager view used by fn_8020A5F0 (fabricated)
 */
struct Unk8020A5F0Snd {
    char unk000[0x100];                  // at 0x0
    nw4r::snd::SoundArchive* mpArchive;  // at 0x100
    char unk104[0x928 - 0x104];          // at 0x104
    u8 mHandle928[4];                    // at 0x928
    char unk92C[0x970 - 0x92C];          // at 0x92C
    bool mIsDisableFanfare;              // at 0x970
};

extern "C" void fn_8020A5F0(Unk8020A5F0* pObj) {
    switch (pObj->mState) {
    case 0: {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj04, pObj->mpPane20, true);
        pObj->mpAnmObj04->mFrameCtrl.mFrame = lbl_804C22A8;
        pObj->mpAnmObj04->mFrameCtrl.mUpdateRate = lbl_804C22A8;
        break;
    }
    case 1: {
        if ((pObj->mpAnmObj04->mFrameCtrl.mFlags & 1) != 0) {
            pObj->mState = 2;
            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane2C,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane34,
                                          true);
            pObj->mpAnmObj08->mFrameCtrl.restart();
            pObj->mpAnmObj0C->mFrameCtrl.restart();
            pObj->mpAnmObj10->mFrameCtrl.restart();
            pObj->field_0x40 = pObj->field_0x48;
            pObj->field_0x44 = pObj->field_0x4C;
        }
        break;
    }
    case 2: {
        s32 flagA;
        s32 flagB;
        s32 flagC;
        s32 flagD;

        flagA = 0;
        if (pObj->field_0x48 != NULL && pObj->field_0x40 == NULL) {
            flagA = 1;
        }
        flagB = 0;
        if (pObj->field_0x48 == NULL && pObj->field_0x40 != NULL) {
            flagB = 1;
        }
        flagC = 0;
        if (pObj->field_0x4C != NULL && pObj->field_0x44 == NULL) {
            flagC = 1;
        }
        flagD = 0;
        if (pObj->field_0x4C == NULL && pObj->field_0x44 != NULL) {
            flagD = 1;
        }

        if (flagA != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane28,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane30,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane28,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane30,
                                          true);
            pObj->mpAnmObj18->mFrameCtrl.restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj14->mFrameCtrl.restart();
            pObj->mpAnmObj14->mFrameCtrl.setRate(1.0f);
        } else {
            if (flagB != 0) {
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C,
                                                pObj->mpPane28, true);
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C,
                                                pObj->mpPane30, true);
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18,
                                                pObj->mpPane28, true);
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18,
                                                pObj->mpPane30, true);
                RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                              true);
                RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                              true);
                pObj->mpAnmObj0C->mFrameCtrl.restart();
            }
            if (flagD != 0) {
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj10,
                                                pObj->mpPane2C, true);
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj10,
                                                pObj->mpPane34, true);
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj1C,
                                                pObj->mpPane2C, true);
                RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj1C,
                                                pObj->mpPane34, true);
                RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane2C,
                                              true);
                RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane34,
                                              true);
                pObj->mpAnmObj10->mFrameCtrl.restart();
            }
        }

        if ((pObj->mpAnmObj14->mFrameCtrl.mFlags & 1) != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj08->mFrameCtrl.restart();
            pObj->mpAnmObj14->mFrameCtrl.mFrame = lbl_804C22A8;
            pObj->mpAnmObj14->mFrameCtrl.mUpdateRate = lbl_804C22A8;
        }

        if ((pObj->field_0x48 != NULL && flagC != 0)
            || (flagA != 0 && pObj->field_0x4C != NULL)) {
            pObj->mState = 3;
            Unk8020A5F0Snd* pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            if (((RPSndAudioMgrVt*)pMgr)->V43(
                    pMgr->mHandle928,
                    ((RPSndAudioMgr*)pMgr)->changeNameToIdRP(&lbl_8038A624[0xE4]))) {
                ((RPSndAudioMgr*)pMgr)->setRemote(0xF);
            }
            pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            if (((RPSndAudioMgrVt*)pMgr)->V43(
                    pMgr->mHandle928,
                    ((RPSndAudioMgr*)pMgr)->changeNameToIdRP(&lbl_8038A624[0x100]))) {
                ((RPSndAudioMgr*)pMgr)->setRemote(1);
            }
        } else if (flagA != 0 && pObj->field_0x4C == NULL) {
            Unk8020A5F0Snd* pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            const char* pName = &lbl_8038A624[0x11C];
            if (!(pMgr->mIsDisableFanfare && pName[7] == 'B'
                  && pName[8] == 'G' && pName[9] == 'M')) {
                ((RPSndAudioMgrVt*)pMgr)->V45(
                    pMgr->mHandle928);
            }
        } else if (flagC != 0 && pObj->field_0x48 == NULL) {
            Unk8020A5F0Snd* pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            const char* pName = &lbl_8038A624[0x139];
            if (!(pMgr->mIsDisableFanfare && pName[7] == 'B'
                  && pName[8] == 'G' && pName[9] == 'M')) {
                ((RPSndAudioMgrVt*)pMgr)->V45(
                    pMgr->mHandle928);
            }
        }
        break;
    }
    default:
        break;
    }

    pObj->field_0x40 = pObj->field_0x48;
    pObj->field_0x44 = pObj->field_0x4C;
    pObj->mpLayout->calc();
}

// Declarations of data used by fn_8020ADBC
extern "C" const char* lbl_8038A5F0[];
extern "C" const char* lbl_8038A608[];
extern "C" const u32 lbl_804C2294;

/**
 * @brief Members initialized by fn_8020ADBC
 *
 * fabricated: name and body; the object is unnamed in the binary.
 */
struct Unk8020ADBC {
    RPSysLayout* mpLayout;         // at 0x0
    RPSysLytAnmObj* mpAnmObj[7];   // at 0x4
    nw4r::lyt::Pane* mpPane[6];     // at 0x20
    RPSysLytTextBox* mpTextBox[1];  // at 0x38
};

/**
 * @brief Six-name table
 */
struct Unk8020ADBCPtrs6 {
    const char* p[6];
};

/**
 * @brief Seven-name table
 */
struct Unk8020ADBCPtrs7 {
    const char* p[7];
};

/**
 * @brief Creates the title background layout and its panes
 *
 * @param pObj Object
 * @param pAccessor Resource accessor
 */
// TODO(fork): 99.66% registers: in the text-box block the name pointer takes r27 where retail
// takes r31 (the accessor's register) and the walk cursor takes r31 where retail takes r29; the
// two loops above it match. Declaring the name first, last, at the top, in its own block, or
// inline in the call moves the pair by one register band at most, never onto retail's pair.
extern "C" void fn_8020ADBC(Unk8020ADBC* pObj, RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038A624 + 0x156);

    Unk8020ADBCPtrs6 names6 = *(Unk8020ADBCPtrs6*)lbl_8038A5F0;
    for (s32 i = 5; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(names6.p[i]);
    }

    Unk8020ADBCPtrs7 names7 = *(Unk8020ADBCPtrs7*)lbl_8038A608;
    for (s32 i = 6; i >= 0; i--) {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, names7.p[i]);
    }

    const char* pName = (const char*)lbl_804C2294;
    s32 i = 0;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pName);
    } while (--i >= 0);

    pObj->mpTextBox[0]->setMessage(lbl_804BF718->mpMessage88, 0x74EA, 0, 0);
}
