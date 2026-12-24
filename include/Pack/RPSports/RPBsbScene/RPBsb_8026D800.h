#ifndef RP_SPORTS_BSB_8026D800_H
#define RP_SPORTS_BSB_8026D800_H
#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * Unk804BF730
 *
 ******************************************************************************/

// Forward declarations
class RPGrpScreen;
class RPSysMiddleDB;

/**
 * @brief Player database reached through Unk804BF730::mpUnk90
 *
 * TODO(fork): placeholder name and view. RPSports_801F8750.cpp holds the real
 * object as its local Unk801F8750DB (file at 0x0, entry array at 0x4, middle
 * database at 0x8); only the middle database at 0x8 is read from this unit,
 * and the entry the database's search returns stays opaque.
 */
struct Unk804BF730DB {
    char unk00[0x8];           // at 0x0
    RPSysMiddleDB* mpMiddleDB; // at 0x8
};

/**
 * @brief Object the global lbl_804BF730 points to
 *
 * TODO(fork): placeholder name and placeholder members. The unit reads a
 * pointer at 0x70 (passed to fn_801F8750) and one at 0x90 (passed with the
 * argument's field 0x38 to fn_801F8E7C); RPBsbBall.cpp declares the same
 * global with only its member at 0x6C, so the class is still open naming.
 */
struct Unk804BF730 {
    char unk00[0x68]; // at 0x0
    //! Passed to fn_801EFA00 (RPTns_8024846C), as RPBow_8032ADD8 passes the
    //! player layout it keeps at 0x68 to the same function.
    void* mpUnk68;    // at 0x68
    //! Layout fn_801F5634 recolours, as the tennis states pass it
    void* mpUnk6C;    // at 0x6C
    void* mpUnk70;    // at 0x70
    //! Intro medal fn_801FBEB4 and fn_801FBE98 update (RPGol_802AAF88 and the
    //! tennis states pass this word to them)
    void* mpUnk74;    // at 0x74
    char unk78[0x90 - 0x78];
    Unk804BF730DB* mpUnk90; // at 0x90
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

/**
 * @brief Camera shot record: a 0x34-byte copy of a camera table entry from
 * lbl_804A7EB0 (entry offset 0x4 on), read by fn_80275F38
 *
 * TODO(fork): placeholder names; the vectors are the shot's position, a second
 * vector, the rotation and a scalar.
 */
struct Unk8026F108Shot {
    u32 mKind;                   // at 0x0 (entry 0x4)
    nw4r::math::VEC3 mPos;       // at 0x4 (entry 0x8)
    nw4r::math::VEC3 mUnk10;     // at 0x10 (entry 0x14)
    nw4r::math::VEC3 mRot;       // at 0x1C (entry 0x20)
    f32 mUnk28;                  // at 0x28 (entry 0x2C)
    void* mpUnk2C;               // at 0x2C (entry 0x30)
    void* mpUnk30;               // at 0x30 (entry 0x34)
};

/******************************************************************************
 *
 * Unk8026F108
 *
 ******************************************************************************/

// Forward declarations
struct Unk8026E440;
class Unk8026F128;
struct Unk8026F120;
struct Unk80265870Model;
struct Unk80265870Models;
class RPBsbAreaHitTarget;
class Unk8027B9C0Obj;
class Unk8027BE84Obj;
struct Unk80282BC8Obj;
class Unk80282BC8Widget;
class Unk803C591C;
class Unk803C6148;

/**
 * @brief One state of the sequence the object at 0x108 runs
 *
 * TODO(fork): placeholder name, taken from the table the states from 0x40 up
 * carry. A state is 0x20 bytes: its table at 0x0, an owner pointer at 0x4
 * (NULL when the constructor runs) and two pointer-to-member callbacks at 0x8
 * and 0x14. The state at 0x8 carries a different table (lbl_803C1A38).
 */
struct Unk803C69B0 {
    char unk00[0x20]; // at 0x0
};

/**
 * @brief Object at the scene object's 0x108, its vtable lbl_803C68E8 at 0x28
 *
 * TODO(fork): placeholder name. Nothing in the binary names the class. The
 * constructor is fn_80278D34, which allocates 0x3B4 bytes, constructs the node
 * at 0x2C with fn_801BFE4C and fills the state at 0x8 and the fourteen states
 * from 0x40; ~Unk80278CC0 is the destructor. Its base at 0x0 runs
 * the sequence: fn_801C4914 resets it to the state at 0x8, fn_801C48F4 starts
 * the state it is given and fn_801C4900 tests the current one. The node at
 * 0x2C is a second base: the thunks at 0x8027A38C subtract 0x2C to reach this
 * object, so it is modelled as a sub-object; no function of this unit calls
 * its virtuals.
 */
class Unk8026F108 {
public:
    Unk803C69B0* mpCurrentState; // at 0x0
    Unk803C69B0* mpNextState;    // at 0x4
    Unk803C69B0 mState0;         // at 0x8

    // vtable lbl_803C68E8 (~Unk80278CC0, fn_801C492C, fn_801C4B74, fn_80278958)
public:
    virtual ~Unk8026F108(); // at 0x8
    virtual void Unk0C();   // at 0xC
    virtual void Unk10();   // at 0x10
    virtual void Unk14();   // at 0x14
    virtual void Unk18();   // at 0x18
    virtual void Unk1C();   // at 0x1C
    virtual void Unk20();   // at 0x20
    virtual void Unk24();   // at 0x24
    virtual void Unk28();   // at 0x28
    virtual void Unk2C();   // at 0x2C
    virtual void Unk30();   // at 0x30
    virtual void Unk34();   // at 0x34
    virtual void Unk38();   // at 0x38
    virtual void Unk3C();   // at 0x3C
    virtual void Unk40();   // at 0x40
    virtual void Unk44();   // at 0x44
    virtual void Unk48();   // at 0x48
    virtual void Unk4C();   // at 0x4C
    virtual void Unk50();   // at 0x50
    virtual void Unk54();   // at 0x54

public:
    Unk803C17F8 mNode;          // at 0x2C
    Unk803C69B0 mStates[14];    // at 0x40
    char unk200[0x204 - 0x200]; // at 0x200
    s32 mUnk204;               // at 0x204
    s32 mUnk208;               // at 0x208
    u8 mUnk20C;                // at 0x20C
    u8 mUnk20D;                // at 0x20D
    u8 mUnk20E;                // at 0x20E
    u8 mUnk20F;                // at 0x20F
    f32 mUnk210;               // at 0x210
    f32 mUnk214;               // at 0x214
    nw4r::math::VEC3 mUnk218;  // at 0x218
    nw4r::math::VEC3 mUnk224;  // at 0x224
    nw4r::math::VEC3 mUnk230;  // at 0x230
    f32 mUnk23C;               // at 0x23C
    nw4r::math::VEC3 mUnk240;   // at 0x240
    char unk24C[0x258 - 0x24C]; // at 0x24C
    nw4r::math::VEC3 mUnk258;   // at 0x258
    f32 mUnk264;                // at 0x264
    f32 mUnk268;                // at 0x268
    Unk8026E440* mpUnk26C;      // at 0x26C
    Unk8026F128* mpUnk270;      // at 0x270
    Unk8026F120* mpUnk274;      // at 0x274
    Unk80265870Model* mUnk278;   // at 0x278
    Unk803C6148* mpUnk27C;      // at 0x27C
    Unk80265870Models* mpUnk280; // at 0x280
    f32 mUnk284;                // at 0x284
    f32 mUnk288;                // at 0x288
    f32 mUnk28C;                // at 0x28C
    nw4r::math::VEC3 mUnk290;   // at 0x290
    nw4r::math::VEC3 mUnk29C;   // at 0x29C
    u8 mUnk2A8;                 // at 0x2A8
    char unk2A9[0x2AC - 0x2A9]; // at 0x2A9
    s32 mUnk2AC;                // at 0x2AC
    f32 mUnk2B0;                // at 0x2B0
    nw4r::math::VEC3 mUnk2B4;   // at 0x2B4
    nw4r::math::VEC3 mUnk2C0;   // at 0x2C0
    nw4r::math::VEC3 mUnk2CC;   // at 0x2CC
    nw4r::math::VEC3 mUnk2D8;   // at 0x2D8
    f32 mUnk2E4;                // at 0x2E4
    f32 mUnk2E8;                // at 0x2E8
    f32 mUnk2EC;                // at 0x2EC
    f32 mUnk2F0;                // at 0x2F0
    char unk2F4[0x2F8 - 0x2F4]; // at 0x2F4
    f32 mUnk2F8;                // at 0x2F8
    f32 mUnk2FC;                // at 0x2FC
    f32 mUnk300;                // at 0x300
    f32 mUnk304;                // at 0x304
    f32 mUnk308;                // at 0x308
    f32 mUnk30C;                // at 0x30C
    char unk310[0x314 - 0x310]; // at 0x310
    f32 mUnk314;               // at 0x314
    f32 mUnk318;               // at 0x318
    char unk31C[0x320 - 0x31C]; // at 0x31C
    Unk8026F108Shot mShotA;     // at 0x320
    char unk354[0x358 - 0x354]; // at 0x354
    Unk8026F108Shot mShotB;     // at 0x358
    f32 mUnk38C;                // at 0x38C
    f32 mUnk390;                // at 0x390
    f32 mUnk394;                // at 0x394
    f32 mUnk398;                // at 0x398
    f32 mUnk39C;                // at 0x39C
    f32 mUnk3A0;                // at 0x3A0
    f32 mUnk3A4;                // at 0x3A4
    f32 mUnk3A8;                // at 0x3A8
    f32 mUnk3AC;                // at 0x3AC
    char unk3B0[0x3B4 - 0x3B0]; // at 0x3B0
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
    char unk00[0xEC];           // at 0x0
    void* mpUnk0EC;             // at 0xEC
    void* mpUnkF0;              // at 0xF0 (points back at the actor)
    char unk0F4[0x180 - 0xF4];  // at 0xF4
    void* mpUnk180;             // at 0x180
    char unk184[0x188 - 0x184]; // at 0x184
    u32 mUnk188;                // at 0x188
};

/******************************************************************************
 *
 * Unk8026F120
 *
 ******************************************************************************/

/**
 * @brief Shot data object at the scene object's 0x120
 *
 * TODO(fork): placeholder name. Reached from this unit are its byte at 0xF5
 * (the shot kind passed to fn_8026C834), its byte at 0x124 (a flag test set
 * by fn_80277408) and its vector at 0x148 (passed to that flag's motion).
 */
struct Unk8026F120 {
    char unk00[0xF5];             // at 0x0
    u8 mUnkF5;                    // at 0xF5
    char unkF6[0x124 - 0xF6];     // at 0xF6
    u8 mUnk124;                   // at 0x124
    char unk125[0x148 - 0x125];   // at 0x125
    nw4r::math::VEC3 mUnk148;     // at 0x148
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
    char unk00[0xA9]; // at 0x0
    u8 mUnkA9;        // at 0xA9
    u8 mUnkAA;        // at 0xAA
    u8 mUnkAB;        // at 0xAB
    u8 mUnkAC;        // at 0xAC
    char unkAD[0xB8 - 0xAD]; // at 0xAD
    f32 mUnkB8;              // at 0xB8
};

/**
 * @brief Object the motion object's 0x7C points to
 *
 * TODO(fork): placeholder name; only its s32 at 0xC is reached from this unit,
 * where the shot compares it with 9, 10 and 12.
 */
struct Unk8026F128State {
    char unk00[0xC]; // at 0x0
    s32 mUnk0C;      // at 0xC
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
    char unk0C[0x18 - 0xC];     // at 0xC
    f32 mUnk18;                 // at 0x18
    f32 mUnk1C;                 // at 0x1C
    f32 mUnk20;                 // at 0x20
    char unk24[0x7C - 0x24];    // at 0x24
    Unk8026F128State* mpUnk7C;  // at 0x7C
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

/**
 * @brief Object whose member function the shot actor's callbacks call
 *
 * TODO(fork): placeholder name; the callback blocks store member function
 * pointers that dispatch through the actor's vtable at 0x28, this view only
 * types the this pointer they receive.
 */
class BsbInner {
public:
    virtual void v0();
};

//! Member function pointer the shot actor's callbacks store (12 bytes)
typedef void (BsbInner::*BsbPmf)();

/**
 * @brief One of the six state blocks at the shot actor's 0x144
 *
 * vtable lbl_803C620C, owner at 0x4 and two member function pointers at
 * 0x8 and 0x14 (0x20 bytes). fn_8027033C calls 0x8 and fn_8027036C 0x14.
 */
struct BsbOuter {
    void* mpVtbl;        // at 0x0
    BsbInner* mpObj;     // at 0x4
    BsbPmf mpPmf;        // at 0x8
    BsbPmf mpPmf2;       // at 0x14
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
 * the constructor is fn_8026FF28, and the object carries six state blocks at
 * 0x144 that the constructor fills with lbl_803C620C. Member names are
 * placeholders by offset.
 *
 * The scene factory fn_8027AE18 allocates it as 0x238 bytes for game mode 1,
 * and its setup (slot 0x18, fn_8026FBFC) builds the same member chain the
 * range-board sibling Unk803C6FF0 has: the layout at 0x110, the four targets
 * at 0x124, one selected target at 0x11C and the widgets at 0x204..0x214, so
 * those members carry the types declared for that sibling.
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
    char unk10C[0x110 - 0x10C];
    Unk80282BC8Obj* mpUnk110;         // at 0x110 (the layout the panes live in)
    char unk114[0x118 - 0x114];
    Unk8026F118* mpUnk118;            // at 0x118
    RPBsbAreaHitTarget* mpUnk11C;     // at 0x11C (the selected target)
    Unk8026F120* mpUnk120;            // at 0x120
    Unk803C591C* mpUnk124;            // at 0x124 (four targets, 0x4F0 bytes each)
    Unk8026F128* mpUnk128;            // at 0x128
    Unk80282BC8Obj* mpUnk12C;          // at 0x12C
    Unk8026F130* mpUnk130;            // at 0x130
    char unk134[0x144 - 0x134];        // at 0x134
    BsbOuter mCallbacks[6];            // at 0x144
    Unk80282BC8Widget* mpUnk204;      // at 0x204
    Unk80282BC8Widget* mpUnk208;      // at 0x208
    Unk80282BC8Widget* mpUnk20C;      // at 0x20C
    Unk8027B9C0Obj* mpUnk210;         // at 0x210
    Unk8027BE84Obj* mpUnk214;         // at 0x214
    u32 mUnk218;                      // at 0x218
    s32 mUnk21C;                      // at 0x21C
    s32 mUnk220;                      // at 0x220
    s32 mUnk224;                      // at 0x224
    s32 mUnk228;                      // at 0x228
    s32 mUnk22C;                      // at 0x22C
    f32 mUnk230;                      // at 0x230
    f32 mUnk234;                      // at 0x234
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
 * @brief Camera shot: where it looks from and to, and how wide (0x38 bytes)
 *
 * TODO(fork): placeholder name.
 */
class Unk8026E440 {
public:
    Unk8026E440();
    Unk8026E440(s32 id, const nw4r::math::VEC3& rPos,
                const nw4r::math::VEC3& rAt, f32 fovy);
    virtual ~Unk8026E440(); // at 0x8


    //! Sets the camera the shot moves and its screen
    void setUp(Unk8026E440Target* pTarget, RPGrpScreen* pScreen) {
        mpUnk30 = pTarget;
        mpUnk34 = pScreen;
    }

    s32 mUnk04;                 // at 0x4
    nw4r::math::VEC3 mUnk08;    // at 0x8
    nw4r::math::VEC3 mUnk14;    // at 0x14
    nw4r::math::VEC3 mUnk20;    // at 0x20
    f32 mUnk2C;                 // at 0x2C
    Unk8026E440Target* mpUnk30; // at 0x30
    RPGrpScreen* mpUnk34;       // at 0x34
};

//! @}

#endif
