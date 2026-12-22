#ifndef RP_SPORTS_GOL_PLAYER_H
#define RP_SPORTS_GOL_PLAYER_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

class RPGolPlayerSoundActor;
class RPGolPowerBar;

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
    char unk94[0x1AC - 0x94];
};

/**
 * @brief Condition object reached through lbl_804BF890
 *
 * TODO(fork): placeholder name; only the fields below are read from RPGolPlayer.
 */
class RPGolPlayerCond {
public:
    char unk0[0x4C - 0x0];
    nw4r::math::VEC3* mpUnk4C; // at 0x4C
    char unk50[0x58 - 0x50];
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
 * TODO(fork): placeholder name; only the members below are seen from RPGolPlayer.
 */
class RPGolPlayerUnk890 {
public:
    char unk0[0x4 - 0x0];
    RPGolPlayerUnk88 mUnk04[4]; // at 0x4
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
class RPGolPlayer : public RPGolStubHead {
public:
    RPGolPlayer();
    virtual ~RPGolPlayer() {} // at 0x8

    s32 mUnk04[8];                 // at 0x04
    s32 mUnk24;                    // at 0x24 (fn_802AB778 compares it with 2)
    RPGolPlayerModel* mpUnk28;     // at 0x28
    EGG::ResTIMG* mpUnk2C;         // at 0x2C
    f32 mUnk30;                    // at 0x30
    u8 mUnk34;                     // at 0x34
    u8 mUnk35;                     // at 0x35
    u8 unk36;
    u8 mUnk37;                     // at 0x37
    bool mUnk38;                   // at 0x38 (RPGolPlayer.cpp stores a test here)
    char unk39[0x3C - 0x39];
    f32 mUnk3C;                    // at 0x3C
    f32 mUnk40[4];                 // at 0x40
    f32 mUnk50;                   // at 0x50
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
    RPGolPowerBar* mpUnk8C;     // at 0x8C
    f32 mUnk90;                    // at 0x90
    nw4r::math::VEC3 mUnk94;        // at 0x94
    Quaternion mUnkA0;             // at 0xA0
    Quaternion mUnkB0;             // at 0xB0
    f32 mUnkC0;                    // at 0xC0
    RPGolPlayerSoundActor* mpUnkC4; // at 0xC4
    u8 mUnkC8;                     // at 0xC8
};

/**
 * @brief Sound actor of the golfer, ten handles (<5, 5>)
 *
 * TODO(fork): placeholder name; the layout is TRPSndAudioActorBaseWithHandles<5, 5>
 * (handle count 10 in the destructor) plus the remote flag at 0x70.
 */
class RPGolPlayerSoundActor : public TRPSndAudioActorBaseWithHandles<5, 5> {
public:
    RPGolPlayerSoundActor() : TRPSndAudioActorBaseWithHandles<5, 5>(1) {}

    virtual ~RPGolPlayerSoundActor();

    virtual void stopSound(u32 id, int frames);            // at 0xC
    virtual void stopSound(unsigned int id, int frames);   // at 0x10
    virtual void stopSound(const char* pName, int frames); // at 0x14
    virtual void stopAllSound(int frames);                 // at 0x18
    virtual void setActorVolume(f32 volume, int frames);   // at 0x1C
    virtual void update();                                // at 0x20

    // TODO(fork): the names of the slots from 0x38 on are placeholders
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C(s32 id); // at 0x4C
    virtual void unk50();
    virtual void* unk54(u32 id, u32 arg); // at 0x54
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();

    virtual f32 getOuterVolume(); // at 0x64

    u32 mRemoteFlag; // at 0x70

    bool isSilenced() const { return mIsSilenced; }
    RPSndMoveValueF32& getVolume() { return mVolume; }
    TRPSndAudioHandles<10>& getHandles() { return *this; }
    s32& getHandleCount() { return mHandleCount; }
    s32& getHandleUnkC() { return unkC; }
    nw4r::snd::SoundHandle& getSoundHandle(s32 idx) { return mSoundHandles[idx]; }
};

//! @}

#endif
