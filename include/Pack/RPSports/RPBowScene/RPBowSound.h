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
 *
 * Layout evidence: fn_80323680 in RPBow_80320EFC destroys it - the vtable
 * pointer __vt__19RPSndAudioActorBase sits at 0x0, so the RPSndAudioActorBase part
 * (silenced flag 0x10, volume interpolator 0x20) fills 0x0..0x3C, and the
 * TRPSndAudioHandles<8> base puts its vtable, handle count and unknown word at
 * 0x3C/0x40/0x44 and eight 4-byte nw4r::snd::SoundHandle values at 0x48.
 */
class RPBowSoundActor : public TRPSndAudioActorBaseWithHandles<4, 4> {
public:
    RPBowSoundActor() : TRPSndAudioActorBaseWithHandles<4, 4>(1) {}

    virtual ~RPBowSoundActor();

    virtual void stopSound(u32 id, int frames);
    virtual void stopSound(unsigned int id, int frames);
    virtual void stopSound(const char* pName, int frames);
    virtual void stopAllSound(int frames);
    virtual void setActorVolume(f32 volume, int frames);
    virtual void update();

    // Slots after the base virtuals, in the retail vtable order.
    virtual void updateVolume();                                       // at 0x38
    virtual nw4r::snd::SoundHandle* startSound(u32 id);                // at 0x3C
    virtual nw4r::snd::SoundHandle* startSoundWithFlag(u32 id, u32 playerFlag); // at 0x40
    virtual nw4r::snd::SoundHandle* startSoundAtIndex(u32 id, s32 index); // at 0x44
    virtual nw4r::snd::SoundHandle* startSound(unsigned int id);       // at 0x48
    virtual nw4r::snd::SoundHandle* holdSound(u32 id);                 // at 0x4C
    virtual nw4r::snd::SoundHandle* holdSound(const char* pName);      // at 0x50
    virtual void startSoundWithRemotePlayer(u32 id, u32 remoteFlag);   // at 0x54
    virtual nw4r::snd::SoundHandle* holdSound(const char* pName, u32 playerFlag); // at 0x58
    virtual nw4r::snd::SoundHandle* prepareSound(u32 id);              // at 0x5C
    virtual nw4r::snd::SoundHandle* prepareSoundAtIndex(u32 id, s32 index); // at 0x60
    virtual f32 getVolume();                                           // at 0x64

    u32 field_0x68; // at 0x68, not set by the constructor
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

    virtual ~RPBowBallSndObject();

    u32 field_0x84; // at 0x84
    u32 field_0x88; // at 0x88
    u32 field_0x8C; // at 0x8C
};

/**
 * @brief Layout of the bowling sound object destroyed by fn_80320C7C
 *
 * The vtable group at 0x78 is the object's own, the one at 0x10 belongs to
 * RPSndAudioActorBase and the one at 0x4C to its set of eight 4-byte sound
 * handles.
 */
struct Unk80320C7CObj {
    char unk00[0x10];                       // at 0x0
    void* mpBaseVtable;                     // at 0x10
    char unk14[0x4C - 0x14];                 // at 0x14
    void* mpHandlesVtable;                  // at 0x4C
    u32 mHandleCount;                       // at 0x50
    u32 unk54;                              // at 0x54
    nw4r::snd::SoundHandle mSoundHandles[8]; // at 0x58
    void* mVtable;                          // at 0x78
};

//! @}

#endif
