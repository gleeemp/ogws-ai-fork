// Behaviour-equivalent tier: records a key in the three-slot table of the
// object, drives the object's hook for the slot, then flags the slot's state.
#include <types.h>

extern "C" {

extern u16 lbl_804C2040[2];

struct UnkSub;

struct UnkSubVtbl {
    u8 pad_00[0x18];
    void (*mpFn18)(struct UnkSub* pSub, u8 idx, s32 arg);
};

struct UnkSub {
    u8 pad_00[4];
    u16 m04lo;
    u16 m04hi;
    u8 pad_08[0x20];
    struct UnkSubVtbl* mpVtbl;
};

struct UnkEntry {
    u8 m00;
    u8 m01;
    u8 pad_02[2];
    struct UnkSub* mp04;
    u8 pad_08;
    u8 m09;
    u8 pad_0A[0x0A];
    u16 m14;
    u8 pad_16[2];
};

struct UnkObj {
    struct UnkEntry mEntries[3];
    u8 pad_48[4];
    struct UnkSub* mp4C;
};

void fn_801F5634(struct UnkObj* pObj, u32 key, s32 value) {
    u8 index;
    struct UnkSub* pSub;

    if (key == pObj->mEntries[0].m09) {
        index = 0;
    } else if (key == pObj->mEntries[1].m09) {
        index = 1;
    } else if (key == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = (u8)key;
        pObj->mEntries[0].m01 = (u8)((pObj->mEntries[0].m01 + 1) % 3);
    }

    pSub = pObj->mp4C;
    pSub->mpVtbl->mpFn18(pSub, index, lbl_804C2040[value]);

    pObj->mEntries[index].m14 |= 1;
    pObj->mEntries[index].mp04->m04lo |= 1;
}

} // extern "C"
