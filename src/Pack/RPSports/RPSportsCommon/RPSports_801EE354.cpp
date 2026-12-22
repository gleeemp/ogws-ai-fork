#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801FAC10(void* pObj);
extern "C" void fn_801FAC60(void* pObj);

/**
 * @brief Object operated on by this unit
 */
struct Unk801EE354 {
    u8 pad_00[0x44]; // at 0x0
    s32 unk44;       // at 0x44
    u8 pad_48[0x10]; // at 0x48
    s32 unk58;       // at 0x58
    u8 pad_5C[0x38]; // at 0x5C
    void* unk94;     // at 0x94
};

#include <Pack/RPSystem/RPSysPauseMgr.h>

// Extern Functions
extern "C" int fn_801F9410(void* pObj);
extern "C" int fn_801F93C4(void* pObj, int index);

// Data of other units
extern "C" void* lbl_804BF740;

// TODO(fork): 98.84% registers: the audio manager, the sound id and the name
// pointer land in r30/r31/r29 where retail has r29/r30/r31.
/**
 * @brief Plays the demo-skip sound for one player
 *
 * @param player Player index
 *
 * @return Whether the skip button was pressed
 */
extern "C" const char lbl_80387978[];

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <nw4r/snd/snd_SoundHandle.h>

/**
 * @brief View of the audio manager up to the stream handle
 */
struct UnkAudioMgrView {
    u8 pad_00[0x924];              // at 0x0
    nw4r::snd::SoundHandle mHandleStream; // at 0x924
};

extern "C" s32 fn_801F93FC(void* pObj);

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

// Functions defined in other units, called by fn_801EE848 and fn_801EE974
extern "C" void fn_801F5724(void* pObj);
extern "C" void fn_801F5C00(void* pObj);
extern "C" void fn_801F8B1C(void* pObj);
extern "C" void fn_801F8B34(void* pObj);
extern "C" void fn_801FB8D4(void* pObj);
extern "C" void fn_801FB8D8(void* pObj);
extern "C" void fn_801FBECC(void* pObj);
extern "C" void fn_801FBEE4(void* pObj);
extern "C" void fn_801FCDBC(void* pObj);
extern "C" void fn_801FCDD4(void* pObj);
extern "C" void fn_801F062C(void* pObj);
extern "C" void fn_801FFA18(void* pObj);
extern "C" void fn_801FFA20(void* pObj);
extern "C" void fn_801FFEE0(void* pObj);
extern "C" void fn_80200600(void* pObj);
extern "C" void fn_80202C08(void* pObj);
extern "C" void fn_80202D34(void* pObj);
extern "C" void fn_80206B3C(void* pObj);
extern "C" void fn_80206B54(void* pObj);
extern "C" void fn_801EFB68(void* pObj);
extern "C" void fn_80214318(void* pObj, f32 value);
extern "C" void fn_801D1AA8(void* pObj);
extern "C" void fn_801D1AC0(void* pObj);

// Data of other units
extern "C" s32 lbl_804BDC0C;
extern "C" s8 lbl_804BF615;
extern "C" void* lbl_804BF760;

// Functions defined in other units, called by fn_801EEA8C
extern "C" void fn_801FB91C(void* pObj);
extern "C" void fn_801F60F4(void* pObj);
extern "C" void fn_801F0B24(void* pObj);
extern "C" void fn_801F8C2C(void* pObj);
extern "C" void fn_801FC378(void* pObj);
extern "C" void fn_801FD088(void* pObj);
extern "C" void fn_801FFC74(void* pObj);
extern "C" void fn_80202E20(void* pObj);
extern "C" void fn_80200A88(void* pObj);
extern "C" void fn_80206B6C(void* pObj);
extern "C" void fn_801D21A8(void* pObj);

// Functions defined in other units, called by fn_801EEB88
extern "C" void fn_801F941C(void* pObj);
extern "C" void fn_801F0E00(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801F63CC(void* pObj);
extern "C" void fn_801F8C68(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801FC3F0(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801FD0D0(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801FFCAC(void* pObj, void* pArchive);
extern "C" void fn_80202F04(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_80200D38(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_80206BEC(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801D2204(void* pObj, void* pArchive, void* pUnk64,
                            s32 flag);

/**
 * @brief Releases this scene's extra user-interface resources
 *
 * @param pThis Scene to release
 */
extern "C" void fn_801EEB88(RPSportsBaseScene* pThis) {
    void* pArchive = RPSysResourceManager::instance()->mpStaticLocalArchive;

    fn_801F941C(lbl_804BF740);
    if (pThis->unk68 != NULL) {
        fn_801F0E00(pThis->unk68, pArchive, pThis->mpMessage);
    }
    fn_801F63CC(pThis->mpUnk6C);
    fn_801F8C68(pThis->unk70, pArchive, pThis->mpMessage);
    if (pThis->unk74 != NULL) {
        fn_801FC3F0(pThis->unk74, pArchive, pThis->mpMessage);
    }
    if (pThis->unk78 != NULL) {
        fn_801FD0D0(pThis->unk78, pArchive, pThis->mpMessage);
    }
    fn_801FFCAC(pThis->unk7C, pArchive);
    if (pThis->unk80 != NULL) {
        fn_80202F04(pThis->unk80, pArchive, pThis->mpMessage);
    }
    if (pThis->unk84 != NULL) {
        fn_80200D38(pThis->unk84, pArchive, pThis->mpMessage);
    }
    fn_80206BEC(pThis->unk88, pArchive, pThis->mpMessage);
    fn_801D2204(pThis->unk98, pArchive, pThis->unk64, 1);
}

/**
 * @brief Tears down this scene's extra user-interface state
 *
 * @param pThis Scene to tear down
 */
extern "C" void fn_801EEA8C(RPSportsBaseScene* pThis) {
    switch (pThis->unk44) {
    case 0:
    case 2:
        pThis->unk58 = 1;
        break;
    case 1:
        pThis->unk58 = 0;
        break;
    }

    RPSysCoreController::disableDpdCtrlAll();
    fn_801FB91C(pThis->unk94);
    f32 fade = 0.0f;
    pThis->unk4C = 0;
    pThis->unk50 = fade;
    fn_801F60F4(pThis->mpUnk6C);
    if (pThis->unk68 != NULL) {
        fn_801F0B24(pThis->unk68);
    }
    fn_801F8C2C(pThis->unk70);
    if (pThis->unk74 != NULL) {
        fn_801FC378(pThis->unk74);
    }
    if (pThis->unk78 != NULL) {
        fn_801FD088(pThis->unk78);
    }
    fn_801FFC74(pThis->unk7C);
    if (pThis->unk80 != NULL) {
        fn_80202E20(pThis->unk80);
    }
    if (pThis->unk84 != NULL) {
        fn_80200A88(pThis->unk84);
    }
    fn_80206B6C(pThis->unk88);
    fn_801D21A8(pThis->unk98);
    pThis->unk5C = 1;
}

/**
 * @brief Updates this scene's extra state
 *
 * @param pThis Scene to update
 */
// TODO(fork): 99.71% registers: the fade block keeps the frame value in f1 and the rate in f2 where
// retail has them in f2/f1 and puts the sum in the rate's register; the instruction stream is
// identical. Swept: both operand orders, the declaration order of the three locals, a separate sum
// local, and an if/else pair of stores (that one gives retail's three FPRs at 97.0% but the compiler
// merges the two stores into one).
extern "C" void fn_801EE974(RPSportsBaseScene* pThis) {
    fn_801FB8D8(pThis->unk94);
    fn_801F5C00(pThis->mpUnk6C);
    fn_801F8B34(pThis->unk70);
    if (pThis->unk74 != NULL) {
        fn_801FBEE4(pThis->unk74);
    }
    if (pThis->unk78 != NULL) {
        fn_801FCDD4(pThis->unk78);
    }
    if (pThis->unk68 != NULL) {
        fn_801F062C(pThis->unk68);
    }
    if (pThis->unk80 != NULL) {
        fn_80202D34(pThis->unk80);
    }
    if (pThis->unk84 != NULL) {
        fn_80200600(pThis->unk84);
    }
    fn_80206B54(pThis->unk88);
    fn_801FFA20(pThis->unk7C);

    if (pThis->unk4C != 0) {
        f32 max = 1.0f;
        f32 value = pThis->unk50;
        f32 rate = 0.05f;
        value += rate;
        pThis->unk50 = value;
        if (value > max) {
            pThis->unk50 = max;
        }
    } else {
        pThis->unk50 = 0.0f;
    }

    f32 alphaMax = 255.0f;
    RPGrpRenderer::GetCurrent()
        ->GetView(28)
        ->GetScreenEffect()
        ->SetBlurAlpha((u8)(alphaMax * pThis->unk50));
    fn_80214318(lbl_804BF760, alphaMax);
    fn_801D1AC0(pThis->unk98);
    pThis->unk5C = 0;
}

/**
 * @brief Draws this scene's extra user-interface state
 *
 * @param pThis Scene to draw
 */
extern "C" void fn_801EE848(RPSportsBaseScene* pThis) {
    fn_801F5724(pThis->mpUnk6C);

    switch (lbl_804BF615) {
    case 0x1C:
        switch (lbl_804BDC0C) {
        case 5:
            if (pThis->unk68 != NULL) {
                fn_801EFB68(pThis->unk68);
            }
            fn_801F8B1C(pThis->unk70);
            if (pThis->unk74 != NULL) {
                fn_801FBECC(pThis->unk74);
            }
            if (pThis->unk78 != NULL) {
                fn_801FCDBC(pThis->unk78);
            }
            fn_801FFA18(pThis->unk7C);
            if (pThis->unk80 != NULL) {
                fn_80202C08(pThis->unk80);
            }
            if (pThis->unk84 != NULL) {
                fn_801FFEE0(pThis->unk84);
            }
            fn_80206B3C(pThis->unk88);
            fn_801FB8D4(pThis->unk94);
            fn_801D1AA8(pThis->unk98);
            break;
        case 4:
            break;
        case 3:
            if (pThis->unk5C != 0) {
                RPGrpRenderer::GetCurrentScreen()->FillBufferGX(
                    1, pThis->getFadeColor(), 0);
            }
            break;
        }
        break;
    }
}

/**
 * @brief Forwards the object at 0x94 to another function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_801EE840(Unk801EE354* pObj) {
    fn_801FAC60(pObj->unk94);
}

/**
 * @brief Forwards the object at 0x94 to another function
 *
 * @param pObj Object to forward
 */
extern "C" void fn_801EE838(Unk801EE354* pObj) {
    fn_801FAC10(pObj->unk94);
}

// TODO(fork): 61.01% registers: our compile keeps 4 callee-saved registers where
// retail hoists the string bases and constants into 9 (stmw r23); frame 0x20 vs 0x30.
/**
 * @brief Skips the demo when a player presses the skip button
 *
 * @return Whether the demo was skipped
 */
extern "C" s32 fn_801EE6A8() {
    s32 i = fn_801F9410(lbl_804BF740);

    while (--i >= 0) {
        s32 player = fn_801F93C4(lbl_804BF740, i);
        bool pressed = fn_8018CF28(RPSysPauseMgr::instance(), player)
                           ? EGG::CoreControllerMgr::instance()
                                 ->getNthController(player)
                                 ->downTrigger(EGG::cCORE_BUTTON_MINUS)
                           : false;

        if (pressed) {
            const char* pName = "SE_TR_Common_Sports_DemoSkipButton";

            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 1 << player);

            pName = "SE_TR_Common_Sports_DemoSkipButton_TVSP";
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 0xF);
            return 1;
        }
    }

    return 0;
}

extern "C" s32 fn_801EE52C(void*, s32 player) {
    bool pressed = !fn_8018CF28(RPSysPauseMgr::instance(), player)
                       ? false
                       : EGG::CoreControllerMgr::instance()
                             ->getNthController(player)
                             ->downTrigger(EGG::cCORE_BUTTON_MINUS);

    if (pressed) {
        const char* pName = lbl_80387978 + 0x5C;
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 1 << player);

        pName = lbl_80387978 + 0x7F;
        RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 0xF);
        return 1;
    }

    return 0;
}

/**
 * @brief Stores the value unless the object is in state 1
 *
 * @param pObj Object to update
 * @param value Value to store
 */
extern "C" void fn_801EE518(Unk801EE354* pObj, s32 value) {
    if (pObj->unk44 == 1) {
        return;
    }

    pObj->unk58 = value;
}

/**
 * @brief Plays the two player-select sound effects on the remote speakers
 */
// TODO(fork): 98.69% registers: the manager, sound id and name land in
// r29/r30/r28 where retail has r28/r29/r30.
extern "C" void fn_801EE3C8() {
    s32 player = fn_801F93C4(lbl_804BF740, fn_801F93FC(lbl_804BF740));

    const char* pName = lbl_80387978 + 0x2D;
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 id = pMgr->changeNameToIdRP(pName);
    if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
        pMgr->setRemote(1 << player);
    }

    pName = lbl_80387978 + 0x42;
    pMgr = RPSndAudioMgr::instance();
    id = pMgr->changeNameToIdRP(pName);
    if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
        pMgr->setRemote(0xF);
    }
}

/**
 * @brief Stops the stream once it has played long enough
 */
extern "C" s32 fn_801EE354() {
    if (!((UnkAudioMgrView*)RPSndAudioMgr::instance())->mHandleStream.IsAttachedSound()) {
        return 0;
    }
    if (RPSndAudioMgr::instance()->getStreamPlaySecond() >= 0x258) {
        if (((UnkAudioMgrView*)RPSndAudioMgr::instance())->mHandleStream.IsAttachedSound()) {
            ((UnkAudioMgrView*)RPSndAudioMgr::instance())->mHandleStream.Stop(0x258);
        }
        return 1;
    }
    return 0;
}
