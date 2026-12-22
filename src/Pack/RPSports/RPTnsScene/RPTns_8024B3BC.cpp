#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B084.h>

#include <egg/core.h>

// Declarations of functions defined in other units
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802318E0(void* pObject);
extern "C" void fn_802318A4(void* pObject);
extern "C" void fn_8024B0A4(Unk8024B084* pObj, const EGG::CoreController* pPad);

// Declarations of data defined in other units
extern "C" u8 lbl_8038C7E0[];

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
                ->startSystemSeWithRemote((const char*)lbl_8038C7E0,
                                          1 << pObj->mIndex);
            RP_GET_INSTANCE(RPSndAudioMgr)
                ->startSystemSeWithRemote((const char*)lbl_8038C7E0 + 0x1D,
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
                    ->startSystemSeWithRemote((const char*)lbl_8038C7E0,
                                              1 << pObj->mIndex);
                RP_GET_INSTANCE(RPSndAudioMgr)
                    ->startSystemSeWithRemote((const char*)lbl_8038C7E0 + 0x1D,
                                              0xF);
            }

            pObj->mpOwner->mFlags |= 0x4;
        }
    }
}
