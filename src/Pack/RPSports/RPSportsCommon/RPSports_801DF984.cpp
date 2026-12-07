#include <types.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <egg/core/eggController.h>

// This unit is built with -inline off, so the headers' inline singleton
// accessors and getters would become external calls here instead of the
// loads the retail code has. Load the singleton pointers directly (real
// method calls on them are unaffected) and read the three private fields
// below through the layout as seen by this unit, as RPSysBootScene.cpp
// does with UnkProjectLocal.
struct ProjectLocalSub {
    u8 pad00[0xC];
    RPSysSceneCreator::EPackID mPack; // at 0xC
};

struct QueuedSceneSub {
    u8 pad00[0x8];
    s32 mNextSceneID; // at 0x8
};

struct CoreControllerSub {
    u8 pad00[0x4];
    s32 mChannelID; // at 0x4
};

struct SystemWinMgrSub {
    u8 pad00[0xAB];
    u8 unkAB; // at 0xAB
    u8 unkAC; // at 0xAC
    u8 unkAD; // at 0xAD
    u8 unkAE; // at 0xAE
    u8 unkAF; // at 0xAF
    u8 unkB0; // at 0xB0
};

extern "C" EGG::CoreControllerMgr* sInstance__Q23EGG17CoreControllerMgr;
extern "C" RPSysCursorDrawMgr* spInstance__18RPSysCursorDrawMgr;
extern "C" RPSysSceneMgr* spInstance__13RPSysSceneMgr;
extern "C" ProjectLocalSub* spInstance__17RPSysProjectLocal;
extern "C" QueuedSceneSub* spInstance__16RPSysQueuedScene;

// Declarations of functions defined in other units
extern "C" void fn_801C9778(RPUtlLytBase* pObj, int enable);
extern "C" void fn_801D67BC(void* pObj, int arg);
extern "C" int fn_801D9700(void* pObj, int arg0, u16 arg1, u16 arg2);
extern "C" void* fn_801D973C(void* pObj, int idx);
extern "C" int fn_801DF0A4(void* pObj, int arg0, int arg1, int arg2);
extern "C" int fn_801DF184(void* pObj);
extern "C" void fn_801DF49C(void* pObj);
extern "C" void fn_801DFBF0(void* pObj, int arg0, int arg1);

/**
 * @brief Stores the message and creates the layout of the player select object
 */
extern "C" void fn_801E2BF4(RPSportsObj* pObj, EGG::Archive* pArchive,
                            void* pMessage) {
    pObj->mpMessage = (RPSysMessage*)pMessage;
    pObj->mpPlayerSelect->create(pArchive);
}

/**
 * @brief Updates the layout object unless the scene state is excluded
 */
extern "C" void fn_801E237C(RPSportsObj* pObj) {
    int state = pObj->mState;

    if (state < 0) {
        return;
    }
    if (state == 0x10) {
        return;
    }
    if (state == 0x13) {
        return;
    }

    pObj->mpPlayerSelect->draw();
}

/**
 * @brief Converts an entry index to a text identifier
 */
extern "C" int fn_801DFFE0(RPSportsObj* pObj, int idx);

struct PairE2274 {
    int idx;
    int id;
};

extern "C" PairE2274 fn_801E2274(RPSportsObj* pObj) {
    int idx;
    switch (pObj->mMode) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 2: {
        EGG::CoreController* pCtrl =
            sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
        idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
        break;
    }
    default:
        idx = 1;
        break;
    }
    PairE2274 pair;
    pair.idx = idx;
    pair.id = fn_801DFFE0(pObj, idx);
    return pair;
}

extern "C" int fn_801DFFE0(RPSportsObj* pObj, int idx) {
    if (idx == 1) {
        int value = pObj->mSel;

        if (value > 5 && value < 9) {
            return value - 6;
        }
        if (value > 0xA && value < 0xE) {
            return value - 8;
        }
        return -1;
    }

    return pObj->mSel + pObj->mpEntries[idx].mUnkC * 10 - 5;
}

/**
 * @brief Updates the layout objects unless the scene state is excluded
 */
extern "C" void fn_801E2308(RPSportsObj* pObj) {
    int state = pObj->mState;

    if (state >= 0 && state != 0x10 && state != 0x13) {
        fn_801DF49C(pObj->mpPlayerSelect);
        pObj->mpUnk34->draw();
        pObj->mpUnk30->draw();
    }
}

/**
 * @brief Advances the scene state
 */
extern "C" void fn_801E162C(RPSportsObj* pObj, int arg) {
    int state = pObj->mSubState;

    if (state == 1) {
        if (arg != 0) {
            fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);
            fn_801C9778(pObj->mpUnk30, 0);
            fn_801DFBF0(pObj, pObj->mPlayer, pObj->mSel);
            pObj->mState = 0xE;
        } else {
            pObj->mState = 1;
        }
    } else if (state == 2) {
        pObj->mState = 0xC;
    } else if (state == 3) {
        if (arg != 0) {
            pObj->mState = 0xC;
        } else {
            spInstance__13RPSysSceneMgr->returnToMenu(false);
            pObj->mState = 0x15;
        }
    } else if (state == 4) {
        pObj->mState = 0xC;
    }
}

extern "C" int fn_801DFDCC(RPSportsObj* pObj) {
    int sel;

    if (pObj->mSel == 4) {
        int value = pObj->mPrevSel;

        if (value >= 0xA && value < 0xE) {
            return 0xE;
        }
        return 9;
    }

    if (pObj->mSel == 3) {
        int value = pObj->mPrevSel;

        if (value >= 0xA) {
            if (value <= 0xE) {
                switch (pObj->mMode) {
                case 0:
                    sel = 0;
                    break;

                case 1:
                    sel = 1;
                    break;

                case 2:
                    sel = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                               ->getNthController(pObj->mChannel))
                              ->mChannelID +
                          2;
                    break;

                default:
                    sel = 1;
                    break;
                }

                int ret = 0xA;
                if (pObj->mpEntries[sel].mUnk14 <= 5) {
                    ret = 5;
                }
                return ret;
            }
        }
        return 5;
    }
    return 5;
}

extern "C" int fn_801DFEC4(RPSportsObj* pObj) {
    int sel;

    switch (pObj->mMode) {
    case 0:
        sel = 0;
        break;

    case 1:
        sel = 1;
        break;

    case 2:
        sel = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                   ->getNthController(pObj->mChannel))
                  ->mChannelID +
              2;
        break;

    default:
        sel = 1;
        break;
    }

    for (int i = 0; i < 4; i++) {
        int value = pObj->mpEntries[sel].mUnkC * 10;
        int limit = pObj->mpEntries[sel].mUnk14;
        int arg = i + value;

        if (i < limit && fn_801D9700(pObj->mpKokeshiMgr, sel,
                                     (u16)arg,
                                     (u16)pObj->mPlayer) == 0) {
            if (sel == 1) {
                return i < 3 ? i + 6 : 0xB;
            }
            return i + 5;
        }
    }

    int ret = 5;
    if (sel == 1) {
        ret = 6;
    }
    return ret;
}

struct Entry16 {
    u8 mActive;               // at 0x0
    char unk1[0x4 - 0x1];     // at 0x1
    s32 mUnk4;                // at 0x4
    s32 mUnk8;                // at 0x8
    s32 mUnkC;                // at 0xC
};

extern "C" void fn_801E01E4(RPSportsObj* pObj) {
    int count = 0;
    int i;
    for (i = 0; i < pObj->mPlayer; i++) {
        Entry16 e = *(Entry16*)fn_801D973C(pObj->mpKokeshiMgr, i);
        if (e.mUnk4 == 0 || ((s8*)&e)[0xA] == 0) {
            count++;
        }
    }
    if (pObj->mpEntries[0].mUnk8 > count) {
        pObj->mMode = 0;
    } else {
        pObj->mMode = 1;
    }
    int ret = fn_801DFEC4(pObj);
    pObj->mSel = ret;
    pObj->mPrevSel = ret;
}

extern "C" void fn_801E05A8(RPSportsObj* pObj, int arg1, int arg2) {
    if (arg1 != 0) {
        int idx = arg2 + 2;
        if (pObj->mpEntries[idx].mActive != 0) {
            return;
        }
        pObj->mpEntries[idx].mActive = 1;
        pObj->mpEntries[idx].mUnk4 = 0;
        pObj->mpEntries[idx].mUnk8 = ((u8*)pObj->mpKokeshiMgr + idx)[0x53];
        pObj->mpEntries[idx].mUnkC = 0;
        pObj->mpEntries[idx].mUnk10 = 1;
        pObj->mpEntries[idx].mUnk14 = ((u8*)pObj->mpKokeshiMgr + idx)[0x53];
    } else {
        for (int i = 2; i < 6; i++) {
            pObj->mpEntries[i].mActive = 0;
            pObj->mpEntries[i].mUnk4 = 0;
            pObj->mpEntries[i].mUnk8 = 0;
            pObj->mpEntries[i].mUnkC = 0;
            pObj->mpEntries[i].mUnk10 = 1;
            pObj->mpEntries[i].mUnk14 = 0;
        }
    }
}

extern "C" void fn_801E12E8(RPSportsObj* pObj, u8* pFlag1, u8* pFlag2);

extern "C" void fn_801E218C(RPSportsObj* pObj, int arg) {
    u8 flag1 = 1;
    u8 flag2 = 0;
    fn_801E12E8(pObj, &flag1, &flag2);
    int bSkip = 0;
    if (spInstance__17RPSysProjectLocal->mPack ==
            RPSysSceneCreator::EPackID_SportsPack &&
        spInstance__16RPSysQueuedScene->mNextSceneID == 0xB) {
        bSkip = 1;
    } else {
        fn_801D67BC(pObj->mpMenuFrame, pObj->mPlayer);
    }
    if (fn_801DF184(pObj->mpPlayerSelect) == 0 && arg != 0) {
        if (flag1 != 0 && flag2 == 0) {
            fn_801C9778(pObj->mpUnk30, 1);
        }
        if (bSkip != 0) {
            fn_801D67BC(pObj->mpMenuFrame, pObj->mPlayer);
        }
        pObj->mState = 1;
    }
}

extern "C" u8 fn_801D9300(void* pObj);
extern "C" void fn_801D98F0(void* pObj, int idx);
extern "C" void fn_801DE840(void* pObj, int arg);
extern "C" void fn_801E1708(RPSportsObj* pObj, int arg);

extern "C" void fn_801E1BD8(RPSportsObj* pObj) {
    if (fn_801D9300(pObj->mpKokeshiMgr) != 0) {
        return;
    }
    int i;
    for (i = 0; i < 6; i++) {
        fn_801D98F0(pObj->mpKokeshiMgr, i);
    }
    for (i = 0; i < 0xF; i++) {
        fn_801DF0A4(pObj->mpPlayerSelect, i, 0, 0);
    }
    int sel = pObj->mSel;
    if (sel == 0) {
        RPSportsObjEntry* entries = pObj->mpEntries;
        if (entries[sel].mUnk8 > 0) {
            pObj->mState = 0xC;
        } else {
            fn_801E1708(pObj, 3);
        }
    } else if (sel == 1) {
        pObj->mState = 0xC;
    } else {
        EGG::CoreController* pCtrl =
            sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
        int idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
        RPSportsObjEntry* entries = pObj->mpEntries;
        if (entries[idx].mActive != 0) {
            if (entries[idx].mUnk8 > 0) {
                pObj->mState = 0xC;
            } else {
                fn_801E1708(pObj, 2);
            }
        } else {
            fn_801DE840(pObj->mpPlayerSelect, 1);
            pObj->mState = 8;
        }
    }
}

extern "C" RPSysSystemWinMgr* lbl_804BF5A0;
extern "C" void fn_801A20F4(RPSysSystemWinMgr* pMenu, int player);

extern "C" void fn_801E1708(RPSportsObj* pObj, int arg) {
    RPSysSystemWinMgr* pMenu = lbl_804BF5A0;
    // The byte stores below are setDefaultCursor(E_BUTTON_YES) inlined by hand:
    // this unit's -inline off would turn the header inline into a call.
    SystemWinMgrSub* pMenuSub = (SystemWinMgrSub*)pMenu;
    if (arg == 1) {
        if (spInstance__17RPSysProjectLocal->mPack ==
            RPSysSceneCreator::EPackID_SportsPack) {
            pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                   0x104, NULL, 0);
            pMenuSub->unkAF = 0;
            pMenuSub->unkB0 = 0;
            pMenuSub->unkAB = 0;
            pMenuSub->unkAC = 0;
            pMenuSub->unkAD = 0;
            pMenuSub->unkAE = 0;
        } else {
            pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                   0x105, NULL, 0);
            pMenuSub->unkAF = 0;
            pMenuSub->unkB0 = 0;
            pMenuSub->unkAB = 0;
            pMenuSub->unkAC = 0;
            pMenuSub->unkAD = 0;
            pMenuSub->unkAE = 0;
        }
    } else if (arg == 2) {
        pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0xFB,
                               NULL, 0);
    } else if (arg == 3) {
        pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0xFA,
                               NULL, 0);
        pMenuSub->unkAF = 0;
        pMenuSub->unkB0 = 0;
        pMenuSub->unkAB = 0;
        pMenuSub->unkAC = 0;
        pMenuSub->unkAD = 0;
        pMenuSub->unkAE = 0;
    } else if (arg == 4) {
        pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0xA1,
                               NULL, 0);
    }
    fn_801A20F4(pMenu, pObj->mPlayer);
    pObj->mSubState = arg;
    pObj->mState = 0x14;
}

/**
 * @brief Tests whether the entry for the given identifier is selectable
 */
extern "C" bool fn_801E0048(RPSportsObj* pObj, int arg) {
    if (arg == 0) {
        return true;
    }
    if (arg == 1) {
        return true;
    }
    if (arg == 2) {
        return true;
    }
    if (arg < 3) {
        return true;
    }
    if (arg == 3) {
        int i = pObj->mMode;
        return !(i == 0 ? pObj->mpEntries[i].mUnkC >= pObj->mpEntries[i].mUnk10 - 1 : 1);
    }
    if (arg == 4) {
        int i = pObj->mMode;
        return !(i == 0 ? pObj->mpEntries[i].mUnkC == 0 : 1);
    }
    if (pObj->mMode == 0) {
        return pObj->mpEntries[0].mUnk14 + 5 - arg > 0;
    }
    if (pObj->mMode == 1) {
        return arg >= 6 && arg < 9 || arg >= 0xB && arg < 0xE;
    }

    EGG::CoreController* pCtrl =
        sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);

    int idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
    return arg - 5 < pObj->mpEntries[idx].mUnk14;
}

extern "C" int fn_801DF0B4(void* pObj, int idx, void* pos);

struct CursorPos {
    int x;
    int y;
};

/**
 * @brief Selects the entry under the player's cursor and advances the scene state
 */
extern "C" void fn_801E1880(RPSportsObj* pObj) {
    if (fn_801D9300(pObj->mpKokeshiMgr) != 0xFF) {
        return;
    }

    switch (pObj->mMode) {
    case 0:
    case 1:
        break;
    case 2:
        sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
        break;
    }

    CursorPos pos = *(CursorPos*)&spInstance__18RPSysCursorDrawMgr->getPlayerCursorPos(
        (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);
    fn_801C9778(pObj->mpUnk30, 1);

    for (int i = 0; i < 0xF; i++) {
        if (fn_801E0048(pObj, i)) {
            if (fn_801DF0B4(pObj->mpPlayerSelect, i, &pos)) {
                pObj->mSel = i;
                fn_801C9778(pObj->mpUnk30, 0);
            }
        }
    }

    int ret;
    if (pObj->mSel >= 5 && pObj->mSel < 0xF) {
        int idx;
        switch (pObj->mMode) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            EGG::CoreController* pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
            idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }
        int id = fn_801DFFE0(pObj, idx);
        ret = fn_801D9700(pObj->mpKokeshiMgr, idx, (u16)id,
                          (u16)pObj->mPlayer);
    } else {
        ret = 0;
    }
    if (ret == 0) {
        fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 1, 0);
    }

    int sel = pObj->mSel;
    if (sel != 3 && sel != 4) {
        pObj->mPrevSel = sel;
    }
    pObj->mState = 1;
}

extern "C" void fn_801E02B0(RPSportsObj* pObj, int arg);
extern "C" void fn_801D930C(void* pObj, int arg);
extern "C" int fn_801DEBE8(void* pObj);
extern "C" void fn_801DECB8(void* pObj, int arg);
extern "C" int fn_801DEEAC(void* pObj);
extern "C" void fn_801DEC00(void* pObj, int arg);
extern "C" void fn_801DE958(void* pObj, int a, int b, int c);

/**
 * @brief Updates the selected entry and advances the scene state
 */
extern "C" void fn_801E1A2C(RPSportsObj* pObj) {
    fn_801E02B0(pObj, 0);
    fn_801D930C(pObj->mpKokeshiMgr, 1);

    int v = pObj->mMode == 0
                ? pObj->mpEntries[pObj->mMode].mUnkC == 0
                : 1;
    if (v == 0) {
        fn_801DE958(pObj->mpPlayerSelect, 0, 1, 0);
    }

    int v2 = pObj->mMode == 0
                 ? pObj->mpEntries[pObj->mMode].mUnkC >=
                       pObj->mpEntries[pObj->mMode].mUnk10 - 1
                 : 1;
    if (v2 == 0) {
        fn_801DE958(pObj->mpPlayerSelect, 1, 1, 0);
    }

    int idx;
    switch (pObj->mMode) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 2: {
        EGG::CoreController* pCtrl =
            sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
        idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
        break;
    }
    default:
        idx = 1;
        break;
    }

    RPSportsObjEntry* entry = &pObj->mpEntries[idx];
    if (entry->mUnk8 > 0) {
        int ret = fn_801DFEC4(pObj);
        pObj->mSel = ret;
        pObj->mPrevSel = ret;
    } else {
        int mode = pObj->mMode;
        pObj->mSel = mode;
        pObj->mPrevSel = mode;
        fn_801DF0A4(pObj->mpPlayerSelect, mode, 1, 0);
        for (int i = 5; i < 0xF; i++) {
            fn_801DF0A4(pObj->mpPlayerSelect, i, 0, 0);
        }
    }

    pObj->mState = 0xD;
}

/**
 * @brief Selects the entry under the player's cursor and advances the scene state
 */
extern "C" void fn_801E1D14(RPSportsObj* pObj) {
    if (fn_801DEBE8(pObj->mpPlayerSelect) != 0) {
        return;
    }
    fn_801DECB8(pObj->mpPlayerSelect, 1);
    fn_801E02B0(pObj, 0);

    CursorPos pos = *(CursorPos*)&spInstance__18RPSysCursorDrawMgr->getPlayerCursorPos(
        (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);
    for (int i = 0; i < 0xF; i++) {
        fn_801DF0A4(pObj->mpPlayerSelect, i, 0, 0);
    }

    int mode = fn_801DFDCC(pObj);
    pObj->mSel = mode;
    pObj->mPrevSel = mode;
    fn_801C9778(pObj->mpUnk30, 1);

    for (int i = 0; i < 0xF; i++) {
        if (fn_801E0048(pObj, i)) {
            if (fn_801DF0B4(pObj->mpPlayerSelect, i, &pos)) {
                pObj->mSel = i;
                fn_801C9778(pObj->mpUnk30, 0);
            }
        }
    }

    int ret;
    if (pObj->mSel >= 5 && pObj->mSel < 0xF) {
        int idx;
        switch (pObj->mMode) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            EGG::CoreController* pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
            idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }
        int id = fn_801DFFE0(pObj, idx);
        ret = fn_801D9700(pObj->mpKokeshiMgr, idx, (u16)id,
                          (u16)pObj->mPlayer);
    } else {
        ret = 0;
    }
    if (ret == 0) {
        fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 1, 0);
    }

    int sel = pObj->mSel;
    if (sel != 3 && sel != 4) {
        pObj->mPrevSel = sel;
    }
    pObj->mState = 1;
}

/**
 * @brief Updates the entry of the player when the cursor leaves it
 */
extern "C" void fn_801E1EE8(RPSportsObj* pObj) {
    if (fn_801DEEAC(pObj->mpPlayerSelect) == 0) {
        return;
    }

    int v1 = pObj->mMode == 0 ? pObj->mpEntries[pObj->mMode].mUnkC == 0 : 1;
    int v2 = pObj->mMode == 0 ? pObj->mpEntries[pObj->mMode].mUnkC >= pObj->mpEntries[pObj->mMode].mUnk10 - 1 : 1;

    if (pObj->mSel == 3) {
        fn_801DEC00(pObj->mpPlayerSelect, 1);
        fn_801E02B0(pObj, 1);

        int idx;
        switch (pObj->mMode) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            EGG::CoreController* pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
            idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }

        if (pObj->mpEntries[idx].mUnk10 > 1) {
            if (v1 != 0) {
                fn_801DE958(pObj->mpPlayerSelect, 0, 1, 0);
            }
            if (pObj->mMode == 0
                    ? pObj->mpEntries[pObj->mMode].mUnkC >=
                          pObj->mpEntries[pObj->mMode].mUnk10 - 1
                    : 1) {
                fn_801DE958(pObj->mpPlayerSelect, 1, 0, 0);
            }
        }
    } else {
        fn_801DEC00(pObj->mpPlayerSelect, 0);
        fn_801E02B0(pObj, -1);

        int idx;
        switch (pObj->mMode) {
        case 0:
            idx = 0;
            break;
        case 1:
            idx = 1;
            break;
        case 2: {
            EGG::CoreController* pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
            idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }

        if (pObj->mpEntries[idx].mUnk10 > 1) {
            if (v2 != 0) {
                fn_801DE958(pObj->mpPlayerSelect, 1, 1, 0);
            }
            if (pObj->mMode == 0
                    ? pObj->mpEntries[pObj->mMode].mUnkC == 0
                    : 1) {
                fn_801DE958(pObj->mpPlayerSelect, 0, 0, 0);
            }
        }
    }

    pObj->mState = 4;
}
