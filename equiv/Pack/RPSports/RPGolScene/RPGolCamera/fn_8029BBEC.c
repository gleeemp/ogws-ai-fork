// Behaviour-equivalent tier: steps the camera tilt angle towards its target.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

extern "C" {
// Data defined in this unit
extern f32 lbl_804BF898;
extern f32 lbl_804BF89C;
extern f32 lbl_804BF8A0;
extern f32 lbl_804BF8A4;
extern f32 lbl_804BF8A8;
extern f32 lbl_804BF8AC;
extern f32 lbl_804C4114;
extern f32 lbl_804C4118;
extern f32 lbl_804C411C;
extern f32 lbl_804C4120;
extern f32 lbl_804C4128;
extern f32 lbl_804C412C;
extern f32 lbl_804C4130;
}

extern "C" void fn_8029BBEC() {
    if (lbl_804C4114 == lbl_804BF898) {
        return;
    }

    if (lbl_804BF8A8 >= lbl_804BF8AC) {
        lbl_804BF8A4 = lbl_804BF8A4 +
                       (lbl_804C412C + lbl_804BF898 - lbl_804BF8A4) *
                           lbl_804C4130;
        return;
    }

    if (lbl_804BF8A8 < lbl_804C4118) {
        f32 next = lbl_804BF8A8 + lbl_804BF89C;
        lbl_804BF8A8 = next > lbl_804C4118 ? lbl_804C4118 : next;
    } else {
        f32 next = lbl_804BF8A8 + lbl_804BF8A0;
        lbl_804BF8A8 = next > lbl_804C411C ? lbl_804C411C : next;
    }

    f32 cos = nw4r::math::CosFIdx(lbl_804BF8A8 * lbl_804C4120);
    lbl_804BF8A4 = lbl_804BF898 * -(1.0f - cos) * lbl_804C4128;
}
