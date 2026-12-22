// Behaviour-equivalent tier: advances a boxing punch timer, clamps it to its
// maximum and resets the object's state; written from the disassembly,
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Extern Data
extern f32 lbl_804C57E8;
extern f32 lbl_804C57FC;
extern f32 lbl_804C5824;

// Object operated on by fn_80305A64
struct Unk80305A64 {
    s32 unk00;      // at 0x00
    u8 pad04[0x4];  // at 0x04
    f32 unk08;      // at 0x08
    f32 unk0C;      // at 0x0C
    f32 unk10;      // at 0x10
    f32 unk14;      // at 0x14
    u8 pad18[0xC];  // at 0x18
    f32 unk24;      // at 0x24
};

/**
 * @brief Advances the object's value
 */
extern "C" void fn_80305A64(Unk80305A64* pObj) {
    f32 v = pObj->unk08;
    f32 add = lbl_804C5824;
    f32 max = lbl_804C57FC;
    v += add;
    pObj->unk08 = v;
    if (v > max) {
        pObj->unk08 = max;
    }

    f32 one = lbl_804C57E8;
    pObj->unk14 = one;
    pObj->unk24 = one;
    pObj->unk00 = 0;
    pObj->unk10 = one;
    pObj->unk0C = pObj->unk08;
}
