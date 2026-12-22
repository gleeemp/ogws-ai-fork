#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <string.h>

/**
 * @brief Bowling parameter block
 */
struct BowParams {
    s32 field_0x00;  // at 0x0
    f32 field_0x04;  // at 0x4
    f32 field_0x08;  // at 0x8
    s32 field_0x0C;  // at 0xC
    s32 field_0x10;  // at 0x10
    s32 field_0x14;  // at 0x14
    s32 field_0x18;  // at 0x18
    f32 field_0x1C;  // at 0x1C
    f32 field_0x20;  // at 0x20
    s32 field_0x24;  // at 0x24
    f32 field_0x28;  // at 0x28
    f32 field_0x2C;  // at 0x2C
    s32 field_0x30;  // at 0x30
    f32 field_0x34;  // at 0x34
    f32 field_0x38;  // at 0x38
    f32 field_0x3C;  // at 0x3C
    f32 field_0x40;  // at 0x40
};

extern "C" BowParams lbl_804BD2A0;

/**
 * @brief Initializes the bowling parameter block
 */
extern "C" void fn_8034D094() {
    lbl_804BD2A0.field_0x00 = 0x78;
    lbl_804BD2A0.field_0x04 = 100.0f;
    lbl_804BD2A0.field_0x08 = 0.01f;
    lbl_804BD2A0.field_0x0C = 0x514;
    lbl_804BD2A0.field_0x10 = 0x1F4;
    lbl_804BD2A0.field_0x14 = 2;
    lbl_804BD2A0.field_0x18 = 5;
    lbl_804BD2A0.field_0x1C = -0.04f;
    lbl_804BD2A0.field_0x20 = 0.3f;
    lbl_804BD2A0.field_0x24 = 0x1E;
    lbl_804BD2A0.field_0x28 = 100.0f;
    lbl_804BD2A0.field_0x2C = 0.1f;
    lbl_804BD2A0.field_0x30 = 0x12C;
    lbl_804BD2A0.field_0x34 = -0.06f;
    lbl_804BD2A0.field_0x38 = 0.8f;
    lbl_804BD2A0.field_0x3C = 0.04f;
    lbl_804BD2A0.field_0x40 = 1.0f;
}

namespace Bowling {

/**
 * @brief Unused
 */
extern "C" void fn_8034D124() {}

} // namespace Bowling

namespace Bowling {

extern u32 lbl_804BF9F0;
extern u32 lbl_804BF9F4;
extern f32 lbl_804C67E0;
extern f32 lbl_804C67E4;
extern f32 lbl_804C67EC;
extern f32 lbl_804C67F0;
extern f32 lbl_804C67F8;

void fn_8034CFC4(NpcIdleState* pIdleState, int param_2, int param_3) {
    pIdleState->unk_0x04 = param_2;
    pIdleState->unk_0x08 = param_3;
    memset(&pIdleState->sub, 0, sizeof(NpcIdleStateSub));
    pIdleState->sub.targetRotation = 80.0f * RPUtlRandom::getF32() + 180.0f - 40.0f;
    pIdleState->sub.rotationSpeed = 0.01f;
    pIdleState->sub.idleState = 0;
    pIdleState->sub.frameCounter = -1;
    lbl_804BF9F0 = 0;
    lbl_804BF9F4 = 0;
}

} // namespace Bowling
