#ifndef RP_SPORTS_BSB_SOUND_OBJ_H
#define RP_SPORTS_BSB_SOUND_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPAudio/RPSportsSndObject.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Sound object of the field
 */
class RPBsbSoundObj4 : public RPSportsSndObject {
public:
    RPBsbSoundObj4()
        : RPSportsSndObject(RPSndAudioMgr::instance()->getPlayer(),
                            *smCommon3DManager[0], 0xF) {}
};

/**
 * @brief Sound actor of the baseball scene, eight handles
 */
class RPBsbFieldSoundActorObj : public TRPSndActor<4, 4> {
public:
    RPBsbFieldSoundActorObj() : TRPSndActor<4, 4>(1) {
        mUnk70 = 0.0f;
        mUnk6C = 0.0f;
        mUnk74 = 0;
    }

    f32 mUnk6C; // at 0x6C
    f32 mUnk70; // at 0x70
    s32 mUnk74; // at 0x74
};

//! @}

#endif
