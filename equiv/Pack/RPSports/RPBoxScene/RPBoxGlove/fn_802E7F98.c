// Behaviour-equivalent tier: while the game is paused, the glove's pose block is refreshed
// from its saved copy and the hand's transform is zeroed, then the flag word gets bit 3.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

// Object the scene global's pointer at 0xAC points at (the pause state)
struct PauseState {
    s32 mUnk0;   // at 0x0
    char unk04[0x8 - 0x4]; // at 0x4
    f32 mUnk8;   // at 0x8
};

// Scene object the global lbl_804BF958 points at
struct PauseScene {
    char unk00[0xAC];       // at 0x0
    PauseState* mpUnkAC;    // at 0xAC
};

// Seven-word block with float fields at 0xC and 0x10
struct PoseBlock {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
};

extern void* lbl_804BF958;
extern f32 lbl_804C5078;

extern "C" void fn_802E7F98(Unk802E7F04Obj* pObj) {
    u8* p = (u8*)pObj;
    PoseBlock* pDst = (PoseBlock*)&pObj->mUnk188;
    u32 flags;
    f32 zero;

    if ((s32)((PauseScene*)lbl_804BF958)->mpUnkAC->mUnk8 != 0) {
        return;
    }

    flags = pObj->mFlags;
    zero = lbl_804C5078;

    pDst->unk00 = *(u32*)(p + 0xE8);
    pDst->unk04 = *(u32*)(p + 0xEC);
    pDst->unk08 = *(u32*)(p + 0xF0);
    pDst->unk0C = *(f32*)(p + 0xF4);
    pDst->unk10 = *(f32*)(p + 0xF8);
    pDst->unk14 = *(u32*)(p + 0xFC);
    pDst->unk18 = *(u32*)(p + 0x100);
    pObj->mUnk1B4 = zero;
    pObj->mUnk1B8 = zero;
    pObj->mUnk1BC = zero;
    pObj->mFlags = flags | 8;
}
