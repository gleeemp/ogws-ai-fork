#ifndef RP_BOX_ARM_H
#define RP_BOX_ARM_H
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBody.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

#include <nw4r/math.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Arm and glove of a boxer
 *
 * TODO(fork): placeholder name; vtable lbl_803C9B50 at 0x144, built by
 * fn_803021B4.
 */
class RPBoxArm : public RPBoxBodyPart {
public:
    s32 mSide;                  // at 0x148
    f32* mpUnk14C;              // at 0x14C
    RPBoxStateRaw mState;   // at 0x150
    s32 mUnk170;                // at 0x170
    char unk174[0x17C - 0x174]; // at 0x174
    RPBoxRope* mpRope;          // at 0x17C
    f32 mUnk180;                // at 0x180
    f32 mUnk184;                // at 0x184
    f32 mUnk188;                // at 0x188
    f32 mUnk18C;                // at 0x18C
    f32 mUnk190;                // at 0x190
    f32 mUnk194;                // at 0x194
    f32 mUnk198;                // at 0x198
    f32 mUnk19C;                // at 0x19C
    f32 mUnk1A0;                // at 0x1A0
    f32 mUnk1A4;                // at 0x1A4
    nw4r::math::VEC3 mPos;      // at 0x1A8
    nw4r::math::VEC3 mUnk1B4;   // at 0x1B4
    nw4r::math::VEC3 mUp;       // at 0x1C0
    nw4r::math::VEC3 mDir;      // at 0x1CC
    nw4r::math::VEC3 mUnk1D8;   // at 0x1D8
    nw4r::math::VEC3 mUnk1E4;   // at 0x1E4
    nw4r::math::VEC3 mUnk1F0;   // at 0x1F0
    nw4r::math::VEC3 mUnk1FC;   // at 0x1FC
    nw4r::math::VEC3 mUnk208;   // at 0x208
    nw4r::math::VEC3 mUnk214;   // at 0x214
    nw4r::math::VEC3 mUnk220;   // at 0x220
    nw4r::math::VEC3 mUnk22C;   // at 0x22C
    nw4r::math::VEC3 mUnk238;   // at 0x238
    nw4r::math::VEC3 mUnk244;   // at 0x244
    char unk250[0x25C - 0x250]; // at 0x250
    RPBoxJointWork mWork1;      // at 0x25C
    RPBoxJointWork mWork2;      // at 0x2F8
    u32 mFlags;                 // at 0x394
};

//! @}

#endif
