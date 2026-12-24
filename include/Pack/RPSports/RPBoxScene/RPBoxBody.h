#ifndef RP_BOX_BODY_H
#define RP_BOX_BODY_H
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

//! @addtogroup rp_box
//! @{

struct UnkBoxer;
class RPBoxTorso;

/**
 * @brief Physics constants of a body part
 */
struct UnkBoxPhys {
    f32 mMass;  // at 0x0
    Vec mUnk4;  // at 0x4
    f32 mUnk10; // at 0x10
    f32 mUnk14; // at 0x14
    f32 mUnk18; // at 0x18
    f32 mUnk1C; // at 0x1C
};

/**
 * @brief Base of the boxer's simulated body parts
 *
 * TODO(fork): placeholder name. Its vtable (0x803C8FF0) sits at 0x144; the
 * constructor is fn_802D8FFC. The two state machines and the block at 0x60 are
 * objects with their own vtables.
 */
class RPBoxBodyPart {
public:
    UnkBoxer* mpBoxer;           // at 0x0
    RPBoxState<3> mAction;   // at 0x4
    RPBoxState<4> mMode;     // at 0x24
    u32 mUnk44;                  // at 0x44
    f32 mUnk48;                  // at 0x48
    f32 mUnk4C;                  // at 0x4C
    f32 mUnk50;                  // at 0x50
    f32 mUnk54;                  // at 0x54
    f32 mUnk58;                  // at 0x58
    s32 mUnk5C;                  // at 0x5C
    u32 mUnk60;                  // at 0x60
    nw4r::math::MTX34 mUnk64;    // at 0x64
    nw4r::math::MTX34 mUnk94;    // at 0x94
    f32 mUnkC4;                  // at 0xC4
    nw4r::math::MTX34 mUnkC8;    // at 0xC8
    void* mpUnkF8Vtbl;           // at 0xF8
    Vec mUnkFC;                  // at 0xFC
    nw4r::math::MTX34 mMtx;      // at 0x108
    u32 mUnk138;                 // at 0x138
    u32 mUnk13C;                 // at 0x13C
    RPBoxBallBody* mpHolder;     // at 0x140

    virtual void unk08();                  // at 0x8
    virtual void unk0C();                  // at 0xC
    virtual void unk10();                  // at 0x10
    virtual void unk14();                  // at 0x14
    virtual void unk18();                  // at 0x18
    virtual void unk1C();                  // at 0x1C
    virtual void unk20();                  // at 0x20
    virtual void unk24(f32 value);         // at 0x24
    virtual void unk28();                  // at 0x28
    virtual void unk2C();                  // at 0x2C
    virtual void unk30();                  // at 0x30
    virtual void unk34();                  // at 0x34
    virtual void unk38(u32 flags);         // at 0x38
    virtual void unk3C();                  // at 0x3C
    virtual bool unk40(s32 kind);          // at 0x40
    virtual s32 unk44() = 0;               // at 0x44
    virtual void unk48();                  // at 0x48
    virtual void unk4C(f32 a, f32 b);      // at 0x4C
};

/**
 * @brief Collision shape of the head
 *
 * TODO(fork): placeholder name; vtable 0x803C8FD0, 0x68 bytes.
 */
class RPBoxHeadHit : public Unk803C9080 {
public:
    RPBoxHeadHit(class RPBoxHead* pOwner) {
        mpOwner = pOwner;
    }

    virtual void unk0C(); // at 0xC

    u32 mUnk60;           // at 0x60
    class RPBoxHead* mpOwner; // at 0x64
};

/**
 * @brief Collision shape of the torso
 *
 * TODO(fork): placeholder name; vtable 0x803C8F30, 0x60 bytes.
 */
class RPBoxTorsoHit : public Unk803C9080 {
public:
    RPBoxTorsoHit(class RPBoxTorso* pOwner, u8 index);

    virtual void unk0C(); // at 0xC
};

/**
 * @brief Collision shape of one point of the torso's rope
 *
 * TODO(fork): placeholder name; vtable 0x803C8F50, 0x6C bytes.
 */
class RPBoxRopeHit : public Unk803C9080 {
public:
    RPBoxRopeHit(class RPBoxRope* pRope, RPBoxTorso* pTorso, u8 index) {
        mpRope = pRope;
        mpTorso = pTorso;
        mIndex = index;
    }

    virtual void unk0C(); // at 0xC

    class RPBoxRope* mpRope; // at 0x60
    RPBoxTorso* mpTorso;  // at 0x64
    u8 mIndex;            // at 0x68
};

/**
 * @brief One point of the rope (0x3C bytes)
 */
struct RPBoxRopePoint {
    RPBoxRopeHit* mpHit;    // at 0x0
    char unk04[0x10 - 0x4]; // at 0x4
    nw4r::math::VEC3 mPos;  // at 0x10
    char unk1C[0x38 - 0x1C]; // at 0x1C
    f32 mUnk38;             // at 0x38
};

/**
 * @brief Rope simulated for the torso (0x10C bytes, made by fn_801C1314)
 *
 * TODO(fork): placeholder name; the class belongs to another unit.
 */
class RPBoxRope : public RPBoxBallBody {
public:
    u8 mNumPoint;               // at 0xE8
    char unkE9[0xEC - 0xE9];    // at 0xE9
    RPBoxRopePoint* mpPoints;   // at 0xEC
};

/**
 * @brief Object the torso resets after its own state
 *
 * TODO(fork): placeholder name; the layout of RPBoxBallUnkB4 (vtable at 0x8).
 */
class RPBoxTorsoUnk370 {
public:
    u32 mUnk0; // at 0x0
    f32 mUnk4; // at 0x4

    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(const nw4r::math::VEC3& rVec, f32 a, f32 b, f32 c,
                       f32 d); // at 0x10
};

/**
 * @brief Head of a boxer
 *
 * TODO(fork): placeholder name; vtable 0x803C8F80.
 */
class RPBoxHead : public RPBoxBodyPart {
public:
    virtual s32 unk44(); // at 0x44

    //! Turns the head towards a position, or releases it
    void SetLookTarget(const nw4r::math::VEC3* pPos) {
        if (pPos != NULL) {
            mUnk1B8 = *pPos;
            mUnk1A0 = 1.0f;
        } else {
            mUnk1A0 = 0.0f;
        }
    }

    f32 mUnk148;                  // at 0x148
    f32 mUnk14C;                  // at 0x14C
    f32 mUnk150;                  // at 0x150
    f32 mUnk154;                  // at 0x154
    f32 mUnk158;                  // at 0x158
    Vec mUnk15C;                  // at 0x15C
    Vec mUnk168;                  // at 0x168
    u16 mUnk174;                  // at 0x174
    u16 mUnk176;                  // at 0x176
    f32 mUnk178;                  // at 0x178
    UnkBoxPhys mPhys;             // at 0x17C
    f32 mUnk19C;                  // at 0x19C
    f32 mUnk1A0;                  // at 0x1A0
    f32 mUnk1A4;                  // at 0x1A4
    u16 mUnk1A8;                  // at 0x1A8
    nw4r::math::VEC3 mUnk1AC;     // at 0x1AC
    nw4r::math::VEC3 mUnk1B8;     // at 0x1B8
    nw4r::math::VEC3 mUnk1C4;     // at 0x1C4
    nw4r::math::VEC3 mUnk1D0;     // at 0x1D0
    nw4r::math::VEC3 mUnk1DC;     // at 0x1DC
    nw4r::math::VEC3 mUnk1E8;     // at 0x1E8
    nw4r::math::VEC3 mUnk1F4;     // at 0x1F4
    nw4r::math::VEC3 mUnk200;     // at 0x200
    nw4r::math::MTX34 mUnk20C;    // at 0x20C
    nw4r::math::MTX34 mUnk23C;    // at 0x23C
    struct RPBoxBallUnk64* mpUnk26C; // at 0x26C
    RPBoxHeadHit* mpHit;          // at 0x270
};

/**
 * @brief Torso of a boxer
 *
 * TODO(fork): placeholder name; vtable 0x803C8EE0.
 */
class RPBoxTorso : public RPBoxBodyPart {
public:
    virtual s32 unk44(); // at 0x44

    nw4r::math::MTX34 mUnk148;    // at 0x148
    nw4r::math::MTX34 mUnk178;    // at 0x178
    nw4r::math::MTX34 mUnk1A8;    // at 0x1A8
    nw4r::math::MTX34 mUnk1D8;    // at 0x1D8
    u32 mUnk208;                  // at 0x208
    nw4r::math::MTX34 mUnk20C;    // at 0x20C
    nw4r::math::MTX34 mUnk23C;    // at 0x23C
    f32 mUnk26C;                  // at 0x26C
    nw4r::math::MTX34 mUnk270;    // at 0x270
    f32 unk2A0;                   // at 0x2A0
    nw4r::math::MTX34 mUnk2A4;    // at 0x2A4
    u32 mUnk2D4;                  // at 0x2D4
    nw4r::math::MTX34 mUnk2D8;    // at 0x2D8
    nw4r::math::MTX34 mUnk308;    // at 0x308
    f32 mUnk338;                  // at 0x338
    nw4r::math::MTX34 mUnk33C;    // at 0x33C
    void* mpUnk36CVtbl;           // at 0x36C
    RPBoxTorsoUnk370* mpUnk370;     // at 0x370
    nw4r::math::MTX34 mUnk374;    // at 0x374
    nw4r::math::MTX34 mUnk3A4;    // at 0x3A4
    nw4r::math::MTX34 mUnk3D4;    // at 0x3D4
    nw4r::math::VEC3 mUnk404;     // at 0x404
    f32 mUnk410;                  // at 0x410
    RPBoxState<5> mState;     // at 0x414
    f32 mUnk434;                  // at 0x434
    f32 mUnk438;                  // at 0x438
    Vec mUnk43C;                  // at 0x43C
    f32 mUnk448;                  // at 0x448
    f32 mUnk44C;                  // at 0x44C
    f32 mUnk450;                  // at 0x450
    f32 mUnk454;                  // at 0x454
    f32 mUnk458;                  // at 0x458
    char unk45C[0x468 - 0x45C];   // at 0x45C
    Vec mUnk468;                  // at 0x468
    f32 mUnk474;                  // at 0x474
    f32 mUnk478;                  // at 0x478
    f32 mUnk47C;                  // at 0x47C
    f32 mUnk480;                  // at 0x480
    f32 mUnk484;                  // at 0x484
    f32 mUnk488;                  // at 0x488
    f32 mUnk48C;                  // at 0x48C
    f32 mUnk490;                  // at 0x490
    f32 mUnk494;                  // at 0x494
    f32 mUnk498;                  // at 0x498
    f32 mUnk49C;                  // at 0x49C
    f32 mUnk4A0;                  // at 0x4A0
    f32 mUnk4A4;                  // at 0x4A4
    f32 mUnk4A8;                  // at 0x4A8
    f32 mUnk4AC;                  // at 0x4AC
    f32 mUnk4B0;                  // at 0x4B0
    f32 mUnk4B4;                  // at 0x4B4
    f32 mUnk4B8;                  // at 0x4B8
    f32 mUnk4BC;                  // at 0x4BC
    f32 mUnk4C0;                  // at 0x4C0
    u8 mUnk4C4;                   // at 0x4C4
    f32 mUnk4C8;                  // at 0x4C8
    f32 mUnk4CC;                  // at 0x4CC
    f32 mUnk4D0;                  // at 0x4D0
    UnkBoxPhys mPhys;             // at 0x4D4
    RPBoxRope* mpRope;            // at 0x4F4
    RPBoxTorsoHit* mpHits[2];     // at 0x4F8
};

//! @}

#endif
