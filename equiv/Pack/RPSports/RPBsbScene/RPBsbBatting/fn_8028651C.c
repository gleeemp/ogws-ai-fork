// Behaviour-equivalent tier: resets the batting sub-object's swing-interpolation fields, fades its two effects
// out, and clears the batting object's own swing state; written from the disassembly, certified by equiv_test.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

extern "C" void fn_80260334(Unk80260314Obj* pObj);
extern const f32 lbl_804C3DAC;

/**
 * @brief Pose object held by the batting object at 0x24C
 */
struct UnkBattingPose {
    char unk000[0x164];              // at 0x0
    nw4r::math::VEC3 mUnk164;        // at 0x164
    char unk170[0x250 - 0x170];      // at 0x170
};

/**
 * @brief Batting object this function operates on
 */
struct UnkBattingSwing {
    char unk000[0x24C];                         // at 0x0
    UnkBattingPose* mpPose;                     // at 0x24C
    u32 mUnk250;                                // at 0x250
    f32 mUnk254;                                // at 0x254
};

/**
 * @brief Clears the pose interpolation, fades out the effects and resets the swing state
 *
 * @param pObj Batting object
 */
extern "C" void fn_8028651C(UnkBattingSwing* pObj) {
    UnkBattingPose* pPose = pObj->mpPose;

    pPose->mUnk164.z = lbl_804C3DAC;
    pPose->mUnk164.y = lbl_804C3DAC;
    pPose->mUnk164.x = lbl_804C3DAC;

    fn_80260334((Unk80260314Obj*)pPose);

    pObj->mUnk250 = 0;
    pObj->mUnk254 = lbl_804C3DAC;
}
