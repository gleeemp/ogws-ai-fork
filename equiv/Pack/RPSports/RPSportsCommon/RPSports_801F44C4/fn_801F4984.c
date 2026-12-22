// Behaviour-equivalent tier: puts the state object back to its initial state
// (-1 indices, zero timer and frame, black colour, zero progress).
#include <types.h>

extern "C" {

extern f32 lbl_804C204C;
extern u8 lbl_804C2044;
extern u8 lbl_804C2045;
extern u8 lbl_804C2046;
extern u8 lbl_804C2047;

// State object driven by this unit, sharing its member names with the unit.
struct UnkSub {
    u32 m00;        // at 0x0
    s32 m04;        // at 0x4
    s32 m08;        // at 0x8
    s32 m0C;        // at 0xC
    s32 m10;        // at 0x10
    f32 m14;        // at 0x14
    f32 m18;        // at 0x18
    s32 m1C;        // at 0x1C
    u8 pad_20[4];   // at 0x20
    s16 m24;        // at 0x24
    s8 m26;         // at 0x26
    u8 pad_27[1];   // at 0x27
    void* mpVtbl;   // at 0x28
    s16 m2C;        // at 0x2C
    u8 m2E;         // at 0x2E
    u8 m2F;         // at 0x2F
    u8 m30;         // at 0x30
    u8 m31;         // at 0x31
    u8 pad_32[2];   // at 0x32
    f32 m34;        // at 0x34
};

void fn_801F4984(struct UnkSub* pSub) {
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = lbl_804C204C;
    pSub->m14 = lbl_804C204C;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;
    pSub->m2E = lbl_804C2044;
    pSub->m2F = lbl_804C2045;
    pSub->m30 = lbl_804C2046;
    pSub->m31 = lbl_804C2047;
    pSub->m34 = lbl_804C204C;
}

}
