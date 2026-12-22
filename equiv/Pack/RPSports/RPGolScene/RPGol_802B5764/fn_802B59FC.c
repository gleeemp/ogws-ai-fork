// Behaviour-equivalent tier: the golf scene's piecewise remap, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

extern "C" f32 lbl_804BE880;
extern "C" f32 lbl_804C44A8;
extern "C" f32 lbl_804C44AC;
extern "C" const f32 lbl_804C4840;
extern "C" f32 lbl_804C4854;
extern "C" f32 lbl_804C485C;
extern "C" f32 lbl_804C4860;

/**
 * @brief Remaps a value through a two-segment curve
 *
 * The first argument is the value, the second the distance it is measured
 * against; the result is the curve's output at that distance, never below
 * lbl_804C4854.
 *
 * @param value Value
 * @param limit Distance
 */
extern "C" f32 fn_802B59FC(f32 value, f32 limit) {
    limit = limit > lbl_804C44AC ? lbl_804C44AC : limit;
    f32 t = limit - value;
    f32 result;

    if (t <= lbl_804C485C) {
        return lbl_804C485C;
    }

    if (t < lbl_804C44A8) {
        f32 span = lbl_804C44A8 - lbl_804C485C;
        f32 step = t - lbl_804C485C;

        if (step == span) {
            result = lbl_804C485C;
        } else {
            result = lbl_804C4854 + lbl_804C4860 * step / span;
        }
    } else {
        f32 high = lbl_804C4840;
        f32 span = lbl_804C4840 - lbl_804C44A8;

        f32 step = t - lbl_804C44A8;

        if (step == span) {
            result = high;
        } else {
            result = lbl_804C4840 + (lbl_804BE880 - high) * step / span;
        }
    }

    if (result < lbl_804C4854) {
        return lbl_804C4854;
    }

    return result;
}
