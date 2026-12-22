// Behaviour-equivalent tier: the scene's shape animation setup - it sets up the
// model shape animation buffer and starts three of its animation slots through
// the animation object's virtual table, with the look-up result of the layout.
#include <Pack/types_pack.h>

// Holder whose animation object is used by the function
struct Unk802837DCHolder {
    u8 pad_00[0x2C];  // at 0x0
    void* mpAnm;      // at 0x2C
};

// Object passed in, which holds the holder
struct Unk802837DCObj {
    u8 pad_00[0x4];                   // at 0x0
    Unk802837DCHolder* mpHolder;      // at 0x4
};

extern "C" u32 fn_801C1838(void* pObj0, void* pObj1, s32 value0, s32 value1,
                           s32 value2, s32 value3);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, s32 anm, u16 num);

extern const f32 lbl_804C3D28;

// Reads the virtual table slot at the given byte offset of the animation object
static void* GetAnmSlot(void* pAnm, u32 offset) {
    void* pVtbl = *(void**)((u8*)pAnm + 0x68);
    return *(void**)((u8*)pVtbl + offset);
}

extern "C" void fn_802837DC(void* pObj0, void* pObj1, s32 value) {
    u16 index = (u16)fn_801C1838(pObj0, pObj1, value, 0, 1, 0x7000);
    void* pAnm = ((Unk802837DCObj*)pObj0)->mpHolder->mpAnm;

    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnm, 5, 1);

    ((void (*)(void*, s32, s32, u16, s32, s32))GetAnmSlot(pAnm, 0x10))(
        pAnm, 5, 0, index, value, 0);
    ((void (*)(void*, s32, s32, f32))GetAnmSlot(pAnm, 0x40))(pAnm, 5, 0,
                                                            lbl_804C3D28);
    ((void (*)(void*, s32, s32, f32))GetAnmSlot(pAnm, 0x5C))(pAnm, 5, 0,
                                                            lbl_804C3D28);
}
