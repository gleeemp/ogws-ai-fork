// Behaviour-equivalent tier: reset of the batting object's swing state and of the sub-object's
// blend fields, written from the disassembly; certified by equiv_test, not by bytes.
#include <types.h>

/**
 * @brief Sub-object referenced by this unit at offset 0x24c
 */
struct UnkBattingSubEq {
    u8 pad_00[0x3D8];     // at 0x0
    f32 field_0x3D8;      // at 0x3d8
    u8 pad_3DC[0xC];      // at 0x3dc
    f32 field_0x3E8;      // at 0x3e8
};

/**
 * @brief Object operated on by this unit
 */
struct UnkBattingEq {
    u8 pad_00[0x24C];             // at 0x0
    UnkBattingSubEq* pSub;        // at 0x24c
    u32 field_0x250;              // at 0x250
    f32 field_0x254;              // at 0x254
};

extern const f32 lbl_804C3DAC;
extern const f32 lbl_804BE688;

/**
 * @brief Resets the swing state, and the sub-object's two blend fields
 *
 * @param pObj Object
 */
extern "C" void fn_80285FB4(UnkBattingEq* pObj) {
    pObj->field_0x250 = 0;
    pObj->field_0x254 = lbl_804C3DAC;
    UnkBattingSubEq* pSub = pObj->pSub;
    pSub->field_0x3E8 = lbl_804C3DAC;
    pSub->field_0x3D8 = lbl_804BE688;
}
