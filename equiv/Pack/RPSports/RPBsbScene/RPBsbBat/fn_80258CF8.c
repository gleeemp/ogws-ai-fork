// Behaviour-equivalent tier: eases the bat's swing amount toward one of two
// limits, picked by the flag at 0x124, with a damped step scaled by the
// current swing value.
#include <Pack/types_pack.h>

extern "C" f32 lbl_804BDF04;
extern "C" f32 lbl_804C3408;
extern "C" f32 lbl_804C3410;
extern "C" f32 lbl_804C3414;
extern "C" f32 lbl_804C3418;

struct UnkBat {
    u8 pad_00[0x124];  // at 0x0
    u8 mFlag124;       // at 0x124
    f32 mSwing128;     // at 0x128
};

/**
 * @brief Eases the swing amount toward its target
 *
 * @param pObj Object
 * @param t Step factor
 */
extern "C" void fn_80258CF8(UnkBat* pObj, f32 t) {
    f32 cur = pObj->mSwing128;

    if (pObj->mFlag124 != 0) {
        f32 target = lbl_804C3408;
        f32 next = t * ((target - cur) * lbl_804BDF04) + cur;
        pObj->mSwing128 = next;
        if (!(next > lbl_804C3410)) {
            return;
        }
        pObj->mSwing128 = target;
        return;
    }

    f32 next = t * (-cur * lbl_804BDF04) + cur;
    pObj->mSwing128 = next;
    if (!(next < lbl_804C3414)) {
        return;
    }
    pObj->mSwing128 = lbl_804C3418;
}
