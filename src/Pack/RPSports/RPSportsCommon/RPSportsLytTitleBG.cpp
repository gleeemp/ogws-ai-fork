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
extern "C" const u16 lbl_804C2210[4];
extern "C" const u16 lbl_804C2218[4];
extern "C" Unk802098D4_Index lbl_8038A584[6];
extern "C" Unk80208744_Tables lbl_803C34E8;
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF760;
extern "C" const f32 lbl_8038A490[5][3];

// Declarations of functions defined in this unit
extern "C" s32 fn_80208744(s32 arg0, s32 arg1);
extern "C" void fn_80208814(u32 arg0, s32 arg1);
extern "C" void fn_80208BF0(void* pVecA, void* pVecB, s32 arg2);
extern "C" void fn_801E73BC(void* pObj, u32* pValueA, u32* pValueB, u32 slot);
extern "C" u16 fn_801E73D8(void* pObj, u32 index);
extern "C" u8 fn_801E73F8(void* pObj, u32 index, u32 offset);
extern "C" void fn_801E73E8(void* pObj, u16 value, u32 index);
extern "C" void fn_801E740C(void* pObj, void* pVecA, void* pVecB);
extern "C" s32 fn_8020943C(u32 arg);
extern "C" void fn_80211CB4(void* pObj, void* pRecord);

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

extern "C" void fn_80208CA0(Unk80208744_Entry* pOut, u32 count, u16 defaultIdx, Unk80208744_Entry* pTable, s32 flag);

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

// TODO(fork): 99.81% frame-only: every instruction matches; the frame is 0x80
// against retail's 0x70 because each pick's returned entry is copied into its
// own 12-byte slot where retail copies all three into one, so only the r1
// offsets differ.
extern "C" void fn_802098D4(u32* pOut0, u32* pOut1, s32 flag) {
    Unk80208744_Entry entry;
    u16 index = RPUtlRandom::getU32(6);

    entry = PickEntry(lbl_804C2210[0], lbl_804C2218[0],
                      lbl_803C34E8.pEntries0, flag);
    Unk802098D4_Index* pIndex = &lbl_8038A584[index];
    u16 idx = pIndex->field_0x0;
    pOut0[idx] = entry.field_0x0;
    pOut1[idx] = entry.field_0x4;

    entry = PickEntry(lbl_804C2210[1], lbl_804C2218[1],
                      lbl_803C34E8.pEntries1, flag);
    idx = pIndex->field_0x2;
    pOut0[idx] = entry.field_0x0;
    pOut1[idx] = entry.field_0x4;

    entry = PickEntry(lbl_804C2210[2], lbl_804C2218[2],
                      lbl_803C34E8.pEntries2, flag);
    idx = pIndex->field_0x4;
    pOut0[idx] = entry.field_0x0;
    pOut1[idx] = entry.field_0x4;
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

extern "C" OSCalendarTime fn_802095E0(u16 arg1);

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
        RPSysPlayerMgr::instance()->getPlayer(0)
            .getSportsPlayerData();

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
 * @brief Tail-call helper with a fixed argument
 */
extern "C" void fn_802095D8(u32 arg0, u32 arg1) {
    fn_80208BF0((void*)arg0, (void*)arg1, 1);
}

/**
 * @brief Tail-call helper with a fixed argument
 */
extern "C" void fn_802095D0(u32 arg0) {
    fn_80208814(arg0, 1);
}

/**
 * @brief Tests whether the save data manager finished its async work
 */
extern "C" bool fn_802095C8() {
    return RPSysSaveDataMgr::instance()->isAsyncFinish();
}

/**
 * @brief Converts a raw value into a rank
 *
 * @param arg Raw value
 */
extern "C" s32 fn_8020943C(u32 arg) {
    f32 sum = 0.0f;
    for (s32 i = 0; i < 5; i++) {
        for (s32 j = 0; j < 3; j++) {
            sum += lbl_8038A490[i][j];
        }
    }
    sum /= 15.0f;

    u16 rank = (u16)(s32)((f32)arg / sum);
    if (rank >= 0x708) {
        return 0x14;
    }
    if (rank >= 0x4B0) {
        return (s32)(-0.016666668f * (f32)(rank - 0x4B0) + 30.0f);
    }
    if (rank >= 0x384) {
        return (s32)(-0.033333335f * (f32)(rank - 0x384) + 40.0f);
    }
    if (rank >= 0x12C) {
        return (s32)(-0.06666667f * (f32)(rank - 0x12C) + 80.0f);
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
        RPSysPlayerMgr::instance()->getPlayer(0)
            .getSportsPlayerData();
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
 * @brief Gets the current calendar time
 */
extern "C" u16 fn_80209380() {
    return RPSysSystem::instance()->getCalendarTime16();
}

/**
 * @brief Gets the last physical end date of the first player
 */
extern "C" u16 fn_80209350() {
    return RPSysPlayerMgr::instance()->getPlayer(0)
        .getSportsPlayerData()->getPhysicalEndLastDate();
}

/**
 * @brief Gets the last physical begin date of the first player
 */
extern "C" u16 fn_80209320() {
    return RPSysPlayerMgr::instance()->getPlayer(0)
        .getSportsPlayerData()->getPhysicalBeginLastDate();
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
 * @brief Finds the scaled stat of one physical event
 *
 * @param event Physical event index
 */
static inline s32 GetEventStat(s32 event) {
    u32 valueB;
    u32 valueA;
    void* pObj = lbl_804BF708;

    for (s32 i = 0; i < 3; i++) {
        fn_801E73BC(pObj, &valueA, &valueB, i);
        if (event == fn_80208744(valueA, valueB)) {
            u32 b = valueB;
            u32 a = valueA;
            u16 stat = fn_801E73D8(pObj, i);
            s32 value = (s32)((f32)stat * lbl_8038A490[a][b]);
            if ((u16)value > 1000) {
                value = 1000;
            }
            return value;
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
    return GetEventStat(arg);
}

/**
 * @brief Gets the first player's stat for a physical event
 */
extern "C" u16 fn_802090F4(s32 arg) {
    RPSportsPlayerData* pData =
        RPSysPlayerMgr::instance()->getPlayer(0)
            .getSportsPlayerData();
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
 * @brief Tests whether the first player has no physical activity data
 */
extern "C" bool fn_80209094() {
    RPSportsPlayerData* pData =
        RPSysPlayerMgr::instance()->getPlayer(0)
            .getSportsPlayerData();
    if (pData->getPhysicalEndCount() == 0 &&
        pData->getPhysicalBeginLastDate() == 0) {
        return true;
    }
    return false;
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
 * @brief Picks a random training entry not yet played this test
 *
 * @param[out] pOut Entry picked
 * @param count Number of entries to pick from
 * @param defaultIdx Entry copied when no test was completed
 * @param pTable Entries to pick from
 * @param flag Whether a played event is acceptable
 */
// TODO(fork): 99.60% registers: only the final entry copy differs, in scratch
// registers alone (retail keeps the base in r5 and the fields in r4/r3/r0, ours
// takes r3 with r0/r4/r3); plain locals, a pointer local, a whole-struct copy and
// reversed field order all compile to the same allocation, and so do a const
// pointer, a struct temporary, u32 locals, hoisted declarations and locals scoped
// inside the loop: the interference graph of the two bodies differs, not the shape.
extern "C" void fn_80208CA0(Unk80208744_Entry* pOut, u32 count, u16 defaultIdx,
                            Unk80208744_Entry* pTable, s32 flag) {
    Unk80208744_Entry* pEntry;
    RPSportsPlayerData* pData =
        RPSysPlayerMgr::instance()->getPlayer(0)
            .getSportsPlayerData();
    void* pObj = lbl_804BF708;
    u16 idx = 0;
    s32 result = 0;

    if (pData->getPhysicalEndCount() == 0) {
        result = 0;
    } else {
        u32 tries;
        bool found;

        for (tries = 0; tries < 30; tries++) {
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


        }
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
        pMgr->getPlayer(0).getSportsPlayerData();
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
 * @brief Records a completed physical test in the first player's data
 *
 * @param arg0 Value stored in the saved record
 * @param arg1 Whether to save asynchronously
 */
// TODO(fork): 98.20% registers: 247 instructions on both sides, identical with
// the registers masked; the callee-saved allocation is permuted (retail keeps the
// manager in r31 and the player data in r30, ours the other way round, and arg0 and
// arg1 sit in r25/r26 where retail has r24/r25). Four declaration orders of the
// locals leave it unchanged, and so do a swapped declaration pair, a player
// pointer, a const source pointer, u32 locals, an inline accessor for the player
// data and every statement order tried here: the interference graph differs.
extern "C" void fn_80208814(u32 arg0, s32 arg1) {
    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();
    RPSportsPlayerData* pData =
        pMgr->getPlayer(0).getSportsPlayerData();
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
