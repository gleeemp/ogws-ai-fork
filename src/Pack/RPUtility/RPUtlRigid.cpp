#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C1720[10];

//! Signature of the virtual functions of Unk801B9EC0
typedef void (*Unk801B9EC0_VFn)(struct Unk801B9EC0* pObj);

/**
 * @brief Rigid body object of this unit
 */
struct Unk801B9EC0 {
    f32 unk00;                       // at 0x000
    Mtx mMtx;                        // at 0x004
    f32 unk34;                       // at 0x034
    Mtx mMtxInv;                     // at 0x038
    nw4r::math::VEC3 mVec68;         // at 0x068
    nw4r::math::VEC3 mVec74;         // at 0x074
    nw4r::math::VEC3 mVec80;         // at 0x080
    nw4r::math::VEC3 mVec8C;         // at 0x08C
    nw4r::math::VEC3 mVec98;         // at 0x098
    Quaternion mQuatA4;              // at 0x0A4
    nw4r::math::VEC3 mVecB4;         // at 0x0B4
    nw4r::math::MTX33 mMtx33;        // at 0x0C0
};

/**
 * @brief Interface whose vtable is embedded at 0xE4 of Unk801B9EC0
 */
class Unk801BAB70_Iface : public Unk801B9EC0 {
public:
    virtual void vfn_0x08();                   // at 0x08
    virtual void vfn_0x0C();                   // at 0x0C
    virtual void vfn_0x10();                   // at 0x10
    virtual void vfn_0x14();                   // at 0x14
    virtual void vfn_0x18();                   // at 0x18
    virtual void vfn_0x1C();                   // at 0x1C
    virtual void vfn_0x20();                   // at 0x20
    virtual void vfn_0x24(nw4r::math::VEC3*);  // at 0x24
};

/**
 * @brief Sets the inertia of the specified rigid body from a sphere
 *
 * @param pObj Rigid body
 * @param radius Radius of the sphere
 * @param mass Mass of the rigid body
 */
extern "C" void fn_801BA634(Unk801B9EC0* pObj, f32 radius, f32 mass) {
    f32 inertia = 2.0f * (radius * radius) * mass / 5.0f;

    PSMTXIdentity(pObj->mMtx);
    pObj->mMtx[0][0] = inertia;
    pObj->mMtx[1][1] = inertia;
    pObj->mMtx[2][2] = inertia;
    PSMTXCopy(pObj->mMtx, pObj->mMtx);
    PSMTXInverse(pObj->mMtx, pObj->mMtxInv);
}

/**
 * @brief Sets the inertia of the specified rigid body from a box
 *
 * @param pObj Rigid body
 * @param x Extent along the X axis
 * @param y Extent along the Y axis
 * @param z Extent along the Z axis
 * @param mass Mass of the rigid body
 */
extern "C" void fn_801BA6B0(Unk801B9EC0* pObj, f32 x, f32 y, f32 z, f32 mass) {
    f32 sq[3];
    f32 scale = mass / 12.0f;

    sq[0] = x * x;
    sq[1] = y * y;
    sq[2] = z * z;

    PSMTXIdentity(pObj->mMtx);
    pObj->mMtx[0][0] = scale * (sq[1] + sq[2]);
    pObj->mMtx[1][1] = scale * (sq[0] + sq[2]);
    pObj->mMtx[2][2] = scale * (sq[0] + sq[1]);
    PSMTXCopy(pObj->mMtx, pObj->mMtx);
    PSMTXInverse(pObj->mMtx, pObj->mMtxInv);
}

/**
 * @brief Configures the matrices and the orientation of the specified rigid
 * body from the specified matrix
 *
 * @param pObj Rigid body
 * @param pMtx Transformation matrix
 */
extern "C" void fn_801BA960(Unk801B9EC0* pObj, const Mtx* pMtx) {
    nw4r::math::VEC3 vec;

    nw4r::math::VEC3TransformNormal(&vec, (const nw4r::math::MTX34*)pMtx,
                                   &pObj->mVecB4);
    C_QUATMtx(&pObj->mQuatA4, *pMtx);

    pObj->mVec68.x = (*pMtx)[0][3] - vec.x;
    pObj->mVec68.y = (*pMtx)[1][3] - vec.y;
    pObj->mVec68.z = (*pMtx)[2][3] - vec.z;
}

/**
 * @brief Calculates the inverse inertia of the specified rigid body
 *
 * @param pObj Rigid body
 * @param pDest[out] Destination matrix
 */
extern "C" void fn_801BAAF4(Unk801B9EC0* pObj, f32 (*pDest)[4]) {
    f32 t0 = pObj->mVec80.y * pObj->mMtx33.m[0][1];
    f32 t1 = pObj->mVec80.y * pObj->mMtx33.m[1][1];
    f32 t2 = pObj->mVec80.y * pObj->mMtx33.m[2][1];

    t0 = pObj->mVec80.x * pObj->mMtx33.m[0][0] + t0;
    t0 = pObj->mVec80.z * pObj->mMtx33.m[0][2] + t0;

    t1 = pObj->mVec80.y * pObj->mMtx33.m[1][0] + t1;
    t1 = pObj->mVec80.z * pObj->mMtx33.m[1][2] + t1;

    t2 = pObj->mVec80.z * pObj->mMtx33.m[2][0] + t2;
    t2 = pObj->mVec80.z * pObj->mMtx33.m[2][2] + t2;

    pDest[0][3] = 1.0f;
    pDest[0][0] = 0.5f * t0;
    pDest[0][1] = 0.5f * t1;
    pDest[0][2] = 0.5f * t2;
}

/**
 * @brief Advances the state of the specified rigid body
 *
 * @param pObj Rigid body
 * @param dt Time step
 */
extern "C" void fn_801BAB70(Unk801B9EC0* pObj, f32 dt) {
    Mtx mtxInv;
    Mtx mtx;
    nw4r::math::VEC3 angVel;

    f32 scale = dt * pObj->unk34;

    pObj->mVec74.x += scale * pObj->mVec8C.x;
    pObj->mVec74.y += scale * pObj->mVec8C.y;
    pObj->mVec74.z += scale * pObj->mVec8C.z;

    pObj->mVec68.x += dt * pObj->mVec74.x;
    pObj->mVec68.y += dt * pObj->mVec74.y;
    pObj->mVec68.z += dt * pObj->mVec74.z;

    pObj->mVec80.x += dt * pObj->mVec98.x;
    pObj->mVec80.y += dt * pObj->mVec98.y;
    pObj->mVec80.z += dt * pObj->mVec98.z;

    PSMTXQuat(mtx, &pObj->mQuatA4);
    PSMTXTranspose(mtx, mtxInv);
    PSMTXConcat(pObj->mMtxInv, mtxInv, mtxInv);
    PSMTXConcat(mtx, mtxInv, mtxInv);
    nw4r::math::MTX34ToMTX33(&pObj->mMtx33,
                            (const nw4r::math::MTX34*)mtxInv);

    ((Unk801BAB70_Iface*)pObj)->vfn_0x24(&angVel);

    angVel.x *= dt;
    angVel.y *= dt;
    angVel.z *= dt;

    PSQUATMultiply((const Quaternion*)&angVel, &pObj->mQuatA4,
                   &pObj->mQuatA4);
    PSQUATNormalize(&pObj->mQuatA4, &pObj->mQuatA4);

    pObj->mVec8C.z = 0.0f;
    pObj->mVec8C.y = 0.0f;
    pObj->mVec8C.x = 0.0f;
    pObj->mVec98.z = 0.0f;
    pObj->mVec98.y = 0.0f;
    pObj->mVec98.x = 0.0f;
}

extern "C" void fn_801BACF0(Unk801B9EC0* pObj, f32 dt) {
    Mtx mtxInv;
    Mtx mtx;
    nw4r::math::VEC3 angVel;

    f32 scale = dt * pObj->unk34;

    pObj->mVec74.x += scale * pObj->mVec8C.x;
    pObj->mVec74.y += scale * pObj->mVec8C.y;
    pObj->mVec74.z += scale * pObj->mVec8C.z;

    pObj->mVec68.x += dt * pObj->mVec74.x;
    pObj->mVec68.y += dt * pObj->mVec74.y;
    pObj->mVec68.z += dt * pObj->mVec74.z;

    pObj->mVec80.x += pObj->mVec98.x;
    pObj->mVec80.y += pObj->mVec98.y;
    pObj->mVec80.z += pObj->mVec98.z;

    PSMTXQuat(mtx, &pObj->mQuatA4);
    PSMTXTranspose(mtx, mtxInv);
    PSMTXConcat(pObj->mMtxInv, mtxInv, mtxInv);
    PSMTXConcat(mtx, mtxInv, mtxInv);
    nw4r::math::MTX34ToMTX33(&pObj->mMtx33,
                            (const nw4r::math::MTX34*)mtxInv);

    ((Unk801BAB70_Iface*)pObj)->vfn_0x24(&angVel);

    angVel.x *= dt;
    angVel.y *= dt;
    angVel.z *= dt;

    PSQUATMultiply((const Quaternion*)&angVel, &pObj->mQuatA4,
                   &pObj->mQuatA4);
    PSQUATNormalize(&pObj->mQuatA4, &pObj->mQuatA4);

    pObj->mVec8C.z = 0.0f;
    pObj->mVec8C.y = 0.0f;
    pObj->mVec8C.x = 0.0f;
    pObj->mVec98.z = 0.0f;
    pObj->mVec98.y = 0.0f;
    pObj->mVec98.x = 0.0f;
}

/**
 * @brief Resets the specified rigid body
 *
 * @param pObj Rigid body
 */
extern "C" void fn_801BAE70(Unk801B9EC0* pObj) {
    f32 zero = 0.0f;
    f32 one = 1.0f;

    pObj->mVec68.z = zero;
    pObj->unk34 = one;
    pObj->unk00 = one;
    pObj->mVec68.y = 0.0f;
    pObj->mVec68.x = 0.0f;
    pObj->mVec74.z = 0.0f;
    pObj->mVec74.y = 0.0f;
    pObj->mVec74.x = 0.0f;
    pObj->mVec8C.z = 0.0f;
    pObj->mVec8C.y = 0.0f;
    pObj->mVec8C.x = 0.0f;

    PSMTXIdentity(pObj->mMtx);
    PSMTXIdentity(pObj->mMtxInv);
    nw4r::math::MTX33Identity(&pObj->mMtx33);

    pObj->mQuatA4.z = 0.0f;
    pObj->mQuatA4.y = 0.0f;
    pObj->mQuatA4.x = 0.0f;
    pObj->mQuatA4.w = 1.0f;
    pObj->mVec80.z = 0.0f;
    pObj->mVec80.y = 0.0f;
    pObj->mVec80.x = 0.0f;
    pObj->mVec98.z = 0.0f;
    pObj->mVec98.y = 0.0f;
    pObj->mVec98.x = 0.0f;
    pObj->mVecB4.z = 0.0f;
    pObj->mVecB4.y = 0.0f;
    pObj->mVecB4.x = 0.0f;
}

/**
 * @brief Destroys and optionally frees the specified rigid body
 *
 * @param pObj Rigid body
 * @param freeFlag Whether the rigid body should be freed
 * @return The rigid body
 */
extern "C" Unk801B9EC0* fn_801BAF20(Unk801B9EC0* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
