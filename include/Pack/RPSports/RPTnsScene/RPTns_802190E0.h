#ifndef RP_SPORTS_TNS_802190E0_H
#define RP_SPORTS_TNS_802190E0_H
#include <Pack/types_pack.h>

/**
 * @brief 3D vector
 */
struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

// fabricated: the context at lbl_804BF768, only the field this unit reads as a
// v-object list owner; the list itself sits at its 0x4C (fn_80232A84)
struct Unk804BF768Ctx {
    char unk00[0x28]; // at 0x0
    void* mpUnk28;    // at 0x28
};
class Unk803C4B10;

// fabricated: the ring buffer fn_802194E0 fills sits past the end of
// Unk803C38F8, which is 0x358 bytes (RPTns_8023A7D4 allocates its own derived
// class at 0x35C), so the functions that reach it take a larger sibling of it.
// Nothing names the class; the offsets are the ones the function stores to.
/**
 * @brief One entry of the ring buffer fn_802191E0 fills
 */
struct UnkRingEntry {
    f32 x;     // at 0x0
    f32 y;     // at 0x4
    f32 z;     // at 0x8
    s32 state; // at 0xC
};

class Unk803C4B10 : public Unk803C38F8 {
public:
    char unk358[0x4AF4 - 0x358]; // at 0x358
    UnkRingEntry mLastEntry;     // at 0x4AF4
    u8* mpRing;                  // at 0x4B04
    u32 mUnk4B08;                // at 0x4B08
    u32 mUnk4B0C;                // at 0x4B0C
};

#endif
