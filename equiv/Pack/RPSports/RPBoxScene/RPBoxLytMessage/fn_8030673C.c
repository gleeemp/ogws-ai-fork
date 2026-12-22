// Behaviour-equivalent tier: the per-frame update of one box state. It clears the state's
// layout-dependent bits, refreshes the flags from the message entries, then advances the
// state's timer (restarting it when the state changed) and runs the state's handler from
// the table. The handler's result is folded into the state's two status bits.
#include <Pack/types_pack.h>

//! Box state; only the fields this body touches
struct Unk80305E5C {
    u8 pad00[0x4];     // at 0x0
    s32 m04;           // at 0x4
    s32 m08;           // at 0x8
    s32 m0C;           // at 0xC
    s32 m10;           // at 0x10
    f32 m14;           // at 0x14
    f32 m18;           // at 0x18
    s32 m1C;           // at 0x1C
    u8 pad20[0x4];     // at 0x20
    f32 m24;           // at 0x24
    u8 pad28[0x44 - 0x28]; // at 0x28
    u32 m44;           // at 0x44
};

typedef void (Unk80305E5C::*BoxStateFunc)(f32);

extern "C" BoxStateFunc lbl_80391888[10];
extern const f32 lbl_804C5848;
extern const f32 lbl_804C584C;

extern "C" void fn_803062C8(Unk80305E5C* pObj);

extern "C" void fn_8030673C(Unk80305E5C* pObj) {
    pObj->m44 &= ~0x18;
    fn_803062C8(pObj);
    pObj->m24 = lbl_804C584C;
    pObj->m18 = pObj->m14;

    if (pObj->m08 != -1) {
        if (pObj->m04 != pObj->m08) {
            pObj->m0C = pObj->m04;
            pObj->m04 = pObj->m08;
        }
        pObj->m08 = -1;
    }

    if (pObj->m04 != pObj->m0C) {
        pObj->m10 = pObj->m0C;
        pObj->m18 = lbl_804C5848;
        pObj->m14 = lbl_804C5848;
        pObj->m1C = 0;
    } else {
        pObj->m14 = pObj->m14 + lbl_804C584C;
    }

    pObj->m0C = pObj->m04;
    (pObj->*lbl_80391888[pObj->m04])(pObj->m14);

    if (pObj->m44 & 0x20) {
        pObj->m44 |= 0x40;
    } else {
        pObj->m44 &= ~0x40;
    }

    if (pObj->m44 & 1) {
        pObj->m44 |= 2;
    } else {
        pObj->m44 &= ~2;
    }

    pObj->m44 &= ~0x2A5;
    if (pObj->m04 == 9 || pObj->m04 == 5) {
        pObj->m44 |= 0x100;
    } else {
        pObj->m44 &= ~0x100;
    }
}
