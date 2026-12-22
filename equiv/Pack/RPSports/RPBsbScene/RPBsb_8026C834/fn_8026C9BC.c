// Behaviour-equivalent tier: the scene object's swing ratio, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>

extern f32 lbl_804BE288;
extern f32 lbl_804BE28C;
extern f32 lbl_804C3724;
extern f32 lbl_804C3734;

/**
 * @brief Clamps a value to the unit's unit range [lbl_804C3724, lbl_804C3734]
 *
 * @param value Value to clamp
 * @return Clamped value
 */
static f32 clampUnit(f32 value) {
    if (value > lbl_804C3734) {
        return lbl_804C3734;
    }
    if (value < lbl_804C3724) {
        return lbl_804C3724;
    }
    return value;
}

/**
 * @brief Gets the ratio of the object's gauge to its scaled strength, clamped to the unit range
 *
 * @param pObj Object
 * @return Clamped ratio
 */
extern "C" f32 fn_8026C9BC(Unk803C5F58* pObj) {
    f32 strength = clampUnit(pObj->mpUnk04->mUnk18);
    s32 scaled = (s32)(strength * lbl_804BE288 + lbl_804BE28C);
    f32 ratio = (f32)(pObj->mUnk74 - scaled) / (f32)scaled;
    return clampUnit(ratio);
}
