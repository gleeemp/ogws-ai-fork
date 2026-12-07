#ifndef RP_SPORTS_BSB_8026D800_H
#define RP_SPORTS_BSB_8026D800_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * Unk804BF730
 *
 ******************************************************************************/

/**
 * @brief Object the global lbl_804BF730 points to
 *
 * TODO(fork): placeholder name and placeholder members. The unit reads a
 * pointer at 0x70 (passed to fn_801F8750) and one at 0x90 (passed with the
 * argument's field 0x38 to fn_801F8E7C); RPBsbBall.cpp declares the same
 * global with only its member at 0x6C, so the class is still open naming.
 */
struct Unk804BF730 {
    char unk00[0x6C]; // at 0x0
    void* mpUnk6C;    // at 0x6C
    void* mpUnk70;    // at 0x70
    char unk74[0x90 - 0x74];
    void* mpUnk90; // at 0x90
};

extern Unk804BF730* lbl_804BF730;

/******************************************************************************
 *
 * Unk8026F100Effect
 *
 ******************************************************************************/

/**
 * @brief Effect object reached through the scene object's pointer at 0x100
 *
 * TODO(fork): placeholder name. The scene object holds a pointer to the
 * pointer that selects this object (its 0x100), so the effect is swapped by
 * assigning the slot; only its float at 0x58 (set to a constant by the
 * effect resets) and its flag at 0x5C (cleared when the shot starts) are
 * reached from this unit.
 */
struct Unk8026F100Effect {
    char unk00[0x58]; // at 0x0
    f32 mUnk58;       // at 0x58
    u8 mUnk5C;        // at 0x5C
};

/******************************************************************************
 *
 * Unk8026F108
 *
 ******************************************************************************/

/**
 * @brief Motion object at the scene object's 0x108
 *
 * TODO(fork): placeholder name. The unit sets its byte at 0x20D when a shot
 * is taken, and stores the shot counter into its word at 0x270.
 */
struct Unk8026F108 {
    char unk00[0x20D]; // at 0x0
    u8 mUnk20D;        // at 0x20D
    char unk20E[0x270 - 0x20E];
    s32 mUnk270; // at 0x270
};

/******************************************************************************
 *
 * Unk8026F118
 *
 ******************************************************************************/

/**
 * @brief Controller object at the scene object's 0x118
 *
 * TODO(fork): placeholder name. The word at 0x188 is the button state the
 * update functions test against 0x404, 0x1800, 0x2000 and 0x10000.
 */
struct Unk8026F118 {
    char unk00[0x188]; // at 0x0
    u32 mUnk188;       // at 0x188
};

/******************************************************************************
 *
 * Unk8026F120
 *
 ******************************************************************************/

/**
 * @brief Shot data object at the scene object's 0x120
 *
 * TODO(fork): placeholder name. Only its byte at 0xF5 (the shot kind passed
 * to fn_8026C834) is reached from this unit.
 */
struct Unk8026F120 {
    char unk00[0xF5]; // at 0x0
    u8 mUnkF5;        // at 0xF5
};

/******************************************************************************
 *
 * Unk8026F128Inner
 *
 ******************************************************************************/

/**
 * @brief Object the motion object's 0x8 points to
 *
 * TODO(fork): placeholder name. fn_80254AD0 reads a vector from it, and its
 * flag at 0xAB selects the timer the scene object restarts, its flag at 0xAC
 * the branch that restarts the shot.
 */
struct Unk8026F128Inner {
    char unk00[0xAB]; // at 0x0
    u8 mUnkAB;        // at 0xAB
    u8 mUnkAC;        // at 0xAC
};

/******************************************************************************
 *
 * Unk8026F128
 *
 ******************************************************************************/

/**
 * @brief Motion object at the scene object's 0x128
 *
 * TODO(fork): placeholder name; the four slots are named by their offset.
 * Its slot at 0x14 starts the motion (fn_8026F580), fn_80253470 and
 * fn_80253DBC are called on it, and its 0x8 is the object fn_80254AD0 reads
 * the position from.
 */
class Unk8026F128 {
public:
    virtual void VF_0x8(); // at 0x8
    virtual void VF_0xC(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14

    char unk04[0x8 - 0x4];      // at 0x4
    Unk8026F128Inner* mpUnk08;  // at 0x8
};

/******************************************************************************
 *
 * Unk8026F130
 *
 ******************************************************************************/

/**
 * @brief Object at the scene object's 0x130, told which motion it follows
 *
 * TODO(fork): placeholder name; only its pointer at 0x14 (assigned the
 * motion object) is reached from this unit.
 */
struct Unk8026F130 {
    char unk00[0x14];    // at 0x0
    Unk8026F128* mpUnk14; // at 0x14
};

/******************************************************************************
 *
 * Unk803C6148
 *
 ******************************************************************************/

/**
 * @brief Sports Pack Baseball shot actor, vtable lbl_803C6148
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable is lbl_803C6148 in RPBsb_8026FED0 (+0xC4, two header words and the
 * forty-seven slots below, filled by the functions named after each slot),
 * the constructor is fn_8026FF28, and the object carries further
 * pointer-to-member sub-objects at 0x144, 0x164, 0x184, 0x1A4 and 0x1C4
 * that the constructor fills with lbl_803C620C. Member names are
 * placeholders by offset.
 */
class Unk803C6148 {
public:
    char unk00[0x28]; // at 0x0

    virtual void VF_0x8();               // at 0x08 fn_8026FED0
    virtual void VF_0xC();               // at 0x0C fn_801C492C
    virtual void VF_0x10();               // at 0x10 fn_801C4B74
    virtual void VF_0x14();               // at 0x14 fn_8026F830
    virtual void VF_0x18();               // at 0x18 fn_8026FBFC
    virtual void VF_0x1C();               // at 0x1C fn_8026FB18
    virtual void VF_0x20();               // at 0x20 fn_8026FA2C
    virtual void VF_0x24();               // at 0x24 fn_8026F9CC
    virtual void VF_0x28();               // at 0x28 fn_8026F95C
    virtual void VF_0x2C();               // at 0x2C fn_80270E14
    virtual void VF_0x30(f32 f);          // at 0x30 fn_80270E10
    virtual void VF_0x34();               // at 0x34 fn_80270DFC
    virtual void VF_0x38();               // at 0x38 fn_80270DF8
    virtual void VF_0x3C();               // at 0x3C fn_80270DF0
    virtual void VF_0x40();               // at 0x40 fn_80270E18
    virtual void VF_0x44();               // at 0x44 fn_80270DEC
    virtual void VF_0x48();               // at 0x48 fn_8026F8CC
    virtual void VF_0x4C();               // at 0x4C fn_8026F8B0
    virtual void VF_0x50();               // at 0x50 fn_8026F838
    virtual void VF_0x54();               // at 0x54 fn_802687F8
    virtual void VF_0x58();               // at 0x58 fn_80252E40
    virtual void VF_0x5C();               // at 0x5C fn_8027281C
    virtual void VF_0x60();               // at 0x60 fn_80272644
    virtual void VF_0x64();               // at 0x64 fn_80272428
    virtual void VF_0x68();               // at 0x68 fn_802720A4
    virtual void VF_0x6C();               // at 0x6C fn_80272090
    virtual void VF_0x70();               // at 0x70 fn_80271F14
    virtual void VF_0x74();               // at 0x74 fn_8026F6AC
    virtual void VF_0x78();               // at 0x78 fn_8026F658
    virtual void VF_0x7C();               // at 0x7C fn_8026EF30
    virtual void VF_0x80();               // at 0x80 fn_8026EE48
    virtual void VF_0x84();               // at 0x84 fn_80271F00
    virtual void VF_0x88();               // at 0x88 fn_80271EFC
    virtual void VF_0x8C(f32 f);          // at 0x8C fn_80271580
    virtual void VF_0x90();               // at 0x90 fn_80271204
    virtual void VF_0x94();               // at 0x94 fn_8026F82C
    virtual void VF_0x98();               // at 0x98 fn_8026F734
    virtual void VF_0x9C();               // at 0x9C fn_8026F580
    virtual void VF_0xA0();               // at 0xA0 fn_8026F528
    virtual void VF_0xA4();               // at 0xA4 fn_8026F4A8
    virtual void VF_0xA8();               // at 0xA8 fn_8026F3BC
    virtual void VF_0xAC();               // at 0xAC fn_8026F38C
    virtual void VF_0xB0();               // at 0xB0 fn_8026F2B4
    virtual void VF_0xB4();               // at 0xB4 fn_8026F0B4
    virtual void VF_0xB8();               // at 0xB8 fn_8026F03C
    virtual void VF_0xBC();               // at 0xBC fn_8026EFE0
    virtual void VF_0xC0();               // at 0xC0 fn_8026EF48

    char unk2C[0xEC - 0x2C];          // at 0x2C
    void* mpUnkEC;                    // at 0xEC
    f32 mUnkF0;                       // at 0xF0
    char unkF4[0xF8 - 0xF4];
    f32 mUnkF8;                       // at 0xF8
    s32 mUnkFC;                       // at 0xFC
    Unk8026F100Effect** mppUnk100;    // at 0x100
    void* mpUnk104;                   // at 0x104
    Unk8026F108* mpUnk108;            // at 0x108
    char unk10C[0x118 - 0x10C];
    Unk8026F118* mpUnk118;            // at 0x118
    Unk803C6148* mpUnk11C;            // at 0x11C
    Unk8026F120* mpUnk120;            // at 0x120
    char unk124[0x128 - 0x124];
    Unk8026F128* mpUnk128;            // at 0x128
    char unk12C[0x130 - 0x12C];
    Unk8026F130* mpUnk130;            // at 0x130
    char unk134[0x204 - 0x134];
    void* mpUnk204;                   // at 0x204
    s32 mUnk208;                      // at 0x208
    void* mpUnk20C;                   // at 0x20C
    char unk210[0x21C - 0x210];
    s32 mUnk21C;                      // at 0x21C
    s32 mUnk220;                      // at 0x220
    s32 mUnk224;                      // at 0x224
    s32 mUnk228;                      // at 0x228
    s32 mUnk22C;                      // at 0x22C
    f32 mUnk230;                      // at 0x230
    char unk234[0x485 - 0x234];
    u8 mUnk485;                       // at 0x485
};

/******************************************************************************
 *
 * Unk8026E8ECParam
 *
 ******************************************************************************/

/**
 * @brief Shot parameter object, its vtable pointer at 0x68
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * s16 at 0x12 is a shot index (negative means the array slot is free) and
 * the slots at 0x1C/0x38/0x40/0x4C/0x5C set, read and apply a shot
 * parameter; the object is held at the 0x8 of the four shot functions below.
 * Slots other than those five are not reached from this unit.
 */
class Unk8026E8ECParam {
public:
    char unk00[0x12];  // at 0x0
    s16 mUnk12;        // at 0x12
    char unk14[0x68 - 0x14];

    virtual void VF_0x8();                                    // at 0x08
    virtual void VF_0xC();                                    // at 0x0C
    virtual void VF_0x10();                                    // at 0x10
    virtual void VF_0x14();                                    // at 0x14
    virtual void VF_0x18();                                    // at 0x18
    virtual void VF_0x1C(s32 arg, s32 n, s32 m);               // at 0x1C
    virtual void VF_0x20();                                    // at 0x20
    virtual void VF_0x24();                                    // at 0x24
    virtual void VF_0x28();                                    // at 0x28
    virtual void VF_0x2C();                                    // at 0x2C
    virtual void VF_0x30();                                    // at 0x30
    virtual void VF_0x34();                                    // at 0x34
    virtual void VF_0x38(s32 arg, s32 n);                     // at 0x38
    virtual void VF_0x3C();                                    // at 0x3C
    virtual void VF_0x40(s32 arg, s32 n, f32 value);          // at 0x40
    virtual void VF_0x44();                                    // at 0x44
    virtual void VF_0x48();                                    // at 0x48
    virtual s32 VF_0x4C(s32 arg, s32 n);                      // at 0x4C
    virtual void VF_0x50();                                    // at 0x50
    virtual void VF_0x54();                                    // at 0x54
    virtual void VF_0x58();                                    // at 0x58
    virtual void VF_0x5C(s32 arg, u16 n, f32 f);               // at 0x5C
};

/******************************************************************************
 *
 * Unk8026E8ECObj
 *
 ******************************************************************************/

/**
 * @brief Owner of a shot parameter object, held at its 0x8
 *
 * TODO(fork): placeholder name. fn_8026EAC8, fn_8026E8EC, fn_8026EA24 and
 * fn_8026EB8C take this shape: the parameter object at 0x8, and a float at
 * 0x10 that follows a value with the maximum at 0x14.
 */
struct Unk8026E8ECObj {
    char unk00[0x8];            // at 0x0
    Unk8026E8ECParam* mpUnk08;  // at 0x8
    f32 mUnk0C;                 // at 0xC
    f32 mUnk10;                 // at 0x10
    f32 mUnk14;                 // at 0x14
};

/******************************************************************************
 *
 * Unk8026E440
 *
 ******************************************************************************/

/**
 * @brief Object whose sub-objects receive the bat's pose
 *
 * TODO(fork): placeholder name and placeholder members. The three vectors at
 * 0x8, 0x14 and 0x20 are copied to the pose target at 0x30, the swing angle
 * at 0x2C is scaled and written to the angle object at 0x34.
 */
struct Unk8026E440Target {
    char unk00[0xC0];            // at 0x0
    nw4r::math::VEC3 mUnkC0;     // at 0xC0
    nw4r::math::VEC3 mUnkCC;     // at 0xCC
    char unkD8[0xF4 - 0xD8];
    nw4r::math::VEC3 mUnkF4;     // at 0xF4
};

/**
 * @brief Angle object at the pose object's 0x34
 */
struct Unk8026E440Angle {
    char unk00[0x10]; // at 0x0
    f32 mUnk10;       // at 0x10
    f32 mUnk14;       // at 0x14
};

struct Unk8026E440 {
    char unk00[0x8];               // at 0x0
    nw4r::math::VEC3 mUnk08;       // at 0x8
    nw4r::math::VEC3 mUnk14;       // at 0x14
    nw4r::math::VEC3 mUnk20;       // at 0x20
    f32 mUnk2C;                    // at 0x2C
    Unk8026E440Target* mpUnk30;    // at 0x30
    Unk8026E440Angle* mpUnk34;     // at 0x34
};

//! @}

#endif
