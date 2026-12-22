// Behaviour-equivalent tier: the player-select scene state machine.
#include <types.h>

#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

#include <egg/core/eggController.h>

struct CoreControllerSub {
    u8 unk00[0x4];    // at 0x0
    s32 mChannelID;   // at 0x4
};

struct SystemWinMgrSub {
    u8 unk00[0x90];   // at 0x0
    s32 mUnk90;       // at 0x90
};

extern "C" EGG::CoreControllerMgr* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void* lbl_804BF5A0;

extern "C" void fn_801C8A08(void* pCursor, void* pPane);
extern "C" void fn_801CA3DC(void* pObj, void* pPane);
extern "C" void fn_801D67A8(void* pMenu);
extern "C" void fn_801D67BC(void* pMenu, int player);
extern "C" int fn_801D71E0(void* pMenu);
extern "C" void fn_801D930C(void* pMgr, int flag);
extern "C" int fn_801D9598(void* pMgr, s32 channel);
extern "C" int fn_801D95A8(void* pMgr, s32 channel);
extern "C" void fn_801D95D8(void* pMgr, s32 channel);
extern "C" int fn_801DED6C(void* pSelect);
extern "C" int fn_801DEEAC(void* pSelect);
extern "C" int fn_801DE760(void* pSelect);
extern "C" void fn_801DE790(void* pSelect);
extern "C" void fn_801DE840(void* pSelect, int forward);
extern "C" void fn_801DE958(void* pSelect, int idx, int a, int b);
extern "C" void* fn_801DEFF0(void* pSelect, int idx);
extern "C" void fn_801DF0A4(void* pSelect, int idx, int a, int b);
extern "C" int fn_801DF184(void* pSelect);
extern "C" void fn_801DF1B4(void* pSelect);
extern "C" void fn_801DF984(RPSportsObj* pObj, int sel, void* pPos);
extern "C" void fn_801E05A8(RPSportsObj* pObj, int arg1, int arg2);
extern "C" void fn_801E06D8(RPSportsObj* pObj, u8 flag1, u8 flag2);
extern "C" void fn_801E12E8(RPSportsObj* pObj, u8* pFlag1, u8* pFlag2);
extern "C" void fn_801E162C(RPSportsObj* pObj, int arg);
extern "C" void fn_801E1708(RPSportsObj* pObj, int arg);
extern "C" void fn_801E1880(RPSportsObj* pObj);
extern "C" void fn_801E1A2C(RPSportsObj* pObj);
extern "C" void fn_801E1BD8(RPSportsObj* pObj);
extern "C" void fn_801E1D14(RPSportsObj* pObj);
extern "C" void fn_801E1EE8(RPSportsObj* pObj);
extern "C" void fn_801E218C(RPSportsObj* pObj, int arg);

/**
 * @brief Advances the player-select scene state machine
 *
 * @param pObj Scene object
 * @param arg Whether the state update is active
 */
extern "C" void fn_801E23B0(RPSportsObj* pObj, int arg) {
    int state = pObj->mState;

    if (state == 0) {
        fn_801E218C(pObj, arg);
    } else if (arg != 0) {
        if (state == 1) {
            u8 flags[2];
            flags[0] = 1;
            flags[1] = 0;

            fn_801E12E8(pObj, &flags[0], &flags[1]);
            fn_801E06D8(pObj, flags[0], flags[1]);
        } else if (state == 2) {
            if (fn_801DED6C(pObj->mpPlayerSelect) != 0) {
                fn_801DF0A4(pObj->mpPlayerSelect, pObj->mSel, 2, 0);

                int sel = pObj->mSel;
                if ((u32)(sel - 3) <= 1) {
                    fn_801DF984(pObj, sel, NULL);
                }
                pObj->mState = 3;
            }
        } else if (state == 3) {
            fn_801E1EE8(pObj);
        } else if (state == 4) {
            fn_801E1D14(pObj);
        } else if (state == 5) {
            if (fn_801DEEAC(pObj->mpPlayerSelect) != 0) {
                pObj->mState = 1;
            }
        } else if (state == 6) {
            if (fn_801DEEAC(pObj->mpPlayerSelect) != 0) {
                fn_801D930C(pObj->mpKokeshiMgr, 0);

                {
                    int idx;
                    if (pObj->mMode == 0) {
                        idx = 0;
                    } else if (pObj->mMode == 1) {
                        idx = 1;
                    } else if (pObj->mMode == 2) {
                        idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                                   ->getNthController(pObj->mChannel))
                                  ->mChannelID +
                              2;
                    } else {
                        idx = 1;
                    }
                    if (pObj->mpEntries[idx].mUnk10 == 1) {
                        fn_801DE958(pObj->mpPlayerSelect, 1, 0, 1);
                    }
                }

                {
                    int idx;
                    if (pObj->mMode == 0) {
                        idx = 0;
                    } else if (pObj->mMode == 1) {
                        idx = 1;
                    } else if (pObj->mMode == 2) {
                        idx = ((CoreControllerSub*)sInstance__Q23EGG17CoreControllerMgr
                                   ->getNthController(pObj->mChannel))
                                  ->mChannelID +
                              2;
                    } else {
                        idx = 1;
                    }
                    if (pObj->mpEntries[idx].mUnk10 == 1) {
                        fn_801DE958(pObj->mpPlayerSelect, 1, 0, 1);
                    }
                }

                fn_801DE958(pObj->mpPlayerSelect, 1, 0, 0);
                fn_801DE958(pObj->mpPlayerSelect, 0, 0, 0);
                pObj->mState = 7;
            }
        } else if (state == 7) {
            fn_801E1BD8(pObj);
        } else if (state == 8) {
            if (fn_801DE760(pObj->mpPlayerSelect) == 0) {
                fn_801DE790(pObj->mpPlayerSelect);

                EGG::CoreController* pCtrl =
                    sInstance__Q23EGG17CoreControllerMgr->getNthController(
                        pObj->mChannel);

                if (((RPSysCoreController*)pCtrl)->isCoreBaseDevice()) {
                    pCtrl = sInstance__Q23EGG17CoreControllerMgr
                                ->getNthController(pObj->mChannel);
                    fn_801D95D8(pObj->mpKokeshiMgr,
                                ((CoreControllerSub*)pCtrl)->mChannelID);
                }
                pObj->mState = 9;
            }
        } else if (state == 9) {
            EGG::CoreController* pCtrl = sInstance__Q23EGG17CoreControllerMgr
                                             ->getNthController(pObj->mChannel);
            s32 channel = ((CoreControllerSub*)pCtrl)->mChannelID;
            pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(
                pObj->mChannel);

            if (!((RPSysCoreController*)pCtrl)->isCoreBaseDevice() ||
                fn_801D95A8(pObj->mpKokeshiMgr, channel) != 0) {
                fn_801DE840(pObj->mpPlayerSelect, 0);
                pObj->mState = 0xA;
            }
        } else if (state == 0xA) {
            if (fn_801DE760(pObj->mpPlayerSelect) == 0) {
                EGG::CoreController* pCtrl = sInstance__Q23EGG17CoreControllerMgr
                                                 ->getNthController(pObj->mChannel);
                s32 channel = ((CoreControllerSub*)pCtrl)->mChannelID;
                pCtrl = sInstance__Q23EGG17CoreControllerMgr->getNthController(
                    pObj->mChannel);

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
        } else if (state == 0xC) {
            fn_801E1A2C(pObj);
        } else if (state == 0xD) {
            fn_801E1880(pObj);
        } else if (state == 0xE) {
            if (fn_801DEEAC(pObj->mpPlayerSelect) != 0) {
                fn_801D930C(pObj->mpKokeshiMgr, 0);
                fn_801D67A8(pObj->mpMenuFrame);
                fn_801DF1B4(pObj->mpPlayerSelect);
                pObj->mState = 0xF;
            }
        } else if (state == 0xF) {
            if (fn_801DF184(pObj->mpPlayerSelect) == 0) {
                pObj->mState = 0x10;
            }
        } else if (state == 0x11) {
            if (fn_801D71E0(pObj->mpMenuFrame) != 0) {
                fn_801D930C(pObj->mpKokeshiMgr, 0);
                fn_801D67A8(pObj->mpMenuFrame);
                fn_801DF1B4(pObj->mpPlayerSelect);
                pObj->mState = 0x12;
            }
        } else if (state == 0x12) {
            if (fn_801DF184(pObj->mpPlayerSelect) == 0) {
                pObj->mState = 0x13;
            }
        } else if (state == 0x14) {
            int sub = pObj->mSubState;
            int win = ((SystemWinMgrSub*)lbl_804BF5A0)->mUnk90;

            if (sub == 2 || sub == 4) {
                if (win == 6) {
                    fn_801E162C(pObj, 1);
                }
            } else if (win == 4 || win == 2) {
                fn_801E162C(pObj, 1);
            } else if (win == 5 || win == 3) {
                fn_801E162C(pObj, 0);
            }
        }
    }

    pObj->mpPlayerSelect->calc();

    int prevSel = pObj->mPrevSel;
    if (prevSel >= 0 && prevSel < 0xF) {
        void* pPane = fn_801DEFF0(pObj->mpPlayerSelect, prevSel);
        fn_801C8A08(pObj->mpUnk30, pPane);
    }

    int sel = pObj->mSel;
    if (sel >= 0 && sel <= 2) {
        void* pPane = fn_801DEFF0(pObj->mpPlayerSelect, sel);
        fn_801CA3DC(pObj->mpUnk34, pPane);
    }
}
