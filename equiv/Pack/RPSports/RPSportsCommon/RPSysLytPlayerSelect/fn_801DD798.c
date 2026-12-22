#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Functions defined in other units
extern "C" void fn_801C8A08(void* pObj, s32 value);
extern "C" void fn_801C9778(void* pObj, s32 value);
extern "C" void fn_801D70D8(void* pObj);
extern "C" void fn_801D715C(void* pObj);
extern "C" s32 fn_801D71E0(void* pObj);
extern "C" s32 fn_801DB49C(void* pObj);
extern "C" void fn_801DB4BC(void* pObj, s32 value);
extern "C" void fn_801DB5E4(void* pObj);
extern "C" s32 fn_801DB6CC(void* pObj);
extern "C" s32 fn_801DB768(void* pObj, s32 idx);
extern "C" s32 fn_801DB854(void* pObj, s32 idx, const void* pPos);
extern "C" void fn_801DB97C(void* pObj, s32 idx, s32 value);
extern "C" s32 fn_801DBBA4(void* pObj);
extern "C" void fn_801DBBD4(void* pObj);
extern "C" void fn_801DBC84(void* pObj, s32 idx, s32 value);
extern "C" void fn_801DC37C(RPSysLytPlayerSelect* pThis, s32 value);

// Functions defined in this unit
extern "C" void fn_801DC784(RPSysLytPlayerSelect* pThis, u8 a, u8 b);
extern "C" void fn_801DD0D0(RPSysLytPlayerSelect* pThis, u8* pA, u8* pB);
extern "C" void fn_801DD40C(RPSysLytPlayerSelect* pThis);
extern "C" void fn_801DD56C(RPSysLytPlayerSelect* pThis);

extern "C" const char lbl_803857F8[];
extern "C" RPSysSystemWinMgr* lbl_804BF5A0;

extern "C" void fn_801DD798(RPSysLytPlayerSelect* pThis, s32 arg) {
    if (pThis->mState != 8 && pThis->mState != 9 && pThis->mState != 10 &&
        pThis->mState != 11) {
        s32 count = 0;
        pThis->mUnk08 = pThis->mUnk0C;
        for (s32 i = 0; i < 4; i++) {
            if (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                     ->getNthController(i))
                    ->isCoreBaseDevice()) {
                fn_801DBC84(pThis->mpUnk24, i, 1);
                count++;
            } else {
                fn_801DBC84(pThis->mpUnk24, i, 0);
            }
        }
        pThis->mUnk0C = count;
    }

    if (pThis->mState == 0) {
        if (fn_801DBBA4(pThis->mpUnk24) == 0 && arg != 0) {
            u8 b;
            u8 a = 1;
            b = 0;
            fn_801DD0D0(pThis, &a, &b);
            if (a != 0 && b == 0) {
                fn_801C9778(pThis->mpUnk20, 1);
            }
            pThis->mState = 1;
        }
    } else if (arg != 0) {
        if (pThis->mState == 1) {
            u8 b;
            u8 a = 1;
            b = 0;
            fn_801DD0D0(pThis, &a, &b);
            fn_801DC784(pThis, a, b);
        } else if (pThis->mState == 2) {
            if (fn_801DB6CC(pThis->mpUnk24) != 0) {
                fn_801D70D8(pThis->mpUnk1C);
                fn_801DB4BC(pThis->mpUnk24, 1);
                RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                const char* pName = lbl_803857F8 + 0xD5;
                if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' &&
                      pName[8] == 'G' && pName[9] == 'M')) {
                    ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928, pName);
                }
                pThis->mState = 3;
            }
        } else if (pThis->mState == 3) {
            if (fn_801DB49C(pThis->mpUnk24) == 0) {
                EGG::Vector2f pos =
                    RPSysCursorDrawMgr::instance()->getActiveCursorPos();
                for (s32 i = 0; i < 5; i++) {
                    fn_801DB97C(pThis->mpUnk24, i, 0);
                }
                pThis->mUnk10 = 5;
                fn_801DB97C(pThis->mpUnk24, 5, 1);
                fn_801C9778(pThis->mpUnk20,
                            fn_801DB854(pThis->mpUnk24, pThis->mUnk10, &pos) == 0);
                RPSysCoreController::enableConnection();
                pThis->mState = 4;
            }
        } else if (pThis->mState == 4) {
            fn_801DD56C(pThis);
        } else if (pThis->mState == 5) {
            if (fn_801DB6CC(pThis->mpUnk24) != 0) {
                fn_801D715C(pThis->mpUnk1C);
                fn_801DB4BC(pThis->mpUnk24, 0);
                RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                const char* pName = lbl_803857F8 + 0xA4;
                if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' &&
                      pName[8] == 'G' && pName[9] == 'M')) {
                    ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928, pName);
                }
                pThis->mState = 6;
            }
        } else if (pThis->mState == 6) {
            fn_801DD40C(pThis);
        } else if (pThis->mState == 7) {
            if (lbl_804BF5A0->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
                pThis->mState = 1;
            }
        } else if (pThis->mState == 8) {
            if (lbl_804BF5A0->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
                fn_801C9778(pThis->mpUnk20, 0);
                fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 2);
                {
                    s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
                    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                    const char* pName = lbl_803857F8 + 0x36;
                    u32 id = pMgr->changeNameToIdRP(pName);
                    if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                        pMgr->setRemote(speaker);
                    }
                }
                {
                    s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
                    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                    const char* pName = lbl_803857F8 + 0x51;
                    u32 id = pMgr->changeNameToIdRP(pName);
                    if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                        pMgr->setRemote(speaker);
                    }
                }
                pThis->mState = 9;
            }
        } else if (pThis->mState == 9) {
            if (fn_801DB6CC(pThis->mpUnk24) != 0) {
                fn_801DBBD4(pThis->mpUnk24);
                fn_801DC37C(pThis, 0x190);
                pThis->mState = 10;
            }
        } else if (pThis->mState == 10) {
            if (fn_801DBBA4(pThis->mpUnk24) == 0) {
                pThis->mState = 11;
            }
        } else if (pThis->mState == 11) {
        } else if (pThis->mState == 12) {
            if (fn_801D71E0(pThis->mpUnk1C) != 0) {
                pThis->mState = 13;
            }
        }
    }

    {
        // True while too few controllers are connected for this scene
        bool tooFewPlayers;
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
            if (sceneID == 3 || sceneID == 7) {
                tooFewPlayers = pThis->mUnk0C < 2;
            } else {
                tooFewPlayers = pThis->mUnk0C < 4;
            }
        } else {
            tooFewPlayers = pThis->mUnk0C < 2;
        }
        if (!tooFewPlayers) {
            fn_801DB5E4(pThis->mpUnk24);
        }
    }
    pThis->mpUnk24->calc();
    fn_801C8A08(pThis->mpUnk20, fn_801DB768(pThis->mpUnk24, pThis->mUnk10));
}
