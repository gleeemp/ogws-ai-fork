// Behaviour-equivalent tier: scales the first element of the matrix copied from the
// entry object by a constant, truncates it to an integer, and returns that value,
// or 1 when it is not positive.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {

extern RPGolWindMatrix fn_802BDD70(void* pSrc);
extern f32 lbl_804C4A0C;

/**
 * @brief Returns the scaled first matrix element of the wind entry at index 2
 *
 * @param pThis Wind object
 * @return The truncated value, or 1 when it is not positive
 */
s32 fn_802BA878(RPGolWind948* pThis) {
    RPGolWindMatrix m = fn_802BDD70(pThis->mEntries[2].mpObj);
    s32 value = (s32)(m.m[0] * lbl_804C4A0C);
    if (value <= 0) {
        value = 1;
    }
    return value;
}

}
