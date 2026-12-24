#ifndef RP_UTILITY_LYT_BASE_H
#define RP_UTILITY_LYT_BASE_H

#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

// Forward declarations
class RPSysLytResAccessor;

namespace EGG {
class Archive;
}

/**
 * @brief Layout culling context built and tested by this unit's free functions
 *
 * TODO(fork): placeholder name and member names; the 0xCC-byte layout comes from
 * the fields fn_801C3574 writes and fn_801C3490 reads.
 */
struct Unk801C3574 {
    nw4r::math::VEC3 mUnk00[4]; // at 0x00
    nw4r::math::VEC3 mUnk30[4]; // at 0x30
    nw4r::math::VEC3 mUnk60[4]; // at 0x60
    nw4r::math::VEC3 mUnk90[4]; // at 0x90
    nw4r::math::VEC3 mUnkC0;    // at 0xC0
};

/**
 * @brief Base of the layout screens: it owns the resource accessor
 */
class RPUtlLytBase {
public:
    RPUtlLytBase();

    virtual void create(EGG::Archive* pArchive) = 0; // at 0x8
    virtual void reset();                        // at 0xC
    virtual void calc();                         // at 0x10
    virtual void draw();                         // at 0x14
    virtual void vfn_18();                       // at 0x18

    static void beginDrawLine(u32 color, u32 num, u8 width);

public:
    RPSysLytResAccessor* mpAccessor; // at 0x4
};

#endif
