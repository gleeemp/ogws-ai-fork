#include <decomp/decomp.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>

// Declarations of functions defined in other units
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
extern "C" void fn_801D45AC(void* pObj, int freeFlag);

/**
 * @brief Object operated on by this unit
 */
struct Unk801D57A0 {
    s32 field_0x0;  // at 0x0
    s32 field_0x4;  // at 0x4
    s32 field_0x8;  // at 0x8
    u8 pad_0xC[0x4]; // at 0xC
    u8 field_0x10;  // at 0x10
};

/**
 * @brief Tests whether a value belongs to this object
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" bool fn_801D57A0(Unk801D57A0* pObj, s32 value) DECOMP_DONT_INLINE {
    bool result = false;

    if (value == pObj->field_0x0) {
        if (value == pObj->field_0x8 || pObj->field_0x10 == 0) {
            result = true;
        }
    }

    return result;
}

/**
 * @brief Destructor of the scene
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
// TODO(fork): R13 kept: the base destructor call is the compiler's own
// deleting-destructor codegen with the delete flag 0. A real
// `~RPSysPlayerSelectScene() {}` produces the same instructions under the
// compiler's __dt__ name (and @36@ adjustor thunk), which cannot pair with
// fn_801D5744/fn_801D57DC, and a typed explicit base dtor call passes -1
// instead of 0 (99.96%).
extern "C" void* fn_801D5744(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void* fn_801D5744(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor thunk
 *
 * @param pObj Object
 */
extern "C" void fn_801D57D4(void* pObj, int freeFlag) {
    fn_801D45AC((u8*)pObj - 0x24, freeFlag);
}

/**
 * @brief Destructor thunk
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_801D57DC(void* pObj, int freeFlag) {
    return fn_801D5744((u8*)pObj - 0x24, freeFlag);
}

extern "C" RPSportsPlayerSelectMenu* lbl_804BF700;
extern "C" void* lbl_804BF6F8;
extern "C" void fn_801E707C();
extern "C" void fn_801EA378();
extern "C" void fn_801E5090();

/**
 * @brief Shuts the player select scene down
 */
extern "C" void fn_801D4560() {
    lbl_804BF700->VF_0x1C();
    fn_801E707C();
    fn_801EA378();

    if (lbl_804BF6F8 != NULL) {
        fn_801E5090();
    }

    RPSysCoreController::disableConnection();
}

/**
 * @brief Sub-object at 0x80 of the player select scene, as seen by this unit
 */
struct Unk801D80 {
    u8 pad_00[0x4];  // at 0x0
    s32 field_0x04; // at 0x4
    u8 pad_08[0x4];  // at 0x8
    s32 field_0x0C; // at 0xC
    s32 field_0x10; // at 0x10
};

extern "C" Unk801E7EB4Obj* lbl_804BF710;
extern "C" u8 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void fn_801DD76C(void* pObj);
extern "C" void fn_801DD740(void* pObj);
extern "C" void fn_801E237C(void* pObj);
extern "C" void fn_801E2308(void* pObj);
extern "C" void fn_801E97C4(void* pObj);
extern "C" void fn_801E9784(void* pObj);
extern "C" void fn_801E9710(void* pObj);
extern "C" void fn_801E6CC0(void* pObj);

/**
 * @brief Updates the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D45AC(void* pObjV, int freeFlag) {
    RPSysPlayerSelectScene* pObj = (RPSysPlayerSelectScene*)pObjV;

    (void)freeFlag;

    if (fn_801CEA8C() == 1) {
        if (fn_801CEA94() == 5) {
            if (pObj->mpLayout != NULL) {
                pObj->mpLayout->draw();
            }

            fn_801DD76C(pObj->mpUnk80);
            fn_801E237C(pObj->mpUnk84);

            if (pObj->mState == 9) {
                lbl_804BF700->VF_0x18();
            }

            fn_801E97C4(lbl_804BF710);
            pObj->mpUnk74->draw();
            fn_801DD740(pObj->mpUnk80);

            if (pObj->mState == 9) {
                fn_801E6CC0(lbl_804BF700);
            }

            fn_801E9784(lbl_804BF710);
        }
    } else if (fn_801CEA8C() == 4 && fn_801CEA94() == 5) {
        fn_801E2308(pObj->mpUnk84);
        fn_801E9710(lbl_804BF710);
    }
}

extern "C" void fn_801D3140(RPSysPlayerSelectScene* pObj, s32 player, s32 a, s32 b);
extern "C" void fn_801D9D44(void* pObj);
extern "C" void fn_801D9A20(void* pObj, s32 a, s32 b);
extern "C" void fn_801E2970(void* pObj, s32 player);

/**
 * @brief Handles the cursor of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D4390(RPSysPlayerSelectScene* pObj) {
    if (pObj->mState != 3) {
        if (pObj->mState == 4) {
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);

            pObj->mPlayer++;
            fn_801D3140(pObj, pObj->mPlayer, 0, 0);
        } else if (pObj->mState == 5) {
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);

            pObj->mPlayer--;
            fn_801D3140(pObj, pObj->mPlayer, 0, 0);
        }
    }

    RPSysCursorDrawMgr::instance()->createPlayerCursor(
        (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);

    fn_801D9D44(pObj->mpUnk88);
    fn_801D9A20(pObj->mpUnk88, 0, 1);
    fn_801E2970(pObj->mpUnk84, pObj->mPlayer);

    pObj->mState = 6;
}

extern "C" void fn_801DD798(void* pObj, s32 value);
extern "C" void* spInstance__14RPSysPlayerMgr;
extern "C" int fn_801D3538(RPSysPlayerSelectScene* pObj);
extern "C" s32 fn_801D9590(void* pObj);
extern "C" void fn_801D9584(void* pObj);
extern "C" void fn_801D3720(RPSysPlayerSelectScene* pObj, s32 state, s32 value);

/**
 * @brief Updates the state of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D4460(RPSysPlayerSelectScene* pObj) {
    s32 value;

    fn_801DD798(pObj->mpUnk80, pObj->isSceneDisplay());

    if (pObj->mpUnk80->field_0x04 == 0xB) {
        ((RPSysPlayerMgr*)spInstance__14RPSysPlayerMgr)
            ->setPlayerNum(pObj->mpUnk80->field_0x10 + 1);
        ((RPSysPlayerMgr*)spInstance__14RPSysPlayerMgr)
            ->setRemoteNum(pObj->mpUnk80->field_0x0C);

        pObj->mPlayer = 0;

        if ((pObj->mUnk52 = (u8)fn_801D3538(pObj)) != 0) {
            pObj->mState = 0xA;
        } else {
            pObj->mState = 3;
        }

        value = fn_801D9590(pObj->mpUnk88);
        fn_801D9584(pObj->mpUnk88);

        if (value) {
            fn_801D3720(pObj, pObj->mState, 0);
        }

        if (pObj->mState == 3) {
            fn_801D3140(pObj, pObj->mPlayer, 1, 0);
        }
    } else if (pObj->mpUnk80->field_0x04 == 0xD) {
        pObj->mState = 0xE;
    }
}

extern "C" int fn_801D95A0(void* pThis, s32 channel);

// TODO(fork): 99.83% registers: pEntry = &pObj->mUnk4D + count gives retail's
// register pair; the add operand order is still reversed.
/**
 * @brief Tests whether the saved controller data can be restored
 *
 * @param pObj Scene
 */
extern "C" int fn_801D3538(RPSysPlayerSelectScene* pObj) {
    s32 count;
    u8* pEntry;
    s32 result;

    result = 0;
    count = RP_GET_INSTANCE(RPSysPlayerMgr)->getPlayerNum();
    pEntry = &pObj->mUnk4D + count;

    if (*pEntry != 0) {
        RP_GET_INSTANCE(RPSysPlayerMgr)->loadOldData();
        result = RP_GET_INSTANCE(RPSysPlayerMgr)->isValidOldData();

        if (result) {
            for (s32 i = 0; i < count; i++) {
                if (RP_GET_INSTANCE(RPSysPlayerMgr)->isCtrlOldData(i)) {
                    u32 channel = RP_GET_INSTANCE(RPSysPlayerMgr)->getChannel(i);

                    if (RP_GET_CORE_CTRL(channel)->isCoreBaseDevice()) {
                        fn_801D95A0(pObj->mpUnk88,
                                    RP_GET_CORE_CTRL(channel)->getChannelID());
                    } else {
                        result = 0;
                    }
                }
            }
        }
    }

    if (result) {
        *pEntry = 0;
    }

    return result;
}

extern "C" void fn_801D9BC0(void* pObj);

/**
 * @brief Changes to the queued scene when the scene change is enabled
 *
 * @param pObj Scene
 */
extern "C" void fn_801D3970(RPSysPlayerSelectScene* pObj) {
    s32 scene;

    fn_801D9BC0(pObj->mpUnk88);

    if (pObj->isSceneChangeEnable()) {
        if (pObj->mPack == 0) {
            scene = RPSysQueuedScene::instance()->getNextSceneID();

            if (scene == 0xA) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(scene, false);
            } else if (scene == 0xB) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(scene, false);
            } else if (scene == 0x1A) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(0x1A, false);
            } else {
                RPSysSceneCreator::instance()->changeSceneAfterFade(2, false);
            }
        } else {
            RPSysSceneCreator::instance()->changeSceneAfterFade(0x1A, false);
        }
    }
}

extern "C" u8 sDisconnectOccurred__19RPSysCoreController;

/**
 * @brief Updates the scene transition state of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D3620(RPSysPlayerSelectScene* pObj) {
    if (!RPSysSceneMgr::instance()->isShutDownReserved() && pObj->mFrame > 0x1E) {
        u8 flag = pObj->mUnk4C;
        RPSysSystemWinMgr* pMenu = RPSysSystemWinMgr::instance();

        if (flag == 0) {
            pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x10F, NULL, 0);
            pMenu->setCursors();

            if ((pObj->mState >= 3 && pObj->mState <= 0xA) ||
                (pObj->mState == 0x10 && pObj->mUnk48 >= 3 &&
                 pObj->mUnk48 <= 0xB)) {
                fn_801D3140(pObj, pObj->mPlayer, 1, 1);
            }
        } else if (pMenu->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
            RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
        }

        pObj->mUnk4C = sDisconnectOccurred__19RPSysCoreController;
    }

    fn_801D9BC0(pObj->mpUnk88);
    pObj->mFrame++;
}

extern "C" void fn_801D6AE4(void* pObj, s32 a, RPSysMessage* pMessage, s32 c,
                           s32 d, s32 e, ...);

extern "C" void fn_801D33E8(RPSysPlayerSelectScene* pObj, s32 id);
extern "C" void fn_801D5888();
extern "C" void fn_801D715C(void* pObj);
extern "C" void fn_801E4A88(s32 value);
extern "C" void fn_801E9FF8(void* pObj, void* pArg);
extern "C" void fn_801EA890(void* pObj);

extern "C" char lbl_803846D0[];

typedef s32 (*RPSndStartFn)(void*, void*, u32);
typedef void (*VF10Fn)(void*, void*);

// TODO(fork): 72.08% scheduling: retail reloads the audio manager per
// sound block; the BGM start still uses the raw vtable form (slot 0xB4)
// like the neighbouring sound blocks, because the header's startSound
// virtual sits elsewhere.
/**
 * @brief Resets the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D4C28(RPSysPlayerSelectScene* pObj) {
    RPSysCoreController::sceneReset();
    RPSysCursorDrawMgr::instance()->startDpdCheck();

    pObj->mUnk4C = 0;
    pObj->mUnk4D = 0;
    pObj->mUnk4E = 1;
    pObj->mUnk4F = 1;
    pObj->mUnk50 = 1;
    pObj->mUnk51 = 1;
    pObj->mUnk52 = 0;
    pObj->mUnk53 = 0;
    pObj->mPlayer = 0;
    if (pObj->mPack == 0 &&
        RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
        pObj->mState = 2;
    } else {
        pObj->mState = 0;
    }
    pObj->mUnk48 = -1;
    pObj->mFrame = 0;
    pObj->mUnk60 = -1;

    if (pObj->mpUnk68 != NULL) {
        fn_801D5888();
        fn_801EA890(pObj->mpUnk6C);
    } else if (lbl_804BF6F8 != NULL) {
        fn_801E4A88(9);
    }

    pObj->mpUnk74->unk0C();
    fn_801D715C(pObj->mpUnk74);
    if (pObj->mState == 0) {
        fn_801D33E8(pObj, 0x191);
    } else {
        fn_801D33E8(pObj, 0x190);
    }
    pObj->mpUnk78->unk0C();
    pObj->mpUnk7C->unk0C();
    ((VF10Fn)(((void**)lbl_804BF700)[4]))(lbl_804BF700, pObj->mpUnk74);
    fn_801E9FF8(lbl_804BF710, pObj->mpUnk74);
    RPSysCoreController::disableConnection();

    if (pObj->mPack == 0) {
        s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();

        if (sceneID == 0xA) {
            const char* pName = lbl_803846D0 + 0x3A;
            u32 id = pMgr->changeNameToIdRP(pName);
            if (pMgr->getStreamSoundId() != id) {
                pMgr->startStream(pName);
            }
        } else if (sceneID == 0xB) {
            const char* pName = lbl_803846D0 + 0x4F;
            u32 id = pMgr->changeNameToIdRP(pName);
            if (pMgr->getStreamSoundId() != id) {
                pMgr->startStream(pName);
            }
        } else {
            const char* pName = lbl_803846D0 + 0x66;
            u32 id = pMgr->changeNameToIdRP(pName);
            if (pMgr->getStreamSoundId() != id) {
                pMgr->startStream(pName);
            }
        }
    } else {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803846D0 + 0x7C;
        u32 id = pMgr->changeNameToIdRP(pName);
        nw4r::snd::detail::BasicSound* pSound =
            *(nw4r::snd::detail::BasicSound**)((u8*)pMgr + 0x920);
        u32 curId = pSound != NULL ? pSound->GetId() : -1;
        if (curId != id) {
            if (pSound != NULL) {
                pSound->Stop(0);
            }
            ((RPSndStartFn)(((void**)pMgr)[45]))(pMgr, (u8*)pMgr + 0x920, id);
            if (RPSysProjectLocal::instance()->getFrameRate() ==
                    RPSysProjectLocal::EFrameRate_50Hz &&
                pMgr->getSoundArchive().GetSoundType(id) == 1 &&
                *(nw4r::snd::detail::BasicSound**)((u8*)pMgr + 0x920) != NULL &&
                (pMgr->getSoundArchive().GetSoundUserParam(id) & 0x80000000)) {
                nw4r::snd::SeqSoundHandle seq((nw4r::snd::SoundHandle*)((u8*)pMgr + 0x920));
                seq.SetTempoRatio(0.8333333f);
            }
        }
    }

    RPSysHomeMenuMgr::instance()->disable(true);
}

/**
 * @brief Sends the message of the queued scene to the message window
 *
 * @param pObj Scene
 * @param id Default message ID
 */
extern "C" void fn_801D33E8(RPSysPlayerSelectScene* pObj, s32 id) {
    s32 scene;

    if (pObj->mPack == 0) {
        scene = RPSysQueuedScene::instance()->getNextSceneID();

        if (scene == 6) {
            fn_801D6AE4(pObj->mpUnk74, 0x192, pObj->mpMessage, 0x192, 0, 0);
            return;
        }
        if (scene == 3) {
            fn_801D6AE4(pObj->mpUnk74, 0x193, pObj->mpMessage, 0x193, 0, 0);
            return;
        }
        if (scene == 4) {
            fn_801D6AE4(pObj->mpUnk74, 0x194, pObj->mpMessage, 0x194, 0, 0);
            return;
        }
        if (scene == 0xE) {
            fn_801D6AE4(pObj->mpUnk74, 0x195, pObj->mpMessage, 0x195, 0, 0);
            return;
        }
        if (scene == 7) {
            fn_801D6AE4(pObj->mpUnk74, 0x196, pObj->mpMessage, 0x196, 0, 0);
            return;
        }
        if (scene == 0xA) {
            fn_801D6AE4(pObj->mpUnk74, 0x197, pObj->mpMessage, 0x197, 0, 0);
            return;
        }
        if (scene != 0xB) {
            return;
        }

        fn_801D6AE4(pObj->mpUnk74, 0x198, pObj->mpMessage, 0x198, 0, 0);
    } else {
        fn_801D6AE4(pObj->mpUnk74, id, pObj->mpMessage, id, 0, 0);
    }
}

/**
 * @brief Player object held by this unit's object
 */
struct Unk801D3C48_Player {
    u8 pad_00[0x10];                        // at 0x0
    RPSportsPlayerData* mpSportsPlayerData; // at 0x10
};

extern "C" s32 fn_801E53EC(void* pObj);
extern "C" s32 fn_801E5348(void* pObj, s32 idx);
extern "C" s32 fn_801E53D8(void* pObj);
extern "C" void fn_801D67BC(void* pObj, s32 idx);

/**
 * @brief Sets the hand of the selected player and moves to the next step
 *
 * @param pObj Scene
 */
extern "C" void fn_801D3C48(RPSysPlayerSelectScene* pObj) {
    RPSportsPlayerSelectMenu* pMenu = lbl_804BF700;

    pMenu->VF_0x14();
    fn_801D67BC(pObj->mpUnk74, pObj->mPlayer);
    fn_801D9BC0(pObj->mpUnk88);

    if (fn_801E53EC(pMenu)) {
        RPSportsPlayerData* pData =
            ((const Unk801D3C48_Player&)RPSysPlayerMgr::instance()
                 ->getPlayer(pObj->mPlayer))
                .mpSportsPlayerData;

        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 0),
            RPSportsPlayerData::ESport_Tns);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 1),
            RPSportsPlayerData::ESport_Bsb);
        pData->setHandSecondary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 2),
            RPSportsPlayerData::ESport_Bsb);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 3),
            RPSportsPlayerData::ESport_Box);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 4),
            RPSportsPlayerData::ESport_Gol);
        pData->setHandPrimary(
            (RPSportsPlayerData::EHand)fn_801E5348(pMenu, 5),
            RPSportsPlayerData::ESport_Bow);

        if (pObj->mPlayer + 1 >= pObj->mpUnk80->field_0x10 + 1) {
            fn_801D3720(pObj, 0xB, 1);
        } else {
            fn_801D3720(pObj, 4, 1);
        }
    } else if (fn_801E53D8(pMenu)) {
        pObj->mState = 3;
    }
}

extern "C" void fn_801E5358(void* pObj, s32 idx, s32 value);
extern "C" void fn_801E5398(void* pObj);
extern "C" void fn_801E51B4(void* pObj, s32 channel, s32 player);
extern "C" void fn_801D930C(void* pObj, s32 value);
extern "C" void fn_801D99C8(void* pThis, u32 first, u32 second, int source,
                           int slot);
extern "C" void* fn_801D973C(void* pObj, s32 idx);
extern "C" u32 fn_801D6710(void* pObj);
extern "C" void fn_801D6718(void* pObj, RPSysMessage* pMessage, s32 b, s32 c,
                           s32 d);

/**
 * @brief Starts a game from the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D3DD0(RPSysPlayerSelectScene* pObj) {
    RPSportsPlayerSelectMenu* pMenu;
    RPSportsPlayerData* pData;
    s32 channel;
    s32 scene;
    u8* pRecord;
    u16 slot;

    if (pObj->mState != 7) {
        if (pObj->mState == 8) {
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);

            pObj->mPlayer--;
            fn_801D3140(pObj, pObj->mPlayer, 0, 0);
        }
    }

    RPSysCursorDrawMgr::instance()->createPlayerCursor(
        (RPSysCursorDrawMgr::EPlayer)pObj->mPlayer);

    pData = ((const Unk801D3C48_Player&)RPSysPlayerMgr::instance()
                 ->getPlayer(pObj->mPlayer))
                .mpSportsPlayerData;
    pMenu = lbl_804BF700;

    fn_801E5358(
        pMenu, 0,
        pData->getHandPrimary(RPSportsPlayerData::ESport_Tns));
    fn_801E5358(
        pMenu, 1,
        pData->getHandPrimary(RPSportsPlayerData::ESport_Bsb));
    fn_801E5358(
        pMenu, 2,
        pData->getHandSecondary(RPSportsPlayerData::ESport_Bsb));
    fn_801E5358(
        pMenu, 3,
        pData->getHandPrimary(RPSportsPlayerData::ESport_Box));
    fn_801E5358(
        pMenu, 4,
        pData->getHandPrimary(RPSportsPlayerData::ESport_Gol));
    fn_801E5358(
        pMenu, 5,
        pData->getHandPrimary(RPSportsPlayerData::ESport_Bow));

    s32 player = pObj->mPlayer;
    channel = RPSysPlayerMgr::instance()->getChannel(player);
    fn_801E51B4(pMenu, channel, player);

    scene = RPSysQueuedScene::instance()->getNextSceneID();

    if (scene == 6) {
        pMenu->mUnk5F0 = 5;
    } else if (scene == 3) {
        pMenu->mUnk5F0 = 5;
    } else if (scene == 4) {
        pMenu->mUnk5F0 = 5;
    } else {
        pMenu->mUnk5F0 = 5;
    }

    fn_801E5398(pMenu);

    fn_801D9D44(pObj->mpUnk88);
    fn_801D9A20(pObj->mpUnk88, 1, 1);
    fn_801D930C(pObj->mpUnk88, 1);

    pRecord = (u8*)fn_801D973C(pObj->mpUnk88, pObj->mPlayer);
    slot = *(u16*)(pRecord + 8);

    pRecord = (u8*)fn_801D973C(pObj->mpUnk88, pObj->mPlayer);
    fn_801D99C8(pObj->mpUnk88, fn_801D6710(pObj->mpUnk74), 0,
                *(s32*)(pRecord + 4), slot);

    fn_801D67BC(pObj->mpUnk74, pObj->mPlayer);

    pRecord = (u8*)fn_801D973C(pObj->mpUnk88, pObj->mPlayer);
    fn_801D6718(pObj->mpUnk74, pObj->mpMessage, 0x1C7, 0,
                *(s32*)pRecord + 0x68);

    pObj->mState = 9;
}

/**
 * @brief Player data of one player, as seen by this unit
 */
struct Unk801D3720_Player {
    u8 pad_00[0x10];                 // at 0x0
    RPSportsPlayerData* mpSports;    // at 0x10
    RPPartyPlayerData* mpParty;       // at 0x14
};

/**
 * @brief Mii data of one player, as seen by this unit
 */
struct Unk801D3720_Mii {
    u8 pad_00[0x94];      // at 0x0
    RFLCreateID createID; // at 0x94
};

extern "C" void fn_801A20F4(void* pMenu, s32 idx);

/**
 * @brief Player record of one player, as seen by this unit
 */
struct Unk801D3720_Record {
    u32 field_0x0; // at 0x0
    u32 field_0x4; // at 0x4
    u32 field_0x8; // at 0x8
    u32 field_0xC; // at 0xC
};

/**
 * @brief Opens the message window for the selected player
 *
 * @param pObj Scene
 * @param state State to enter
 * @param flag Which window to open
 */
extern "C" void fn_801D3720(RPSysPlayerSelectScene* pObj, s32 state, s32 flag) {
    RPSysSystemWinMgr* pMenu = RPSysSystemWinMgr::instance();

    if (flag == 0) {
        if (pObj->mPack == 0) {
            pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x122, NULL, 0);
        } else {
            pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x123, NULL, 0);
        }

        pMenu->setCursors();
        pObj->mUnk48 = state;
        pObj->mState = 0x10;
    } else if (flag == 1) {
        RPSportsPlayerData* pSports;
        RPPartyPlayerData* pParty;
        s32 registered;
        registered = 0;
        const Unk801D3720_Player& rPlayer =
            (const Unk801D3720_Player&)RPSysPlayerMgr::instance()
                ->getPlayer(pObj->mPlayer);
        pSports = rPlayer.mpSports;
        pParty = rPlayer.mpParty;

        RFLCreateID createID;
        Unk801D3720_Record record =
            *(Unk801D3720_Record*)fn_801D973C(pObj->mpUnk88, pObj->mPlayer);
        Unk801D3720_Mii* pMii = (Unk801D3720_Mii*)record.field_0x0;

        createID = pMii->createID;

        if (pSports != NULL) {
            registered = pSports->isRegistered();
            pSports->setRegistered(true);
            pSports->setDebutTime(
                RPSysSystem::instance()->getCalendarTime32());
            pSports->setCreateID(&createID);
        } else if (pParty != NULL) {
            registered = pParty->isRegistered();
            pParty->setRegistered(true);
            pParty->setDebutTime(RPSysSystem::instance()->getCalendarTime32());
            pParty->setCreateID(&createID);
        }

        if (registered == 0 && record.field_0x4 == 0) {
            if (pObj->mPack == 0) {
                pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x118, NULL, 1, record.field_0x0 + 0x68);
            } else {
                pMenu->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x119, NULL, 1, record.field_0x0 + 0x68);
            }

            fn_801A20F4(pMenu, pObj->mPlayer);
            pObj->mUnk48 = state;
            pObj->mState = 0x10;
        } else {
            if (state == 0xB) {
                fn_801D3140(pObj, pObj->mPlayer, 1, 1);
            }

            pObj->mState = state;
        }
    }
}

/**
 * @brief Mii model data, as seen by this unit
 */
struct Unk801D4020_Mii {
    u8 pad_00[0x94];      // at 0x0
    RFLCreateID createID; // at 0x94
};

/**
 * @brief Player record, as seen by this unit
 */
struct Unk801D4020_Record {
    Unk801D4020_Mii* pMii; // at 0x0
    u32 field_0x4;         // at 0x4
    u32 field_0x8;         // at 0x8
    u32 field_0xC;         // at 0xC
};

extern "C" s32 fn_801D95A8(void* pThis, s32 channel);
extern "C" void fn_801D974C(void* pThis, s8 source, u16 slot, s32 index);

/**
 * @brief Restores the saved player data of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D4020(RPSysPlayerSelectScene* pObj) {
    bool ok = true;
    s8 dataSrc;
    u16 index;
    RFLCreateID createID;
    Unk801D4020_Record record;

    for (s32 i = 0; i < RPSysPlayerMgr::instance()->getPlayerNum(); i++) {
        if (RPSysPlayerMgr::instance()->isCtrlOldData(i)) {
            s32 channel = RPSysPlayerMgr::instance()->getChannel(i);
            if (fn_801D95A8(pObj->mpUnk88,
                            RP_GET_CORE_CTRL(channel)->getChannelID()) == 0) {
                ok = false;
            }
        }
    }

    if (ok) {
        for (s32 i = 0; i < RPSysPlayerMgr::instance()->getPlayerNum(); i++) {
            RPSysPlayerMgr::instance()->getOldData(&dataSrc, &index, i);
            fn_801D974C(pObj->mpUnk88, dataSrc, index, i);

            record = *(Unk801D4020_Record*)fn_801D973C(pObj->mpUnk88, i);

            createID = record.pMii->createID;

            RPSysPlayerMgr::instance()->setAvatar(
                ((s8*)&record)[0xA], *(u16*)&record.field_0xC, createID, i);
            RPSysPlayerMgr::instance()->loadData(i);
        }

        pObj->mPlayer = RPSysPlayerMgr::instance()->getPlayerNum() - 1;
        pObj->mState = 0xB;
    }
}

// Declarations of functions defined in other units
extern "C" void fn_801D59B8(void* pObj, void* pArchive);
extern "C" void fn_801EA90C(void* pObj, void* pArchive);
extern "C" void fn_801E4CFC(void* pObj, void* pArchive);
extern "C" void fn_801DDE24(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801E2BF4(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801DA100(void* pObj, void* pArchive);
extern "C" void fn_801E6EC0(void* pObj, void* pArchive, void* pStaticArchive);
extern "C" void fn_801EA0D8(void* pObj);

// Declarations of data defined in this unit
extern "C" char lbl_803846D0[];

// TODO(fork): 99.33% registers: the four loaded pointers hold r28..r31 against retail's r27..r30
// (only r28 agrees), so every `mr` that passes an archive differs; twenty-four declaration
// orders and accessor/breff scope forms leave the same one-slot shift.
/**
 * @brief Creates the resources of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D5210(RPSysPlayerSelectScene* pObj) {
    EGG::Archive* pCommonArchive;
    EGG::Archive* pLocalArchive;
    EGG::Archive* pStaticArchive;
    void* pMessageResource;
    void* pBreff;
    void* pBreft;

    pLocalArchive = RPSysResourceManager::LoadGameLocalArchive();
    pStaticArchive = RPSysResourceManager::instance()->GetStaticLocalArchive();
    pCommonArchive = RPSysResourceManager::LoadGameCommonArchive();
    pMessageResource =
        RPSysResourceManager::GetMessageResource(lbl_803846D0 + 0x95);

    pObj->mpMessage = new RPSysMessage(pMessageResource, NULL);

    if (pObj->mpUnk68 != NULL) {
        fn_801D59B8(pObj->mpUnk68, pCommonArchive);
        fn_801EA90C(pObj->mpUnk6C, pCommonArchive);
    } else if (lbl_804BF6F8 != NULL) {
        fn_801E4CFC(lbl_804BF6F8, pCommonArchive);
    }

    if (pObj->mPack == 0) {
        RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create();

        pAccessor->mountArchive(RPSysResourceManager::GetFileFromArchive(
            pLocalArchive, lbl_803846D0 + 0x1B));

        pObj->mpLayout =
            RPSysLayout::create(NULL, pAccessor, lbl_803846D0 + 0x2A);
    }

    pObj->mpUnk74->unk08(pLocalArchive);
    pObj->mpUnk78->unk08(pStaticArchive);
    pObj->mpUnk7C->unk08(pStaticArchive);

    fn_801DDE24(pObj->mpUnk80, pLocalArchive, (void*)pObj->mpMessage);
    fn_801E2BF4(pObj->mpUnk84, pLocalArchive, (void*)pObj->mpMessage);
    fn_801DA100(pObj->mpUnk88, pCommonArchive);
    fn_801E6EC0(lbl_804BF700, pLocalArchive, pStaticArchive);
    fn_801EA0D8(lbl_804BF710);

    pBreff = RPSysResourceManager::GetFileFromArchive(
        pCommonArchive, lbl_803846D0 + 0xA8);
    pBreft = RPSysResourceManager::GetFileFromArchive(
        pCommonArchive, lbl_803846D0 + 0xBC);

    pObj->getEffectCreator()->setEffectResource(pBreff, pBreft);
}

// Declarations of functions defined in other units
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, s32 p1,
                           s32 p2, s32 p3, s32 p4);
extern "C" void* fn_801EAA34(void* pObj, s32 a, s32 b);
extern "C" void fn_801E5140(s32 a, s32 b, s32 c);
extern "C" void* fn_801D8654(void* pObj, s32 pack);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void* fn_801CB3B8(void* pObj);
extern "C" void* fn_801DDE3C(void* pObj, void* a, void* b);
extern "C" void* fn_801DA48C(void* pObj, s32 a, s32 b);
extern "C" void* fn_801E2C0C(void* pObj, void* a, void* b, void* c, void* d);
extern "C" void fn_801E70C0();
extern "C" void fn_801EA414(s32 pack);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, s32 idx,
                           RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);

/**
 * @brief Draw path entry, as seen by this unit
 */
struct UnkXluSnap {
    u8 pad_00[0x7C]; // at 0x0
    u8 field_0x7C;   // at 0x7C
};

/**
 * @brief Xlu snap draw path, as seen by this unit
 */
struct UnkDrawPathXluSnap {
    u8 pad_00[0xC];        // at 0x0
    UnkXluSnap* field_0xC; // at 0xC
};

/**
 * @brief Draw path manager, as seen by this unit
 */
struct UnkDrawPathManager {
    u8 pad_00[0x20];               // at 0x0
    UnkDrawPathXluSnap* field_0x20; // at 0x20
};

/**
 * @brief Initializes the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D53EC(RPSysPlayerSelectScene* pObj) {
    void* pUnk;
    s32 type;

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();

    fn_801AE1B4(pModelMgr, 0, 0, 1, 0, 0);
    fn_801AE1B4(pModelMgr, 1, 5, 1, 0, 0);

    ((UnkDrawPathManager*)pModelMgr->GetDrawPathManager(1))
        ->field_0x20->field_0xC->field_0x7C |= 1;

    fn_801AE1B4(pModelMgr, 2, 0, 1, 0, 0);
    fn_801AE1B4(pModelMgr, 3, 0, 1, 0, 0);

    pObj->mState = 0;
    pObj->mUnk4C = 0;
    pObj->mUnk4D = 0;
    pObj->mUnk4E = 1;
    pObj->mUnk4F = 1;
    pObj->mUnk50 = 1;
    pObj->mUnk51 = 1;
    pObj->mUnk52 = 0;
    pObj->mUnk53 = 0;
    pObj->mPlayer = 0;
    pObj->mPack = RPSysProjectLocal::instance()->getPack();
    pObj->mFrame = 0;
    pObj->mUnk60 = -1;
    pObj->mpMessage = 0;
    pObj->mpUnk68 = NULL;
    pObj->mpUnk6C = NULL;

    if (pObj->mPack == 0) {
        type = 0;

        if (RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
            type = 1;
        } else if (RPSysQueuedScene::instance()->getNextSceneID() == 0xA) {
            type = 2;
        }

        pObj->mpUnk68 = new RPSportsMenuBgModel(0, 0, type);

        pUnk = ::operator new(0x28);
        if (pUnk != NULL) {
            pUnk = fn_801EAA34(pUnk, 3, 2);
        }
        pObj->mpUnk6C = pUnk;
    } else {
        fn_801E5140(0, 0, 0);
    }

    pObj->mpLayout = NULL;

    pUnk = ::operator new(0x288);
    if (pUnk != NULL) {
        pUnk = fn_801D8654(pUnk, pObj->mPack);
    }
    pObj->mpUnk74 = (Unk801E7EB4Node*)pUnk;

    pUnk = ::operator new(0x258);
    if (pUnk != NULL) {
        pUnk = fn_801C9C8C(pUnk);
    }
    pObj->mpUnk78 = (Unk801E7EB4Node*)pUnk;

    pUnk = ::operator new(0x250);
    if (pUnk != NULL) {
        pUnk = fn_801CB3B8(pUnk);
    }
    pObj->mpUnk7C = (Unk801E7EB4Node*)pUnk;

    pUnk = ::operator new(0x28);
    if (pUnk != NULL) {
        pUnk = fn_801DDE3C(pUnk, pObj->mpUnk74, pObj->mpUnk78);
    }
    pObj->mpUnk80 = (Unk801D80*)pUnk;

    pUnk = ::operator new(0xB8);
    if (pUnk != NULL) {
        pUnk = fn_801DA48C(pUnk, 2, 1);
    }
    pObj->mpUnk88 = pUnk;

    pUnk = ::operator new(0x3C);
    if (pUnk != NULL) {
        pUnk = fn_801E2C0C(pUnk, pObj->mpUnk74, pObj->mpUnk78,
                           pObj->mpUnk7C, pObj->mpUnk88);
    }
    pObj->mpUnk84 = pUnk;

    fn_801E70C0();
    lbl_804BF700->VF_0x0C();
    fn_801EA414(pObj->mPack);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 1, pScreen);

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 4, pScreen);

    RPGrpRenderer::GetCurrent()->GetView(4)->SetDrawScene(3);
    fn_801AF454(RPGrpRenderer::GetCurrent());
}

extern "C" void fn_801D79F0(void* pObj);
extern "C" void fn_801D57E4();
extern "C" void fn_801D7960(void* pOut, void* pObj);
extern "C" void fn_801EA7CC(void* pObj, void* pArg);
extern "C" void fn_801EA7EC(void* pObj);
extern "C" void fn_801E49D8();
extern "C" void fn_801DDD8C(void* pObj);
struct PairE2274 {
    int idx;
    int id;
};

extern "C" void fn_801E23B0(void* pObj, bool display);
extern "C" PairE2274 fn_801E2274(void* pObj);
extern "C" void fn_801D983C(void* pObj, int source, u16 slot, int index);

/**
 * @brief Shows the selected Mii and advances the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D41B0(RPSysPlayerSelectScene* pObj) {
    fn_801E23B0((RPSportsObj*)pObj->mpUnk84, pObj->isSceneDisplay());
    fn_801D9BC0(pObj->mpUnk88);

    if (((RPSportsObj*)pObj->mpUnk84)->mState == 0x10) {
        PairE2274 pair = fn_801E2274((RPSportsObj*)pObj->mpUnk84);
        fn_801D983C(pObj->mpUnk88, pair.idx, (u16)pair.id, pObj->mPlayer);

        Unk801D4020_Record record =
            *(Unk801D4020_Record*)fn_801D973C(pObj->mpUnk88, pObj->mPlayer);
        RFLCreateID createID;
        createID = record.pMii->createID;
        RPSysPlayerMgr::instance()->setAvatar(
            ((s8*)&record)[0xA], *(u16*)&record.field_0xC, createID,
            pObj->mPlayer);
        RPSysPlayerMgr::instance()->loadData(pObj->mPlayer);

        if (pObj->mPack == 0) {
            pObj->mState = 7;
        } else if (pObj->mPlayer + 1 >= pObj->mpUnk80->field_0x10 + 1) {
            fn_801D3720(pObj, 0xB, 1);
        } else {
            fn_801D3720(pObj, 4, 1);
        }
    } else if (((RPSportsObj*)pObj->mpUnk84)->mState == 0x13) {
        if (pObj->mPlayer == 0) {
            bool flag;
            if (pObj->mPack == 0 &&
                RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
                flag = true;
            } else {
                flag = false;
            }
            if (flag) {
                pObj->mState = 0xE;
            } else {
                pObj->mState = 0;
            }
        } else if (pObj->mPack == 0) {
            pObj->mState = 8;
        } else {
            pObj->mState = 5;
        }
    }
}

extern "C" void fn_801D3A34(RPSysPlayerSelectScene* pObj);
extern "C" void fn_801EA458(void* pObj);
extern "C" void fn_801E9658(void* pObj, void* pArg);
extern "C" u32 fn_801E9650(void* pObj, s32 idx);
extern "C" void fn_801D67A8(void* pObj);
extern "C" u32 lbl_804BF6F0;

/**
 * @brief Player records passed to fn_801E9658, as seen by this unit
 */
struct Unk801D46A0Info {
    s32 mCount;        // at 0x0
    s32 mEntries[4];   // at 0x4
    s32 mChannels[4];  // at 0x14
    s32 mUnk24;        // at 0x24
    u8 mUnk28;         // at 0x28
    char unk29[0x3C - 0x29];
};

// TODO(fork): 93.22% registers: retail keeps a walking pointer in r27
// (stmw r27 saved set) where ours reuses r30/r29; frame size now matches.
/**
 * @brief Calculates the player select scene
 *
 * @param pObj Scene
 */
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
        fn_801D57E4();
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
        if (RPSysSystemWinMgr::instance()->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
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

// TODO(fork): 98.21% registers: the two saved-register pairs are swapped
// (remote number/channel and audio manager/sound name).
/**
 * @brief Plays the player change sound and rumbles the player's remote
 *
 * @param pObj Scene
 * @param player Player index
 * @param checkActive Whether to skip the sound when the player is active
 * @param forceActive Whether to use the active player's channel
 */
extern "C" void fn_801D3140(RPSysPlayerSelectScene*, s32 player, s32 checkActive,
                           s32 forceActive) {
    RPSysPlayerMgr* pPlayerMgr = RPSysPlayerMgr::instance();
    s32 channel;
    s32 remoteNum = pPlayerMgr->getRemoteNum();
    channel = pPlayerMgr->getChannel(player);
    s32 activePlayer = RPSysCoreController::getActiveController()->mPlayerNo;

    if (remoteNum <= 1) {
        return;
    }

    if (checkActive != 0 && channel == activePlayer) {
        return;
    }

    if (forceActive != 0) {
        channel = activePlayer;
    }

    switch (channel) {
    case 0: {
        const char* pName = lbl_803846D0;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(pName, 1);
        break;
    }
    case 1: {
        const char* pName = lbl_803846D0;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(pName, 2);
        break;
    }
    case 2: {
        const char* pName = lbl_803846D0;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(pName, 4);
        break;
    }
    case 3: {
        const char* pName = lbl_803846D0;
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(pName, 8);
        break;
    }
    }

    RP_GET_CORE_CTRL(channel)->rumble(RPSysCoreController::ERumblePattern_Change);
}

extern "C" void fn_801E9F14(void* pObj);
extern "C" void fn_801D67A8(void* pObj);

/**
 * @brief Updates the save state of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D3A34(RPSysPlayerSelectScene* pObj) {
    Unk801E7EB4Obj* pCalls;
    bool flag;
    Unk801E7EB4Obj* pUnk;

    pUnk = (Unk801E7EB4Obj*)lbl_804BF710;
    fn_801E9F14(pUnk);
    pCalls = (Unk801E7EB4Obj*)lbl_804BF710;
    flag = true;

    if (fn_801D57A0((Unk801D57A0*)pCalls->mpUnk34, 7) == 0 &&
        fn_801D57A0((Unk801D57A0*)pCalls->mpUnk34, 8) == 0) {
        flag = false;
    }

    if (flag && pUnk->mUnk38 != 0) {
        fn_801D930C(pObj->mpUnk88, 0);
    }

    fn_801D67A8(pObj->mpUnk74);
    fn_801D9BC0(pObj->mpUnk88);

    if (pObj->mUnk4D == 0 && pUnk->mUnk38 == 0) {
        pObj->mUnk4D = 1;
        RPSysPlayerMgr::instance()->saveAllData();
        RPSysPlayerMgr::instance()->calcOldData();
        RPSysPlayerMgr::instance()->saveOldData();
        RPSysSaveDataMgr::instance()->saveAsync();
        return;
    }

    if (fn_801D57A0((Unk801D57A0*)((Unk801E7EB4Obj*)lbl_804BF710)->mpUnk34, 8) == 0) {
        return;
    }
    if (!RPSysSaveDataMgr::instance()->isAsyncFinish()) {
        return;
    }

    s32 state = ((Unk801E7EB4Obj*)lbl_804BF710)->mUnk38;
    if (pObj->mUnk4D != 0 && state == 0) {
        if (lbl_804BF6F0 == 0 || pObj->mUnk60 == 0) {
            lbl_804BF6F0 =
                (u32)(OSGetTime() / (s64)(*(u32*)0x800000F8 >> 2));
        }
        pObj->mState = 0xD;
        return;
    }

    if (state == 1) {
        pObj->mUnk52 = 0;
        pObj->mState = 0xF;
        return;
    }

    if (pObj->mUnk52 != 0) {
        if (pObj->mPack == 0) {
            if (RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
                pObj->mState = 0xE;
            } else {
                pObj->mState = 0;
            }
        } else {
            pObj->mState = 0;
        }
        return;
    }

    if (pObj->mPack == 0) {
        pObj->mState = 7;
    } else {
        pObj->mState = 3;
    }
    fn_801D3140(pObj, pObj->mPlayer, 1, 0);
}
