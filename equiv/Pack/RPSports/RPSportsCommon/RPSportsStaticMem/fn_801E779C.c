// Behaviour-equivalent tier: steps the object's state machine, and while it is
// active copies the object's position into the pane's translation and recalculates
// the layout.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <nw4r/lyt/lyt_pane.h>

/**
 * @brief State machine data: only the active flag this function reads
 */
struct Unk801E7B78 {
    u32 field_0x0; // at 0x0
};

/**
 * @brief Object operated on by this function: layout owner
 */
struct Unk801E7A58 {
    char unk00[0x8];              // at 0x0
    Unk801E7B78* pState;          // at 0x8
    f32 field_0xC;                // at 0xC
    f32 field_0x10;               // at 0x10
    char unk14[0x18 - 0x14];      // at 0x14
    RPSysLayout* pLayout;         // at 0x18
    char unk1C[0x2C - 0x1C];      // at 0x1C
    nw4r::lyt::Pane* pPane;       // at 0x2C
};

// Functions defined in this unit
extern "C" void fn_801E7CD4(Unk801E7B78* pState);

/**
 * @brief Updates the state machine and the pane translation
 *
 * @param pObj Object
 */
extern "C" void fn_801E779C(Unk801E7A58* pObj) {
    fn_801E7CD4(pObj->pState);

    if (pObj->pState->field_0x0 != 0) {
        pObj->pPane->SetTranslate(
            nw4r::math::VEC3(pObj->field_0xC, pObj->field_0x10, 0.0f));
        pObj->pLayout->calc();
    }
}
