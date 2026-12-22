// Behaviour-equivalent tier: resets a state object to its initial state for a
// given state, timer and initialisation byte quadruple.
#include <types.h>

extern "C" {

extern f32 lbl_804C204C;

struct UnkSub {
    u32 m00;            // at 0x0
    s32 m04;            // at 0x4
    s32 m08;            // at 0x8
    s32 m0C;            // at 0xC
    s32 m10;            // at 0x10
    f32 m14;            // at 0x14
    f32 m18;            // at 0x18
    s32 m1C;            // at 0x1C
    u8 pad_20[4];       // at 0x20
    s16 m24;            // at 0x24
    s8 m26;             // at 0x26
    u8 pad_27;          // at 0x27
    void* mpVtbl;       // at 0x28
    s16 m2C;            // at 0x2C
    u8 m2E;             // at 0x2E
    u8 m2F;             // at 0x2F
    u8 m30;             // at 0x30
    u8 m31;             // at 0x31
};

void fn_801F4A34(struct UnkSub* pSub, s16 m24, s16 m2C, const u8* pInit) {
    pSub->m08 = -1;
    pSub->m04 = -1;
    pSub->m24 = m24;
    pSub->m26 = -1;
    pSub->m2C = m2C;
    pSub->m2E = pInit[0];
    pSub->m2F = pInit[1];
    pSub->m30 = pInit[2];
    pSub->m31 = pInit[3];
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = lbl_804C204C;
    pSub->m14 = lbl_804C204C;
    pSub->m1C = 0;
    pSub->m08 = 1;
    pSub->m04 = 1;
}

}
