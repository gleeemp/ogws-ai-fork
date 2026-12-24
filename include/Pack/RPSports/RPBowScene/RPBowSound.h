#ifndef RP_SPORTS_BOW_SCENE_BOW_SOUND_H
#define RP_SPORTS_BOW_SCENE_BOW_SOUND_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSportsSndObject.h>

//! @addtogroup rp_bow
//! @{

/******************************************************************************
 *
 * RPBowSoundActor
 *
 ******************************************************************************/

/**
 * @brief Bowling sound actor with eight sound handles
 *
 * TODO(fork): placeholder name; symbols.txt has no name for this actor yet.
 */
class RPBowSoundActor : public TRPSndActor<4, 4> {
public:
    RPBowSoundActor() : TRPSndActor<4, 4>(1) {}

    virtual ~RPBowSoundActor() {} // at 0x8
};

/******************************************************************************
 *
 * RPBowBallSndObject
 *
 ******************************************************************************/

// Bowling's sound state, reset with every ball sound object
extern "C" f32 lbl_804BF9A0;
extern "C" u8 lbl_804BF9A4;

/**
 * @brief Sounds of the rolling ball (fabricated name)
 */
class RPBowBallSndObject : public RPSportsSndObject {
public:
    RPBowBallSndObject()
        : RPSportsSndObject(RPSndAudioMgr::instance()->getPlayer(),
                            RPSndAudioMgr::instance()->getSound3DManager(0),
                            FLAG_REMOTE_ALL),
          field_0x84(0),
          field_0x88(0),
          field_0x8C(0) {
        lbl_804BF9A0 = 0.0f;
        lbl_804BF9A4 = 0;
    }

    virtual ~RPBowBallSndObject() {}

    u32 field_0x84; // at 0x84
    u32 field_0x88; // at 0x88
    u32 field_0x8C; // at 0x8C
};


//! @}

#endif
