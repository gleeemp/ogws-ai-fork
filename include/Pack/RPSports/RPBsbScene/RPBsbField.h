#ifndef RP_SPORTS_BSB_FIELD_H
#define RP_SPORTS_BSB_FIELD_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPAudio/RPSndObject.h>

#include <nw4r/math.h>

// Forward declarations
class RPGrpModel;
class RPGrpShadowTexture;
class RPSysEffect;
struct RPBsbSoundValueHolder;

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * RPBsbFieldData2
 *
 ******************************************************************************/

/**
 * @brief Second data object copied between two fields (0x16 bytes)
 *
 * TODO(fork): placeholder name; the unit reaches it as mpData2 in
 * RPBsbField and only its member at 0xC (a state switched on by the
 * sound updates) and the whole-object copy in fn_802539B8 are known.
 */
struct RPBsbFieldData2 {
    RPBsbFieldData2() : mUnk10(0xD), mUnk14(1), mUnk15(0) {}

    f32 mUnk00; // at 0x0
    f32 mUnk04; // at 0x4
    f32 mUnk08; // at 0x8
    s32 mUnk0C; // at 0xC
    u32 mUnk10; // at 0x10
    u8 mUnk14;  // at 0x14
    u8 mUnk15;  // at 0x15
};

/******************************************************************************
 *
 * RPBsbFieldData
 *
 ******************************************************************************/

/**
 * @brief Data object a field points to at 0x8 (0xC4 bytes)
 *
 * TODO(fork): placeholder name; no symbol in the binary names this
 * type. Two matrices at 0x0/0x30, the vectors at 0x60/0x6C, a third
 * matrix at 0x78 and the timer/state block at 0xA8 are all read by
 * the unit and by the many wrappers that keep this object at their
 * 0x8 member.
 */
struct RPBsbFieldData {
    // matrices at 0x0/0x30, vectors at 0x60/0x6C, a matrix at 0x78
    f32 mUnk00; // at 0x0
    f32 mUnk04; // at 0x4
    f32 mUnk08; // at 0x8
    f32 mUnk0C; // at 0xC
    f32 mUnk10; // at 0x10
    f32 mUnk14; // at 0x14
    f32 mUnk18; // at 0x18
    f32 mUnk1C; // at 0x1C
    f32 mUnk20; // at 0x20
    f32 mUnk24; // at 0x24
    f32 mUnk28; // at 0x28
    f32 mUnk2C; // at 0x2C
    f32 mUnk30; // at 0x30
    f32 mUnk34; // at 0x34
    f32 mUnk38; // at 0x38
    f32 mUnk3C; // at 0x3C
    f32 mUnk40; // at 0x40
    f32 mUnk44; // at 0x44
    f32 mUnk48; // at 0x48
    f32 mUnk4C; // at 0x4C
    f32 mUnk50; // at 0x50
    f32 mUnk54; // at 0x54
    f32 mUnk58; // at 0x58
    f32 mUnk5C; // at 0x5C
    f32 mUnk60; // at 0x60
    f32 mUnk64; // at 0x64
    f32 mUnk68; // at 0x68
    f32 mUnk6C; // at 0x6C
    f32 mUnk70; // at 0x70
    f32 mUnk74; // at 0x74
    f32 mUnk78; // at 0x78
    f32 mUnk7C; // at 0x7C
    f32 mUnk80; // at 0x80
    f32 mUnk84; // at 0x84
    f32 mUnk88; // at 0x88
    f32 mUnk8C; // at 0x8C
    f32 mUnk90; // at 0x90
    f32 mUnk94; // at 0x94
    f32 mUnk98; // at 0x98
    f32 mUnk9C; // at 0x9C
    f32 mUnkA0; // at 0xA0
    f32 mUnkA4; // at 0xA4
    u8 mUnkA8;                // at 0xA8
    u8 mUnkA9;                // at 0xA9
    u8 mUnkAA;                // at 0xAA
    u8 mUnkAB;                // at 0xAB
    u8 mUnkAC;                // at 0xAC
    u8 mUnkAD; // at 0xAD
    f32 mUnkB0;               // at 0xB0
    f32 mUnkB4;               // at 0xB4
    f32 mUnkB8;               // at 0xB8
    f32 mUnkBC;               // at 0xBC
    s32 mUnkC0;               // at 0xC0
};

/******************************************************************************
 *
 * RPBsbFieldSoundActor
 *
 ******************************************************************************/

/**
 * @brief Sound actor whose handles the field starts and stops
 *
 * The layout is TRPSndAudioActorBaseWithHandles as built by the
 * unit's own constructor for the 0x78-byte object at RPBsbField+0x88:
 * the volume interpolator at 0x20, the handle set (vtable, count and
 * eight nw4r::snd::SoundHandle values) at 0x3C, and the remote-send
 * flag at 0x68. Declared with the members public, as the fn_
 * functions in the unit that drive it are not members of the class.
 */
struct RPBsbFieldSoundActorVolume {
    char unk00[0x10];          // at 0x0
    bool mIsSilenced;          // at 0x10
    char unk11[0x20 - 0x11];   // at 0x11
    RPSndMoveValueF32 mVolume; // at 0x20
};

struct RPBsbFieldSoundActor : public RPBsbFieldSoundActorVolume,
                              public TRPSndAudioHandles<8> {
public:
    using TRPSndAudioHandles<8>::mHandleCount;
    using TRPSndAudioHandles<8>::mSoundHandles;

    u32 mRemoteFlag; // at 0x68
};

/******************************************************************************
 *
 * RPBsbSoundObject
 *
 ******************************************************************************/

/**
 * @brief Sound object of the baseball scene, told its position (0x84 bytes)
 *
 * The field keeps one at RPBsbField+0x84 and the scene object one at its
 * 0x5C; both are handed a position through the slot at 0x48.
 *
 * TODO(fork): placeholder view of the TRPSndObject<4> the field's
 * constructor allocates (its loudspeaker bases sit at 0x10/0x4C in that
 * object). Only the vtable pointer at 0x78 and its slot at 0x48 are
 * reached from these units; the header's TRPSndObject declares no vtable
 * there, so the slot is kept as unk48 until that vtable is recovered.
 */
class RPBsbSoundObject {
public:
    char unk00[0x78]; // at 0x0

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
    virtual void unk48(nw4r::math::VEC3* pPos); // at 0x48
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    //! Returns the value holder of the sound at the index (fn_802734E0)
    virtual RPBsbSoundValueHolder* unk5C(s32 arg, s32 zero); // at 0x5C
    virtual RPBsbSoundValueHolder* unk60(s32 arg, s32 zero); // at 0x60
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    //! Returns the value holder of the sound at the index (fn_80273638)
    virtual RPBsbSoundValueHolder* unk7C(s32 arg, s32 zero); // at 0x7C

    char unk7CGap[0x80 - 0x7C]; // at 0x7C
    s32 mUnk80;             // at 0x80
};

/******************************************************************************
 *
 * RPBsbField
 *
 ******************************************************************************/

/**
 * @brief Sports Pack Baseball field
 *
 * A model-debug style wrapper (model at 0x4, as in RPUtlModelDebug)
 * carrying its data object at 0x8, three RPSysEffect objects created
 * by fn_8025404C at 0x6C/0x70/0x74, the shadow texture at 0x80 and
 * the sound objects at 0x84/0x88. Member names other than the model
 * are placeholders by offset.
 *
 * The six virtual functions are the slots of the unit's vtable
 * (lbl_803C53F8, whose entries are fn_802542E8, fn_8025404C, fn_80253FBC,
 * fn_80253F2C, fn_802538F0 and fn_802536C4); their names are open work.
 * Declared with the members public, as the fn_ functions in the unit that
 * drive them are not members of the class.
 */
struct RPBsbField {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    //! Advances the field by the frame delta (fn_802538F0)
    virtual void VF_18(f32 value); // at 0x18
    virtual void VF_1C();          // at 0x1C

    RPGrpModel* mpModel;                  // at 0x4
    RPBsbFieldData* mpData;               // at 0x8
    u8 mUnk0C;                            // at 0xC
    u8 mUnk0D;                            // at 0xD
    u8 mUnk0E;                            // at 0xE
    u8 unk0F[0x14 - 0xF];                 // at 0xF
    f32 mUnk14;                           // at 0x14
    nw4r::math::VEC3 mUnk18;              // at 0x18
    nw4r::math::VEC3 mUnk24;              // at 0x24
    nw4r::math::MTX34 mUnk30;             // at 0x30
    nw4r::math::VEC3 mUnk60;              // at 0x60
    RPSysEffect* mpEffect6C;              // at 0x6C
    RPSysEffect* mpEffect70;              // at 0x70
    RPSysEffect* mpEffect74;              // at 0x74
    f32 mUnk78;                           // at 0x78
    RPBsbFieldData2* mpData2;             // at 0x7C
    RPGrpShadowTexture* mpShadowTexture;  // at 0x80
    RPBsbSoundObject* mpSound84;          // at 0x84
    void* mpSound88;                      // at 0x88
    s32 mUnk8C;                           // at 0x8C
    s32 mUnk90;                           // at 0x90
};

//! @}

#endif
