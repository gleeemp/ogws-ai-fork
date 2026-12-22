// Behaviour-equivalent tier: arms a layout object once and unbinds its animation
// objects; written from the disassembly, certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

// Extern Data
extern f32 lbl_804C5924;

// Object operated on by this function (layout of the unit's own struct)
struct Unk8030AA6C {
    char unk00[0x4];         // at 0x00
    RPSysLayout* unk04;      // at 0x04
    RPSysLytAnmObj** unk08;  // at 0x08
    char unk0C[0x20 - 0x0C]; // at 0x0C
    s32 unk20;               // at 0x20
    u8 unk24;                // at 0x24
    u8 unk25;                // at 0x25
    char unk26[0x28 - 0x26]; // at 0x26
    f32 unk28;               // at 0x28
};

/**
 * @brief Starts the layout object's first state and unbinds its animation objects
 *
 * @param pObj Object
 */
extern "C" void fn_8030AA6C(Unk8030AA6C* pObj) {
    if (pObj->unk25 != 0) {
        return;
    }

    pObj->unk20 = 1;
    pObj->unk28 = lbl_804C5924;

    for (u8 i = 0; i < 8; i++) {
        pObj->unk04->unbindAnmObj(pObj->unk08[i]);
    }
}
