// Behaviour-equivalent tier: fades the two swing-blend fields of the batting sub-object towards a target,
// resets its interpolation vector, and clears the batting object's own swing state; written from the
// disassembly, certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

extern "C" void fn_802631C8(Unk80260314Obj* pObj, f32 value, f32 ratio);
extern const f32 lbl_804C3DAC;
extern const f32 lbl_804C3DB0;
extern const f32 lbl_804BE6FC;

/**
 * @brief Batting object this function operates on
 */
struct UnkBattingFade {
    char unk000[0x24C];              // at 0x0
    Unk80260314Obj* mpPose;          // at 0x24C
    u32 mUnk250;                     // at 0x250
    f32 mUnk254;                     // at 0x254
};

/**
 * @brief Fades the pose's blend fields and resets the swing state
 *
 * @param pObj Batting object
 */
extern "C" void fn_80286350(UnkBattingFade* pObj) {
    Unk80260314Obj* pPose = pObj->mpPose;

    fn_802631C8(pPose, lbl_804C3DB0, lbl_804BE6FC);

    pPose->mUnk164.z = lbl_804C3DAC;
    pPose->mUnk164.y = lbl_804C3DAC;
    pPose->mUnk164.x = lbl_804C3DAC;

    pObj->mUnk254 = lbl_804C3DAC;
    pObj->mUnk250 = 0;
}
