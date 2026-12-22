#include <Pack/types_pack.h>

// Extern Data
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4DF0[2];
extern "C" f32 lbl_804C4DF8[2];

/**
 * @brief Interpolates between two constants
 */
extern "C" f32 fn_802D976C() {
    f32 x = lbl_804BDC30;
    f32 y = lbl_804C4DF0[1] * x;
    return lbl_804C4DF8[0] * (lbl_804C4E14 - x) + y;
}
