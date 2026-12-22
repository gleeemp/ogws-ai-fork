// Behaviour-equivalent tier: resets the tennis scene state object. It clears the per-player counters and the
// look-up block, sets the pending index to -1, copies the scene's default vector into the position slot and
// stores the timeout constant 0x708.
#include <types.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>

// Extern Data
extern "C" UnkVec3 lbl_804A4770;

extern "C" void fn_802280C4(Unk80227C3C* pObj) {
    pObj->field_0x38 = 0;
    pObj->field_0x3C = 0;
    pObj->field_0x40 = 0;
    pObj->field_0x44 = 0;
    pObj->field_0x48 = 0;
    pObj->field_0x4C = 0;
    pObj->field_0x50 = 0;
    pObj->field_0x54 = 0;
    pObj->field_0x58 = 0;
    pObj->field_0x5C = 0;
    pObj->field_0x60 = 0;
    pObj->field_0x64 = 0;
    pObj->field_0x6C = 0;
    pObj->field_0x68 = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x74 = 0;
    pObj->field_0x78 = 0;
    pObj->field_0x7C = 0;
    pObj->field_0x80 = 0;
    pObj->field_0x84 = -1;
    pObj->field_0x88 = 0;
    pObj->field_0xC = 0;

    pObj->field_0x90 = 0;
    pObj->field_0x94 = 0;
    pObj->field_0x98 = 0;
    pObj->field_0x9C = 0;

    pObj->field_0xA0 = lbl_804A4770;

    pObj->field_0xAC = 0;
    pObj->field_0xB0 = 0x708;
}
