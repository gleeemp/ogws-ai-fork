#ifndef RP_SPORTS_BSB_8026C834_H
#define RP_SPORTS_BSB_8026C834_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Forward declarations
struct BsbMtxFlat;
struct Unk8026D574;
struct MotionObj;
struct RPBsbField;
struct Unk80260314Obj;
struct Unk80282BC8Arg;
class Unk803C5F58Obj50;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief State of the action an object steps through (0x14 bytes)
 */
struct BsbState {
    f32 mUnk00; // at 0x0 (the value the action ends on)
    s32 mUnk04; // at 0x4 (the step the action is at)
    s32 mUnk08; // at 0x8 (the kind the probability reads)
    u8 mUnk0C;  // at 0xC
    u8 mUnk0D;  // at 0xD
    u8 mUnk0E;  // at 0xE
    f32 mUnk10; // at 0x10 (the result of the step)
};

/**
 * @brief Object at 0x10 of Unk803C5F58
 *
 * TODO(fork): placeholder view; only the pointer at 0x50 and the byte at 0x485 are reached.
 */
class Unk803C5F58Obj10 {
public:
    char unk00[0x50 - 0x0];    // at 0x0
    Unk803C5F58Obj50* mpUnk50; // at 0x50
    char unk54[0x485 - 0x54];  // at 0x54
    u8 mUnk485;                // at 0x485
};

/**
 * @brief Object at 0x50 of Unk803C5F58Obj10
 */
class Unk803C5F58Obj50 {
public:
    char unk00[0x18 - 0x0]; // at 0x0
    BsbState mState;        // at 0x18
};

/**
 * @brief Object whose table is lbl_803C5F58 (0x88 bytes, constructor fn_8026CEA0)
 *
 * TODO(fork): placeholder name taken from the object's own table label; no
 * symbol in the binary names the class. The table has two header words and
 * the twenty-two slots below, in the order the constructor stores. The
 * 0x44 member is the controller object (MotionObj) the motion helpers are
 * called on. Member names are placeholders by offset.
 */
class Unk803C5F58 {
public:
    virtual void unk08();       // at 0x08 fn_8026CE60
    virtual void unk0C();       // at 0x0C fn_8026CDE0
    virtual void unk10(f32 f);    // at 0x10 fn_8026CE4C
    virtual void unk14();       // at 0x14 fn_8026CE48
    virtual void unk18();       // at 0x18 fn_8026A198
    virtual void unk1C();       // at 0x1C fn_8026E0D4
    virtual void unk20();       // at 0x20 fn_8026CDA8
    virtual void unk24();       // at 0x24 fn_8026CD88
    virtual void unk28();       // at 0x28 fn_8026CD54
    virtual void unk2C();       // at 0x2C fn_8026CD74
    virtual void unk30();       // at 0x30 fn_8026CD60
    virtual void unk34();       // at 0x34 fn_8026CD58
    virtual void unk38();       // at 0x38 fn_8026CB98
    virtual void unk3C();       // at 0x3C fn_8026CB90
    virtual void unk40();       // at 0x40 fn_8026CAF0
    virtual void unk44();       // at 0x44 fn_8026CAA8
    virtual void unk48();       // at 0x48 fn_8026CA6C
    virtual void unk4C();       // at 0x4C fn_8026C9BC
    virtual void unk50();       // at 0x50 fn_8026DB8C
    virtual void unk54();       // at 0x54 fn_8026C4D4
    virtual void unk58(s32 arg); // at 0x58 fn_8026C9B8
    virtual void unk5C();       // at 0x5C fn_8026BF88

    Unk80282BC8Arg* mpUnk04;      // at 0x4 (the setup argument object)
    Unk80260314Obj* mpUnk08;      // at 0x8 (the object the pose is handed to)
    char unkGap0C[0x10 - 0xC];    // at 0xC
    Unk803C5F58Obj10* mpUnk10;    // at 0x10
    RPBsbField* mpUnk14;          // at 0x14 (the field the pose is played on)
    f32 mUnk18;                   // at 0x18
    s32 mUnk1C;                   // at 0x1C
    s32 mUnk20;                   // at 0x20
    u8 mUnk24;                    // at 0x24
    u8 mUnk25;                    // at 0x25
    u8 mUnk26;                    // at 0x26
    f32 mUnk28;                   // at 0x28
    s32 mUnk2C;                   // at 0x2C
    s32 mUnk30;                   // at 0x30
    s32 mUnk34;                   // at 0x34
    s32 mUnk38;                   // at 0x38
    u8 mUnk3C;                    // at 0x3C
    u8 mUnk3D;                    // at 0x3D
    char unkGap3E[0x40 - 0x3E];   // at 0x3E
    f32 mUnk40;                   // at 0x40
    MotionObj* mpUnk44;           // at 0x44 (the controller the object follows)
    RPBsbField* mpUnk48;          // at 0x48 (the 0x94-byte field fn_80254340 builds)
    s32 mUnk4C;                   // at 0x4C
    s32 mUnk50;                   // at 0x50
    s32 mUnk54;                   // at 0x54
    s32 mUnk58;                   // at 0x58
    s32 mUnk5C;                   // at 0x5C
    s32 mUnk60;                   // at 0x60
    s32 mUnk64;                   // at 0x64
    s32 mUnk68;                   // at 0x68
    s32 mUnk6C;                   // at 0x6C
    s32 mUnk70;                   // at 0x70
    s32 mUnk74;                   // at 0x74
    s32 mUnk78;                   // at 0x78
    f32 mUnk7C;                   // at 0x7C
    f32 mUnk80;                   // at 0x80
    f32 mUnk84;                   // at 0x84
};

/**
 * @brief Object whose table is lbl_803C5FB8 (0x50 bytes, constructor fn_8026DB18)
 *
 * TODO(fork): placeholder name taken from the object's own table label; no
 * symbol in the binary names the class. Slots are in table order and member
 * names are placeholders by offset.
 */
class Unk803C5FB8 {
public:
    virtual void unk08(); // at 0x08 fn_8026DAD8
    virtual void unk0C(); // at 0x0C fn_8026E04C
    virtual void unk10(f32 f); // at 0x10 fn_8026D830
    virtual void unk14(); // at 0x14 fn_8026D82C
    virtual void unk18(); // at 0x18 fn_8026E0D0
    virtual void unk1C(); // at 0x1C fn_8026E0C0
    virtual void unk20(); // at 0x20 fn_8026E020
    virtual void unk24(); // at 0x24 fn_8026D800
    virtual void unk28(); // at 0x28 fn_8026D5D0
    virtual nw4r::math::VEC3 unk2C(s32 index); // at 0x2C fn_8026D7F8
    virtual nw4r::math::VEC3 unk30(f32 f); // at 0x30 fn_8026D774
    virtual void unk34(); // at 0x34 fn_8026D5DC
    virtual void unk38(); // at 0x38 fn_8026D570
    virtual void unk3C(); // at 0x3C fn_8026D564
    virtual void unk40(); // at 0x40 fn_8026D0DC
    virtual void unk44(); // at 0x44 fn_8026D0B0
    virtual void unk48(); // at 0x48 fn_8026D0A8
    virtual void unk4C(); // at 0x4C fn_8026E0C8
    virtual BsbMtxFlat unk50(f32* pState); // at 0x50 fn_8026DB8C
    virtual s32 unk54(); // at 0x54 fn_8026CF58
    virtual void unk58(); // at 0x58 fn_8026CF60
    virtual s32 unk5C(f32* pState); // at 0x5C fn_8026CF68
    virtual s32 unk60(); // at 0x60 fn_8026D414

    s32 mUnk04; // at 0x4
    s32 mUnk08; // at 0x8
    s32 mUnk0C; // at 0xC
    s32 mUnk10; // at 0x10
    RPBsbField* mpUnk14; // at 0x14
    f32 mUnk18; // at 0x18
    s32 mUnk1C; // at 0x1C
    s32 mUnk20; // at 0x20
    u8 mUnk24; // at 0x24
    u8 mUnk25; // at 0x25
    u8 mUnk26; // at 0x26
    f32 mUnk28; // at 0x28
    s32 mUnk2C; // at 0x2C
    s32 mUnk30; // at 0x30
    s32 mUnk34; // at 0x34
    s32 mUnk38; // at 0x38
    u8 mUnk3C; // at 0x3C
    u8 mUnk3D; // at 0x3D
    f32 mUnk40; // at 0x40
    Unk8026D574* mpUnk44; // at 0x44
    s32 mUnk48; // at 0x48
    u8 mUnk4C; // at 0x4C
};

//! @}

#endif
