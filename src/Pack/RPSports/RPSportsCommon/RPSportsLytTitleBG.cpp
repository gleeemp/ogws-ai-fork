#include <types.h>

#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>

/**
 * @brief Entry of this unit's lookup tables
 */
struct Unk80208744_Entry {
    s32 field_0x0;   // at 0x0
    s32 field_0x4;   // at 0x4
    u8 pad_08[0x4];  // at 0x8
};

/**
 * @brief Lookup tables held by this unit
 */
struct Unk80208744_Tables {
    Unk80208744_Entry* pEntries0;  // at 0x0
    Unk80208744_Entry* pEntries1;  // at 0x4
    Unk80208744_Entry* pEntries2;  // at 0x8
};

// Declarations of data defined in this unit
extern "C" u8 lbl_803C34F8[];
extern "C" u16 lbl_804C2210[4];
extern "C" Unk80208744_Tables lbl_803C34E8;

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" u32 lbl_804BF718;
extern "C" void* lbl_804BF708;
extern "C" f32 lbl_804C2258;
extern "C" f32 lbl_8038A490[5][3];
extern "C" f32 lbl_804C2228;
extern "C" f32 lbl_804C222C;
extern "C" f32 lbl_804C2230;
extern "C" f32 lbl_804C2234;
extern "C" f32 lbl_804C2238;
extern "C" f32 lbl_804C223C;
extern "C" f32 lbl_804C2240;
extern "C" f32 lbl_804C2244;

// Declarations of functions defined in this unit
extern "C" s32 fn_80208744(s32 arg0, s32 arg1);
extern "C" void fn_80208814(u32 arg0, u32 arg1);
extern "C" void fn_80208BF0(void* pVecA, void* pVecB, s32 arg2);

// Declarations of functions defined in other units
extern "C" void fn_801BE444(void* pThis);
extern "C" void fn_801E73BC(void* pObj, u32* pValueA, u32* pValueB, u32 slot);
extern "C" u16 fn_801E73D8(void* pObj, u32 index);
extern "C" void fn_801E73E8(void* pObj, u16 value, u32 index);
extern "C" void fn_801E740C(void* pObj, void* pVecA, void* pVecB);
extern "C" void fn_8020B120(void* pArg);
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pThis, s32 flag);
extern "C" void __dl__FPv(void* pMem);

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
    return pInner->pTable->pFn(pInner, 0, 0) >= lbl_804C2258;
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
 * @brief Constructor
 */
extern "C" void* fn_8020A110(void* pThis) {
    fn_801BE444(pThis);
    *(void**)pThis = lbl_803C34F8;
    return pThis;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8020A14C(void* pThis, s32 freeFlag) {
    if (pThis != NULL) {
        if (pThis != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pThis, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(pThis);
        }
    }
    return pThis;
}

/**
 * @brief Checks the title screen state
 */
extern "C" void fn_8020A1A8() {
    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 5) {
            fn_8020B120(*(void**)(lbl_804BF718 + 0x94));
        }
        return;
    case 0:
    default:
        return;
    }
}

/**
 * @brief Empty function
 */
extern "C" void fn_8020A2F4() {}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8020A598(void* pThis, s32 freeFlag) {
    if (pThis != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pThis, 0);
        if (freeFlag > 0) {
            __dl__FPv(pThis);
        }
    }
    return pThis;
}
