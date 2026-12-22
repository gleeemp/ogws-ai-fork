// Behaviour-equivalent tier: clears the joint matrices of every ball path from `start` to the last joint.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Extern Data
extern "C" f32 lbl_804C6440; // Joint matrix element

//! Number of joints in one ball path
#define JOINT_NUM 0x5B

/**
 * @brief Clears the joint matrices of the specified ball paths
 *
 * @param pThis Ball path manager
 * @param start First joint to clear
 */
extern "C" void fn_8033FD0C(Unk803CA7C0* pThis, s32 start) {
    f32 value = lbl_804C6440;

    for (s32 i = start; i < JOINT_NUM; i++) {
        RPBowJoint& joint = pThis->mJoints[i];

        joint.mMtxs[0] = nw4r::math::MTX34(value, value, value, value, value,
                                           value, value, value, value, value,
                                           value, value);
        joint.mMtxs[1] = nw4r::math::MTX34(value, value, value, value, value,
                                           value, value, value, value, value,
                                           value, value);
    }
}
