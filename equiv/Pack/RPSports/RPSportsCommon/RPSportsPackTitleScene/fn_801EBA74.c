// Behaviour-equivalent tier: runs the Pack title screen scene's state machine.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysSystemWinMgr.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>
#include <Pack/RPSystem.h>

// Functions defined in other units
extern "C" void fn_801CCA0C(RPUtlLoadSaveDataScene* pScene);
extern "C" void fn_801CC9F4(RPUtlLoadSaveDataScene* pScene);
extern "C" bool fn_80209A58(Unk8020A110* pObj);
extern "C" void fn_80209ABC(Unk8020A110* pObj);
extern "C" void fn_80209BE8(Unk8020A110* pObj);
extern "C" void fn_8020B09C(Unk8020B294* pObj);
extern "C" void fn_8020B044(Unk8020B294* pObj);
extern "C" void fn_8020B160(Unk8020B294* pObj);
extern "C" void fn_8020A1D8(Unk803C3508* pObj);
extern "C" void fn_801D2634(Unk801D2684* pObj);

// Functions defined in this unit
extern "C" void fn_801EB86C(RPSportsPackTitleScene* pObj);

/**
 * @brief Updates the title screen scene state machine
 *
 * @param pObj Scene
 */
extern "C" void fn_801EBA74(RPSportsPackTitleScene* pObj) {
    fn_801CCA0C(pObj);

    switch (pObj->mState) {
    case 0x11:
        if (pObj->isSceneDisplay()) {
            pObj->mState = 0x12;
            fn_80209ABC(pObj->mpUnk8C);
            fn_8020B09C(pObj->mpUnk94);
        }
        break;
    case 0x12:
        if (fn_80209A58(pObj->mpUnk8C)) {
            pObj->mState = 0x13;
            fn_8020B044(pObj->mpUnk94);
        }
        break;
    case 0x13:
        if (pObj->mpUnk94->mpUnk08->mState == 2) {
            pObj->mState = 0x15;
            pObj->mUnk98 = 0;
        }
        break;
    case 0x14:
        if (pObj->mpWinMgr->mResult == RPSysSystemWinMgr::RESULT_CONTINUE) {
            pObj->mState = 0x15;
            pObj->mUnk98 = 0x4650;
        }
        break;
    case 0x15:
        fn_801EB86C(pObj);
        break;
    case 0x16:
        if (--pObj->mUnk98 < 0) {
            nw4r::snd::detail::BasicSound* pSound = RPSndAudioMgr::instance()
                ->getStreamHandle()
                ->detail_GetAttachedSound();
            if (pSound != NULL) {
                pSound->Stop(0x1E);
            }

            nw4r::ut::Color color = 0xFF;
            pObj->setFadeColor(color);
            fn_801CC9F4(pObj);
        }
        break;
    }

    fn_80209BE8(pObj->mpUnk8C);
    fn_8020A1D8(pObj->mpUnk90);
    fn_8020B160(pObj->mpUnk94);
    fn_801D2634(pObj->mpUnk9C);
}
