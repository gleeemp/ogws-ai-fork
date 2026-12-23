#ifndef RP_BOX_SOUND_ACTOR_H
#define RP_BOX_SOUND_ACTOR_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>

#include <nw4r/snd.h>

// Extern Data
extern u32 lbl_804BF960;
extern u32 lbl_804BF968;

/**
 * @brief Boxing scene sound actor with four sound 3D actors and twelve handles
 */
class RPBoxSoundActorBase : public TRPSndAudio3DActor<4>,
                            public TRPSndAudioActorBaseWithHandles<4, 8> {
public:
    RPBoxSoundActorBase()
        : TRPSndAudio3DActor<4>(RPSndAudioMgr::instance()->getPlayer()),
          TRPSndAudioActorBaseWithHandles<4, 8>(0),
          mUnk8C(false),
          mRemoteFlag(0xF) {}

    virtual ~RPBoxSoundActorBase();

    virtual void stopSound(u32 id, int frames);            // at 0xC
    virtual void stopSound(unsigned int id, int frames);   // at 0x10
    virtual void stopSound(const char* pName, int frames); // at 0x14
    virtual void stopAllSound(int frames);                 // at 0x18
    virtual void setActorVolume(f32 volume, int frames);   // at 0x1C
    virtual void update();                                 // at 0x20

public:
    bool mUnk8C;     // at 0x8C
    u32 mRemoteFlag; // at 0x90
};

/**
 * @brief Boxing scene sound actor with per-sound counters
 */
class RPBoxSoundActor : public RPBoxSoundActorBase {
public:
    RPBoxSoundActor() {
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
 */
class RPBoxSoundActor16 : public TRPSndAudioActorBaseWithHandles<4, 12> {
public:
    RPBoxSoundActor16()
        : TRPSndAudioActorBaseWithHandles<4, 12>(1) {
        lbl_804BF968 = 0;
        mUnk8C = 0;
        mUnk90 = 0;
        mUnk94 = 0;
    }

    virtual ~RPBoxSoundActor16();

    virtual void stopSound(u32 id, int frames);            // at 0xC
    virtual void stopSound(unsigned int id, int frames);   // at 0x10
    virtual void stopSound(const char* pName, int frames); // at 0x14
    virtual void stopAllSound(int frames);                 // at 0x18
    virtual void setActorVolume(f32 volume, int frames);   // at 0x1C
    virtual void update();                                 // at 0x20

public:
    u32 mUnk88; // at 0x88
    s32 mUnk8C; // at 0x8C
    s32 mUnk90; // at 0x90
    s32 mUnk94; // at 0x94
};

#endif
