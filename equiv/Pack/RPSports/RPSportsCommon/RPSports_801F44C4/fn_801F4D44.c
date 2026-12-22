// Behaviour-equivalent tier: binds a controller to one of the object's three
// entries (reusing the entry already bound to it, or recycling the oldest one),
// then fills the state object of the controller slot from two player records.
#include <types.h>

extern f32 lbl_804C204C;

extern "C" {

struct UnkSub {
    u32 m00;
    union {
        s32 m04;
        struct {
            u16 m04lo; // at 0x4
            u16 m04hi; // at 0x6
        };
    };
    s32 m08;
    s32 m0C;
    s32 m10;
    f32 m14;
    f32 m18;
    s32 m1C;
    u8 pad_20[4];
    s16 m24;
    u8 pad_26[0xA];
    f32 m30;
    f32 m34;
    u8 pad_38[9];
    s8 m41;
    u8 pad_42[2];
    u32 m44;
    u32 m48;
    u32 m4C;
    u32 m50;
    u32 m54;
    u32 m58;
};

struct UnkEntry {
    u8 m00;
    u8 m01;
    u8 pad_02[2];
    struct UnkSub* mp04;
    u8 m08;
    u8 m09; // the controller bound to this entry
    u8 pad_0A[2];
    void* mp0C;
    void* mpScreen;
    u16 m14;
    s16 m16;
};

struct UnkObj {
    struct UnkEntry mEntries[3];
    u8 pad_48[0x60];
    struct UnkSub* mpA8;
};

void fn_801F4D44(struct UnkObj* pObj, u8 padId, struct UnkSub* pIn,
                 struct UnkSub* pOut, s32 arg4, f32 field30, f32 field34) {
    u32 index;

    if (padId == pObj->mEntries[0].m09) {
        index = 0;
    } else if (padId == pObj->mEntries[1].m09) {
        index = 1;
    } else if (padId == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = padId;
        pObj->mEntries[0].m01 = (u8)((pObj->mEntries[0].m01 + 1) % 3);
    }

    struct UnkSub* pState = pObj->mpA8;

    pState->m24 = (s16)index;
    pState->m30 = field30;
    pState->m34 = field34;
    pState->m10 = -1;
    pState->m0C = -1;
    pState->m18 = lbl_804C204C;
    pState->m14 = lbl_804C204C;
    pState->m1C = 0;
    pState->m08 = 1;
    pState->m04 = 1;
    pState->m41 = -1;

    pState->m48 = pIn->m00;
    pState->m44 = pOut->m00;

    if (pOut->m00 != pIn->m00) {
        pState->m41 = 0;
    }

    pState->m50 = pIn->m04;
    pState->m4C = pOut->m04;

    if (pOut->m04 != pIn->m04) {
        pState->m41 = 1;
    }

    pState->m58 = arg4;

    pObj->mEntries[index].m14 |= 0x20;
    pObj->mEntries[index].mp04->m04lo |= 1;
}

} // extern "C"
