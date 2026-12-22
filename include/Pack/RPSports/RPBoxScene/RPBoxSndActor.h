#ifndef RP_BOX_SND_ACTOR_H
#define RP_BOX_SND_ACTOR_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>

#include <nw4r/snd.h>

// Forward declarations
class Unk802EEB1CB3Base;

/**
 * @brief Sound actor holding sound handles, as seen by RPBox_802EEB1C
 *
 * TODO(fork): placeholder name; the boxing sound actor is not named in
 * symbols.txt yet. Layout evidence: the constructor in RPBoxSound.cpp
 * (fn_802EDB50) allocates 0xA0 bytes, builds four sound 3D actors at 0x0,
 * the RPSndAudioActorBase part at 0x10 (silenced flag at 0x20, volume move
 * value at 0x30), twelve sound handles at 0x58 and sets the flag at 0x90
 * to 15 (the remote flag all bits set).
 */
struct Unk802EEB1CObj {
    nw4r::snd::Sound3DActor* mSound3DActors[4]; // at 0x0
    void* mpBaseVtable;                         // at 0x10
    char unk14[0x20 - 0x14];                    // at 0x14
    bool mIsSilenced;                           // at 0x20
    char unk21[0x30 - 0x21];                    // at 0x21
    RPSndMoveValueF32 mVolume;                  // at 0x30
    TRPSndAudioHandles<12> mHandles;            // at 0x4C
    void* mVtable;                              // at 0x88
    bool mUnk8C;                                // at 0x8C
    char unk8D[0x90 - 0x8D];                    // at 0x8D
    u32 mRemoteFlag;                            // at 0x90
};

/**
 * @brief Base of the boxing sound actor's primary vtable view, up to its
 * vtable pointer at 0x88
 */
class Unk802EEB1CB3Base {
public:
    char unk0[0x88]; // at 0x0
};

/**
 * @brief Primary interface of the boxing sound actor (vtable at 0x88)
 *
 * TODO(fork): placeholder name; only its slots at 0xBC..0xCC are called
 * from this unit. Those slots are the start/hold/prepare-at-index methods
 * whose implementations (fn_802E1490, fn_802E1030, fn_802EE798,
 * fn_802EE688 and fn_802EE5A0 in the neighbouring units) start the sound
 * through the sound 3D actor at the given index and send its remote
 * parameters. The remaining slots keep placeholder names by offset.
 */
class Unk802EEB1CObjVt : public Unk802EEB1CB3Base {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void unkA8();
    virtual void unkAC();
    virtual void unkB0();
    virtual void unkB4();
    virtual void unkB8();
    virtual void startSoundAtIndex(nw4r::snd::SoundHandle* pHandle, u32 id,
                                   s32 index); // at 0xBC
    virtual void holdSoundAtIndex(nw4r::snd::SoundHandle* pHandle, u32 id,
                                  s32 index); // at 0xC0
    virtual void prepareSoundAtIndex(nw4r::snd::SoundHandle* pHandle, u32 id,
                                     s32 index); // at 0xC4
    virtual void startSoundWithFlagAtIndex(nw4r::snd::SoundHandle* pHandle,
                                           u32 id, u32 playerFlag,
                                           s32 index); // at 0xC8
    virtual void holdSoundWithFlagAtIndex(nw4r::snd::SoundHandle* pHandle,
                                          u32 id, u32 playerFlag,
                                          s32 index); // at 0xCC
    virtual void unkD0();
};

/**
 * @brief Sound actor with sixteen handles, as seen by RPBox_802EEB1C
 *
 * TODO(fork): placeholder name; layout evidence: fn_802F0D0C reads the
 * silenced flag at 0x10, the volume move value at 0x20 and the handles
 * sub-object at 0x3C (count at 0x40, handles at 0x48), and passes the word
 * at 0x88 as the player flag to setRemoteSend.
 */
struct Unk802F0D0CObj {
    void* mVtable;                    // at 0x0
    char unk4[0x10 - 0x4];            // at 0x4
    bool mIsSilenced;                 // at 0x10
    char unk11[0x20 - 0x11];          // at 0x11
    RPSndMoveValueF32 mVolume;        // at 0x20
    TRPSndAudioHandles<16> mHandles;  // at 0x3C
    u32 mRemoteFlag;                  // at 0x88
};

/**
 * @brief Sound actor with twelve handles, as seen by RPBoxSound
 *
 * TODO(fork): placeholder name; the same actor as Unk802F0D0CObj with a
 * twelve-handle set, which is the actor RPBoxSound.cpp destroys: its
 * destructor fn_802EE130 clears the handle count and the unknown word at 0x40
 * and 0x44, destroys the twelve handles at 0x48 (stored element size 4) and
 * then runs the RPSndAudioActorBase part whose vtable pointer sits at 0x0.
 */
struct Unk802EE130Obj {
    void* mpBaseVtable;               // at 0x0
    char unk4[0x10 - 0x4];            // at 0x4
    bool mIsSilenced;                 // at 0x10
    char unk11[0x20 - 0x11];          // at 0x11
    RPSndMoveValueF32 mVolume;        // at 0x20
    TRPSndAudioHandles<12> mHandles;  // at 0x3C
};

#endif
