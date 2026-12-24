#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Data defined in this unit
extern "C" s32 lbl_80385718[2][6][4];
extern "C" const char lbl_803857F8[];
extern "C" u16 sTVModeWidths__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;
extern "C" s32 sTVMode__Q23EGG6Screen;

// Functions defined in other units
extern "C" s32 fn_801C9764(void* pObj);
extern "C" void fn_801C9778(void* pObj, s32 value);
extern "C" s32 fn_801DB768(void* pObj, s32 idx);
extern "C" void fn_801DB97C(void* pObj, s32 idx, s32 value);
extern "C" s32 fn_801D7374(void* pObj);
extern "C" void fn_801D7210(void* pObj, u32 value);

// fabricated: split out so the two window paths share one condition
static inline bool IsTooFewPlayers(RPSysLytPlayerSelect* pThis) {
    if (RPSysProjectLocal::instance()->getPack() == 0) {
        s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
        if (sceneID == 0xE || sceneID == 4 || sceneID == 0xA) {
            return pThis->mUnk0C == 0;
        }
    }
    return pThis->mUnk10 + 1 > pThis->mUnk0C;
}

/**
 * @brief Handles the player-select input and its sounds
 */
extern "C" void fn_801DC784(RPSysLytPlayerSelect* pThis, u8 a, u8 b) {
    u32 masks[4] = {0x00010008, 0x00080002, 0x00020004, 0x00040001};

    RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
    s32 next;
    u32 speaker;
    RPSndAudioMgr* pMgr;
    const char* pName;
    u32 id;

    for (s32 i = 0; i < 4; i++) {
        if ((pCtrl->mCursorHold & masks[i]) == 0) {
            continue;
        }
        if (fn_801C9764(pThis->mpUnk20) != 0) {
            next = lbl_80385718[pThis->mVisible][pThis->mUnk10][i];
            if (pThis->mUnk10 != next) {
                nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)(u32)fn_801DB768(
                    pThis->mpUnk24, pThis->mUnk10);
                f32 paneY = pPane->GetGlobalMtx()._13;
                f32 paneX = pPane->GetGlobalMtx()._03;
                nw4r::math::VEC2 vec;
                vec.y = paneY /
                        (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)
                                    [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
                vec.x = paneX /
                        (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)
                                    [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
                if (next == 4) {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        lbl_803857F8, vec, 0.5f, 0);
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        lbl_803857F8 + 0x1B, vec, 0.5f, 0);
                }
            }
            pThis->mUnk10 = next;
            return;
        }
        if (a == 0) {
            return;
        }
        fn_801C9778(pThis->mpUnk20, 1);
        bool enabled;
        if (pThis->mUnk10 == 4) {
            if (RPSysProjectLocal::instance()->getPack() == 0) {
                s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
                if (sceneID == 3 || sceneID == 7) {
                    enabled = pThis->mUnk0C < 2;
                } else {
                    enabled = pThis->mUnk0C < 4;
                }
            } else {
                enabled = pThis->mUnk0C < 2;
            }
        } else {
            enabled = true;
        }
        if (enabled) {
            fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 1);
        }
        {
            bool isCancel = pThis->mUnk10 == 4;
            nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)(u32)fn_801DB768(
                pThis->mpUnk24, pThis->mUnk10);
            f32 paneY = pPane->GetGlobalMtx()._13;
            f32 paneX = pPane->GetGlobalMtx()._03;
            nw4r::math::VEC2 vec;
            vec.y = paneY /
                    (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)
                                [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
            vec.x = paneX /
                    (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)
                                [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
            if (isCancel) {
                RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8,
                                                              vec, 0.5f, 0);
            } else {
                RPSndAudioMgr::instance()->startPointCursorSe(
                    lbl_803857F8 + 0x1B, vec, 0.5f, 0);
            }
        }
        return;
    }

    u32 trigger = pCtrl->getCoreStatus()->getTrigger();
    if ((trigger & (EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS)) != 0) {
        if (fn_801D7374(pThis->mpUnk1C) != 0) {
            for (s32 j = 0; j < 6; j++) {
                fn_801DB97C(pThis->mpUnk24, j, 0);
            }
            u32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
            fn_801D7210(pThis->mpUnk1C, speaker);
            fn_801C9778(pThis->mpUnk20, 0);
            pThis->mState = 0xC;
        }
        return;
    }
    if ((trigger & EGG::cCORE_BUTTON_A) == 0) {
        return;
    }
    if (fn_801C9764(pThis->mpUnk20) == 0) {
        if (a != 0) {
            return;
        }
    }
    if (b != 0) {
        if (fn_801D7374(pThis->mpUnk1C) == 0) {
            return;
        }
        u32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        fn_801D7210(pThis->mpUnk1C, speaker);
        pThis->mState = 0xC;
        return;
    }
    if (pThis->mUnk10 == 4) {
        bool enabled;
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
            if (sceneID == 3 || sceneID == 7) {
                enabled = pThis->mUnk0C < 2;
            } else {
                enabled = pThis->mUnk0C < 4;
            }
        } else {
            enabled = pThis->mUnk0C < 2;
        }
        if (enabled) {
            fn_801C9778(pThis->mpUnk20, 0);
            fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 2);
            speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
            pMgr = RPSndAudioMgr::instance();
            pName = lbl_803857F8 + 0x36;
            id = pMgr->changeNameToIdRP(pName);
            if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                pMgr->setRemote(speaker);
            }
            speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
            pMgr = RPSndAudioMgr::instance();
            pName = lbl_803857F8 + 0x51;
            id = pMgr->changeNameToIdRP(pName);
            if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                pMgr->setRemote(speaker);
            }
            pThis->mState = 2;
            return;
        }
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x6C;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x88;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        return;
    } else if (pThis->mUnk10 < 4) {
        bool tooFew = IsTooFewPlayers(pThis);
        if (tooFew) {
            RPSysSystemWinMgr* pWinMgr = RPSysSystemWinMgr::instance();
            wchar_t buffer[8];
            RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk10 + 1,
                                                        buffer, 8, false);
            pWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                     0xC8, NULL, 1, buffer);
            pWinMgr->setCursors();
            pThis->mState = 7;
            return;
        }
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            tooFew = pThis->mUnk10 + 1 > pThis->mUnk0C;
        } else {
            tooFew = false;
        }
        if (tooFew) {
            RPSysSystemWinMgr* pWinMgr = RPSysSystemWinMgr::instance();
            wchar_t bufA[8];
            wchar_t bufB[8];
            RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk10 + 1,
                                                        bufA, 8, false);
            RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk0C, bufB, 8,
                                                        false);
            pWinMgr->setSystemWindow(
                RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                (u16)(0xD2 + (pThis->mUnk0C > 1)), NULL, 2, bufB, bufA);
            pWinMgr->setCursors();
            pThis->mState = 8;
            return;
        }
        fn_801C9778(pThis->mpUnk20, 0);
        fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 2);
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x36;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x51;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        pThis->mState = 9;
        return;
    }
}
