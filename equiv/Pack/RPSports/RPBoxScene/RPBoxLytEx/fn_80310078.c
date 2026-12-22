// Behaviour-equivalent tier: advances the two hands' animation frames of one
// layout extension, refreshing each hand's status flags, clamping the frame
// span and copying the animation scale into the owner's message blocks;
// written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>

// Functions used by fn_80310078
extern "C" int fn_802D98BC(void* pObj, int id);
extern "C" void fn_802FF6D8(void* pObj, u16 frame);

// Extern Data
extern f32 lbl_804C59B4;
extern s16 lbl_804C5610;
extern s16 lbl_804C5612;
extern s16 lbl_804C5614;

//! One hand's status, read for its animation flags
struct Unk80310078Status {
    u8 pad00[0x680]; // at 0x00
    u32 unk680;      // at 0x680 (animation flags)
};

//! State the layout extension's owner keeps at 0x10
struct Unk80310078State {
    u8 pad00[0xE8];              // at 0x00
    Unk80310078Status* status[2]; // at 0xE8 (one per hand)
};

//! Owner of the layout extension, as this function reads it
struct Unk80310078Owner {
    f32 unk00;                 // at 0x00 (frame span handed to the animation)
    u16 unk04;                 // at 0x04 (frames of the first hand)
    u16 unk06;                 // at 0x06 (frames of the second hand)
    u8 pad08[0x8];             // at 0x08
    Unk80310078State* mpState; // at 0x10
};

//! One hand's entry of the animation block's array at 0x20
struct Unk80310078Entry {
    u8 pad00[0x20]; // at 0x00
    f32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    u8 pad28[0x3C]; // at 0x28
    u16 unk64;      // at 0x64 (flags)
    u8 pad66[0x2];  // at 0x66
};

//! Animation block the layout extension keeps at 0xC
struct Unk80310078Block {
    s32 unk00;                   // at 0x00
    s32 unk04;                   // at 0x04
    s32 unk08;                   // at 0x08
    s32 unk0C;                   // at 0x0C
    f32 unk10;                   // at 0x10
    f32 unk14;                   // at 0x14
    s32 unk18;                   // at 0x18
    void* mpVtbl;                // at 0x1C
    Unk80310078Entry entries[2]; // at 0x20
    u8 padF0[0x2];               // at 0xF0
    u16 unkF2;                   // at 0xF2
    u8 padF4[0x4];               // at 0xF4
    void* mpVtbl2;               // at 0xF8
};

//! Object of fn_80310078: the layout extension of one hand
struct Unk80310078 {
    Unk80310078Owner* unk00; // at 0x00
    Unk80311040Block* unk04;  // at 0x04 (the owner's two message blocks)
    u8 pad08[0x4];           // at 0x08
    Unk80310078Block* unk0C; // at 0x0C
};

//! Whether one hand's entry is shown: not hidden, and enabled
static inline bool IsShown(Unk80310078Entry* pEntry) {
    return !(pEntry->unk64 & 2) && (pEntry->unk64 & 8);
}

/**
 * @brief Updates the frame counters and the animation entries of the layout
 *
 * For each hand, a status flag either advances its frame counter and marks
 * the entry, or advances the shared counter and raises the block's flag. The
 * span between the counters becomes the animation frame (clamped at zero),
 * and each hand's animation scale is copied into its message block.
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310078(Unk80310078* pObj) {
    for (int i = 0; i < 2; i++) {
        u32 flags = pObj->unk00->mpState->status[i]->unk680;
        if (flags & 0x01000000) {
            if (IsShown(&pObj->unk0C->entries[i])) {
                if (pObj->unk0C->unk00 != 0 && pObj->unk0C->unk04 != 0) {
                    pObj->unk00->unk04 += lbl_804C5610;
                }
            }
            pObj->unk0C->entries[i].unk64 |= 0x12;
        } else if (flags & 0x02000000) {
            if (pObj->unk0C->unk00 != 0 && pObj->unk0C->unk04 != 0) {
                pObj->unk00->unk06 += lbl_804C5614;
            }
            pObj->unk0C->unkF2 |= 1;
        }
    }

    if (fn_802D98BC(pObj->unk00->mpState, 0xD) != 0) {
        if (pObj->unk0C->unk00 != 0 && pObj->unk0C->unk04 != 0) {
            pObj->unk00->unk06 += lbl_804C5612;
        }
        pObj->unk0C->unkF2 |= 1;
    }

    pObj->unk00->unk00 = (f32)(pObj->unk00->unk04 - pObj->unk00->unk06);
    if (pObj->unk00->unk00 < lbl_804C59B4) {
        pObj->unk00->unk00 = lbl_804C59B4;
    }
    fn_802FF6D8(pObj->unk0C, (u16)pObj->unk00->unk00);

    for (int i = 0; i < 2; i++) {
        Unk80310078Entry* pEntry = &pObj->unk0C->entries[i];
        Unk80311040Block* pMsg = &pObj->unk04[i];
        pMsg->unk0 = pEntry->unk20;
        pMsg->unk4 = pEntry->unk24;
        pMsg->unk8 = pEntry->unk24;
        if (IsShown(&pObj->unk0C->entries[i])) {
            pObj->unk04[i].unkC |= 0x10;
        }
    }
}
