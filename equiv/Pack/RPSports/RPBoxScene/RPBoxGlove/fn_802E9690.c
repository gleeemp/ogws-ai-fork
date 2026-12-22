// Behaviour-equivalent tier: static initializer that builds and registers three
// box-glove param targets in the unit's BSS.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_802DE5E4();

extern f32 lbl_804C50D0;
extern f32 lbl_804C50DC;
extern u8 lbl_803C90AC[];
extern u8 lbl_804A97E0[];

//! First 0x18 bytes of each static target below (the vptr follows it)
struct UnkTargetBase {
    f32 unk00; // at 0x00
    f32 unk04; // at 0x04
    f32 unk08; // at 0x08
    f32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
};

/**
 * @brief Constructs and registers the three static targets of this unit
 */
extern "C" void fn_802E9690() {
    u8* pNode = lbl_804A97E0;
    UnkTargetBase* p = (UnkTargetBase*)(pNode + 0xC);

    p->unk00 = lbl_804C50D0;
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk04 = lbl_804C50D0;
    p->unk08 = lbl_804C50D0;
    p->unk0C = lbl_804C50DC;
    p->unk10 = lbl_804C50DC;
    p->unk14 = lbl_804C50D0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode);

    p = (UnkTargetBase*)(pNode + 0x34);
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk00 = lbl_804C50D0;
    p->unk04 = lbl_804C50D0;
    p->unk08 = lbl_804C50DC;
    p->unk0C = lbl_804C50DC;
    p->unk10 = lbl_804C50DC;
    p->unk14 = lbl_804C50D0;
    __register_global_object(p, (void*)fn_802DE5E4, pNode + 0x28);

    p = (UnkTargetBase*)(pNode + 0x5C);
    *(u32*)((u8*)p + 0x18) = (u32)lbl_803C90AC;
    p->unk00 = lbl_804C50D0;
    p->unk04 = lbl_804C50D0;
    p->unk08 = lbl_804C50D0;
    p->unk0C = lbl_804C50DC;
    p->unk10 = lbl_804C50DC;
    p->unk14 = lbl_804C50DC;
    __register_global_object(p, (void*)fn_802DE5E4, pNode + 0x50);
}
