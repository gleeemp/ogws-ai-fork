#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/types_pack.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" s32 fn_80216E00(void* pObj);
extern "C" void fn_80216E14(void* pObj);
extern "C" void fn_802330D0(void* pObj, s32 id);
extern "C" void fn_80233168(void* pObj);

// Declarations of data defined in other units
extern Unk802356E4At770* lbl_804BF770;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" u8* sInstance__Q23EGG17CoreControllerMgr;

/**
 * @brief Selects the state of the match and activates its entry
 *
 * @param pObj Manager
 */
extern "C" void fn_802342C4(Unk802356E4Mgr* pObj) {
    Unk802356E4At770* pSys = lbl_804BF770;
    void* pMenu = lbl_804BF768->mpUnk28;

    fn_80233168(pMenu);
    fn_802330D0(pMenu, 3);

    s32 sel;
    switch (pSys->mUnk8) {
    case 0:
        sel = 0;
        if (pSys->mUnk20 == 0) {
            fn_802330D0(pMenu, 1);
        } else {
            fn_802330D0(pMenu, 5);
            fn_802330D0(pMenu, 6);
        }
        fn_802330D0(pMenu, 4);
        fn_802330D0(pMenu, 8);
        RPSysCursorDrawMgr::instance()->startDpdCheck();
        s32 i = lbl_804BF770->mUnk24 - 1;
        do {
            RPSysCursorDrawMgr::instance()->createPlayerCursor(
                (RPSysCursorDrawMgr::EPlayer)i);
        } while (--i >= 0);
        break;
    case 1:
        sel = 0xE;
        fn_802330D0(pMenu, 4);
        fn_802330D0(pMenu, 5);
        fn_802330D0(pMenu, 6);
        break;
    case 2:
        sel = 0x13;
        fn_802330D0(pMenu, 0);
        fn_802330D0(pMenu, 4);
        fn_802330D0(pMenu, 5);
        fn_802330D0(pMenu, 6);
        break;
    case 3:
        sel = 0x18;
        fn_802330D0(pMenu, 2);
        fn_802330D0(pMenu, 7);
        break;
    }

    pObj->mNextStateIndex = -1;
    pObj->mStateIndex = sel;
    pObj->mpState = pObj->mppState[sel];
    pObj->mpEventEnd = pObj->mEvent;
    pObj->mpUnk1A0 = pObj->mpUnk18C[pSys->mUnk18];
    fn_80216E14(pObj->mpUnk1A0);
}

/**
 * @brief Activates the pending state and dispatches it
 *
 * @param pObj Manager
 */
extern "C" void fn_80234280(Unk802356E4Mgr* pObj) {
    if (pObj->mNextStateIndex >= 0) {
        pObj->mStateIndex = pObj->mNextStateIndex;
        pObj->mpState = pObj->mppState[pObj->mNextStateIndex];
        pObj->mpEventEnd = pObj->mEvent;
        pObj->mNextStateIndex = -1;
    }

    pObj->mpState->unk0C();
}

/**
 * @brief Forwards to the object at the end of this one
 *
 * @param pObj Manager
 */
extern "C" s32 fn_80234278(Unk802356E4Mgr* pObj) {
    return fn_80216E00(pObj->mpUnk1A0);
}

/**
 * @brief Decrements an entry, appending it when missing
 *
 * @param pObj Manager
 * @param id Entry id
 * @param value Value used when the entry is appended
 *
 * @return Whether the entry's value is still non-zero
 */
extern "C" s32 fn_80234204(Unk802356E4Mgr* pObj, s32 id, s32 value) {
    Unk802356E4Event* pNew = pObj->mpEventEnd;
    Unk802356E4Event* pEntry = pNew;

    while (--pEntry >= pObj->mEvent) {
        if (pEntry->mId == id) {
            if (--pEntry->mValue <= 0) {
                pEntry->mValue = 0;
                return 0;
            }

            return 1;
        }
    }

    pObj->mpEventEnd++;
    pNew->mId = id;
    pNew->mValue = value;

    return value != 0;
}

/**
 * @brief Appends an entry to the table when it is missing
 *
 * @param pObj Manager
 * @param id Entry id
 *
 * @return Whether the entry was appended
 */
extern "C" s32 fn_802341BC(Unk802356E4Mgr* pObj, s32 id) {
    Unk802356E4Event* pNew = pObj->mpEventEnd;
    Unk802356E4Event* pEntry = pNew;

    while (--pEntry >= pObj->mEvent) {
        if (pEntry->mId == id) {
            return 0;
        }
    }

    pObj->mpEventEnd++;
    pNew->mId = id;

    return 1;
}

/**
 * @brief Looks up an entry, appending it with value 1 when missing
 *
 * @param pObj Manager
 * @param id Entry id
 *
 * @return Whether the entry's value is non-zero
 */
extern "C" s32 fn_80234160(Unk802356E4Mgr* pObj, s32 id) {
    Unk802356E4Event* pNew = pObj->mpEventEnd;
    Unk802356E4Event* pEntry = pNew;

    while (--pEntry >= pObj->mEvent) {
        if (pEntry->mId == id) {
            return pEntry->mValue > 0;
        }
    }

    pObj->mpEventEnd++;
    pNew->mId = id;
    pNew->mValue = 1;

    return 1;
}

/**
 * @brief Sets the value of an entry in the table
 *
 * @param pObj Manager
 * @param id Entry id
 * @param value New value
 */
extern "C" void fn_80234130(Unk802356E4Mgr* pObj, s32 id, s32 value) {
    Unk802356E4Event* pEntry = pObj->mpEventEnd;

    while (--pEntry >= pObj->mEvent) {
        if (pEntry->mId == id) {
            pEntry->mValue = value;
            return;
        }
    }
}

/**
 * @brief Queues a state of the match
 *
 * @param pObj Manager
 * @param state Index of the state to switch to
 */
extern "C" void fn_80234128(Unk802356E4Mgr* pObj, s32 state) {
    pObj->mNextStateIndex = state;
}

/**
 * @brief Tests whether one of the four controllers of the object is active
 */
extern "C" s32 fn_802340D4() {
    RPTnsSndObject** ppSndObject = lbl_804BF768->mppSndObject;

    return (ppSndObject[1]->mUnk30 == 1 || ppSndObject[3]->mUnk30 == 1) &&
           (ppSndObject[2]->mUnk30 == 1 || ppSndObject[4]->mUnk30 == 1);
}

// fabricated
/**
 * @brief Plays the demo skip sound on a player's Wii Remote and on the TV
 *
 * @param player Player number
 */
static inline void PlaySkipSe(s32 player) {
    RPSndAudioMgr::instance()->startSystemSeWithPlayer(
        "SE_TR_Common_Sports_DemoSkipButton", player);
    RPSndAudioMgr::instance()->startSystemSeWithRemote(
        "SE_TR_Common_Sports_DemoSkipButton_TVSP", 0xF);
}

/**
 * @brief Plays the demo-skip sound for the first player pressing A or B
 *
 * @return Whether a sound was played
 */
extern "C" s32 fn_80233F68() {
    s32 i = lbl_804BF770->mUnk24;

    while (--i >= 0) {
        if (EGG::CoreControllerMgr::instance()->getNthController(i)->downTrigger(
                EGG::cCORE_BUTTON_A | EGG::cCORE_BUTTON_B)) {
            PlaySkipSe(i);
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Looks for the highest pad channel holding any of the given buttons
 *
 * @param buttons Button mask
 * @param pChannel Channel of the pad that was found
 *
 * @return Whether a pad was found
 */
extern "C" s32 fn_80233EE8(void*, u32 buttons, u32* pChannel) {
    s32 channel = lbl_804BF770->mUnk24;

    while (--channel >= 0) {
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(channel);

        if (buttons & pController->getCoreStatus()->getTrigger()) {
            if (pChannel != NULL) {
                *pChannel = channel;
            }

            return 1;
        }
    }

    return 0;
}
