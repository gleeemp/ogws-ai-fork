#ifndef RP_UTILITY_RP_SPORTS_UTL_MODEL_RIGID_H
#define RP_UTILITY_RP_SPORTS_UTL_MODEL_RIGID_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/Unk803C1910.h>

#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Model that moves as a rigid ball (0x108 bytes)
 *
 * Evidence: the constructor computes the inertia of a solid ball
 * (0.4 * mass * radius * radius).
 *
 * TODO(fork): the class name is the one of the file; no symbol carries it.
 */
class RPSportsUtlModelRigid : public Unk803C1910 {
public:
    //! Properties of the body (0x20 bytes)
    struct Param {
        u32 mUnk0;   // at 0x0
        f32 mMass;   // at 0x4
        f32 mUnk8;   // at 0x8
        f32 mRadius; // at 0xC
        f32 mUnk10;  // at 0x10
        f32 mUnk14;  // at 0x14
        f32 mUnk18;  // at 0x18
        f32 mUnk1C;  // at 0x1C

        Param()
            : mUnk10(1.1920929e-07f),
              mUnk14(1.1920929e-07f),
              mUnk18(0.0f),
              mUnk1C(0.0f) {}
    };

    //! Positions of the current and the previous step
    struct History {
        nw4r::math::VEC3 mCurrent;  // at 0x0
        nw4r::math::VEC3 mPrevious; // at 0xC

        History()
            : mCurrent(EGG::Vector3f::zero), mPrevious(EGG::Vector3f::zero) {}
    };

    explicit RPSportsUtlModelRigid(const Param& rParam);
    virtual ~RPSportsUtlModelRigid() {} // at 0x8

private:
    Param mParam;                // at 0x60
    EGG::Matrix34f mRotation;    // at 0x80
    EGG::Matrix34f mRotationInv; // at 0xB0
    EGG::Vector3f mSpin;         // at 0xE0
    f32 mInertia;                // at 0xEC
    EGG::Vector3f mUnkF0;        // at 0xF0
    History* mpUnkFC;           // at 0xFC
    History* mpUnk100;     // at 0x100
    History* mpUnk104;     // at 0x104
};

//! @}

#endif
