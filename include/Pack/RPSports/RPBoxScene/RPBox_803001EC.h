#ifndef RP_BOX_803001EC_H
#define RP_BOX_803001EC_H
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

// Forward declarations
class RPSysKokeshi;
class RPSysKokeshiIcon;
class RPSysMiddleDB;

//! @addtogroup rp_box
//! @{

/**
 * @brief Camera manager the objects of this unit keep at 0x140 and 0x1C0
 *
 * TODO(fork): placeholder name; the class has no symbol of its own. It is the
 * block fn_80301F0C allocates with @c operator @c new(0x10C) and fills with
 * fn_801C1314, so its vtable pointer sits at 0xE4 (MWCC places it after the
 * members above) and its vtable has at least five slots.
 */
class Unk801C0D90Cam {
public:
    f32 m0;                   // at 0x0
    char unk4[0x90 - 0x4];    // at 0x4
    f32 m90;                  // at 0x90
    char unk94[0xE4 - 0x94];  // at 0x94

    virtual void vf00();      // at 0x8
    virtual void vf01();      // at 0xC
    virtual void vf02();      // at 0x10
    virtual void vf03();      // at 0x14
    virtual void vf04();      // at 0x18
};

/**
 * @brief Object driven by the RPBox_803001EC functions
 *
 * The constructor fn_803021B4 stores the vtable lbl_803C9B50 at 0x144, so the
 * members that follow it start at 0x148; this unit reaches the class through
 * the free functions its vtable lists rather than through its virtuals.
 */
struct Unk803002A4 {
    void* unk00;     // at 0x00
    u8 pad04[0xC];   // at 0x04
    f32 unk10;       // at 0x10
    u8 pad14[0xC];   // at 0x14
    union {
        u32 unk20;   // at 0x20
        f32 unk20f;  // at 0x20
    };
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u32 unk64;       // at 0x64
    u8 unk68;        // at 0x68
    u8 pad69[0x5B];  // at 0x69
    f32 mUnkC4;      // at 0xC4
    u8 padC8[0x4C];  // at 0xC8
    f32 unk114;      // at 0x114
    u8 pad118[0xC];  // at 0x118
    f32 unk124;      // at 0x124
    u8 pad128[0xC];  // at 0x128
    f32 unk134;      // at 0x134
    u8 pad138[0x4];  // at 0x138
    u32 unk13C;      // at 0x13C
    Unk801C0D90Cam* mpUnk140; // at 0x140
    void* unk144;    // at 0x144
    u32 unk148;      // at 0x148
    u32 unk14C;      // at 0x14C
    u32 unk150;      // at 0x150
    u32 unk154;      // at 0x154
    u32 unk158;      // at 0x158
    u32 unk15C;      // at 0x15C
    f32 unk160;      // at 0x160
    f32 unk164;      // at 0x164
    u32 unk168;      // at 0x168
    u32 unk16C;      // at 0x16C
    s32 unk170;      // at 0x170
    u8 pad174[0x8];  // at 0x174
    void* unk17C;    // at 0x17C
    u8 pad180[0x24]; // at 0x180
    f32 unk1A4;      // at 0x1A4
    f32 unk1A8;      // at 0x1A8
    f32 unk1AC;      // at 0x1AC
    f32 unk1B0;      // at 0x1B0
    f32 unk1B4;      // at 0x1B4
    f32 unk1B8;      // at 0x1B8
    f32 unk1BC;      // at 0x1BC
    Unk801C0D90Cam* mpUnk1C0; // at 0x1C0
    u8 pad1C4[0x6C]; // at 0x1C4
    f32 unk230;      // at 0x230
    f32 unk234;      // at 0x234
    f32 unk238;      // at 0x238
    u8 pad23C[0x14]; // at 0x23C
    u8 unk250[0x70]; // at 0x250
    f32 mUnk2C0;     // at 0x2C0
    u8 pad2C4[0x30]; // at 0x2C4
    u32 unk2F4;      // at 0x2F4
    u8 pad2F8[0x64]; // at 0x2F8
    f32 mUnk35C;     // at 0x35C
    u8 pad360[0x30]; // at 0x360
    u32 unk390;      // at 0x390
    u32 unk394;      // at 0x394
};

/**
 * @brief Object reached through Unk80304A5CModel::mpUnkA8
 *
 * TODO(fork): placeholder name; only the record assignment of fn_80304A5C
 * shows anything about this object.
 */
struct Unk80304A5CData {
    char unk0[0x38];               // at 0x0
    RPGrpModelRecord* mpUnk38;     // at 0x38
};

/**
 * @brief Object an entry of the table at 0x14 points at
 *
 * TODO(fork): placeholder name; only the fields the entry-table functions of
 * this unit read are named.
 */
struct Unk80304A5CModel {
    char unk0[0x68];               // at 0x0
    char unk68[0x3C];              // at 0x68
    u32 mUnkA4;                    // at 0xA4
    Unk80304A5CData* mpUnkA8;      // at 0xA8
    u32 mUnkAC;                    // at 0xAC
    u32 mUnkB0;                    // at 0xB0
};

/**
 * @brief One of the six entries of the table at 0x14 (0x10 bytes each)
 */
struct Unk80304930Entry {
    Unk80304A5CModel* mpModel; // at 0x0
    RPSysKokeshiIcon* mpIcon;  // at 0x4
    u32 mUnk8;                 // at 0x8
    s16 mUnkC;                 // at 0xC
    char unkE[0x10 - 0xE];     // at 0xE
};

/**
 * @brief Result of one fn_80304A5C call
 */
struct Unk80304A5COut {
    u32 mUnk00;                    // at 0x0
    Unk80304A5CData* mpUnk04;      // at 0x4
    char unk8[0x10 - 0x8];         // at 0x8
    u32 mUnk10;                    // at 0x10
    u32 mUnk14;                    // at 0x14
};

/**
 * @brief Object whose table fn_80304930 and fn_80304A5C share
 *
 * its constructor (RPBox_80304D70.cpp) builds it on top of the debug stub
 * base and replaces the stub's vtable with __vt__11Unk80304A5C.
 */
class Unk80304A5C : public Unk803C18A0 {
public:
    Unk80304A5C();
    virtual ~Unk80304A5C() {} // at 0x8

    virtual void unk0C(); // at 0xC

    // TODO(fork): the overrides of unk10 and unk14 are still free functions
    // (fn_80304B58, fn_80304B04), so the vtable this class emits is incomplete.

    RPSysMiddleDB* mpMiddleDB;    // at 0x10 (created by fn_80304D70)
    Unk80304930Entry mEntries[6]; // at 0x14
    RPGrpModelRecord* mpUnk74[2]; // at 0x74
    u8 mUnk7C;                    // at 0x7C
    f32 mUnk80;                   // at 0x80
    s16 mUnk84;                   // at 0x84
    u8 unk86[0x88 - 0x86];        // at 0x86
};

/**
 * @brief Object whose vtable pointer sits at 0x30
 *
 * TODO(fork): placeholder name; nothing but the vtable store of its
 * constructor (fn_803048C4, vtable lbl_803C9C08) survives in this unit.
 */
struct Unk803048C4Obj {
    char unk0[0x30];  // at 0x0
    void** mpVt;      // at 0x30
};

/**
 * @brief Matrix user of the object fn_803030DC drives
 *
 * TODO(fork): placeholder name, updated by fn_802FC7F8.
 */
struct RPBoxJointWork {
    char unk0[0x34]; // at 0x0
    nw4r::math::MTX34 mIn; // at 0x34
    f32 mUnk64;            // at 0x64
    Mtx mOffset;     // at 0x68
    void* mpUnkVtbl; // at 0x98
};

extern u32 lbl_803C9BDC[];

/**
 * @brief Object at 0x16C of RPBoxRoot
 */
struct RPBoxCameraSway {
    RPBoxCameraSway() {
        mpUnkVtbl = lbl_803C9BDC;
        mUnk14 = 0.02f;
        mUnk18 = 0.03f;
        mUnk1C = 0.6f;
        mUnk20 = 0.5f;
        mUnk24 = 0.5f;
        mUnk28 = 0.5f;
        mUnk2C = 0.5f;
        mUnk30 = 0.5f;
        mUnk34 = 0.2f;
        mUnk38 = 0.3f;
        mUnk3C = 0.2f;
    }

    nw4r::math::VEC3 mPos; // at 0x0
    f32 mUnkC;             // at 0xC
    f32 mUnk10;            // at 0x10
    f32 mUnk14;            // at 0x14
    f32 mUnk18;            // at 0x18
    f32 mUnk1C;            // at 0x1C
    f32 mUnk20;            // at 0x20
    f32 mUnk24;            // at 0x24
    f32 mUnk28;            // at 0x28
    f32 mUnk2C;            // at 0x2C
    f32 mUnk30;            // at 0x30
    f32 mUnk34;            // at 0x34
    f32 mUnk38;            // at 0x38
    f32 mUnk3C;            // at 0x3C
    f32 mUnk40;            // at 0x40
    void* mpUnkVtbl;       // at 0x44
};


struct RPBoxRootTorso {
    char unk0[0x108]; // at 0x0
    Mtx mMtx;         // at 0x108
};

struct RPBoxRootHand {
    char unk0[0x138]; // at 0x0
    u32 mFlags;       // at 0x138
};

struct Unk80304488;

struct RPBoxRootBoxer {
    char unk0[0xCC];          // at 0x0
    Unk80304488* mpUnkCC;     // at 0xCC
    char unkD0[0xE4 - 0xD0];  // at 0xD0
    RPBoxRootTorso* mpUnkE4; // at 0xE4
    char unkE8[0xF0 - 0xE8];  // at 0xE8
    RPBoxRootHand* mpUnkF0;   // at 0xF0
    RPBoxRootHand* mpUnkF4;   // at 0xF4
    char unkF8[0x118 - 0xF8]; // at 0xF8
    f32 mUnk118;              // at 0x118
    Mtx mMtx;                 // at 0x11C
    Mtx mMtx14C;              // at 0x14C
};

/**
 * @brief Camera rig of one boxer (vtable lbl_803C9BD0, built by fn_80303B9C)
 *
 * TODO(fork): placeholder name. The camera is a simulated body: the kick adds
 * to its force, and the reset gives it a mass of 2.
 */
class RPBoxRoot {
public:
    RPBoxRootBoxer* mpPlayer; // at 0x0
    Mtx mMtx4;                   // at 0x4
    Mtx mMtx;                    // at 0x34
    Mtx mLocalMtx;               // at 0x64
    Mtx mMtx94;                  // at 0x94
    nw4r::math::VEC3 mUnkC4;     // at 0xC4
    RPBoxJointWork mWork;        // at 0xD0
    RPBoxCameraSway* mpShake;   // at 0x16C
    RPBoxStateRaw mState;    // at 0x170
    Mtx mViewMtx;                // at 0x190
    RPBoxBallBody* mpCamera;     // at 0x1C0
    char unk1C4[0x4];            // at 0x1C4
    f32 mUnk1C8;                 // at 0x1C8
    f32 mUnk1CC;                 // at 0x1CC
    f32 mUnk1D0;                 // at 0x1D0
    nw4r::math::VEC3 mUnk1D4;    // at 0x1D4
    nw4r::math::VEC3 mUnk1E0;    // at 0x1E0
    f32 mUnk1EC;                 // at 0x1EC
    f32 mUnk1F0;                 // at 0x1F0
    nw4r::math::VEC3 mUnk1F4;    // at 0x1F4
    nw4r::math::VEC3 mUnk200;    // at 0x200
    nw4r::math::VEC3 mUnk20C;    // at 0x20C
    nw4r::math::VEC3 mUnk218;    // at 0x218
    nw4r::math::VEC3 mUnk224;    // at 0x224
    nw4r::math::VEC3 mUnk230;    // at 0x230
    f32 mUnk23C;                 // at 0x23C
    f32 mUnk240;                 // at 0x240
    f32 mUnk244;                 // at 0x244
    f32 mUnk248;                 // at 0x248
    f32 mUnk24C;                 // at 0x24C
    nw4r::math::VEC3 mUnk250;    // at 0x250
    f32 mUnk25C;                 // at 0x25C
    f32 mUnk260;                 // at 0x260
    f32 mUnk264;                 // at 0x264
    s32 mUnk268;                 // at 0x268
    f32 mUnk26C;                 // at 0x26C
    f32 mUnk270;                 // at 0x270
    void* mpUnkVtbl;             // at 0x274
};

/**
 * @brief Drawing object the trail of Unk80304488 resets
 *
 * TODO(fork): placeholder name; only the call of its slot at 0xC is known. It
 * is built by fn_801BB57C.
 */
class Unk803044D0Draw {
public:
    char unk0[0x10]; // at 0x0

    virtual ~Unk803044D0Draw(); // at 0x8
    virtual void unk0C();       // at 0xC
    virtual void unk10(nw4r::math::VEC3* pPos); // at 0x10
    virtual void unk14();                       // at 0x14
    virtual void unk18();                       // at 0x18
    virtual void unk1C();                       // at 0x1C
    virtual nw4r::math::VEC3* unk20(u16 idx);   // at 0x20
};

/**
 * @brief Two vectors the trail's setup copies as a whole
 *
 * TODO(fork): placeholder name.
 */
struct Unk80304604Pair {
    Vec mValue[2]; // at 0x0
};

/**
 * @brief Two-sided trail of a glove (vtable lbl_803C9BF8 at 0x15C)
 *
 * TODO(fork): placeholder name.
 */
struct Unk80304488 {
    nw4r::math::VEC3 mPos[2]; // at 0x0
    nw4r::math::VEC3 mUp[2];  // at 0x18
    f32 mWidth[2];            // at 0x30
    nw4r::math::VEC3 mUnk38;  // at 0x38
    nw4r::math::VEC3 mUnk44;  // at 0x44
    nw4r::math::VEC3 mUnk50;  // at 0x50
    nw4r::math::VEC3 mUnk5C;  // at 0x5C
    nw4r::math::VEC3 mUnk68;  // at 0x68
    nw4r::math::VEC3 mUnk74;  // at 0x74
    nw4r::math::VEC3 mUnk80;  // at 0x80
    f32 mUnk8C;               // at 0x8C
    f32 mUnk90;               // at 0x90
    f32 mUnk94;               // at 0x94
    Unk803044D0Draw* mpDraw;  // at 0x98
    f32 mUnk9C;               // at 0x9C
    f32 mUnkA0;               // at 0xA0
    f32 mUnkA4;               // at 0xA4
    f32 mUnkA8;               // at 0xA8
    f32 mUnkAC;               // at 0xAC
    f32 mUnkB0;               // at 0xB0
    f32 mUnkB4;               // at 0xB4
    f32 mUnkB8;               // at 0xB8
    f32 mUnkBC;               // at 0xBC
    f32 mUnkC0;               // at 0xC0
    Unk80304604Pair mUnkC4[5]; // at 0xC4
    u16 mUnk13C;              // at 0x13C
    char unk13E[0x140 - 0x13E]; // at 0x13E
    nw4r::math::VEC3 mUnk140; // at 0x140
    nw4r::math::VEC3 mUnk14C; // at 0x14C
    char unk158[0x15C - 0x158]; // at 0x158
    void* mpUnkVtbl;          // at 0x15C
};

//! @}

#endif
