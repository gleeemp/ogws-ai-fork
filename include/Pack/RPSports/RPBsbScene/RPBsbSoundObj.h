#ifndef RP_SPORTS_BSB_SOUND_OBJ_H
#define RP_SPORTS_BSB_SOUND_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPAudio/RPSndUtility.h>

//! @addtogroup rp_bsb
//! @{

template <>
inline TRPSndAudioActorBaseWithHandles<4, 4>::~TRPSndAudioActorBaseWithHandles() {}

template <> inline TRPSndObject<4>::~TRPSndObject() {}

/**
 * @brief Sound object that stops every sound player when it goes away
 *
 * fabricated: unnamed in the binary.
 */
class RPBsbSoundObjBase : public TRPSndObject<4> {
public:
    RPBsbSoundObjBase(nw4r::snd::SoundArchivePlayer& rPlayer,
                      nw4r::snd::Sound3DManager& rManager, u32 remoteFlag)
        : TRPSndObject<4>(rPlayer, rManager, remoteFlag) {}
    virtual ~RPBsbSoundObjBase() {
        for (u32 i = 0; i < RPSndUtility::getPlayer()->GetSoundPlayerCount();
             i++) {
            RPSndUtility::getPlayer()->GetSoundPlayer(i).StopAllSound(0);
        }
    }
};

/**
 * @brief Sound object of the field built as TRPSndObject<4>
 */
class RPBsbSoundObj4 : public RPBsbSoundObjBase {
public:
    RPBsbSoundObj4()
        : RPBsbSoundObjBase(RPSndAudioMgr::instance()->getPlayer(),
                            *smCommon3DManager[0], 0xF) {}
};

/**
 * @brief Class between the field's sound actor and its base
 *
 * fabricated: unnamed in the binary; the actor's destructor tests the object
 * once more than its known bases account for.
 */
class RPBsbFieldSoundActorBase : public TRPSndAudioActorBaseWithHandles<4, 4> {
public:
    RPBsbFieldSoundActorBase() : TRPSndAudioActorBaseWithHandles<4, 4>(1) {}
    virtual ~RPBsbFieldSoundActorBase() {}
};

/**
 * @brief Sound actor of the field built as TRPSndAudioActorBaseWithHandles
 */
class RPBsbFieldSoundActorObj : public RPBsbFieldSoundActorBase {
public:
    RPBsbFieldSoundActorObj() {
        mUnk70 = 0.0f;
        mUnk6C = 0.0f;
        mUnk74 = 0;
    }

    // TODO(fork): the slots are not called by this unit; empty bodies make the
    // reconstruction concrete.
    virtual void stopSound(u32, int) {}
    virtual void stopSound(unsigned int, int) {}
    virtual void stopSound(const char*, int) {}
    virtual void stopAllSound(int) {}
    virtual void setActorVolume(f32, int) {}
    virtual void update() {}

    s32 mUnk68; // at 0x68
    f32 mUnk6C; // at 0x6C
    f32 mUnk70; // at 0x70
    s32 mUnk74; // at 0x74
};

//! @}

#endif
