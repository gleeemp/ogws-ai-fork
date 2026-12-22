// Behaviour-equivalent tier: converts the wind entries (or the travel distance) to a
// wind strength. In the NTSC-U region the count is scaled and, when the flag is set,
// searched down to the largest step whose tenth matches the count. Elsewhere the ten
// entries are summed with their scale, and the flag scales the sum.
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {

extern f32 lbl_804C4A38;
extern f32 lbl_804C4A3C;
extern f32 lbl_804C4A40;
extern f32 lbl_804C4A44;
extern f32 lbl_804C4A4C;
extern f32 lbl_804C4A50;
extern f32 lbl_804C4A54;
extern f32 lbl_804C4A58;
extern f32 lbl_804C4A5C;
extern f32 lbl_804C4A60;
extern f32 lbl_804C4A64;
extern f32 lbl_804C4A68;

/**
 * @brief Converts the wind entries (or the travel distance) to a strength
 *
 * @param pThis Object
 * @param arg Whether to scale the result
 * @return Wind strength
 */
f32 fn_802BB8E4(RPGolWind10* pThis, s32 arg) {
    f32 value = lbl_804C4A3C;

    if (RP_GET_INSTANCE(RPSysProjectLocal)->getRegion() ==
        RPSysProjectLocal::ERegion_NTSC_U) {
        value = lbl_804C4A54 * (f32)pThis->mD4 / lbl_804C4A58;

        if (arg != 0) {
            s32 n = (s32)(lbl_804C4A5C * value) + 1;
            do {
                n--;
            } while (pThis->mD4 ==
                     (s32)(lbl_804C4A5C *
                               (lbl_804C4A60 * ((f32)n / lbl_804C4A5C)) +
                           lbl_804C4A64) /
                         10);
            n++;
            if (n < 0) {
                n = 0;
            }
            value = (f32)n;
        }
    } else {
        // This branch only runs outside NTSC-U, so the region-dependent
        // scale of the "plus 9999" entries is always the non-NTSC-U one.
        for (u32 i = 0; i < 10; i++) {
            f32 scale = pThis->mEntries[i];
            if (scale == lbl_804C4A40 || scale == lbl_804C4A38) {
                scale = lbl_804C4A3C;
            } else if (scale == lbl_804C4A44) {
                scale = lbl_804C4A4C;
            } else if (!(scale >= lbl_804C4A50)) {
                scale = lbl_804C4A50;
            }
            f32 scaled = lbl_804C4A68 * scale;
            value += scaled;
        }

        if (arg != 0) {
            value *= lbl_804C4A5C;
        }
    }

    return value;
}

}
