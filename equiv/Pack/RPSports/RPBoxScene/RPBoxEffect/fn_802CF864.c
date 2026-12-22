// Behaviour-equivalent tier, UNTESTED: the box effect object's constructor. It gives the object the 0x2C-byte
// vtable word at 0xEC, fills two drawing descriptors (0x0: a 5, then white colour, the small-data zero in the
// two floats at +0x8/+0xC, no state at +0x10, a draw object at +0x14; 0x18: the same set except the 5) and
// lets the renderer helper fn_803075A4 build the rest. Only the header the stores touch is modelled.
//
// The body reproduces retail's 38 instructions with the unit's own compiler (GC/3.0a5.2) and flags: every
// store and its order, the loads of the vtable, the draw object and the .sdata2 zero, and the trailing call.
// The harness cannot certify it: retail names the .sdata2 zero `lbl_804C4D78` (a located constant), the
// candidate's own (non-literal) constant compiles to an anonymous `@N` pool literal, and the harness keys
// such a literal by name and content only - it never places it at its address - so the two zeros land in two
// slots and the first `stfs` that reads it stores to two different addresses. A literal in the source avoids
// that misplacement but moves the load past the 0x18 store, so no clean body both compiles to retail's
// ordering and shares the constant's identity with retail. No row was added.
#include <Pack/types_pack.h>

extern "C" {
void fn_803075A4(void* pObj);
}

extern "C" {
u32 lbl_803C8AF4[];   // the object's vtable, written by the library at startup
u8 lbl_803C1900[];    // the draw object both descriptors point at

// Read-only small data (r2): the zero both descriptors start from
const f32 lbl_804C4D78 = 0.0f;
}

//! @brief One drawing descriptor: colour, two floats, state and the draw object it owns
struct Unk802CF864_Draw {
    u8 r;          // at 0x4
    u8 g;          // at 0x5
    u8 b;          // at 0x6
    u8 a;          // at 0x7
    f32 x;         // at 0x8
    f32 y;         // at 0xC
    s32 state;     // at 0x10
    void* pDraw;   // at 0x14
};

//! @brief The object: two descriptors at 0x0 and 0x18, and its vtable word at 0xEC
struct Unk802CF864 {
    u32 unk0;    // at 0x0
    void* pVtbl; // at 0xEC
};

extern "C" Unk802CF864* fn_802CF864(Unk802CF864* pObj) {
    Unk802CF864_Draw* pDraw0 = (Unk802CF864_Draw*)((u8*)pObj + 0x0);
    Unk802CF864_Draw* pDraw1 = (Unk802CF864_Draw*)((u8*)pObj + 0x18);

    pObj->pVtbl = lbl_803C8AF4;
    pObj->unk0 = 5;

    pDraw0->pDraw = lbl_803C1900;
    pDraw0->a = 0xFF;
    pDraw0->b = 0xFF;
    pDraw0->g = 0xFF;
    pDraw0->r = 0xFF;
    pDraw0->y = lbl_804C4D78;
    pDraw0->x = lbl_804C4D78;
    pDraw0->state = 0;

    pDraw1->pDraw = lbl_803C1900;
    pDraw1->a = 0xFF;
    pDraw1->b = 0xFF;
    pDraw1->g = 0xFF;
    pDraw1->r = 0xFF;
    pDraw1->y = lbl_804C4D78;
    pDraw1->x = lbl_804C4D78;
    pDraw1->state = 0;

    fn_803075A4(pObj);
    return pObj;
}
