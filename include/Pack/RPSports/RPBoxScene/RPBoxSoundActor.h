#ifndef RP_BOX_SOUND_ACTOR_H
#define RP_BOX_SOUND_ACTOR_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSportsSndObject.h>

#include <nw4r/snd.h>

// Extern Data
extern u32 lbl_804BF960;
extern u32 lbl_804BF968;

/**
 * @brief Boxing scene sound object with per-sound counters
 *
 * fabricated: unnamed in the binary.
 */
class RPBoxSoundActor : public TRPSportsSndObject<4, 8> {
public:
    RPBoxSoundActor()
        : TRPSportsSndObject<4, 8>(RPSndAudioMgr::instance()->getPlayer(),
                                   *smCommon3DManager[0], FLAG_REMOTE_ALL) {
        lbl_804BF960 = 0;
        mUnk94 = 0;
        mUnk98 = 0;
        mUnk9C = 0;
    }

public:
    s32 mUnk94; // at 0x94
    s32 mUnk98; // at 0x98
    s32 mUnk9C; // at 0x9C
};

/**
 * @brief Boxing scene sound actor with sixteen handles
 *
 * fabricated: unnamed in the binary.
 */
class RPBoxSoundActor16 : public TRPSndActor<4, 12> {
public:
    RPBoxSoundActor16()
        : TRPSndActor<4, 12>(1) {
        lbl_804BF968 = 0;
        mCounter = 0;
        mState90 = 0;
        mState94 = 0;
    }

    virtual ~RPBoxSoundActor16() {} // at 0x8

public:
    s32 mCounter; // at 0x8C
    s32 mState90; // at 0x90
    s32 mState94; // at 0x94
};

#endif
