// Behaviour-equivalent tier: plays the demo-skip sound for one player when that
// player's controller presses MINUS while the pause manager allows input.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysPauseMgr.h>

// Extern Data
extern "C" const char lbl_80387978[];

/**
 * @brief Plays the demo-skip sound for one player
 *
 * @param player Player index
 *
 * @return Whether the skip button was pressed
 */
extern "C" s32 fn_801EE52C(void*, s32 player) {
    if (!fn_8018CF28(RPSysPauseMgr::instance(), player)) {
        return 0;
    }

    bool pressed = EGG::CoreControllerMgr::instance()
                       ->getNthController(player)
                       ->downTrigger(EGG::cCORE_BUTTON_MINUS);
    if (!pressed) {
        return 0;
    }

    const char* pName = lbl_80387978 + 0x5C;
    RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 1 << player);

    pName = lbl_80387978 + 0x7F;
    RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 0xF);
    return 1;
}
