#ifndef RP_SPORTS_BSB_8027DC80_H
#define RP_SPORTS_BSB_8027DC80_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Forward declarations
class Unk8027C2F0Obj;

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * Unk803C6BE8Entry
 *
 ******************************************************************************/

/**
 * @brief One slot of the runner array at Unk803C6BE8+0x18 (0x1C bytes)
 *
 * The unit snaps the position at 0x0 through fn_801BF32C, steps it along a
 * route of four points, and switches on mState: 1 runs towards the route
 * point at mIndex and leaves at 3 when the route runs out or at 2 when
 * mCount reaches zero, 2 holds the route point, and 3 retires the slot.
 *
 * TODO(fork): placeholder name; no symbol or string names this type.
 */
struct Unk803C6BE8Entry {
    nw4r::math::VEC3 mPos; // at 0x0
    s32 mState;            // at 0xC
    s32 mIndex;            // at 0x10
    s32 mCount;            // at 0x14
    f32 mTimer;            // at 0x18
};

/******************************************************************************
 *
 * Unk803C6BE8
 *
 ******************************************************************************/

/**
 * @brief Object the scene creates at its 0x284 for the streaming runners (0x80 bytes)
 *
 * fn_8027DC80, the constructor in RPBsb_8027DC80.cpp, runs fn_801BFE4C, stores
 * the vtable lbl_803C6BE8, clears 0x14, 0x18 and 0x7C and builds the two
 * four-element arrays at 0x1C and 0x4C through __construct_array; the scene
 * allocates 0x80 bytes for it and then stores the layout object it built at
 * 0x28C in the field at 0x7C. fn_8027DBA0 (the slot that runs the array),
 * fn_8027D6F4, fn_8027DB78, fn_8027DBC4 and the deleting destructor
 * ~Unk803C6BE8Obj are this object's, and all of them live in RPBsb_8027D300.cpp.
 *
 * This is the data view: the unit reaches no slot through the vtable here, so
 * the class declares no virtual and RPBsb_8027D300.cpp keeps the vtable store
 * of its constructor as written.
 *
 * TODO(fork): placeholder name, taken from the vtable label the object stores,
 * as Unk803C18A0 was. The six-entry array the field at 0x18 points to is
 * allocated by a caller this work has not found; the two arrays are four
 * RPUtlVec3 objects, declared by their base class until this is a real class.
 */
struct Unk803C6BE8 {
    char unk00[0x14 - 0x00];     // at 0x0
    s32 mUnk14;                  // at 0x14
    Unk803C6BE8Entry* mpEntries; // at 0x18
    nw4r::math::VEC3 mUnk1C[4];  // at 0x1C
    nw4r::math::VEC3 mUnk4C[4];  // at 0x4C
    Unk8027C2F0Obj* mpLyt;       // at 0x7C
};

//! @}

#endif
