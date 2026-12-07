#ifndef RP_BOX_BALL_H
#define RP_BOX_BALL_H
#include <Pack/types_pack.h>

#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Boxing ball sub-object of 0x3C bytes, vtable pointer at 0x8
 *
 * TODO(fork): placeholder name. The unit's data holds three vtables of this
 * shape (lbl_803C9B08, lbl_803C9B20, lbl_803C9B38): a deleting destructor, an
 * empty slot, a reset method that stores the angle at 0x4 and the identity
 * matrix at 0xC, and the shared base slot fn_802F56A4. The class is not named
 * in symbols.txt, and its vtable is stored by the constructor because there is
 * no declaration of the real class.
 */
class RPBoxBallUnk3C {
public:
    u32 mUnk0;      // at 0x0
    f32 mUnk4;      // at 0x4
    void* mpUnkVtbl; // at 0x8
    Mtx mMtx;       // at 0xC
};

/**
 * @brief Boxing ball sub-object of 0xB4 bytes, vtable pointer at 0x8
 *
 * TODO(fork): placeholder name; the constructor fn_803000BC is allocated 0xB4
 * bytes by its caller. Its reset method fn_80300050 clears the fields at
 * 0xC..0x20 and the three matrices. The vtable is stored by hand for the same
 * reason as RPBoxBallUnk3C.
 */
class RPBoxBallUnkB4 {
public:
    u32 mUnk0;                 // at 0x0
    f32 mUnk4;                 // at 0x4
    void* mpUnkVtbl;           // at 0x8
    f32 mUnkC;                 // at 0xC
    s8 mUnk10;                 // at 0x10
    char unk11[0x14 - 0x11];    // at 0x11
    f32 mUnk14;                // at 0x14
    f32 mUnk18;                // at 0x18
    f32 mUnk1C;                // at 0x1C
    f32 mUnk20;                // at 0x20
    Mtx mMtx24;                // at 0x24
    Mtx mMtx54;                // at 0x54
    Mtx mMtx84;                // at 0x84
};

/**
 * @brief View of the object whose state word sits at 0x228
 *
 * TODO(fork): placeholder name; the vtable this state setter belongs to is
 * stored in this unit's data (0x803C9A2C), but the class is not named in
 * symbols.txt and its constructor is not decompiled yet.
 */
struct RPBoxBallState228View {
    char unk00[0x228]; // at 0x0
    u32 mState;       // at 0x228
};

/**
 * @brief View of the object whose state word sits at 0x3C
 *
 * TODO(fork): placeholder name; the function is reached through the adjustor
 * thunks at 0x803C9910, a secondary base at +0x10. The class is not named in
 * symbols.txt.
 */
struct RPBoxBallState3CView {
    char unk00[0x3C]; // at 0x0
    u32 mState;      // at 0x3C
};

/**
 * @brief View of the ball flags, timer and angle at 0x4..0x110
 *
 * TODO(fork): placeholder name; one view for the four accessors of the flags
 * word at 0x10C, the shifted word at 0x10E, the mode at 0x110, the state at
 * 0x4 and the angle at 0xEC.
 */
struct RPBoxBallFlagsView {
    char unk00[0x4];         // at 0x0
    s32 mState;              // at 0x4
    char unk08[0xEC - 0x8];   // at 0x8
    f32 mUnkEC;              // at 0xEC
    char unkF0[0x10C - 0xF0]; // at 0xF0
    u16 mFlags;              // at 0x10C
    u16 mUnk10E;             // at 0x10E
    u32 mMode;               // at 0x110
};

/**
 * @brief Sixty-four byte object initialised by fn_802FD228
 *
 * TODO(fork): placeholder name; allocated as 0x64 bytes by its caller.
 */
struct RPBoxBallUnk64 {
    u32 mUnk0;                 // at 0x0
    u32 mUnk4;                 // at 0x4
    nw4r::math::VEC3 mUnk8;     // at 0x8
    nw4r::math::VEC3 mUnk14;    // at 0x14
    char unk20[0x60 - 0x20];    // at 0x20
    void* mpUnk60;             // at 0x60
};

/**
 * @brief View of the matrices at 0x4, 0x34 and 0x68
 *
 * TODO(fork): placeholder name; the owning class is not named in symbols.txt.
 */
struct RPBoxBallMtxView {
    u32 mUnk0;              // at 0x0
    Mtx mMtx4;              // at 0x4
    Mtx mMtx34;             // at 0x34
    f32 mUnk64;             // at 0x64
    Mtx mMtx68;             // at 0x68
};

/**
 * @brief Sub-object initialised by fn_802FE3A0 at +0x2D0 of its owner
 *
 * TODO(fork): placeholder name; two vtable pointers (0x20 and 0x140) and the
 * fields at 0x0..0x1C. The owning class is not named in symbols.txt.
 */
struct RPBoxBallSubView {
    u32 mUnk0;                 // at 0x0
    u32 mUnk4;                 // at 0x4
    u32 mUnk8;                 // at 0x8
    u32 mUnkC;                 // at 0xC
    u32 mUnk10;                // at 0x10
    f32 mUnk14;                // at 0x14
    f32 mUnk18;                // at 0x18
    u32 mUnk1C;                // at 0x1C
    void* mpUnkVtbl20;         // at 0x20
    char unk24[0x140 - 0x24];   // at 0x24
    void* mpUnkVtbl140;        // at 0x140
};

/**
 * @brief Sixty-eight byte array element constructed by fn_802FFD24
 *
 * TODO(fork): placeholder name; two of them are built at +0x20 of the 0xFC
 * byte object by __construct_array, with fn_802FFCE4 as the destructor.
 */
struct RPBoxBallElem68 {
    u32 mUnk0;              // at 0x0
    u32 mUnk4;              // at 0x4
    u32 mUnk8;              // at 0x8
    u32 mUnkC;              // at 0xC
    f32 mUnk10;             // at 0x10
    f32 mUnk14;             // at 0x14
    u32 mUnk18;             // at 0x18
    void* mpUnkVtbl;        // at 0x1C
    char unk20[0x68 - 0x20]; // at 0x20
};

/**
 * @brief One entry of the object array at 0x24
 *
 * TODO(fork): placeholder name; the entry state at 0x24 and the object
 * pointer at 0x20 are all this unit reads.
 */
struct RPBoxBallEntry {
    char unk00[0x20];       // at 0x0
    void* mpUnk20;          // at 0x20
    s32 mState;             // at 0x24
    s32 mUnk28;             // at 0x28
    char unk2C[0x58 - 0x2C]; // at 0x2C
    s32 mUnk58;             // at 0x58
};

/**
 * @brief View of the object holding the 0x80 entry array at 0x24
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt. The
 * array at 0x20 is the same entry array one word earlier.
 */
struct RPBoxBallArrayView {
    char unk00[0x20];               // at 0x0
    void* mpUnk20;                  // at 0x20
    RPBoxBallEntry* mpEntries[0x80]; // at 0x24
};

/**
 * @brief Views of the two objects added by fn_803001BC
 *
 * TODO(fork): placeholder names; the first holds a vector at 0x8, the second a
 * vector pointer at 0x1C.
 */
struct RPBoxBallVecAView {
    char unk00[0x8];        // at 0x0
    nw4r::math::VEC3 mVec;   // at 0x8
};

struct RPBoxBallVecBView {
    char unk00[0x1C];       // at 0x0
    nw4r::math::VEC3* mpVec; // at 0x1C
};

/**
 * @brief View of the axis, index and scale fields used by fn_802FDA94
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct RPBoxBallRotView {
    u32 mUnk0;                 // at 0x0
    char unk04[0x2C - 0x4];     // at 0x4
    nw4r::math::VEC3 mAxis;     // at 0x2C
    char unk38[0x68 - 0x38];    // at 0x38
    f32 mUnk68;                // at 0x68
    char unk6C[0x80 - 0x6C];    // at 0x6C
    f32 mUnk80;                // at 0x80
    char unk84[0x90 - 0x84];    // at 0x84
    f32 mUnk90;                // at 0x90
    char unk94[0xA0 - 0x94];    // at 0x94
    f32 mUnkA0;                // at 0xA0
};

//! @}

#endif
