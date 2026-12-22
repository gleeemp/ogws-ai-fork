// Behaviour-equivalent tier: resets a sports object to its initial state,
// storing the caller's byte in its first field and clearing the rest.
#include <types.h>

extern "C" {

struct SportsObj {
    u8 m00;
    u8 pad_01;
    u8 m02;
    u8 pad_03;
    u32 m04;
    u8 m08;
    u8 m09;
    u8 pad_0A[2];
    u32 m0C;
    u32 m10;
    s16 m14;
    s16 m16;
    s16 m18;
    u8 pad_1A[2];
    u32 m1C;
    u8 m20;
    u8 m21;
    u8 pad_22[2];
    u32 m24;
    u32 m28;
    s16 m2C;
    s16 m2E;
    s16 m30;
    u8 pad_32[2];
    u32 m34;
    u8 m38;
    u8 m39;
    u8 pad_3A[2];
    u32 m3C;
    u32 m40;
    s16 m44;
    s16 m46;
    s16 m48;
    u8 pad_4A[2];
    u32 m4C;
    u32 m50;
    u32 m54;
    u32 m58[20];
    u32 mA8;
    u32 mAC;
    u8 pad_B0[4];
    u32 mB4;
};

void fn_801F67CC(struct SportsObj* pObj, u8 arg) {
    s16 neg = -1;
    s32 i;

    pObj->m00 = arg;
    pObj->m02 = 0;
    pObj->m4C = 0;
    pObj->m50 = 0;
    pObj->m54 = 0;
    pObj->mA8 = 0;
    pObj->mAC = 0;
    pObj->mB4 = 0;
    pObj->m08 = 0;
    pObj->m09 = 0;
    pObj->m0C = 0;
    pObj->m10 = 0;
    pObj->m04 = 0;
    pObj->m14 = 0;
    pObj->m16 = neg;
    pObj->m18 = neg;
    pObj->m20 = 0;
    pObj->m21 = 0;
    pObj->m24 = 0;
    pObj->m28 = 0;
    pObj->m1C = 0;
    pObj->m2C = 0;
    pObj->m2E = neg;
    pObj->m30 = neg;
    pObj->m38 = 0;
    pObj->m39 = 0;
    pObj->m3C = 0;
    pObj->m40 = 0;
    pObj->m34 = 0;
    pObj->m44 = 0;
    pObj->m46 = neg;
    pObj->m48 = neg;
    for (i = 0; i < 20; i++) {
        pObj->m58[i] = 0;
    }
}

}
