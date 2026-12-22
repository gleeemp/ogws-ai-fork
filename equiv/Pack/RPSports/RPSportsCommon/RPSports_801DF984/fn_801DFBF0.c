// Behaviour-equivalent tier: the Mii selection effect and sound.
#include <types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>

#include <nw4r/math.h>

extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;
extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" f32 lbl_804C1E98;
extern "C" const char lbl_803863F0[];
extern "C" void fn_801DE594(void* pOut, void* pThis, s32 idx);

/**
 * @brief Plays the Mii selection effect and sound
 *
 * @param pObj Object
 * @param arg0 Player index
 * @param arg1 Selected entry
 */
extern "C" void fn_801DFBF0(RPSportsObj* pObj, int arg0, int arg1) {
    const char* names[4] = {
        "Seq_choice_mii_blue",
        "Seq_choice_mii_red",
        "Seq_choice_mii_green",
        "Seq_choice_mii_yellow",
    };
    RPSysEffect effect(names[arg0], 3, 0);

    effect.create();

    nw4r::math::_VEC2 pos;
    fn_801DE594(&pos, pObj->mpPlayerSelect, arg1);

    effect.setPos(nw4r::math::VEC3(pos.x, pos.y, lbl_804C1E98));
    effect.update();

    u32 flag = spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer);
    spInstance__13RPSndAudioMgr->startSystemSeWithRemote(lbl_803863F0 + 0xBE,
                                                         flag);

    flag = spInstance__14RPSysPlayerMgr->getSpeakerFlag(pObj->mPlayer);
    spInstance__13RPSndAudioMgr->startSystemSeWithRemote(lbl_803863F0 + 0xD9,
                                                         flag);
}
