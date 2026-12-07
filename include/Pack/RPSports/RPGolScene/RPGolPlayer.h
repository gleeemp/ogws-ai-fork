#ifndef RP_SPORTS_GOL_PLAYER_H
#define RP_SPORTS_GOL_PLAYER_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

namespace EGG {
class ResTIMG;
}

/**
 * @brief Object the player drives at +0x28 (created by fn_802B18B4)
 *
 * TODO(fork): placeholder name; the layout the golf units reach is in
 * RPGolPlayerModel.h.
 */
class RPGolPlayerModel;

/**
 * @brief Object at the player's +0x88 member
 *
 * TODO(fork): placeholder name; only the fields below are seen from RPGolPlayer.
 */
class RPGolPlayerUnk88 {
public:
    char unk0[0x4C - 0x0];
    nw4r::math::VEC3* mpUnk4C; // at 0x4C
    char unk50[0x90 - 0x50];
    u16 mUnk90; // at 0x90
    u16 mUnk92; // at 0x92
};

/**
 * @brief Object at the player's +0x8C member
 *
 * TODO(fork): placeholder name; only the fields below are seen from RPGolPlayer.
 */
class RPGolPlayerUnk8C {
public:
    char unk0[0xC - 0x0];
    f32 mUnk0C; // at 0xC
    char unk10[0x40 - 0x10];
    u8 mUnk40; // at 0x40
    char unk41[0x1A4 - 0x41];
    s32 mUnk1A4; // at 0x1A4
};

/**
 * @brief Player action object at the player's +0xC4 member
 *
 * TODO(fork): placeholder name; slot 17 (0x4C) is the action request the unit sends.
 */
class RPGolPlayerAction {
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
    virtual void unk4C(s32 id); // at 0x4C

    char unk4[0x70 - 0x4];
    u32 mUnk70; // at 0x70
};

/**
 * @brief Condition object reached through lbl_804BF890
 *
 * TODO(fork): placeholder name; only the fields below are read from RPGolPlayer.
 */
class RPGolPlayerCond {
public:
    char unk0[0x58 - 0x0];
    s32 mUnk58; // at 0x58
    char unk5C[0x114 - 0x5C];
    s32 mUnk114; // at 0x114
    char unk118[0x11C - 0x118];
    s32 mUnk11C; // at 0x11C
    char unk120[0x138 - 0x120];
    s32 mUnk138; // at 0x138
};

/**
 * @brief Object behind lbl_804BF890
 *
 * TODO(fork): placeholder name; only the +0x6B4 member is seen from RPGolPlayer.
 */
class RPGolPlayerUnk890 {
public:
    char unk0[0x6B4 - 0x0];
    RPGolPlayerCond* mpCond; // at 0x6B4
};

/**
 * @brief Object behind lbl_804BF900
 *
 * TODO(fork): placeholder name; only the mode field below is seen from RPGolPlayer.
 */
class RPGolPlayerUnk900 {
public:
    char unk0[0x1C - 0x0];
    s32 mUnk1C; // at 0x1C
};

/**
 * @brief Controller object behind the player's +0xBC view of lbl_804BF948
 *
 * TODO(fork): placeholder name; only the flags below are seen from RPGolPlayer.
 */
class RPGolPlayerCtl {
public:
    char unk0[0x40 - 0x0];
    bool mUnk40; // at 0x40
    char unk41[0xC4 - 0x41];
    bool mUnkC4; // at 0xC4
};

/**
 * @brief Object behind lbl_804BF948
 *
 * TODO(fork): placeholder name; only the +0xBC member is seen from RPGolPlayer.
 */
class RPGolPlayerUnk948 {
public:
    char unk0[0xBC - 0x0];
    RPGolPlayerCtl* mpCtl; // at 0xBC
};

/**
 * @brief Golfer (0xCC bytes; RPGolPlayerManager constructs four in an array)
 */
class RPGolPlayer : public RP_DEBUG_STUB_1 {
public:
    s32 mUnk04[8];                 // at 0x04
    s32 mUnk24;                    // at 0x24 (fn_802AB778 compares it with 2)
    RPGolPlayerModel* mpUnk28;     // at 0x28
    EGG::ResTIMG* mpUnk2C;         // at 0x2C
    char unk30[0x34 - 0x30];
    u8 mUnk34;                     // at 0x34
    u8 mUnk35;                     // at 0x35
    char unk36;
    u8 mUnk37;                     // at 0x37
    bool mUnk38;                   // at 0x38 (RPGolPlayer.cpp stores a test here)
    char unk39[0x3C - 0x39];
    f32 mUnk3C;                    // at 0x3C
    f32 mUnk40[4];                 // at 0x40
    char unk50[0x54 - 0x50];
    nw4r::math::VEC3 mUnk54;       // at 0x54
    nw4r::math::VEC3 mUnk60;       // at 0x60
    u16 mUnk6C;                    // at 0x6C
    u16 mUnk6E;                    // at 0x6E
    s32 mUnk70;                    // at 0x70
    f32 mUnk74;                    // at 0x74
    s32 mUnk78;                    // at 0x78
    s32 mUnk7C;                    // at 0x7C
    u8 mUnk80;                     // at 0x80
    char unk81[0x84 - 0x81];
    s32 mUnk84;                    // at 0x84
    RPGolPlayerUnk88* mpUnk88;     // at 0x88
    RPGolPlayerUnk8C* mpUnk8C;     // at 0x8C
    f32 mUnk90;                    // at 0x90
    char unk94[0xC0 - 0x94];
    f32 mUnkC0;                    // at 0xC0
    RPGolPlayerAction* mpUnkC4;    // at 0xC4
    char unkC8[0xCC - 0xC8];
};

/**
 * @brief Handle block of the golfer's sound actor (TRPSndAudioHandles<10> layout)
 *
 * TODO(fork): placeholder name; only the fields below are seen from RPGolPlayer.
 */
class RPGolPlayerSoundHandles {
public:
    virtual f32 getOuterVolume(); // at 0x8
    virtual f32 getOuterPitch();  // at 0xC

    s32 mHandleCount;                        // at 0x40
    s32 unkC;                                // at 0x44
    nw4r::snd::SoundHandle mSoundHandles[10]; // at 0x48
};

/**
 * @brief Sound actor of the golfer, ten handles (<5, 5>)
 *
 * TODO(fork): placeholder name; the layout is TRPSndAudioActorBaseWithHandles<5, 5>
 * (handle count 10 in the destructor) plus the remote flag at 0x70.
 */
class RPGolPlayerSoundActor {
public:
    char unk0[0x10 - 0x0];
    bool mIsSilenced; // at 0x10
    char unk11[0x14 - 0x11];
    u32 WORD_0x14; // at 0x14
    char unk18[0x20 - 0x18];
    RPSndMoveValueF32 mVolume;          // at 0x20
    RPGolPlayerSoundHandles mHandles;   // at 0x3C

    u32 mRemoteFlag; // at 0x70

    bool isSilenced() const { return mIsSilenced; }
    RPSndMoveValueF32& getVolume() { return mVolume; }
    f32 getOuterVolume() { return mHandles.getOuterVolume(); }
    f32 getOuterPitch() { return mHandles.getOuterPitch(); }
    s32& getHandleCount() { return mHandles.mHandleCount; }
    s32& getHandleUnkC() { return mHandles.unkC; }
    nw4r::snd::SoundHandle& getSoundHandle(s32 idx) { return mHandles.mSoundHandles[idx]; }
};

//! @}

#endif
