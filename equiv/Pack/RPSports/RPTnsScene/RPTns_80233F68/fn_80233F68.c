#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the demo-skip sound, played for the first player
// pressing A or B. Types as the unit's own source uses them.

// Declarations of data defined in other units
extern Unk802356E4At770* lbl_804BF770;
extern "C" const char lbl_8038B828[];

/**
 * @brief Plays the demo-skip sound for the first player pressing A or B
 *
 * @return Whether a sound was played
 */
extern "C" s32 fn_80233F68() {
    const char* pName;
    s32 i = lbl_804BF770->mUnk24;

    while (--i >= 0) {
        if (EGG::CoreControllerMgr::instance()->getNthController(i)->downTrigger(
                EGG::cCORE_BUTTON_A | EGG::cCORE_BUTTON_B)) {
            pName = lbl_8038B828;
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 1 << i);

            pName = lbl_8038B828 + 0x23;
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, 0xF);
            return 1;
        }
    }

    return 0;
}
