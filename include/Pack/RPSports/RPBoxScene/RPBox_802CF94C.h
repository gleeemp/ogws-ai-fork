#ifndef RP_BOX_802CF94C_H
#define RP_BOX_802CF94C_H
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/types_pack.h>

#include <nw4r/math/math_types.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Object at 0xD4 of Unk802CF94COwner
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94COwnerD4 {
    s32 m0;           // at 0x0
    char unk4[0x10 - 0x4]; // at 0x4
    f32 m10;          // at 0x10
};

/**
 * @brief Object at 0xCC of Unk802CF94COwner
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94COwnerCC {
    char unk0[0x38]; // at 0x0
    f32 m38;         // at 0x38
    char unk3C[0x44 - 0x3C]; // at 0x3C
    f32 m44;         // at 0x44
    f32 m48;         // at 0x48
    f32 m4C;         // at 0x4C
};

/**
 * @brief Base of the boxer parts that have a vtable pointer at 0x144
 *
 * TODO(fork): placeholder name.
 */
class Unk802CF94CPart {
public:
    char unk0[0x44];          // at 0x0
    u32 m44;                  // at 0x44
    char unk48[0xC4 - 0x48];  // at 0x48
    f32 mC4;                  // at 0xC4
    char unkC8[0x104 - 0xC8]; // at 0xC8
    nw4r::math::MTX34 mMtx104; // at 0x104
    char unk134[0x140 - 0x134]; // at 0x134
    RPBoxBallBody* mpBody;    // at 0x140

    virtual void vf00();          // at 0x8
    virtual void vf01();          // at 0xC
    virtual void vf02();          // at 0x10
    virtual void vf03();          // at 0x14
    virtual void vf04();          // at 0x18
    virtual void vf05();          // at 0x1C
    virtual void vf06();          // at 0x20
    virtual void vf07();          // at 0x24
    virtual void vf08();          // at 0x28
    virtual void vf09();          // at 0x2C
    virtual void vf10();          // at 0x30
    virtual void vf11();          // at 0x34
    virtual void vf12();          // at 0x38
    virtual void vf13();          // at 0x3C
    virtual void vf14();          // at 0x40
    virtual void vf15();          // at 0x44
    virtual void vf16(f32 value); // at 0x48
};

/**
 * @brief Object at 0xC4 of Unk802CF94COwner
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94COwnerC4 {
    char unk0[0x34];  // at 0x0
    nw4r::math::MTX34 mMtx34; // at 0x34
    char unk64[0x134 - 0x64]; // at 0x64
    f32 m134;         // at 0x134
    char unk138[0x170 - 0x138]; // at 0x138
    s32 m170;         // at 0x170
    char unk174[0x20C - 0x174]; // at 0x174
    nw4r::math::VEC3 m20C;      // at 0x20C
};

/**
 * @brief Object at 0xE4 of Unk802CF94COwner
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94COwnerE4 : public Unk802CF94CPart {
    char unk148[0x1A8 - 0x148]; // at 0x148
    Mtx mMtx;          // at 0x1A8
    char unk1D8[0x418 - 0x1D8]; // at 0x1D8
    s32 m418;          // at 0x418
};

/**
 * @brief Interface at 0x10 of an owner, told where a glove reaches to
 *
 * TODO(fork): placeholder name.
 */
class Unk802CF94CListener : public RPBoxBallPunchTarget {
public:
    virtual void vf02(nw4r::math::VEC3* pPos, const nw4r::math::VEC3* pBase,
                      const nw4r::math::VEC3* pAxis); // at 0x10
};

/**
 * @brief First base of the object behind Unk802CF94CListener
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CListenerHead {
    char unk0[0x10]; // at 0x0
};

/**
 * @brief View of an owner that reaches its listener interface
 *
 * TODO(fork): placeholder name.
 */
class Unk802CF94CListenerOwner : public Unk802CF94CListenerHead,
                                 public Unk802CF94CListener {};

/**
 * @brief Object at 0xDC of Unk802CF94COwner
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94COwnerDC {
    u16 m0;                 // at 0x0
    char unk2[0xC - 0x2];   // at 0x2
    f32 mC;                 // at 0xC
    char unk10[0x14 - 0x10]; // at 0x10
    s32 m14;                // at 0x14
};

/**
 * @brief Settings of one boxer, kept by the owner (0x18 bytes)
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CStyle {
    Vec mDir;   // at 0x0
    u32 mFlags; // at 0xC
    u8 m10;     // at 0x10
    f32 m14;    // at 0x14
};

/**
 * @brief Object reached through the pointer at 0x0 of Unk802CF94C
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class Unk802CF94COwner {
public:
    char unk0[0x14];             // at 0x0
    s32 mUnk14;                  // at 0x14
    u8 m18;                      // at 0x18
    char unk19[0x1E - 0x19];     // at 0x19
    u16 m1E;                     // at 0x1E
    Unk802CF94CStyle m20[2];     // at 0x20
    char unk50[0x70 - 0x50];     // at 0x50
    s32 m70;                     // at 0x70
    s32 m74;                     // at 0x74
    char unk78[0x84 - 0x78];     // at 0x78
    f32 m84;                     // at 0x84
    char unk88[0xC4 - 0x88];     // at 0x88
    Unk802CF94COwnerC4* mpC4;    // at 0xC4
    char unkC8[0xCC - 0xC8];     // at 0xC8
    Unk802CF94COwnerCC* mpCC;    // at 0xCC
    char unkD0[0xD4 - 0xD0];     // at 0xD0
    Unk802CF94COwnerD4* mpD4;    // at 0xD4
    char unkD8[0xDC - 0xD8];     // at 0xD8
    Unk802CF94COwnerDC* mpDC;    // at 0xDC
    Unk802CF94CPart* mpE0;       // at 0xE0
    Unk802CF94COwnerE4* mpE4;    // at 0xE4
    class Unk802CF94C* mpE8[2];  // at 0xE8
    Unk802CF94CPart* mpF0;       // at 0xF0
    Unk802CF94CPart* mpF4;       // at 0xF4
    char unkF8[0xFC - 0xF8];     // at 0xF8
    Unk802CF94COwner* mpFC;      // at 0xFC
    char unk100[0x104 - 0x100];  // at 0x100
    RPBoxBallManager* mpBallManager; // at 0x104
    f32 m108;                    // at 0x108
    f32 m10C;                    // at 0x10C
    char unk110[0x11C - 0x110];  // at 0x110
    nw4r::math::MTX34 mMtx11C;   // at 0x11C
    char unk14C[0x208 - 0x14C];  // at 0x14C
    f32 m208;                    // at 0x208
    f32 m20C;                    // at 0x20C
    f32 m210;                    // at 0x210
    f32 m214;                    // at 0x214
    f32 m218;                    // at 0x218
    char unk21C[0x220 - 0x21C];  // at 0x21C
    f32 m220;                    // at 0x220
    char unk224[0x228 - 0x224];  // at 0x224
    f32 m228;                    // at 0x228
    char unk22C[0x234 - 0x22C];  // at 0x22C
    f32 m234;                    // at 0x234
    f32 m238;                    // at 0x238
    f32 m23C;                    // at 0x23C
    f32 m240;                    // at 0x240
    f32 m244;                    // at 0x244
    f32 m248;                    // at 0x248
    f32 m24C;                    // at 0x24C
    f32 m250;                    // at 0x250
    f32 m254;                    // at 0x254
    f32 m258;                    // at 0x258
    f32 m25C;                    // at 0x25C
    f32 m260;                    // at 0x260
    f32 m264;                    // at 0x264
    f32 m268;                    // at 0x268
    f32 m26C;                    // at 0x26C
    f32 m270;                    // at 0x270
    f32 m274;                    // at 0x274
    char unk278[0x27C - 0x278];  // at 0x278
    f32 m27C[3];                 // at 0x27C
    char unk288[0x2B8 - 0x288];  // at 0x288
    f32 m2B8;                    // at 0x2B8
    f32 m2BC;                    // at 0x2BC
    f32 m2C0;                    // at 0x2C0
    char unk2C4[0x2D0 - 0x2C4];  // at 0x2C4
    f32 m2D0;                    // at 0x2D0
    char unk2D4[0x2E4 - 0x2D4];  // at 0x2D4
    f32 m2E4;                    // at 0x2E4
    f32 m2E8;                    // at 0x2E8
    char unk2EC[0x30C - 0x2EC];  // at 0x2EC
    f32 m30C;                    // at 0x30C
    f32 m310;                    // at 0x310
    f32 m314;                    // at 0x314
    char unk318[0x330 - 0x318];  // at 0x318
    f32 m330;                    // at 0x330
    f32 m334;                    // at 0x334
    f32 m338;                    // at 0x338
    char unk33C[0x35C - 0x33C];  // at 0x33C
    f32 m35C;                    // at 0x35C
    f32 m360;                    // at 0x360
    char unk364[0x374 - 0x364];  // at 0x364
    u16 m374;                    // at 0x374
    char unk376[0x378 - 0x376];  // at 0x376
    f32 m378;                    // at 0x378
    f32 m37C;                    // at 0x37C
    char unk380[0x384 - 0x380];  // at 0x380
    nw4r::math::VEC3 m384;       // at 0x384
    nw4r::math::VEC3 m390;       // at 0x390
    f32 m39C;                    // at 0x39C
    char unk3A0[0x3AC - 0x3A0];  // at 0x3A0
    u16 m3AC;                    // at 0x3AC
    char unk3AE[0x3B0 - 0x3AE];  // at 0x3AE
    f32 m3B0;                    // at 0x3B0
    f32 m3B4;                    // at 0x3B4
    char unk3B8[0x3C8 - 0x3B8];  // at 0x3B8
    s32 m3C8;                    // at 0x3C8
    f32 m3CC;                    // at 0x3CC
    char unk3D0[0x3D4 - 0x3D0];  // at 0x3D0
    s32 m3D4;                    // at 0x3D4
    char unk3D8[0x3E4 - 0x3D8];  // at 0x3D8
    class Unk802CF94C* mp3E4;    // at 0x3E4
    nw4r::math::VEC3 m3E8;       // at 0x3E8
    f32 m3F4;                    // at 0x3F4
    char unk3F8[0x400 - 0x3F8];  // at 0x3F8
    f32 m400;                    // at 0x400
    f32 m404;                    // at 0x404
    char unk408[0x40C - 0x408];  // at 0x408
    f32 m40C;                    // at 0x40C
    f32 m410;                    // at 0x410
    char unk414[0x418 - 0x414];  // at 0x414
    nw4r::math::VEC3 m418;       // at 0x418
    nw4r::math::VEC3 m424;       // at 0x424
    nw4r::math::VEC3 m430;       // at 0x430
};

/**
 * @brief Object at 0x154 of Unk802CF94C
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt. Its
 * vtable pointer sits at 0x5C (MWCC places it after the members above).
 */
class Unk802D3758Sub {
public:
    u8 m0;                      // at 0x0
    char unk1[0x4 - 0x1];        // at 0x1
    u32 m4;                     // at 0x4
    f32 m8;                     // at 0x8
    f32 mC;                     // at 0xC
    f32 m10;                    // at 0x10
    f32 m14;                    // at 0x14
    f32 m18;                    // at 0x18
    f32 m1C;                    // at 0x1C
    s32 m20;                    // at 0x20
    f32 m24;                    // at 0x24
    f32 m28;                    // at 0x28
    f32 m2C;                    // at 0x2C
    f32 m30;                    // at 0x30
    f32 m34;                    // at 0x34
    f32 m38;                    // at 0x38
    char unk3C[0x44 - 0x3C];     // at 0x3C
    f32 m44;                    // at 0x44
    char unk48[0x5C - 0x48];     // at 0x48

    virtual void vf00();        // at 0x8
    virtual void vf01();        // at 0xC
    virtual void vf02();        // at 0x10
};

/**
 * @brief Position and orientation pair kept by Unk802CF94C (0x3C bytes)
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CPose {
    nw4r::math::VEC3 mPos;    // at 0x0
    nw4r::math::MTX34 mMtx;   // at 0xC
};

/**
 * @brief Matrix work area (0x9C bytes)
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CWork {
    RPBoxBallMtxView mView;   // at 0x0
    char unk98[0x9C - 0x98];  // at 0x98
};

/**
 * @brief Object at 0x538 and 0x53C of Unk802CF94C
 *
 * TODO(fork): placeholder name; its vtable pointer sits at 0x8.
 */
class Unk802CF94CPosed {
public:
    f32 m0;          // at 0x0
    f32 m4;          // at 0x4
    virtual void vf00();   // at 0x8
    virtual void vf01();   // at 0xC
    virtual void vf02();   // at 0x10
    Mtx mMtx;        // at 0xC
};

/**
 * @brief Object at 0x684 and 0x688 of Unk802CF94C
 *
 * TODO(fork): placeholder name; its vtable pointer sits at 0x10.
 */
class Unk802CF94CTrack {
public:
    char unk0[0x10];       // at 0x0
    virtual void vf00();   // at 0x8
    virtual void vf01();   // at 0xC
    virtual void vf02(Unk802CF94CPose* pPose); // at 0x10
    virtual void vf03();   // at 0x14
    virtual void vf04();   // at 0x18
    virtual void vf05();   // at 0x1C
    virtual void vf06(int value); // at 0x20
};

/**
 * @brief Object driven by this unit
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt. The
 * constructor fn_802D4E64 stores vtable lbl_803C8E38 at 0x144; MWCC places
 * that vtable pointer after the members above.
 */
class Unk802CF94C {
public:
    Unk802CF94COwner* mpUnk0;    // at 0x0
    RPBoxStateRaw mStateA;   // at 0x4
    RPBoxStateRaw mStateB;   // at 0x24
    u32 mUnk44;                  // at 0x44
    f32 mUnk48;                  // at 0x48
    f32 mUnk4C;                  // at 0x4C
    f32 mUnk50;                  // at 0x50
    f32 mUnk54;                  // at 0x54
    f32 mUnk58;                  // at 0x58
    s32 mUnk5C;                  // at 0x5C
    Unk802CF94CWork mWork60;     // at 0x60
    nw4r::math::VEC3 mUnkFC;     // at 0xFC
    nw4r::math::MTX34 mMtx108;   // at 0x108
    u32 mUnk138;                 // at 0x138
    u32 mUnk13C;                 // at 0x13C
    RPBoxBallBody* mpUnk140;     // at 0x140

    virtual void vf00();        // at 0x8
    virtual void vf01();        // at 0xC
    virtual void vf02();        // at 0x10
    virtual void vf03();        // at 0x14
    virtual void vf04();        // at 0x18
    virtual void vf05();        // at 0x1C
    virtual void vf06();        // at 0x20
    virtual void vf07();        // at 0x24
    virtual void vf08();        // at 0x28
    virtual void vf09();        // at 0x2C
    virtual void vf10();        // at 0x30
    virtual void vf11();        // at 0x34
    virtual void vf12(int mode); // at 0x38
    virtual void vf13();        // at 0x3C
    virtual int vf14(int value); // at 0x40
    virtual int vf15();         // at 0x44
    virtual void vf16(f32 value); // at 0x48
    virtual void vf17();        // at 0x4C
    virtual void vf18();        // at 0x50

    s32 mUnk148;                 // at 0x148
    s32 mUnk14C;                 // at 0x14C
    RPBoxBallUnk64* mpUnk150;    // at 0x150
    Unk802D3758Sub* mpUnk154;    // at 0x154
    f32 mUnk158;                 // at 0x158
    f32 mUnk15C;                 // at 0x15C
    f32 mUnk160;                 // at 0x160
    f32 mUnk164;                 // at 0x164
    Unk802CF94CPose mPose168;    // at 0x168
    Unk802CF94CPose mPose1A4;    // at 0x1A4
    Unk802CF94CPose mPose1E0;    // at 0x1E0
    Unk802CF94CPose mPose21C;    // at 0x21C
    Unk802CF94CPose mPose258;    // at 0x258
    char unk294[0x2A0 - 0x294];  // at 0x294
    nw4r::math::VEC3 mUnk2A0;    // at 0x2A0
    f32 mUnk2AC;                 // at 0x2AC
    RPBoxStateRaw mState2B0; // at 0x2B0
    RPBoxBallPunch mPunch;       // at 0x2D0
    nw4r::math::VEC3 mUnk414;    // at 0x414
    f32 mUnk420;                 // at 0x420
    f32 mUnk424;                 // at 0x424
    f32 mUnk428;                 // at 0x428
    nw4r::math::VEC3 mUnk42C;    // at 0x42C
    nw4r::math::VEC3 mUnk438;    // at 0x438
    nw4r::math::VEC3 mUnk444;    // at 0x444
    nw4r::math::VEC3 mUnk450;    // at 0x450
    nw4r::math::VEC3 mUnk45C;    // at 0x45C
    nw4r::math::VEC3 mUnk468;    // at 0x468
    nw4r::math::VEC3 mUnk474;    // at 0x474
    nw4r::math::VEC3 mUnk480;    // at 0x480
    nw4r::math::VEC3 mUnk48C;    // at 0x48C
    nw4r::math::VEC3 mUnk498;    // at 0x498
    nw4r::math::VEC3 mUnk4A4;    // at 0x4A4
    nw4r::math::VEC3 mUnk4B0;    // at 0x4B0
    nw4r::math::VEC3 mUnk4BC;    // at 0x4BC
    nw4r::math::VEC3 mUnk4C8;    // at 0x4C8
    RPBoxStateRaw mState4D4; // at 0x4D4
    RPBoxStateRaw mState4F4; // at 0x4F4
    RPBoxStateRaw mState514; // at 0x514
    f32 mUnk534;                 // at 0x534
    Unk802CF94CPosed* mpUnk538;  // at 0x538
    Unk802CF94CPosed* mpUnk53C;  // at 0x53C
    Unk802CF94CWork mWork540;    // at 0x540
    Unk802CF94CWork mWork5DC;    // at 0x5DC
    s32 mUnk678;                 // at 0x678
    f32 mUnk67C;                 // at 0x67C
    u32 mUnk680;                 // at 0x680
    Unk802CF94CTrack* mpUnk684;  // at 0x684
    Unk802CF94CTrack* mpUnk688;  // at 0x688
};

/**
 * @brief Drives the animation frame of the boxer's parts
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CAnim {
    Unk802CF94COwner* mpUnk0;  // at 0x0
    RPBoxStateRaw mStateA; // at 0x4
    RPBoxStateRaw mStateB; // at 0x24
    s32 mUnk44;                // at 0x44
    s16 mUnk48;                // at 0x48
    s16 mUnk4A;                // at 0x4A
    s16 mUnk4C;                // at 0x4C
    f32 mUnk50;                // at 0x50
    f32 mUnk54;                // at 0x54
    f32 mUnk58;                // at 0x58
    char unk5C[0x60 - 0x5C];   // at 0x5C
    f32 mUnk60;                // at 0x60
};

/**
 * @brief Collision shape of a boxer's glove
 *
 * TODO(fork): placeholder name.
 */
class Unk802CF94CHit : public RPBoxBallHitBase {
public:
    Unk802CF94C* mpBoxer; // at 0x60
    f32 mUnk64;           // at 0x64
};

/**
 * @brief First base of the object behind a ball's punch target
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CBallHead {
    char unk0[0x4]; // at 0x0
};

/**
 * @brief View of a punched object that a ball's shape points to
 *
 * TODO(fork): placeholder name.
 */
class Unk802CF94CBallTarget : public Unk802CF94CBallHead,
                              public RPBoxBallPunchTarget {
public:
    char unk8[0x9C - 0x8]; // at 0x8
    f32 m9C;               // at 0x9C

    bool IsLive() const {
        return m9C > 0.0f;
    }
};

//! @}

#endif
