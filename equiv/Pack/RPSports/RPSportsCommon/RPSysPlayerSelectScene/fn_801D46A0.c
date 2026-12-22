// Behaviour-equivalent tier: the player-select scene state machine.
#include <decomp/decomp.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>

#include <revolution/OS.h>

extern "C" u8 sDisconnectOccurred__19RPSysCoreController;
extern "C" RPSysSystemWinMgr* lbl_804BF5A0;
extern "C" u32 lbl_804BF6F0;
extern "C" void* lbl_804BF6F8;
extern "C" void* lbl_804BF710;

extern "C" void fn_801D79F0(void* pObj);
extern "C" void fn_801D57E4(void* pObj);
extern "C" void fn_801D7960(void* pOut, void* pObj);
extern "C" void fn_801EA7CC(void* pObj, void* pArg);
extern "C" void fn_801EA7EC(void* pObj);
extern "C" void fn_801E49D8();
extern "C" void fn_801DDD8C(void* pObj);
extern "C" void fn_801D4460(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D4390(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D41B0(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D4020(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D3DD0(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D3C48(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D3A34(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D3970(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D3620(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801D33E8(RPSysPlayerSelectScene* pObj, s32 id);
extern "C" s32 fn_801D3538(RPSysPlayerSelectScene* pObj);
extern "C" s32 fn_801D9590(void* pObj);
extern "C" void fn_801D9584(void* pObj);
extern "C" void fn_801D3720(RPSysPlayerSelectScene* pObj, s32 state, s32 flag);
extern "C" void fn_801D3140(RPSysPlayerSelectScene* pObj, s32 player, s32 a, s32 b);
extern "C" void fn_801EA458(void* pObj);
extern "C" void fn_801E9658(void* pObj, void* pArg);
extern "C" u32 fn_801E9650(void* pObj, s32 idx);
extern "C" void fn_801D9D44(void* pObj);
extern "C" void fn_801D9A20(void* pObj, s32 a, s32 b);
extern "C" void fn_801D930C(void* pObj, s32 value);
extern "C" void fn_801D99C8(void* pThis, u32 first, u32 second, int source, u32 fifth);
extern "C" void fn_801D67A8(void* pObj);
extern "C" void fn_801D9BC0(void* pObj);
extern "C" void* fn_801D973C(void* pObj, s32 idx);

/**
 * @brief Player records passed to fn_801E9658, as seen by this unit
 */
struct Unk801D46A0Info {
    s32 mCount;
    s32 mEntries[4];
    s32 mChannels[4];
    s32 mUnk24;
    u8 mUnk28;
    char unk29[0x3C - 0x29];
};

extern "C" void fn_801D46A0(RPSysPlayerSelectScene* pObj) {
    Unk801D46A0Info info;
    void* local08[2];
    u8* pRecord;
    u16 slot;
    s32 value;
    s32 i;
    s32 sceneID;

    if (pObj->mUnk53 == 0) {
        if (pObj->isSceneDisplay()) {
            pObj->mUnk53 = 1;
            fn_801D79F0(pObj->mpUnk74);
        }
    }

    pObj->mpUnk74->calc();

    if (pObj->mpUnk68 != NULL) {
        fn_801D57E4(pObj->mpUnk68);
        fn_801D7960(local08, pObj->mpUnk74);
        fn_801EA7CC(pObj->mpUnk6C, local08);
        fn_801EA7EC(pObj->mpUnk6C);
    } else if (lbl_804BF6F8 != NULL) {
        fn_801E49D8();
    }

    if (sDisconnectOccurred__19RPSysCoreController != 0) {
        fn_801D3620(pObj);
        goto calcLayout;
    }

    if (pObj->mState == 0) {
        RPSysCursorDrawMgr::instance()->createActiveCursor();
        fn_801DDD8C(pObj->mpUnk80);
        RPSysPlayerMgr::instance()->reset();
        pObj->mState = 1;
        goto calcLayout;
    } else if (pObj->mState == 1) {
        fn_801D4460(pObj);
        goto calcLayout;
    } else if (pObj->mState == 2) {
        fn_801DDD8C(pObj->mpUnk80);
        RPSysPlayerMgr::instance()->reset();
        RPSysPlayerMgr::instance()->setPlayerNum(1);
        RPSysPlayerMgr::instance()->setRemoteNum(1);
        pObj->mPlayer = 0;

        if ((pObj->mUnk52 = (u8)fn_801D3538(pObj)) != 0) {
            pObj->mState = 0xA;
        } else {
            pObj->mState = 3;
        }

        fn_801D33E8(pObj, 0x190);
        value = fn_801D9590(pObj->mpUnk88);
        fn_801D9584(pObj->mpUnk88);

        if (value != 0) {
            fn_801D3720(pObj, pObj->mState, 0);
        }
        goto calcLayout;
    } else if ((u32)(pObj->mState - 3) <= 2) {
        fn_801D4390(pObj);
        goto calcLayout;
    } else if (pObj->mState == 6) {
        fn_801D41B0(pObj);
        goto calcLayout;
    } else if (pObj->mState == 0xA) {
        fn_801D4020(pObj);
        goto calcLayout;
    } else if ((u32)(pObj->mState - 7) <= 1) {
        fn_801D3DD0(pObj);
        goto calcLayout;
    } else if (pObj->mState == 9) {
        fn_801D3C48(pObj);
        goto calcLayout;
    } else if (pObj->mState == 0xB) {
        pObj->mUnk4D = 0;
        RPSysCursorDrawMgr::instance()->createActiveCursor();
        fn_801EA458(&info);
        info.mCount = RPSysPlayerMgr::instance()->getPlayerNum();

        for (i = 0; i < info.mCount; i++) {
            pRecord = (u8*)fn_801D973C(pObj->mpUnk88, i);
            info.mEntries[i] = *(s32*)pRecord;
            info.mChannels[i] = RPSysPlayerMgr::instance()->getChannel(i);
        }

        if (pObj->mPack != 0) {
            pObj->mUnk60 = -1;
        } else if (lbl_804BF6F0 == 0) {
            pObj->mUnk60 = 1;
        } else if (RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
            pObj->mUnk60 = 1;
        } else if ((u32)((u32)(OSGetTime() /
                                (s64)(*(u32*)0x800000F8 >> 2)) -
                         lbl_804BF6F0) < 0x384) {
            pObj->mUnk60 = 1;
        } else {
            pObj->mUnk60 = 0;
        }

        info.mUnk24 = pObj->mUnk60;
        info.mUnk28 = 0;

        if (pObj->mPack == 0) {
            sceneID = RPSysQueuedScene::instance()->getNextSceneID();
            if (sceneID == 6 || sceneID == 3 || sceneID == 7 || sceneID == 0xB) {
                info.mUnk28 = 1;
            }
        }

        fn_801E9658(lbl_804BF710, &info);
        fn_801D9D44(pObj->mpUnk88);
        fn_801D9A20(pObj->mpUnk88, 2, RPSysPlayerMgr::instance()->getPlayerNum());
        fn_801D930C(pObj->mpUnk88, 1);

        for (i = 0; i < RPSysPlayerMgr::instance()->getPlayerNum(); i++) {
            pRecord = (u8*)fn_801D973C(pObj->mpUnk88, i);
            slot = *(u16*)(pRecord + 8);
            pRecord = (u8*)fn_801D973C(pObj->mpUnk88, i);
            fn_801D99C8(pObj->mpUnk88, fn_801E9650(lbl_804BF710, i), 0,
                        *(s32*)(pRecord + 4), slot);
        }

        fn_801D67A8(pObj->mpUnk74);
        pObj->mState = 0xC;
        goto calcLayout;
    } else if (pObj->mState == 0xC) {
        fn_801D3A34(pObj);
        goto calcLayout;
    } else if (pObj->mState == 0xD) {
        fn_801D3970(pObj);
        goto calcLayout;
    } else if (pObj->mState == 0xE) {
        if (pObj->isSceneChangeEnable()) {
            if (pObj->mPack == 0) {
                sceneID = RPSysQueuedScene::instance()->getNextSceneID();
                if (sceneID == 0xA || sceneID == 0xB) {
                    RPSndAudioMgr::instance()->stopStream(0x1E);
                }
                RPSysSceneCreator::instance()->changeSceneAfterFade(9, false);
            } else {
                RPSndAudioMgr::instance()->stopBgm(0x23);
                RPSysSceneCreator::instance()->changeSceneAfterFade(0x19, false);
            }
        }
        goto calcLayout;
    } else if (pObj->mState == 0xF) {
        pObj->mPlayer = 0;
        pObj->mState = 3;
        fn_801D3140(pObj, pObj->mPlayer, 1, 0);
        goto calcLayout;
    } else if (pObj->mState == 0x10) {
        if (lbl_804BF5A0->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
            if (pObj->mUnk48 == 0xB) {
                fn_801D3140(pObj, pObj->mPlayer, 1, 1);
            }
            pObj->mState = pObj->mUnk48;
        }
        fn_801D9BC0(pObj->mpUnk88);
    }

calcLayout:
    if (pObj->mpLayout != NULL) {
        pObj->mpLayout->calc();
    }

    pObj->mpUnk78->calc();
    pObj->mpUnk7C->calc();
}
