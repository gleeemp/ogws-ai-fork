// Behaviour-equivalent tier (plan 96): splits the object's range into two output values by mode.
#include <types.h>

/**
 * @brief Object the range comes from: only the fields this body reads
 */
struct Unk8020E324 {
    u8 pad_00[0x195C];  // at 0x0
    f32 field_195C;     // at 0x195C
    f32 field_1960;     // at 0x1960
    f32 field_1964;     // at 0x1964
    f32 field_1968;     // at 0x1968
};

extern "C" const f32 lbl_804C22F0;
extern "C" const f32 lbl_804C22F4;
extern "C" const f32 lbl_804C2304;

/**
 * @brief Computes five points over the object's range and returns the pair chosen by mode
 *
 * @param pObj Object the range comes from
 * @param mode Which pair of points to return (0 to 5)
 * @param pOut0 First output value
 * @param pOut1 Second output value
 */
extern "C" void fn_8020E324(Unk8020E324* pObj, int mode, f32* pOut0, f32* pOut1) {
    f32 v[5];
    v[0] = pObj->field_1960;

    f32 d = __fabs(pObj->field_1968 - v[0]);

    v[1] = v[0] + d / lbl_804C2304;
    v[2] = d * lbl_804C22F0 + v[0];
    v[3] = v[0] + (lbl_804C22F4 * d) / lbl_804C2304;
    v[4] = v[0] + d;

    switch (mode) {
    case 0:
        *pOut0 = v[0];
        *pOut1 = v[1];
        break;
    case 1:
        *pOut0 = v[1];
        *pOut1 = v[3];
        break;
    case 2:
        *pOut0 = v[3];
        *pOut1 = v[4];
        break;
    case 3:
        *pOut0 = v[0];
        *pOut1 = v[2];
        break;
    case 4:
        *pOut0 = v[2];
        *pOut1 = v[4];
        break;
    case 5:
        *pOut0 = v[0];
        *pOut1 = v[4];
        break;
    }
}
