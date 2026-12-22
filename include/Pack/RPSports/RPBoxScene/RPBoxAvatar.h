#ifndef RP_BOX_AVATAR_H
#define RP_BOX_AVATAR_H
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

// Forward declarations
class RPGrpCaptureTexture;
class RPGrpScreen;
class RPSysMiddleDB;
class RPGrpModel;

//! @addtogroup rp_box
//! @{

/**
 * @brief Base of the cameras of the avatar, vtable lbl_803C97DC
 *
 * TODO(fork): placeholder names. The virtuals are still free functions, so the
 * classes only declare them and their vtables stay in the split data.
 */
class Unk802F25F4Cam : public Unk802E9604Cam {
public:
    Unk802F25F4Cam() : mUnk220(0) {
        mUnk23E = 0;
    }

    // fabricated names; Reset and Update are the two inherited slots
    virtual void v18();                      // at 0x18
    virtual void v1C(int shot, f32 time) = 0; // at 0x1C
    virtual void v20() = 0;                  // at 0x20

    u8 mUnk220;                  // at 0x220
    u8 unk221[0x224 - 0x221];    // at 0x221
    RPUtlState<u16> mShotState;  // at 0x224
    u16 mUnk23C;                 // at 0x23C
    u16 mUnk23E;                 // at 0x23E
};

//! Camera of the avatar, vtable lbl_803C97B8
class Unk803C97B8Cam : public Unk802F25F4Cam {
public:
    virtual void v18();
    virtual void v1C(int shot, f32 time);
    virtual void v20();
};

//! Camera of the avatar, vtable lbl_803C9770
class Unk803C9770Cam : public Unk802F25F4Cam {
public:
    virtual void v18();
    virtual void v1C(int shot, f32 time);
    virtual void v20();
};

/**
 * @brief Camera of the avatar of the boxing scene, vtable lbl_803C9740
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class Unk803C9740Cam : public Unk802F25F4Cam {
public:
    virtual void v18();
    virtual void v1C(int shot, f32 time);
    virtual void v20();

    //! Shot number; mUnk18 is the direction the camera turns in
    RPUtlState<s32> mShot; // at 0x240
};

/**
 * @brief Camera of the avatar of the boxing scene, vtable lbl_803C9794
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet.
 */
class Unk803C9794Cam : public Unk802F25F4Cam {
public:
    virtual void v18();
    virtual void v1C(int shot, f32 time);
    virtual void v20();

    f32 mUnk240; // at 0x240
    f32 mUnk244; // at 0x244
    f32 mUnk248; // at 0x248
    f32 mUnk24C; // at 0x24C
    f32 mUnk250; // at 0x250
    f32 mUnk254; // at 0x254
    f32 mUnk258; // at 0x258
    f32 mUnk25C; // at 0x25C
    f32 mUnk260; // at 0x260
    nw4r::math::VEC3 mUnk264; // at 0x264
};

//! @brief Item of the lists the avatar manager updates (fabricated name)
class Unk802F5084Item {
public:
    virtual void v08();
    virtual void v0C(int arg); // at 0xC
};

/**
 * @brief Two models the avatar manager updates together
 *
 * TODO(fork): placeholder name; the pair is only walked two pointers at a
 * time.
 */
struct Unk802F5084Pair {
    Unk802F5084Item* mpUnk0; // at 0x0
    Unk802F5084Item* mpUnk4; // at 0x4
};

/**
 * @brief Avatar manager of the boxing scene
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. It
 * is the debug stub fn_801C2A20 constructs (RPUtlDebugStub1.cpp), so its first
 * four members are that stub's. Its vtable (lbl_803C9828) holds the deleting
 * destructor fn_802F5598 and the virtuals fn_802F5220 (0x0C), fn_802F5084
 * (0x10), fn_802F4F68 (0x14), fn_802F4F40 (0x18), fn_802F4F3C (0x1C),
 * fn_802F47B0 (0x20) and fn_802F47AC (0x24); a second interface sits at 0x2E8
 * (lbl_803C9850). Its virtuals are still free functions because their bodies
 * live in this unit only.
 */
class Unk802F55F4Obj {
public:
    //! Vtable pointer written by the constructor
    void* mpVtbl; // at 0x0
    //! Next debug stub in the list of this unit
    Unk802F55F4Obj* mpNext; // at 0x4
    //! Next debug stub in the other list of this unit
    Unk802F55F4Obj* mpNextUnk; // at 0x8
    //! Debug stub flags
    u16 mFlags; // at 0xC
    char unkE[0x10 - 0xE]; // at 0xE
    //! Mii database the icons are picked from
    RPSysMiddleDB* mpMiddleDB; // at 0x10
    //! Capture texture the avatar models are built from
    RPGrpCaptureTexture* mpCapTexture; // at 0x14
    //! Models of the avatar, selected by the index at 0x2A4
    RPGrpModel* mpModels[3]; // at 0x18
    //! First table of model pairs. TODO(fork): the count is unknown; the
    //! array is sized to reach the table at 0xA4.
    Unk802F5084Pair mPairs0[16]; // at 0x24
    //! Second table of model pairs. TODO(fork): the count is unknown; the
    //! array is sized to reach 0x124.
    Unk802F5084Pair mPairs1[16]; // at 0xA4
    char unk124[0x2A4 - 0x124]; // at 0x124
    u32 mUnk2A4;               // at 0x2A4
    s16 mUnk2A8;               // at 0x2A8
    u16 mUnk2AA;               // at 0x2AA
    u16 mIconSize[2];          // at 0x2AC
    f32 mUnk2B0;               // at 0x2B0
    f32 mUnk2B4;               // at 0x2B4
    f32 mUnk2B8;               // at 0x2B8
    f32 mUnk2BC;               // at 0x2BC
    f32 mUnk2C0;               // at 0x2C0
    f32 mUnk2C4;               // at 0x2C4
    s32 mUnk2C8;               // at 0x2C8
    //! Animation the avatar plays
    RPUtlStateBase<s32> mAnm; // at 0x2CC
    //! Vtable pointer of the state (lbl_803C9850)
    void* mpUnk2E8; // at 0x2E8
};

/**
 * @brief Object the global lbl_804BF958 points at, the boxing scene
 *
 * TODO(fork): placeholder name; this unit only follows its pointer at 0xB4.
 */
struct Unk802F4F40Local;

// Forward declarations
struct Unk802F6CD8;

//! Sub-object the scene reaches at 0x9C
struct Unk802F4F40Sub9C {
    char unk00[0x438]; // at 0x0
    void* mpUnk438;    // at 0x438
};

//! Sub-object the scene reaches at 0xAC
struct Unk802F4F40SubAC {
    s32 mUnk0;               // at 0x0
    u8 mUnk4;                // at 0x4
    char unk05[0x38 - 0x5];  // at 0x5
    s32 mUnk38;              // at 0x38
    char unk3C[0xCC - 0x3C]; // at 0x3C
    u8 mUnkCC;               // at 0xCC
};

//! Sub-object the scene reaches at 0xA0
struct Unk802F4F40SubA0 {
    char unk00[0x4]; // at 0x0
    s32 mUnk4;       // at 0x4
};

struct Unk802F4F40Scene {
    char unk00[0x9C];             // at 0x0
    Unk802F4F40Sub9C* mpUnk9C;    // at 0x9C
    Unk802F4F40SubA0* mpUnkA0;    // at 0xA0
    void* mpSound;                // at 0xA4
    char unkA8[0xAC - 0xA8];      // at 0xA8
    Unk802F4F40SubAC* mpUnkAC;    // at 0xAC
    Unk802F6CD8* mpB0;            // at 0xB0
    Unk802F4F40Local* mpUnkB4;    // at 0xB4
    char unkB8[0xD8 - 0xB8];      // at 0xB8
    RPGrpScreen* mpScreen;        // at 0xD8
};

/**
 * @brief Object the scene's pointer at 0xB4 refers to
 *
 * TODO(fork): placeholder name; the fields the avatar reads.
 */
struct Unk802F4F40Local {
    char unk00[0x32]; // at 0x0
    u8 mUnk32;        // at 0x32
    u8 mUnk33;        // at 0x33
    char unk34[0x6];  // at 0x34
    u8 mUnk3A;        // at 0x3A
    u8 mUnk3B;        // at 0x3B
    u8 mUnk3C;        // at 0x3C
    u32 mUnk40;       // at 0x40
    u32 mUnk44;       // at 0x44
};

/**
 * @brief Object fn_802F4180 constructs
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. Like
 * the manager below it starts with the four members of the debug stub
 * fn_801C2A20 constructs (RPUtlDebugStub1.cpp). Its vtable (lbl_803C9718) holds
 * the deleting destructor fn_802F42E4 and the virtuals fn_802F3EEC (0x0C),
 * fn_802F3EE8 (0x10), fn_802F3E54 (0x14), fn_802F3E50 (0x18), fn_802F3E4C
 * (0x1C), fn_802F3DB8 (0x20) and fn_802F4340 (0x24).
 */
class Unk802F4180Obj {
public:
    //! Vtable pointer written by the constructor
    void* mpVtbl; // at 0x0
    //! Next debug stub in the list of this unit
    Unk802F4180Obj* mpNext; // at 0x4
    //! Next debug stub in the other list of this unit
    Unk802F4180Obj* mpNextUnk; // at 0x8
    //! Debug stub flags
    u16 mFlags; // at 0xC
    char unkE[0x18 - 0xE]; // at 0xE
    u32 mUnk18;            // at 0x18
};

/**
 * @brief Small polymorphic object of this unit
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. Eight
 * bytes of data precede the vtable pointer at 0x8, so the class has a
 * non-polymorphic base or the pointer was declared after them. Its vtable
 * (lbl_803C9860) holds the deleting destructor fn_802F5760 and the virtuals
 * fn_802F5748 (0x0C), fn_802F573C (0x10) and fn_802F56A4 (0x14), which are still
 * free functions because their bodies live in this unit only.
 */
class Unk802F573CObj {
public:
    s32 mUnk0;    // at 0x0
    f32 mUnk4;    // at 0x4
    void* mpVtbl; // at 0x8
};

/**
 * @brief Object fn_802F57A0 and fn_802F57CC fill in
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. The
 * word at 0xC is always 2 and comes first in the table lbl_80390D00, whose
 * entries are 0xC bytes of the same shape.
 */
struct Unk802F57A0Obj {
    f32 mUnk00; // at 0x0
    f32 mUnk04; // at 0x4
    f32 mUnk08; // at 0x8
    u32 mUnk0C; // at 0xC
    u16 mUnk10; // at 0x10
    u16 mUnk12; // at 0x12
    u16 mUnk14; // at 0x14
    u16 mUnk16; // at 0x16
};

//! @}

#endif
