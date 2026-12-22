// Behaviour-equivalent tier: plays the player change sound and rumbles the
// changed player's remote.
#include <decomp/decomp.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysPlayerSelectScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

extern "C" char lbl_803846D0[];

/**
 * @brief Plays the player change sound and rumbles the player's remote
 *
 * @param player Player index
 * @param checkActive Whether to skip the sound when the player is active
 * @param forceActive Whether to use the active player's channel
 */
extern "C" void fn_801D3140(RPSysPlayerSelectScene*, s32 player,
                           s32 checkActive, s32 forceActive) {
    RPSysPlayerMgr* pPlayerMgr = RPSysPlayerMgr::instance();
    s32 remoteNum = pPlayerMgr->getRemoteNum();
    s32 channel = pPlayerMgr->getChannel(player);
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
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(lbl_803846D0, 1);
        break;
    }
    case 1: {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(lbl_803846D0, 2);
        break;
    }
    case 2: {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(lbl_803846D0, 4);
        break;
    }
    case 3: {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        pMgr->startSystemSeWithRemote(lbl_803846D0, 8);
        break;
    }
    }

    RP_GET_CORE_CTRL(channel)->rumble(RPSysCoreController::ERumblePattern_Change);
}
