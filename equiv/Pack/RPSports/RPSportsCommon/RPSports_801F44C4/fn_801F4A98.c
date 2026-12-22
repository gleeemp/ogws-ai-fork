// Behaviour-equivalent tier: advances a state object's timer by one frame and
// drives its state-specific virtual hooks.
#include <types.h>

extern "C" {

extern f32 lbl_804C204C;
extern f32 lbl_804C2050;

struct UnkSub;

struct UnkSubVtbl {
    u8 pad_00[0x24];
    s32 (*mpFn24)(struct UnkSub* pSub, s32 arg);
    void (*mpFn28)(struct UnkSub* pSub, s32 arg);
};

struct UnkSub {
    u32 m00;
    s32 m04;
    s32 m08;
    s32 m0C;
    s32 m10;
    f32 m14;
    f32 m18;
    s32 m1C;
    u8 pad_20[4];
    s16 m24;
    s8 m26;
    struct UnkSubVtbl* mpVtbl;
    s16 m2C;
    u8 m2E;
    u8 m2F;
    u8 pad_30[4];
    f32 m34;
};

void fn_801F4A98(struct UnkSub* pSub) {
    s32 next;
    s32 state;
    s32 frame;
    s32 ret;

    pSub->m18 = pSub->m14;

    next = pSub->m08;
    if (next != -1) {
        if (next != pSub->m04) {
            pSub->m0C = pSub->m04;
            pSub->m04 = next;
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

    state = pSub->m04;
    pSub->m0C = state;
    frame = (s32)pSub->m14;

    if (state == 0) {
        if (frame == 0) {
            pSub->m34 = lbl_804C204C;
        }
        pSub->mpVtbl->mpFn28(pSub, frame);
    } else if (state == 1) {
        if (pSub->m2C > 0) {
            pSub->m34 = (f32)frame / (f32)pSub->m2C;
        }
        ret = pSub->mpVtbl->mpFn24(pSub, frame);
        if (ret != 0 || (pSub->m2C >= 0 && pSub->m2C <= frame)) {
            pSub->m08 = 0;
        }
    }
}

}
