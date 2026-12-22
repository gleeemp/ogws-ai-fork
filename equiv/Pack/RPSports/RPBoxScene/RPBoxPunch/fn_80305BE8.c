// Behaviour-equivalent tier: applies one frame of acceleration to a boxing punch
// object, selecting the acceleration scale by index and clamping the speed;
// written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Extern Data
extern f32 lbl_804C5828;
extern f32 lbl_804C582C;
extern f32 lbl_804C5830;
extern f32 lbl_804C5834;
extern f32 lbl_804C5838;
extern f32 lbl_804C583C;
extern f32 lbl_804C5840;
extern f32 lbl_804C5844;

// Object operated on by fn_80305BE8
struct Unk80305BE8 {
    u8 pad00[0x4];  // at 0x00
    f32 unk04;      // at 0x04
    f32 unk08;      // at 0x08
    u8 pad0C[0x8];  // at 0x0C
    u16 unk14;      // at 0x14
};

/**
 * @brief Applies one frame of acceleration to the object
 */
extern "C" void fn_80305BE8(Unk80305BE8* pObj, f32 f1, u32 idx) {
    f32 f2;
    f32 f3;

    if (f1 > lbl_804C582C) {
        f3 = f1 * lbl_804C5830;
        if (f3 > lbl_804C5834) {
            f3 = lbl_804C5834;
        }
    } else {
        f3 = lbl_804C5834;
    }

    f2 = lbl_804C582C;
    switch (idx) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 6:
        f2 = lbl_804C5838;
        break;
    case 2:
        f2 = lbl_804C583C;
        break;
    case 5:
        if (pObj->unk08 <= lbl_804C5828) {
            pObj->unk14 |= 1;
            pObj->unk04 = -pObj->unk08;
        } else {
            f2 = lbl_804C5840;
        }
        break;
    case 7:
        f2 = lbl_804C5828;
        break;
    case 8:
        f2 = lbl_804C5844;
        break;
    }
    pObj->unk04 += f2 * f3;
}
