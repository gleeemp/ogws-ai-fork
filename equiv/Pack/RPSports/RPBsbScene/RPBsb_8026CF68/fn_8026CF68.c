#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>

// Extern Functions
extern "C" f32 fn_801BEB1C(f32 max);

// Extern Data
extern f32 lbl_804C3734;
extern f32 lbl_804C3744;
extern f32 lbl_804C3790;
extern f32 lbl_804C37A0;

struct BlendState {
    f32 mWeight;  // at 0x0
    s32 mPhase;   // at 0x4
    s32 mNext;    // at 0x8
    u8 mUnk0C;    // at 0xC
    u8 mFlag;     // at 0xD
};

/**
 * @brief Updates a state machine against a blend weight
 *
 * @param pObj Object
 * @param pState State
 * @return One when the state was updated
 */
extern "C" s32 fn_8026CF68(Unk803C5F58* pObj, BlendState* pState) {
    f32 value = fn_801BEB1C(lbl_804C3734);

    if (pState->mPhase == 1) {
        if (value <= lbl_804C37A0) {
            f32 scaled = pState->mWeight * lbl_804C3790;

            pState->mPhase = 0;
            pState->mNext = 1;
            pState->mWeight = scaled;
            pObj->mUnk3D = 1;
            return 1;
        }
        return 0;
    }

    f32 limit = (pObj->mpUnk04->mUnk14 == 0) ? lbl_804C3744 : lbl_804C37A0;

    if (value > limit) {
        return 0;
    }

    if (pState->mFlag != 0) {
        if (pState->mPhase == 2 && pState->mNext == 2) {
            pState->mNext = 1;
        }
        if (pState->mPhase == 3 && pState->mNext == 0) {
            pState->mNext = 1;
        }
    } else {
        if (pState->mPhase == 2 && pState->mNext == 0) {
            pState->mNext = 1;
        }
        if (pState->mPhase == 3 && pState->mNext == 2) {
            pState->mNext = 1;
        }
    }

    return 1;
}
