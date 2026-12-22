// Behaviour-equivalent tier: resets a boxing punch object to its initial state;
// written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Extern Data
extern f32 lbl_804C57D8;

// Object reset by fn_803055D8 (the unit's own view)
struct Unk803055D8 {
    s32 unk00;            // at 0x00
    s32 unk04;            // at 0x04
    s32 unk08;            // at 0x08
    s32 unk0C;            // at 0x0C
    f32 unk10;            // at 0x10
    f32 unk14;            // at 0x14
    s32 unk18;            // at 0x18
    u8 pad1C[0x30];       // at 0x1C
    u8 unk4C;             // at 0x4C
};

/**
 * @brief Resets the object
 */
extern "C" void fn_803055D8(Unk803055D8* pObj) {
    f32 v = lbl_804C57D8;

    pObj->unk18 = 0;
    pObj->unk0C = -1;
    pObj->unk08 = -1;
    pObj->unk14 = v;
    pObj->unk10 = v;
    pObj->unk04 = 0;
    pObj->unk00 = 0;
    pObj->unk4C = 0;
}
