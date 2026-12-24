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
extern "C" s32 lbl_804BF9F0;
extern "C" s32 lbl_804BF9F4;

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

/**
 * @brief Updates the idle state of a background NPC
 *
 * @param pState Idle state to update
 * @return Updated idle state
 */
// TODO(fork): 95.80% registers: the body, its order and every operand match; what is left is the
// compiler's allocation. Retail keeps the seed the previous RPUtlRandom call stored in a
// callee-saved register across the __cvt_fp2unsigned call and multiplies from it, so our two
// reloads of sRandom (case 0's first if, case 2's second if) are the only two instructions we
// have that retail does not, and every register in those blocks follows from them. The other
// half is the f2/f3 choice for the u32-to-float conversion scratch, which retail hands the lower
// register to the converted value and the higher one to the 2^32 constant.
// Ruled out: a sweep of 310 compiler version and flag configurations finds nothing above
// this body, and 18 spellings here (a named random value, a const params reference, int/BOOL flag)
// plus an inline roll helper give identical or worse bytes. The sibling
// RPBowBackgroundNpcManager::UpdateMovement is the only other code in the binary that keeps the
// seed this way, so the next attempt needs a new idea about the forwarding, not another spelling.
// Ruled out (measured twice): the forwarding lives in the generator's own inline
// body. A two-statement RPUtlRandom::calcRand() plus a getRandF32() that returns the quotient
// directly keeps the seed in r24 and takes this body to 99.80% (16 differing instructions, all of
// them the RANDF_MAX + 1 against RANDF_SHIFT register pair). The same edit drops seven matched
// users of the generator: fn_802FB494 100 -> 94.04, fn_8030C6E8 -> 99.43, fn_8020B904 -> 99.62,
// fn_8029DCF4 -> 99.68, fn_8029DEA8 -> 99.71, fn_802FB958 -> 99.76, unk0C__11Unk80304A5CFv ->
// 99.86. Those seven prove the current header body is retail's, so it stays and this body stays
// with it. Nothing left in this file decides the two reloads: under that header form every
// instruction and operand matches. Four more spellings of the call sites (BOOL flag, declaration
// order, the rotation product's operand order, a named random result) move nothing at all.
NpcIdleStateSub* fn_8034C95C(NpcIdleState* pState) {
    BowParams& rParams = lbl_804BD2A0;
    s32 flag = 0;

    if (pState->sub.unk_0x8 != lbl_804BF9F4) {
        flag = lbl_804BF9F0;
        pState->sub.unk_0x8 = lbl_804BF9F4;
    }

    if (pState->sub.frameCounter < 0) {
        pState->sub.frameCounter = 0;
    }

    switch (pState->sub.idleState) {
    case 0:
        // Randomizes the target rotation and the rotation speed
        if (RPUtlRandom::getU32(rParams.field_0x00) == 0) {
            pState->sub.targetRotation =
                rParams.field_0x04 * RPUtlRandom::getF32() + 180.0f -
                0.5f * rParams.field_0x04;
        }
        pState->sub.rotationSpeed = rParams.field_0x08;
        if (RPUtlRandom::getU32(rParams.field_0x0C) == 0) {
            pState->sub.idleState = 1;
            pState->sub.frameCounter = -1;
        }
        if (RPUtlRandom::getU32(rParams.field_0x10) == 0 ||
            pState->sub.field_0x2C != 0) {
            pState->sub.field_0x2C = 0;
            pState->sub.idleState = 2;
            pState->sub.frameCounter = -1;
        }
        if (flag == 1) {
            pState->sub.idleState = 3;
            pState->sub.frameCounter = -1;
        }
        break;
    case 1:
        if (pState->sub.frameCounter == 0) {
            pState->sub.bouncesRemaining =
                rParams.field_0x14 +
                RPUtlRandom::getU32(rParams.field_0x18);
            pState->sub.bounceVelocity = rParams.field_0x20;
        }
        pState->sub.bounceVelocity += rParams.field_0x1C;
        pState->sub.pos.y += pState->sub.bounceVelocity;
        if (pState->sub.pos.y < 0.0f) {
            pState->sub.pos.y = 0.0f;
            if (--pState->sub.bouncesRemaining <= 0) {
                pState->sub.idleState = 0;
                pState->sub.frameCounter = -1;
            }
            pState->sub.bounceVelocity = rParams.field_0x20;
        }
        break;
    case 2:
        if (pState->sub.frameCounter == 0) {
            pState->sub.unk_countdown_0x28 =
                RPUtlRandom::getU32(rParams.field_0x30);
        }
        if (RPUtlRandom::getU32(rParams.field_0x24) == 0) {
            pState->sub.targetRotation =
                rParams.field_0x28 * RPUtlRandom::getF32() + 180.0f -
                0.5f * rParams.field_0x28;
        }
        pState->sub.rotationSpeed = rParams.field_0x2C;
        if (--pState->sub.unk_countdown_0x28 < 0) {
            pState->sub.idleState = 0;
            pState->sub.frameCounter = -1;
        }
        if (flag == 1) {
            pState->sub.idleState = 3;
            pState->sub.frameCounter = -1;
        }
        break;
    case 3:
        if (pState->sub.frameCounter == 0) {
            pState->sub.field_0x30 =
                rParams.field_0x38 * RPUtlRandom::getF32() * 0.2f +
                rParams.field_0x38;
            pState->sub.field_0x34 = 0.0f;
            if (RPUtlRandom::getU32(2) == 0) {
                pState->sub.field_0x38 = true;
            } else {
                pState->sub.field_0x38 = false;
            }
        }
        pState->sub.field_0x34 += rParams.field_0x3C;
        if (pState->sub.field_0x34 > 1.0f) {
            pState->sub.field_0x34 = 1.0f;
        }
        pState->sub.targetRotation =
            2.0f * (360.0f *
                    (f32)sin(0.5f * (3.14159f * pState->sub.field_0x34))) +
            180.0f;
        if (pState->sub.field_0x34 > 0.99f) {
            pState->sub.targetRotation = 180.0f;
        }
        if (pState->sub.field_0x38 != 0) {
            pState->sub.targetRotation = 360.0f - pState->sub.targetRotation;
        }
        pState->sub.rotationSpeed = rParams.field_0x40;
        pState->sub.field_0x30 += rParams.field_0x34;
        pState->sub.pos.y += pState->sub.field_0x30;
        if (pState->sub.pos.y < 0.0f) {
            pState->sub.pos.y = 0.0f;
            pState->sub.idleState = 0;
            pState->sub.frameCounter = -1;
        }
        break;
    }

    pState->sub.frameCounter++;
    return &pState->sub;
}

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
