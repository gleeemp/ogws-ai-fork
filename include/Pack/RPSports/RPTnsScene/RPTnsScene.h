#ifndef RP_SPORTS_TNS_SCENE_H
#define RP_SPORTS_TNS_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Sports Pack Tennis scene
 */
class RPTnsScene : public RPSportsBaseScene {
private:
    char unk9C[0xA0 - 0x9C];
};

/**
 * @brief Sound actor of the tennis scene, as seen by RPTns_802151B4
 *
 * TODO(fork): placeholder name; layout evidence: fn_8021633C reads the
 * silenced flag at 0x10, the outer volume moves the value at 0x20, the handles
 * start at 0x3C (count at 0x40, slots at 0x48) and the word at 0x60 is passed
 * to setRemoteSend as the player flag.
 */
struct Unk8021633CObj {
    char unk0[0x10];                 // at 0x0
    bool mIsSilenced;                // at 0x10
    char unk11[0x20 - 0x11];         // at 0x11
    RPSndMoveValueF32 mVolume;       // at 0x20
    TRPSndAudioHandles<6> mHandles;  // at 0x3C
    u32 mRemoteFlag;                 // at 0x60
};

//! @}

#endif
