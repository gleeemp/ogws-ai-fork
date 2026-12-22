// Behaviour-equivalent tier: tests whether the state object of a slot is busy,
// i.e. in one of its active states and holding its busy flag.
#include <types.h>

extern "C" {

struct UnkSub {
    u32 m00;         // at 0x0
    s32 m04;         // at 0x4
    s32 m08;         // at 0x8
    u8 pad_0C[0x38]; // at 0xC
    u8 m44;          // at 0x44
};

struct Unk801F44C4 {
    u8 pad_00[0x50]; // at 0x0
    UnkSub* mp50;    // at 0x50
};

s32 fn_801F54B8(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp50;
    s32 busy = pSub->m04 == 1 || pSub->m08 == 1;

    return busy != 0 && pSub->m44 != 0;
}

} // extern "C"
