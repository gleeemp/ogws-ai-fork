#include <types.h>

#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <egg/core/eggController.h>
#include <egg/math/eggVector.h>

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

struct PlayerMgrSub {
    u8 pad00[0x8];
    s32 mPlayerNum; // at 0x8
    s32 mRemoteNum; // at 0xC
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
extern "C" void fn_801DFBF0(RPSportsObj* pObj, int arg0, int arg1);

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

struct CursorPos {
    int x;
    int y;
};

extern "C" void fn_801CB0B8(void* pObj, int arg);
extern "C" void fn_801D6718(void* pObj, void* pMsg, int id, int arg3, void* pData);
extern "C" void fn_801D7210(void* pObj, int arg);
extern "C" int fn_801D7374(void* pObj);
extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;
extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" const char lbl_803863F0[];
extern "C" const s32 lbl_80386100[][0xF][4];
extern "C" u32 lbl_804BDC90[2];
extern "C" void* fn_801D92E4(void* pObj, int idx, int id);
extern "C" bool fn_801E0048(RPSportsObj* pObj, int arg);
extern "C" void fn_801DF984(RPSportsObj* pObj, int idx, void* pos);
extern "C" int fn_801C9764(void* pObj);
extern "C" void fn_801E1708(RPSportsObj* pObj, int arg);

/**
 * @brief Handles the player-select cursor input and updates the selected entry
 *
 * @param pObj Object
 * @param arg1 First flag from fn_801E12E8
 * @param arg2 Second flag from fn_801E12E8
 */
// TODO(fork): 99.56% registers: the instruction stream is retail's,
// including the length; what is left is which callee-saved register the
// entry index and the sound call's speaker-flag/id pair land in.
extern "C" void fn_801E06D8(RPSportsObj* pObj, u8 arg1, u8 arg2) {
    u32 masks[4] = {
        WPAD_BUTTON_UP | WPAD_BUTTON_MINUS,
        WPAD_BUTTON_RIGHT | WPAD_BUTTON_A,
        WPAD_BUTTON_DOWN | WPAD_BUTTON_1,
        WPAD_BUTTON_LEFT | WPAD_BUTTON_B,
    };
    for (int i = 0; i < 4; i++) {
        RPSysCoreController* pCtrl = (RPSysCoreController*)
            sInstance__Q23EGG17CoreControllerMgr->getNthController(pObj->mChannel);
        if (!(pCtrl->mCursorHold & masks[i])) {
            continue;
        }
        if (fn_801C9764(pObj->mpUnk30) != 0) {
            int entry = lbl_80386100[pObj->mMode][pObj->mSel][i];
            if (fn_801E0048(pObj, entry) != 0) {
                if (pObj->mSel != entry && entry != 3 && entry != 4) {
                    fn_801DF984(pObj, entry, NULL);
                }
                if ((u32)(entry - 3) <= 1) {
                    pObj->mSel = entry;
                    for (int j = 0; j < 0xF; j++) {
                        fn_801DF0A4(pObj->mpPlayerSelect, j, 0, 0);
                    }
                    fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 1, 0);
                    fn_801C9778(pObj->mpUnk30, 0);
                    pObj->mState = 2;
                } else if (pObj->mSel < 3 && entry > 4) {
                    int sel = fn_801DFEC4(pObj);
                    pObj->mSel = sel;
                    pObj->mPrevSel = sel;
                } else {
                    pObj->mSel = entry;
                    pObj->mPrevSel = entry;
                }
            }
        } else {
            pObj->mSel = pObj->mPrevSel;
            if (arg1 != 0) {
                fn_801C9778(pObj->mpUnk30, 1);
                for (int j = 0; j < 0xF; j++) {
                    fn_801DF0A4(pObj->mpPlayerSelect, j, 0, 0);
                }
                fn_801DF0A4(pObj->mpPlayerSelect, pObj->mPrevSel, 1, 0);
                fn_801DF984(pObj, pObj->mPrevSel, NULL);
            }
        }
        if (pObj->mSel >= 0 && pObj->mSel <= 2) {
            fn_801CB0B8(pObj->mpUnk34, 1);
        } else {
            fn_801CB0B8(pObj->mpUnk34, 0);
        }
        if (pObj->mSel >= 5 && pObj->mSel <= 0xE) {
            int idx;
            switch (pObj->mMode) {
            case 0:
                idx = 0;
                break;
            case 1:
                idx = 1;
                break;
            case 2: {
                idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                           ->getNthController(pObj->mChannel))
                      ->mChannelID + 2;
                break;
            }
            default:
                idx = 1;
                break;
            }
            fn_801D6718(pObj->mpMenuFrame, pObj->mpMessage, 0x1C7, 0,
                        fn_801D92E4(pObj->mpKokeshiMgr, idx,
                                    fn_801DFFE0(pObj, idx)));
        } else {
            fn_801D6718(pObj->mpMenuFrame, pObj->mpMessage, 0x1C7, 0,
                        lbl_804BDC90);
        }
        return;
    }

    if ((arg1 == 0 && arg2 == 0) || fn_801C9764(pObj->mpUnk30) != 0) {
        if (pObj->mSel >= 0 && pObj->mSel <= 2) {
            fn_801CB0B8(pObj->mpUnk34, 1);
        } else {
            fn_801CB0B8(pObj->mpUnk34, 0);
        }
        if (pObj->mSel >= 5 && pObj->mSel <= 0xE) {
            int idx;
            switch (pObj->mMode) {
            case 0:
                idx = 0;
                break;
            case 1:
                idx = 1;
                break;
            case 2: {
                idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                           ->getNthController(pObj->mChannel))
                      ->mChannelID + 2;
                break;
            }
            default:
                idx = 1;
                break;
            }
            fn_801D6718(pObj->mpMenuFrame, pObj->mpMessage, 0x1C7, 0,
                        fn_801D92E4(pObj->mpKokeshiMgr, idx,
                                    fn_801DFFE0(pObj, idx)));
        } else {
            fn_801D6718(pObj->mpMenuFrame, pObj->mpMessage, 0x1C7, 0,
                        lbl_804BDC90);
        }
    } else {
        fn_801CB0B8(pObj->mpUnk34, 0);
        fn_801D6718(pObj->mpMenuFrame, pObj->mpMessage, 0x1C7, 0,
                    lbl_804BDC90);
    }

    if (((RPSysCoreController*)sInstance__Q23EGG17CoreControllerMgr
             ->getNthController(pObj->mChannel))
            ->mCoreStatus[0].trig &
        0x1400) {
        if (fn_801D7374(pObj->mpMenuFrame) != 0) {
            for (int j = 0; j < 0xF; j++) {
                fn_801DF0A4(pObj->mpPlayerSelect, j, 0, 0);
            }
            fn_801D7210(pObj->mpMenuFrame,
                        spInstance__14RPSysPlayerMgr->getSpeakerFlag(
                            pObj->mPlayer));
            fn_801C9778(pObj->mpUnk30, 0);
            fn_801CB0B8(pObj->mpUnk34, 0);
            pObj->mState = 0x11;
        }
    } else if (((RPSysCoreController*)sInstance__Q23EGG17CoreControllerMgr
                    ->getNthController(pObj->mChannel))
                   ->mCoreStatus[0].trig &
               0x800) {
        if (fn_801C9764(pObj->mpUnk30) != 0 || arg1 == 0) {
            if (arg2 != 0) {
                if (fn_801D7374(pObj->mpMenuFrame) != 0) {
                    fn_801D7210(pObj->mpMenuFrame,
                                spInstance__14RPSysPlayerMgr->getSpeakerFlag(
                                    pObj->mPlayer));
                    fn_801C9778(pObj->mpUnk30, 0);
                    pObj->mState = 0x11;
                }
            } else if (pObj->mSel < 3) {
                fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);
                spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
                    "RP_COMMON_SE_KEY_A_03_CTSP",
                    spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer));
                spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
                    "RP_COMMON_SE_KEY_A_03_TVSP",
                    spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer));
                if (pObj->mSel == pObj->mMode) {
                    int idx;
                    switch (pObj->mMode) {
                    case 0:
                        idx = 0;
                        break;
                    case 1:
                        idx = 1;
                        break;
                    case 2: {
                        idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                                ->getNthController(pObj->mChannel))->mChannelID + 2;
                        break;
                    }
                    default:
                        idx = 1;
                        break;
                    }
                    if (pObj->mpEntries[idx].mActive != 0) {
                        if (pObj->mpEntries[idx].mUnk8 == 0) {
                            if (pObj->mSel == 0) {
                                fn_801E1708(pObj, 3);
                            } else {
                                fn_801E1708(pObj, 2);
                            }
                        } else {
                            pObj->mState = 5;
                        }
                    } else {
                        fn_801C9778(pObj->mpUnk30, 0);
                        pObj->mState = 6;
                    }
                } else {
                    fn_801DF0A4(pObj->mpPlayerSelect, pObj->mMode, 0, 1);
                    pObj->mMode = pObj->mSel;
                    fn_801C9778(pObj->mpUnk30, 0);
                    pObj->mState = 6;
                }
            } else if (pObj->mSel < 5) {
                fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);
                fn_801DF984(pObj, pObj->mSel, NULL);
                pObj->mState = 3;
            } else if (pObj->mSel < 0xF) {
                // The mode-to-index switch is written out in both arms: the
                // retail code keeps two copies of it, one per mode path.
                if (pObj->mMode == 0) {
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
                            idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                                    ->getNthController(pObj->mChannel))->mChannelID + 2;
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
                    if (ret != 0) {
                        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
                            "RP_COMMON_SE_KEY_NG_01_CTSP",
                            spInstance__14RPSysPlayerMgr->getSpeakerFlag(
                                pObj->mPlayer));
                        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
                            "RP_COMMON_SE_KEY_NG_01_TVSP",
                            spInstance__14RPSysPlayerMgr->getSpeakerFlag(
                                pObj->mPlayer));
                    } else {
                        fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);
                        fn_801C9778(pObj->mpUnk30, 0);
                        fn_801DFBF0(pObj, pObj->mPlayer, pObj->mSel);
                        pObj->mState = 0xE;
                    }
                } else {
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
                            idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                                    ->getNthController(pObj->mChannel))->mChannelID + 2;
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
                    if (ret != 0) {
                        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
                            "RP_COMMON_SE_KEY_NG_01_CTSP",
                            spInstance__14RPSysPlayerMgr->getSpeakerFlag(
                                pObj->mPlayer));
                        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
                            "RP_COMMON_SE_KEY_NG_01_TVSP",
                            spInstance__14RPSysPlayerMgr->getSpeakerFlag(
                                pObj->mPlayer));
                    } else {
                        BOOL bNotSameParty;
                        if (spInstance__17RPSysProjectLocal->mPack ==
                                RPSysSceneCreator::EPackID_PartyPack &&
                            ((PlayerMgrSub*)spInstance__14RPSysPlayerMgr)->mPlayerNum == 2 &&
                            ((PlayerMgrSub*)spInstance__14RPSysPlayerMgr)->mRemoteNum == 2) {
                            bNotSameParty = FALSE;
                        } else {
                            bNotSameParty = TRUE;
                        }
                        if (bNotSameParty) {
                            fn_801E1708(pObj, 1);
                        } else {
                            fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);
                            fn_801C9778(pObj->mpUnk30, 0);
                            fn_801DFBF0(pObj, pObj->mPlayer, pObj->mSel);
                            pObj->mState = 0xE;
                        }
                    }
                }
            }
        }
    }

    BOOL bNoSelection = arg2 != 0 || fn_801C9764(pObj->mpUnk30) == 0;
    if (bNoSelection) {
        fn_801CB0B8(pObj->mpUnk34, 0);
    } else if (pObj->mSel >= 0 && pObj->mSel <= 2) {
        fn_801CB0B8(pObj->mpUnk34, 1);
    } else {
        fn_801CB0B8(pObj->mpUnk34, 0);
    }
}

extern "C" int fn_801DF0B4(void* pObj, int idx, void* pos);
extern "C" bool fn_801E0048(RPSportsObj* pObj, int arg);
extern "C" void fn_801DF984(RPSportsObj* pObj, int idx, void* pos);
extern "C" int fn_801C9764(void* pObj);
extern "C" int fn_801D72EC(void* pObj, const void* pPos);
extern "C" void fn_801D7220(void* pObj, int a, int b);

/**
 * @brief Tracks the entry under the player's cursor and reports the selection
 */
extern "C" void fn_801E12E8(RPSportsObj* pObj, u8* pFlag1, u8* pFlag2) {
    CursorPos pos = *(CursorPos*)&spInstance__18RPSysCursorDrawMgr->getPlayerCursorPos(
        (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);
    int found = -1;

    for (int i = 0; i < 0xF; i++) {
        if (fn_801E0048(pObj, i)) {
            if (fn_801DF0B4(pObj->mpPlayerSelect, i, &pos) && *pFlag1 != 0) {
                *pFlag1 = 0;
                found = i;
                pObj->mSel = i;

                int ret;
                if (i >= 5 && i < 0xF) {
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
                            sInstance__Q23EGG17CoreControllerMgr->getNthController(
                                pObj->mChannel);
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
                    fn_801DF0A4(pObj->mpPlayerSelect, i, 1, 0);
                }
            } else if (i == pObj->mSel && fn_801C9764(pObj->mpUnk30)) {
                int sel = pObj->mSel;
                int ret;
                if (sel >= 5 && sel < 0xF) {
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
                            sInstance__Q23EGG17CoreControllerMgr->getNthController(
                                pObj->mChannel);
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
                    fn_801DF0A4(pObj->mpPlayerSelect, i, 1, 0);
                }
            } else {
                fn_801DF0A4(pObj->mpPlayerSelect, i, 0, 0);
            }
        } else {
            fn_801DF0A4(pObj->mpPlayerSelect, i, 0, 0);
        }
    }

    if (fn_801D72EC(pObj->mpMenuFrame, &pos) != 0) {
        *pFlag1 = 0;
        found = 0xF;
        *pFlag2 = 1;
        fn_801D7220(pObj->mpMenuFrame, 1, -1);
    } else {
        fn_801D7220(pObj->mpMenuFrame, 0, -1);
    }
    if (*pFlag1 == 0) {
        fn_801C9778(pObj->mpUnk30, 0);
    }

    int sel = pObj->mSel;
    if (sel != 3 && sel != 4) {
        pObj->mPrevSel = sel;
    }

    if (found >= 0 && found != pObj->mUnk14) {
        EGG::CoreController* pCtrl =
            sInstance__Q23EGG17CoreControllerMgr->getNthController(
                spInstance__18RPSysCursorDrawMgr->getPlayerCursorChannel(
                    (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer));
        ((RPSysCoreController*)pCtrl)
            ->rumble(RPSysCoreController::ERumblePattern_Cursor);

        if (pObj->mSel != 3 && pObj->mSel != 4) {
            fn_801DF984(pObj, pObj->mSel, &pos);
        } else {
            fn_801DF984(pObj, 5, &pos);
        }
    }
    pObj->mUnk14 = found;
}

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

extern "C" void fn_801A20F4(RPSysSystemWinMgr* pMenu, int player);

extern "C" void fn_801E1708(RPSportsObj* pObj, int arg) {
    RPSysSystemWinMgr* pMenu = RPSysSystemWinMgr::instance();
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
extern "C" void fn_801D996C(void* pObj, int source, int slot);
extern "C" nw4r::lyt::Pane* fn_801DE704(void* pObj, int idx);
extern "C" nw4r::lyt::Pane* fn_801DE6A8(void* pObj, int idx);
extern "C" void fn_801D99C8(void* pObj, void* first, void* second,
                           int source, int slot);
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
 * @brief Moves the digits of the measured weight by one step
 */
extern "C" void fn_801E02B0(RPSportsObj* pObj, int arg) {
    if (pObj->mMode == 0) {
        int end;
        int i = 0;
        int cur = pObj->mpEntries[pObj->mMode].mUnk4;
        int max = pObj->mpEntries[pObj->mMode].mUnk14;
        int limit = pObj->mpEntries[pObj->mMode].mUnk8;

        if (arg == -1) {
            end = cur + max;
            cur -= 10;
            pObj->mpEntries[pObj->mMode].mUnk4 = cur;
            pObj->mpEntries[pObj->mMode].mUnk14 = 10;
            pObj->mpEntries[pObj->mMode].mUnkC =
                pObj->mpEntries[pObj->mMode].mUnkC - 1;
        } else if (arg == 1) {
            if (cur + 0x14 < limit) {
                limit = cur + 0x14;
            }
            pObj->mpEntries[pObj->mMode].mUnk4 = cur + 10;
            pObj->mpEntries[pObj->mMode].mUnk14 = limit - 0xA - cur;
            end = limit;
            pObj->mpEntries[pObj->mMode].mUnkC =
                pObj->mpEntries[pObj->mMode].mUnkC + 1;
        } else {
            end = cur + max;
            for (int j = 0; j < cur; j++) {
                fn_801D996C(pObj->mpKokeshiMgr, pObj->mMode, j);
            }
            for (int j = end; j < limit; j++) {
                fn_801D996C(pObj->mpKokeshiMgr, pObj->mMode, j);
            }
        }

        while (cur < end) {
            nw4r::lyt::Pane* pos = fn_801DE704(pObj->mpPlayerSelect, i);
            nw4r::lyt::Pane* val = fn_801DE6A8(pObj->mpPlayerSelect, i);
            fn_801D99C8(pObj->mpKokeshiMgr, pos, val, pObj->mMode, cur);
            i++;
            cur++;
        }
    } else if (pObj->mMode == 1) {
        pObj->mpEntries[pObj->mMode].mUnk4 = 0;
        int i = 0;

        for (int j = 1; j < 4; j++) {
            nw4r::lyt::Pane* pos = fn_801DE704(pObj->mpPlayerSelect, j);
            nw4r::lyt::Pane* val = fn_801DE6A8(pObj->mpPlayerSelect, j);
            fn_801D99C8(pObj->mpKokeshiMgr, pos, val, pObj->mMode, i);
            i++;
        }
        for (int j = 6; j < 9; j++) {
            nw4r::lyt::Pane* pos = fn_801DE704(pObj->mpPlayerSelect, j);
            nw4r::lyt::Pane* val = fn_801DE6A8(pObj->mpPlayerSelect, j);
            fn_801D99C8(pObj->mpKokeshiMgr, pos, val, pObj->mMode, i);
            i++;
        }
    } else {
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
                sInstance__Q23EGG17CoreControllerMgr->getNthController(
                    pObj->mChannel);
            idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
            break;
        }
        default:
            idx = 1;
            break;
        }

        pObj->mpEntries[idx].mUnk4 = 0;
        for (int i = 0; i < pObj->mpEntries[idx].mUnk8; i++) {
            nw4r::lyt::Pane* pos = fn_801DE704(pObj->mpPlayerSelect, i);
            nw4r::lyt::Pane* val = fn_801DE6A8(pObj->mpPlayerSelect, i);
            fn_801D99C8(pObj->mpKokeshiMgr, pos, val, idx, i);
        }
    }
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

extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;
extern "C" void fn_801DF338(void* pLyt, void* pMessage, int player, int flag);
extern "C" void fn_801DF264(void* pLyt, void* pMessage);
extern "C" void fn_801D95E0(void* pMgr, int channel);

/**
 * @brief Sets up the page counts of the two player select entries
 *
 * @param pObj Player select object
 */
// fabricated
static inline void InitEntries(RPSportsObj* pObj) {
    // Entry indices (fabricated: the original enum's name is unknown)
    enum EEntry {
        EEntry_0 = 0,
        EEntry_1 = 1,
    };
    EEntry i = EEntry_0;
    pObj->mpEntries[i].mActive = 1;
    pObj->mpEntries[i].mUnk4 = 0;
    pObj->mpEntries[i].mUnk8 = ((u8*)pObj->mpKokeshiMgr)[0x53];
    pObj->mpEntries[i].mUnkC = 0;
    pObj->mpEntries[i].mUnk10 = (pObj->mpEntries[i].mUnk8 - 1) / 10 + 1;
    pObj->mpEntries[i].mUnk14 =
        pObj->mpEntries[i].mUnk8 < 10 ? pObj->mpEntries[i].mUnk8 : 10;

    i = EEntry_1;
    pObj->mpEntries[i].mActive = 1;
    pObj->mpEntries[i].mUnk4 = 0;
    pObj->mpEntries[i].mUnk8 = ((u8*)pObj->mpKokeshiMgr)[0x54];
    pObj->mpEntries[i].mUnkC = 0;
    pObj->mpEntries[i].mUnk10 = 1;
    pObj->mpEntries[i].mUnk14 = ((u8*)pObj->mpKokeshiMgr)[0x54];
}

/**
 * @brief Sets up the player select entries for the current player
 */
extern "C" void fn_801E2970(RPSportsObj* pObj, int channel) {
    pObj->mPlayer = channel;
    pObj->mChannel = spInstance__14RPSysPlayerMgr->getChannel(channel);

    InitEntries(pObj);

    fn_801E01E4(pObj);

    pObj->mState = 0;
    pObj->mSubState = 0;
    pObj->mUnk14 = 0xF;
    fn_801D7220(pObj->mpMenuFrame, 0, -1);
    pObj->mpUnk30->reset();
    pObj->mpUnk34->reset();
    pObj->mpPlayerSelect->reset();

    fn_801DF338(pObj->mpPlayerSelect, pObj->mpMessage, pObj->mPlayer,
                spInstance__14RPSysPlayerMgr->getPlayerNum() - 1 == 0);
    fn_801DF0A4(pObj->mpPlayerSelect, pObj->mMode, 2, 1);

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

    if (pObj->mpEntries[idx].mUnk10 > 1) {
        fn_801DE958(pObj->mpPlayerSelect, 1, 1, 0);
    }

    fn_801DF264(pObj->mpPlayerSelect, pObj->mpMessage);
    fn_801E02B0(pObj, 0);
    fn_801D930C(pObj->mpKokeshiMgr, 1);
    fn_801D95E0(pObj->mpKokeshiMgr, pObj->mPlayer);
}

extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" nw4r::lyt::Pane* fn_801DEFF0(void* pThis, s32 idx);
extern "C" const char lbl_803863F0[];

/**
 * @brief Pane object returned by fn_801DEFF0, as seen by this unit
 *
 * @note Offsets read from this unit's target code; the name is a placeholder.
 */
// fabricated: only the two fields read here are known
struct Unk801DF984Pane {
    char unk00[0x90];         // at 0x0
    f32 mUnk90;               // at 0x90
    char unk94[0xA0 - 0x94];   // at 0x94
    f32 mUnkA0;               // at 0xA0
};

// TODO(fork): 99.65% registers: every instruction is right; the two sound-start
// calls keep the speaker flag in r29 and the sound id in r28 where retail has
// the flag in r28 and the id in r29.
/**
 * @brief Plays the cursor sound effect at the player's cursor position
 *
 * @param pObj Object
 * @param idx Entry index
 * @param pPos Cursor position, or NULL to read it from the layout
 */
extern "C" void fn_801DF984(RPSportsObj* pObj, int idx, void* pPos) {
    nw4r::math::VEC2* pVec = (nw4r::math::VEC2*)pPos;
    EGG::Vector2f pos;
    if (pVec != NULL) {
        pos.x = pVec->x / (f32)(u16)((u32)RPGrpScreen::GetSizeXMax() >> 1);
        pos.y = pVec->y / (f32)(u16)((u32)RPGrpScreen::GetSizeYMax() >> 1);
    } else {
        Unk801DF984Pane* pPane =
            (Unk801DF984Pane*)fn_801DEFF0(pObj->mpPlayerSelect, idx);
        pos.set(pPane->mUnk90 / (f32)(u16)((u32)RPGrpScreen::GetSizeXMax() >> 1),
                pPane->mUnkA0 / (f32)(u16)((u32)RPGrpScreen::GetSizeYMax() >> 1));
    }

    if (idx < 3) {
        spInstance__13RPSndAudioMgr->startPointCursorSe(
            lbl_803863F0 + 0x52, pos, 0.5f, 0);
    } else if (idx < 5) {
        u32 flag = spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer);
        const char* name = lbl_803863F0 + 0x6D;
        RPSndAudioMgr* pMgr = spInstance__13RPSndAudioMgr;
        pMgr->startSystemSeWithRemote(name, flag);
        flag = spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer);
        name = lbl_803863F0 + 0x88;
        pMgr = spInstance__13RPSndAudioMgr;
        pMgr->startSystemSeWithRemote(name, flag);
    } else {
        spInstance__13RPSndAudioMgr->startPointCursorSe(
            lbl_803863F0 + 0xA3, pos, 0.5f, 0);
    }
}

extern "C" void fn_801DE594(void* pOut, void* pThis, s32 idx);

/**
 * @brief Plays the Mii selection effect and sound
 *
 * @param pObj Object
 * @param arg0 Player index
 * @param arg1 Selected entry
 */
// TODO(fork): 99.08% registers: the audio locals keep rotated callee-saved
// registers; every instruction and relocation matches.
extern "C" void fn_801DFBF0(RPSportsObj* pObj, int arg0, int arg1) {
    const char* names[4] = {
        "Seq_choice_mii_blue",
        "Seq_choice_mii_red",
        "Seq_choice_mii_green",
        "Seq_choice_mii_yellow",
    };
    RPSysEffect effect(names[arg0], 3, 0);

    effect.create();

    nw4r::math::_VEC2 pos;
    fn_801DE594(&pos, pObj->mpPlayerSelect, arg1);

    f32 x;
    f32 y = pos.y;
    x = pos.x;
    nw4r::math::_VEC3 vec;
    vec.x = x;
    vec.y = y;
    vec.z = 0.0f;
    effect.setPos(*(const nw4r::math::VEC3*)&vec);
    effect.update();

    const char* pName;
    RPSndAudioMgr* pMgr;
    u32 flag;
    flag = spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer);
    pName = lbl_803863F0 + 0xBE;
    pMgr = spInstance__13RPSndAudioMgr;
    pMgr->startSystemSeWithRemote(pName, flag);
    flag = spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer);
    pName = lbl_803863F0 + 0xD9;
    pMgr = spInstance__13RPSndAudioMgr;
    pMgr->startSystemSeWithRemote(pName, flag);
}

extern "C" RPSysSystemWinMgr* spInstance__17RPSysSystemWinMgr;
extern "C" int fn_801DED6C(void* pObj);
extern "C" int fn_801DE760(void* pObj);
extern "C" void fn_801DE790(void* pObj);
extern "C" void fn_801DF1B4(void* pObj);
extern "C" int fn_801D71E0(void* pObj);
extern "C" void fn_801D67A8(void* pObj);
extern "C" void fn_801D95D8(void* pObj, int arg);
extern "C" int fn_801D95A8(void* pObj, int arg);
extern "C" int fn_801D9598(void* pObj, int arg);
extern "C" void fn_801C8A08(void* pObj, void* pArg);
extern "C" void fn_801CA3DC(void* pObj, void* pArg);
extern "C" void fn_801E06D8(RPSportsObj* pObj, u8 arg1, u8 arg2);

/**
 * @brief Advances the player-select state machine one frame
 *
 * @param pObj Object
 * @param arg1 Whether the state machine runs this frame
 */
// TODO(fork): 99.13% registers: state 0x14 loads mResult a few instructions
// later than retail; its empty state 0x10 and 0x13 branches are what retail
// compares before falling to the tail.
extern "C" void fn_801E23B0(RPSportsObj* pObj, int arg1) {
    if (pObj->mState == 0) {
        fn_801E218C(pObj, arg1);
    } else if (arg1 != 0) {
        if (pObj->mState == 1) {
            u8 flag2;
            u8 flag1;
            flag1 = 1;
            flag2 = 0;
            fn_801E12E8(pObj, &flag1, &flag2);
            fn_801E06D8(pObj, flag1, flag2);
        } else if (pObj->mState == 2) {
            if (fn_801DED6C(pObj->mpPlayerSelect) != 0) {
                fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);
                if ((u32)(pObj->mSel - 3) <= 1) {
                    fn_801DF984(pObj, pObj->mSel, NULL);
                }
                pObj->mState = 3;
            }
        } else if (pObj->mState == 3) {
            fn_801E1EE8(pObj);
        } else if (pObj->mState == 4) {
            fn_801E1D14(pObj);
        } else if (pObj->mState == 5) {
            if (fn_801DEEAC(pObj->mpPlayerSelect) != 0) {
                pObj->mState = 1;
            }
        } else if (pObj->mState == 6) {
            if (fn_801DEEAC(pObj->mpPlayerSelect) != 0) {
                fn_801D930C(pObj->mpKokeshiMgr, 0);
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
                        sInstance__Q23EGG17CoreControllerMgr
                            ->getNthController(pObj->mChannel);
                    idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
                    break;
                }
                default:
                    idx = 1;
                    break;
                }
                if (pObj->mpEntries[idx].mUnk10 == 1) {
                    fn_801DE958(pObj->mpPlayerSelect, 1, 0, 1);
                }
                switch (pObj->mMode) {
                case 0:
                    idx = 0;
                    break;
                case 1:
                    idx = 1;
                    break;
                case 2: {
                    EGG::CoreController* pCtrl =
                        sInstance__Q23EGG17CoreControllerMgr
                            ->getNthController(pObj->mChannel);
                    idx = ((CoreControllerSub*)pCtrl)->mChannelID + 2;
                    break;
                }
                default:
                    idx = 1;
                    break;
                }
                if (pObj->mpEntries[idx].mUnk10 == 1) {
                    fn_801DE958(pObj->mpPlayerSelect, 1, 0, 1);
                }
                fn_801DE958(pObj->mpPlayerSelect, 1, 0, 0);
                fn_801DE958(pObj->mpPlayerSelect, 0, 0, 0);
                pObj->mState = 7;
            }
        } else if (pObj->mState == 7) {
            fn_801E1BD8(pObj);
        } else if (pObj->mState == 8) {
            if (fn_801DE760(pObj->mpPlayerSelect) == 0) {
                fn_801DE790(pObj->mpPlayerSelect);
                if (((RPSysCoreController*)
                         sInstance__Q23EGG17CoreControllerMgr
                             ->getNthController(pObj->mChannel))
                        ->isCoreBaseDevice()) {
                    EGG::CoreController* pCtrl =
                        sInstance__Q23EGG17CoreControllerMgr
                            ->getNthController(pObj->mChannel);
                    fn_801D95D8(pObj->mpKokeshiMgr,
                                ((CoreControllerSub*)pCtrl)->mChannelID);
                }
                pObj->mState = 9;
            }
        } else if (pObj->mState == 9) {
            EGG::CoreController* pCtrl =
                sInstance__Q23EGG17CoreControllerMgr->getNthController(
                    pObj->mChannel);
            int channel = ((CoreControllerSub*)pCtrl)->mChannelID;
            pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(
                pObj->mChannel);
            if (!((RPSysCoreController*)pCtrl)->isCoreBaseDevice() ||
                fn_801D95A8(pObj->mpKokeshiMgr, channel) != 0) {
                fn_801DE840(pObj->mpPlayerSelect, 0);
                pObj->mState = 0xA;
            }
        } else if (pObj->mState == 0xA) {
            if (fn_801DE760(pObj->mpPlayerSelect) == 0) {
                EGG::CoreController* pCtrl =
                    sInstance__Q23EGG17CoreControllerMgr->getNthController(
                        pObj->mChannel);
                int channel = ((CoreControllerSub*)pCtrl)->mChannelID;
                pCtrl = sInstance__Q23EGG17CoreControllerMgr
                            ->getNthController(pObj->mChannel);
                if (((RPSysCoreController*)pCtrl)->isCoreBaseDevice() &&
                    fn_801D9598(pObj->mpKokeshiMgr, channel) == 0) {
                    fn_801E05A8(pObj, 1, channel);
                    if (pObj->mpEntries[channel + 2].mUnk8 > 0) {
                        pObj->mState = 0xC;
                    } else {
                        fn_801E1708(pObj, 2);
                    }
                } else {
                    fn_801E1708(pObj, 4);
                }
            }
        } else if (pObj->mState == 0xC) {
            fn_801E1A2C(pObj);
        } else if (pObj->mState == 0xD) {
            fn_801E1880(pObj);
        } else if (pObj->mState == 0xE) {
            if (fn_801DEEAC(pObj->mpPlayerSelect) != 0) {
                fn_801D930C(pObj->mpKokeshiMgr, 0);
                fn_801D67A8(pObj->mpMenuFrame);
                fn_801DF1B4(pObj->mpPlayerSelect);
                pObj->mState = 0xF;
            }
        } else if (pObj->mState == 0xF) {
            if (fn_801DF184(pObj->mpPlayerSelect) == 0) {
                pObj->mState = 0x10;
            }
        } else if (pObj->mState == 0x10) {
            // retail compares state 0x10 and falls through to the tail
        } else if (pObj->mState == 0x11) {
            if (fn_801D71E0(pObj->mpMenuFrame) != 0) {
                fn_801D930C(pObj->mpKokeshiMgr, 0);
                fn_801D67A8(pObj->mpMenuFrame);
                fn_801DF1B4(pObj->mpPlayerSelect);
                pObj->mState = 0x12;
            }
        } else if (pObj->mState == 0x12) {
            if (fn_801DF184(pObj->mpPlayerSelect) == 0) {
                pObj->mState = 0x13;
            }
        } else if (pObj->mState == 0x13) {
            // retail compares state 0x13 and falls through to the tail
        } else if (pObj->mState == 0x14) {
            RPSysSystemWinMgr* pWin = spInstance__17RPSysSystemWinMgr;
            if (pObj->mSubState == 2 || pObj->mSubState == 4) {
                if (pWin->mResult == RPSysSystemWinMgr::RESULT_CONTINUE) {
                    fn_801E162C(pObj, 1);
                }
            } else if (pWin->mResult == RPSysSystemWinMgr::RESULT_4 ||
                       pWin->mResult == RPSysSystemWinMgr::RESULT_YES) {
                fn_801E162C(pObj, 1);
            } else if (pWin->mResult == RPSysSystemWinMgr::RESULT_5 ||
                       pWin->mResult == RPSysSystemWinMgr::RESULT_NO) {
                fn_801E162C(pObj, 0);
            }
        }
    }

    pObj->mpPlayerSelect->calc();
    if (pObj->mPrevSel >= 0 && pObj->mPrevSel < 0xF) {
        fn_801C8A08(pObj->mpUnk30,
                    fn_801DEFF0(pObj->mpPlayerSelect, pObj->mPrevSel));
    }
    if (pObj->mSel >= 0 && pObj->mSel <= 2) {
        fn_801CA3DC(pObj->mpUnk34,
                    fn_801DEFF0(pObj->mpPlayerSelect, pObj->mSel));
    }
}
