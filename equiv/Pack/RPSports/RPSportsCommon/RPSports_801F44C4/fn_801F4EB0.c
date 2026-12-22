// Behaviour-equivalent tier: binds a controller to one of the object's three
// entries (reusing the entry already bound to it, or recycling the oldest one),
// then fills the state object of one slot from the table and flags the entry.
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
    u8 pad_26[2];
    void* mpVtbl28;
    u32 m2C;
    f32 m30;
    f32 m34;
    u8 pad_38[0x10];
    u32* mp48; // table of 32-bit words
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
    u8 pad_48[0x58];
    struct UnkSub* mpA0[2];
};

void fn_801F4EB0(struct UnkObj* pObj, u8 padId, s32 slot, s32 tableIndex,
                 f32 field30, f32 field34) {
    u32 index;
    struct UnkSub* pState;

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

    pState = pObj->mpA0[slot];

    pState->m2C = pState->mp48[(u16)tableIndex];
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

    pObj->mEntries[index].m14 |= 0x10;
    // The slot is stored in the two bytes that follow the entry.
    *(s16*)((u8*)&pObj->mEntries[index] + 0x18) = (s16)slot;
    pObj->mEntries[index].mp04->m04lo |= 1;
}

} // extern "C"
