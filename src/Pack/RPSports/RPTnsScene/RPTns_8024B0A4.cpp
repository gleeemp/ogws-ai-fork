#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024AB30.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B0A4.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802318E0(void* pObject);
extern "C" void fn_802318A4(void* pObject);
extern "C" void fn_8024C194(void* pObj);
extern "C" void fn_8024C1A4(void* pObj);

// Forward declarations
extern "C" void fn_8024B0A4(Unk8024B084* pObj, const EGG::CoreController* pPad);

/**
 * @brief Restarts the match timer
 *
 * @param pObj Field object of the tennis actor
 */
extern "C" void fn_8024B728(Unk8024C010* pObj) {
    pObj->mUnk4470 = 30;
}

/**
 * @brief Destructor of the swing object
 */
Unk8024B084::~Unk8024B084() {}

// TODO(fork): 94.77% registers: the sound-slot wall recorded earlier is gone -
// retail's 0xB4 is the `u32` startSound overload, so the name wrapper now
// converts and calls startSound itself (see RPSndAudioMgr.h) instead of
// delegating through the `unsigned int` one, and the manager is reloaded per
// call as retail does. Left: the two system_halt argument setups order their
// li/addi like EGG_ASSERT_MSG does here rather than retail's (lis lis mr li
// addi addi), and the manager's saved register is r27 against retail's r28.
// Controller branches, scene calls and the flag handling all match.
/**
 * @brief Handles the controller input of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8024B3BC(Unk8024B084Child* pObj) {
    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->mIndex);

    if ((pObj->mpOwner->mFlags & 0x4) != 0) {
        Unk803C42D0* pScene = lbl_804BF768->mpUnk14->mpUnk18;
        fn_802287E4(pScene, 6, 1);
        fn_802318E0(lbl_804BF768->mpUnk14);
        fn_8024B0A4(pObj->mpOwner, pController);

        pController = EGG::CoreControllerMgr::instance()->getNthController(
            pObj->mIndex);

        if (pController->downTrigger(EGG::cCORE_BUTTON_A |
                                     EGG::cCORE_BUTTON_B)) {
            fn_802287E4(pScene, 0, 1);
            pScene->mpActor->mUnk70 = 0;
            fn_802318A4(lbl_804BF768->mpUnk14);
            pObj->mpOwner->mFlags &= ~0x4;

            RP_GET_INSTANCE(RPSndAudioMgr)
                ->startSystemSeWithRemote("SE_TR_Common_ModeChange_CTSP",
                                          1 << pObj->mIndex);
            RP_GET_INSTANCE(RPSndAudioMgr)
                ->startSystemSeWithRemote("SE_TR_Common_ModeChange_TVSP",
                                          0xF);
        }
    } else {
        pController = EGG::CoreControllerMgr::instance()->getNthController(
            pObj->mIndex);

        if (pController->downTrigger(EGG::cCORE_BUTTON_UP |
                                     EGG::cCORE_BUTTON_DOWN |
                                     EGG::cCORE_BUTTON_LEFT |
                                     EGG::cCORE_BUTTON_RIGHT |
                                     EGG::cCORE_BUTTON_A |
                                     EGG::cCORE_BUTTON_B)) {
            pController = EGG::CoreControllerMgr::instance()->getNthController(
                pObj->mIndex);

            if (pController->downTrigger(EGG::cCORE_BUTTON_A |
                                         EGG::cCORE_BUTTON_B)) {
                RP_GET_INSTANCE(RPSndAudioMgr)
                    ->startSystemSeWithRemote("SE_TR_Common_ModeChange_CTSP",
                                              1 << pObj->mIndex);
                RP_GET_INSTANCE(RPSndAudioMgr)
                    ->startSystemSeWithRemote("SE_TR_Common_ModeChange_TVSP",
                                              0xF);
            }

            pObj->mpOwner->mFlags |= 0x4;
        }
    }
}

/**
 * @brief Constructor
 */
Unk8024B084::Unk8024B084() {
    mFlags = 0;

    for (s32 i = 3; i >= 0; i--) {
        mChildren[i] = new Unk8024B084Child(i, this);
    }
}

/**
 * @brief Resets the tilt angles of the swing object
 */
void Unk8024B084::unk0C() {
    mFlags = 0;
    mAngle1C = 0.0f;
    mAngle20 = 0.0f;
    mInput1C = 0.0f;
    mInput20 = 0.0f;
}

/**
 * @brief Releases the children of the swing object
 */
void Unk8024B084::unk1C() {
    if ((mFlags & 1) != 0 && (mFlags & 2) != 0) {
        for (s32 i = 3; i >= 0; i--) {
            fn_8024B3BC(mChildren[i]);
        }
    }
}

/**
 * @brief Switches the mode bit of the swing object on or off
 *
 * @param pObj Object to switch
 * @param enable Whether the bit is set
 */
extern "C" void fn_8024B27C(Unk8024B084* pObj, s32 enable) {
    void* pArg = lbl_804BF768->mpUnk30->mUnk2C;

    if (enable != 0) {
        pObj->mFlags |= 1;
    } else {
        pObj->mFlags &= ~1;
        fn_8024C194(pArg);
    }
}

/**
 * @brief Switches the swing object on or off
 *
 * @param pObj Object to switch
 * @param enable Whether the object is switched on
 */
extern "C" void fn_8024B234(Unk8024B084* pObj, s32 enable) {
    void* pArg = lbl_804BF768->mpUnk30->mUnk2C;

    if (enable != 0) {
        pObj->mFlags |= 2;

        if ((pObj->mFlags & 1) != 0) {
            fn_8024C1A4(pArg);
        }
    } else {
        pObj->mFlags &= ~2;
        fn_8024C194(pArg);
    }
}

/**
 * @brief Tilts the swing object along the input of the scene
 *
 * @param pObj Object to update
 * @param pPad Input of the scene
 */
extern "C" void fn_8024B0A4(Unk8024B084* pObj, const EGG::CoreController* pPad) {
    if (pPad->downTrigger(3)) {
        pObj->mInput1C = 0.0f;
    }

    if (pPad->down(2)) {
        pObj->mInput1C += 0.02f;

        if (pObj->mInput1C > 1.0f) {
            pObj->mInput1C = 1.0f;
        }

        pObj->mAngle1C += pObj->mInput1C;

        if (pObj->mAngle1C > 180.0f) {
            pObj->mAngle1C -= 360.0f;
        }
    } else if (pPad->down(1)) {
        pObj->mInput1C += 0.02f;

        if (pObj->mInput1C > 1.0f) {
            pObj->mInput1C = 1.0f;
        }

        pObj->mAngle1C -= pObj->mInput1C;

        if (pObj->mAngle1C < -180.0f) {
            pObj->mAngle1C += 360.0f;
        }
    }

    if (pPad->downTrigger(0xC)) {
        pObj->mInput20 = 0.0f;
    }

    if (pPad->down(8)) {
        pObj->mInput20 += 0.02f;

        if (pObj->mInput20 > 1.0f) {
            pObj->mInput20 = 1.0f;
        }

        pObj->mAngle20 += pObj->mInput20;

        if (pObj->mAngle20 > 45.0f) {
            pObj->mAngle20 = 45.0f;
        }
    } else if (pPad->down(4)) {
        pObj->mInput20 += 0.02f;

        if (pObj->mInput20 > 1.0f) {
            pObj->mInput20 = 1.0f;
        }

        pObj->mAngle20 -= pObj->mInput20;

        if (pObj->mAngle20 < 0.0f) {
            pObj->mAngle20 = 0.0f;
        }
    }

    Unk803C4658* pView = lbl_804BF768->mpUnk14;
    Unk803C42D0* pState = pView->mpUnk18;

    pState->mpUnk68->field_0x60 = pObj->mAngle1C;
    pState->mpUnk68->field_0x64 = pObj->mAngle20;
}
