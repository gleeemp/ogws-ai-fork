#ifndef RP_SPORTS_BSB_8027D3EC_H
#define RP_SPORTS_BSB_8027D3EC_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/RPUtility/RPUtlVec3.h>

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
    Unk803C6BE8Entry();
    ~Unk803C6BE8Entry() {}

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
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk803C6BE8 : public Unk803C17F8 {
public:
    Unk803C6BE8();

    virtual ~Unk803C6BE8(); // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18
    virtual void VF_0x24(); // at 0x24

    s32 mUnk14;                  // at 0x14
    Unk803C6BE8Entry* mpEntries; // at 0x18
    RPUtlVec3 mUnk1C[4];         // at 0x1C
    RPUtlVec3 mUnk4C[4];         // at 0x4C
    Unk8027C2F0Obj* mpLyt;       // at 0x7C
};

//! @}

#endif
