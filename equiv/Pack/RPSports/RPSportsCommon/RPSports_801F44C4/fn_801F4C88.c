// Behaviour-equivalent tier: advances the state object one frame. A pending
// entry switches the current entry (remembering the previous one), and the
// timer restarts on a change or runs on when the entry holds.
#include <types.h>

extern f32 lbl_804C204C;
extern f32 lbl_804C2050;

typedef struct UnkSub {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    s32 m04;         // at 0x4
    s32 m08;         // at 0x8
    s32 m0C;         // at 0xC
    s32 m10;         // at 0x10
    f32 m14;         // at 0x14
    f32 m18;         // at 0x18
    s32 m1C;         // at 0x1C
} UnkSub;

extern "C" void fn_801F4C88(UnkSub* pSub);

extern "C" void fn_801F4C88(UnkSub* pSub) {
    s32 pending;

    pSub->m18 = pSub->m14;

    pending = pSub->m08;
    if (pending != -1) {
        if (pending != pSub->m04) {
            pSub->m0C = pSub->m04;
            pSub->m04 = pending;
        }
        pSub->m08 = -1;
    }

    if (pSub->m04 != pSub->m0C) {
        pSub->m10 = pSub->m0C;
        pSub->m18 = lbl_804C204C;
        pSub->m14 = lbl_804C204C;
        pSub->m1C = 0;
    } else {
        pSub->m14 = pSub->m14 + lbl_804C2050;
    }

    pSub->m0C = pSub->m04;
}
