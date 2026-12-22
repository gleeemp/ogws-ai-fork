#include <types.h>

// Declarations of data defined in other units
extern "C" f32 lbl_804C44A8;
extern "C" f32 lbl_804C44AC;
extern "C" f32 lbl_804C4560;
extern "C" f32 lbl_804C4574;
extern "C" f32 lbl_804C4578;
extern "C" f32 lbl_804C457C;
extern "C" f32 lbl_804BE880;

/**
 * @brief Maps the distance between two values onto [0.2, 1] in two bands
 *
 * @param lo Lower end of the input range
 * @param hi Upper end of the input range, clamped to the capped span
 * @param unused Third argument, not read by the original
 */
extern "C" f32 fn_802AFB80(f32 lo, f32 hi, f32 unused) {
    (void)unused;
    f32 v = (hi > lbl_804C44AC ? lbl_804C44AC : hi) - lo;

    if (v <= lbl_804C4578) {
        return lbl_804C4578;
    }
    if (v < lbl_804C44A8) {
        if (lbl_804C4578 == lbl_804C44A8 - lbl_804C4578) {
            return lbl_804C4574;
        }
        return lbl_804C4574 +
            (lbl_804C457C * (v - lbl_804C4578)) / (lbl_804C44A8 - lbl_804C4578);
    }
    if (lbl_804C4578 == lbl_804C4560 - lbl_804C44A8) {
        return lbl_804C4560;
    }
    v = lbl_804C4560 +
        ((lbl_804BE880 - lbl_804C4560) * (v - lbl_804C44A8)) / (lbl_804C4560 - lbl_804C44A8);
    if (v < lbl_804C4574) {
        return lbl_804C4574;
    }
    return v;
}
