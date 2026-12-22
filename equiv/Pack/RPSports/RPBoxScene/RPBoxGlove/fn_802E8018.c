// Behaviour-equivalent tier: while the game is paused, the glove's pose block is refreshed
// from the block at 0xCC and the hand's transform is zeroed, then the flag word gets bit 3.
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

extern "C" void fn_802E8018(Unk802E7F04Obj* pObj) {
    PauseScene* pScene = (PauseScene*)lbl_804BF958;
    PoseBlock* pSrc = (PoseBlock*)((u8*)pObj + 0xCC);
    PoseBlock* pDst = (PoseBlock*)&pObj->mUnk188;
    f32 zero;

    if ((s32)pScene->mpUnkAC->mUnk8 != 0) {
        return;
    }

    zero = lbl_804C5078;

    pDst->unk00 = pSrc->unk00;
    pDst->unk04 = pSrc->unk04;
    pDst->unk08 = pSrc->unk08;
    pDst->unk0C = pSrc->unk0C;
    pDst->unk10 = pSrc->unk10;
    pDst->unk14 = pSrc->unk14;
    pDst->unk18 = pSrc->unk18;
    pObj->mUnk1B4 = zero;
    pObj->mUnk1B8 = zero;
    pObj->mUnk1BC = zero;
    pObj->mFlags |= 8;
}
