#ifndef RP_UTILITY_RIGID_H
#define RP_UTILITY_RIGID_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <revolution/MTX.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Position, velocity and inertia of a rigid body (0xE4 bytes)
 *
 * Evidence: the functions of RPUtlRigid.cpp read and write these offsets, and the
 * box scene allocates 0xE8 bytes for a body: this class's 0xE4 plus the vtable
 * pointer RPUtlRigid adds at 0xE4.
 *
 * TODO(fork): placeholder name, taken from the address of the first function that
 * takes the type. No symbol or string carries the class's name.
 */
class Unk801B9EC0 {
public:
    f32 mUnk00;                    // at 0x000
    Mtx mInertia;                  // at 0x004
    f32 mInvMass;                  // at 0x034
    Mtx mInertiaInv;               // at 0x038
    nw4r::math::VEC3 mPos;         // at 0x068
    nw4r::math::VEC3 mVel;         // at 0x074
    nw4r::math::VEC3 mAngMom;      // at 0x080
    nw4r::math::VEC3 mForce;       // at 0x08C
    nw4r::math::VEC3 mTorque;      // at 0x098
    Quaternion mQuat;              // at 0x0A4
    nw4r::math::VEC3 mCenter;      // at 0x0B4
    nw4r::math::MTX33 mInvInertia; // at 0x0C0
};

/**
 * @brief Rigid body that integrates the impulses applied to it (0xE8 bytes)
 *
 * The vtable is lbl_803C1720; its slots are the virtuals below, in order.
 *
 * TODO(fork): the class name is the one of the unit; no symbol carries it. The
 * state sits in a base class because the binary puts the vtable pointer at 0xE4,
 * past the state, which is where a derived class keeps it. Calc and CalcForce are
 * the same 97-instruction step and differ only in whether the angular momentum
 * update scales the torque by the time step, so their two names are guesses.
 */
class RPUtlRigid : public Unk801B9EC0 {
public:
    virtual ~RPUtlRigid(); // at 0x08

    //! Clears the motion and sets the inertia matrices to identity
    virtual void Reset(); // at 0x0C

    //! Applies the stored torque as it stands
    virtual void Calc(f32 dt); // at 0x10

    //! Integrates the stored torque over the step
    virtual void CalcForce(f32 dt); // at 0x14

    //! Writes the body's orientation and position as a matrix
    virtual void GetMatrix(Mtx* pMtx) const; // at 0x18

    //! Reads the orientation and position back from a matrix
    virtual void SetMatrix(const Mtx* pMtx); // at 0x1C

    //! Moves the orientation and position a step towards a matrix
    virtual void Interpolate(Mtx* pOut, f32 t, const Mtx* pIn); // at 0x20

    //! Writes the rotation step of the stored angular momentum
    virtual void GetRotStep(Quaternion* pQuat); // at 0x24
};

//! @}

#endif
