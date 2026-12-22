// Behaviour-equivalent tier: builds the initial state of a scene's sport
// settings object (timers cleared, indices to -1) and fills its second state
// from the static defaults.
#include <types.h>

extern f32 lbl_804C204C;

extern "C" {

// All four bytes hold 0xFF in retail.
extern u8 lbl_804C2044[4];

struct UnkObj {
    u32 m00;
    u32 m04;
    u32 m08;
    s32 m0C;
    s32 m10;
    f32 m14;
    f32 m18;
    s32 m1C;
    u8 pad_20[4];
    s16 m24;
    s8 m26;
    u8 pad_27[5];
    s16 m2C;
    u8 m2E[4]; // at 0x2E
    f32 m34;
};

void fn_801F4C14(struct UnkObj* pObj) {
    s32 i;

    pObj->m10 = -1;
    pObj->m0C = -1;
    pObj->m18 = lbl_804C204C;
    pObj->m14 = lbl_804C204C;
    pObj->m1C = 0;
    pObj->m08 = 0;
    pObj->m04 = 0;
    pObj->m24 = -1;
    pObj->m26 = -1;
    pObj->m2C = 0;

    for (i = 0; i < 4; i++) {
        pObj->m2E[i] = lbl_804C2044[i];
    }

    pObj->m34 = lbl_804C204C;
}

} // extern "C"
