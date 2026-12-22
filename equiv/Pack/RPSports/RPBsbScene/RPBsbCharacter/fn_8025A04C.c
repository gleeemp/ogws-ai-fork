// Behaviour-equivalent tier: mean of the values in a ring window, summed from
// the object's value ring starting at its cursor and divided by the window size.
#include <types.h>

/**
 * @brief Object holding the value ring of fn_8025A04C
 */
struct Unk8025A04C {
    u8 pad_00[0x14]; // at 0x0
    f32* mpValues;   // at 0x14
    s32 field_0x18;  // at 0x18
};

extern s32 lbl_804BDF10;
extern s32 lbl_804BDF14;
extern f32 lbl_804C3420;

/**
 * @brief Mean of the recorded values over the ring window
 *
 * @param pObj Object
 * @return Mean value
 */
extern "C" f32 fn_8025A04C(Unk8025A04C* pObj) {
    s32 count = lbl_804BDF10 - lbl_804BDF14;
    s32 idx = pObj->field_0x18;
    f32 sum = lbl_804C3420;

    for (s32 i = 0; i < count; i++) {
        sum += pObj->mpValues[(idx + i) % lbl_804BDF10];
    }

    return sum / (f32)count;
}
