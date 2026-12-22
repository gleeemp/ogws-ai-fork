// Behaviour-equivalent tier: plays the advice sound effects and restarts the
// blink animation once.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

extern "C" const char lbl_80387510[];

/**
 * @brief Plays the advice sound effects and restarts the blink animation once
 *
 * @param pThis Advice layout
 */
extern "C" void fn_801EAE50(Unk801E7EB4Advice* pThis) {
    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80387510 + 0x9C,
                                                       pThis->mUnk24);
    RPSndAudioMgr::instance()->startSystemSeWithRemote(lbl_80387510 + 0xB7,
                                                       pThis->mUnk24);
    pThis->mpAnmObj[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
}
