#include <Pack/RPSports/RPBowScene/RPBow_Entry.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk80354C78 {
    // total size: 0x20
    u8 pad_00[0xC];         // offset 0x0, size 0xC
    RPSysLayout* pLayout;   // offset 0xC, size 0x4
    f32 field_0x10;         // offset 0x10, size 0x4
    f32 field_0x14;         // offset 0x14, size 0x4
    f32 field_0x18;         // offset 0x18, size 0x4
    f32 field_0x1C;         // offset 0x1C, size 0x4
};

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80354CA4(Unk80354C78* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the layout pointer slot is unused
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_80354C94(Unk80354C78* pObj) {
    return *(u32*)&pObj->field_0x14 == 0;
}

/**
 * @brief Initializes the limits of the first block
 */
UnkB118::UnkB118() {
    blk0.field_0x10 = 1.1920929e-7f;
    blk0.field_0x14 = 1.1920929e-7f;
    blk0.field_0x18 = 0.0f;
    blk0.field_0x1C = 0.0f;
}
