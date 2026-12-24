#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlRigid.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// TODO(fork): fn_801B9EC0, fn_801BA284, fn_801BA41C, fn_801BA634 and fn_801BA6B0
// are the rigid body's other operations. They stay free functions because the box
// scene calls them by these names.

/**
 * @brief Destroys the rigid body and frees it when requested
 */
RPUtlRigid::~RPUtlRigid() {}

/**
 * @brief Clears the motion of the rigid body
 */
void RPUtlRigid::Reset() {
    f32 zero = 0.0f;
    f32 one = 1.0f;

    mPos.z = zero;
    mInvMass = one;
    mUnk00 = one;
    mPos.y = 0.0f;
    mPos.x = 0.0f;
    mVel.z = 0.0f;
    mVel.y = 0.0f;
    mVel.x = 0.0f;
    mForce.z = 0.0f;
    mForce.y = 0.0f;
    mForce.x = 0.0f;

    PSMTXIdentity(mInertia);
    PSMTXIdentity(mInertiaInv);
    nw4r::math::MTX33Identity(&mInvInertia);

    mQuat.z = 0.0f;
    mQuat.y = 0.0f;
    mQuat.x = 0.0f;
    mQuat.w = 1.0f;
    mAngMom.z = 0.0f;
    mAngMom.y = 0.0f;
    mAngMom.x = 0.0f;
    mTorque.z = 0.0f;
    mTorque.y = 0.0f;
    mTorque.x = 0.0f;
    mCenter.z = 0.0f;
    mCenter.y = 0.0f;
    mCenter.x = 0.0f;
}

/**
 * @brief Advances the rigid body by one step
 *
 * @param dt Time step
 */
void RPUtlRigid::Calc(f32 dt) {
    Mtx mtxInv;
    Mtx mtx;
    Quaternion rotStep;

    f32 scale = dt * mInvMass;

    mVel.x += scale * mForce.x;
    mVel.y += scale * mForce.y;
    mVel.z += scale * mForce.z;

    mPos.x += dt * mVel.x;
    mPos.y += dt * mVel.y;
    mPos.z += dt * mVel.z;

    mAngMom.x += mTorque.x;
    mAngMom.y += mTorque.y;
    mAngMom.z += mTorque.z;

    PSMTXQuat(mtx, &mQuat);
    PSMTXTranspose(mtx, mtxInv);
    PSMTXConcat(mInertiaInv, mtxInv, mtxInv);
    PSMTXConcat(mtx, mtxInv, mtxInv);
    nw4r::math::MTX34ToMTX33(&mInvInertia, (const nw4r::math::MTX34*)mtxInv);

    GetRotStep(&rotStep);

    rotStep.x *= dt;
    rotStep.y *= dt;
    rotStep.z *= dt;

    PSQUATMultiply(&rotStep, &mQuat, &mQuat);
    PSQUATNormalize(&mQuat, &mQuat);

    mForce.z = 0.0f;
    mForce.y = 0.0f;
    mForce.x = 0.0f;
    mTorque.z = 0.0f;
    mTorque.y = 0.0f;
    mTorque.x = 0.0f;
}

/**
 * @brief Advances the rigid body by one step, integrating the stored torque
 *
 * @param dt Time step
 */
void RPUtlRigid::CalcForce(f32 dt) {
    Mtx mtxInv;
    Mtx mtx;
    Quaternion rotStep;

    f32 scale = dt * mInvMass;

    mVel.x += scale * mForce.x;
    mVel.y += scale * mForce.y;
    mVel.z += scale * mForce.z;

    mPos.x += dt * mVel.x;
    mPos.y += dt * mVel.y;
    mPos.z += dt * mVel.z;

    mAngMom.x += dt * mTorque.x;
    mAngMom.y += dt * mTorque.y;
    mAngMom.z += dt * mTorque.z;

    PSMTXQuat(mtx, &mQuat);
    PSMTXTranspose(mtx, mtxInv);
    PSMTXConcat(mInertiaInv, mtxInv, mtxInv);
    PSMTXConcat(mtx, mtxInv, mtxInv);
    nw4r::math::MTX34ToMTX33(&mInvInertia, (const nw4r::math::MTX34*)mtxInv);

    GetRotStep(&rotStep);

    rotStep.x *= dt;
    rotStep.y *= dt;
    rotStep.z *= dt;

    PSQUATMultiply(&rotStep, &mQuat, &mQuat);
    PSQUATNormalize(&mQuat, &mQuat);

    mForce.z = 0.0f;
    mForce.y = 0.0f;
    mForce.x = 0.0f;
    mTorque.z = 0.0f;
    mTorque.y = 0.0f;
    mTorque.x = 0.0f;
}

/**
 * @brief Turns a vector by a unit quaternion
 */
static inline void RotateByQuat(const Quaternion& rQuat,
                                const nw4r::math::VEC3& rIn,
                                nw4r::math::VEC3& rOut) {
    Quaternion t;
    t.x = rQuat.w * rIn.x + (rQuat.y * rIn.z - rQuat.z * rIn.y);
    t.y = rQuat.w * rIn.y + (-rQuat.x * rIn.z + rQuat.z * rIn.x);
    t.z = rQuat.w * rIn.z + (rQuat.x * rIn.y - rQuat.y * rIn.x);
    t.w = -rQuat.x * rIn.x - rQuat.y * rIn.y - rQuat.z * rIn.z;

    rOut.x = t.w * -rQuat.x +
             (t.x * rQuat.w + t.y * -rQuat.z - t.z * -rQuat.y);
    rOut.y = t.w * -rQuat.y +
             (t.z * -rQuat.x + (-t.x * -rQuat.z + t.y * rQuat.w));
    rOut.z = t.w * -rQuat.z +
             (t.z * rQuat.w + (t.x * -rQuat.y - t.y * -rQuat.x));
}

/**
 * @brief Moves a vector towards another one by a ratio
 */
static inline void BlendVec(nw4r::math::VEC3* pOut, const nw4r::math::VEC3& rA,
                            const nw4r::math::VEC3& rB, f32 t) {
    if (0.0f == t) {
        *pOut = rA;
    } else if (1.0f == t) {
        *pOut = rB;
    } else {
        pOut->x = rA.x + t * (rB.x - rA.x);
        pOut->y = rA.y + t * (rB.y - rA.y);
        pOut->z = rA.z + t * (rB.z - rA.z);
    }
}

/**
 * @brief Writes the rotation step of the stored angular momentum
 *
 * @param pQuat[out] Rotation step
 */
void RPUtlRigid::GetRotStep(Quaternion* pQuat) {
    // @bug The last two rows read mAngMom.y and mAngMom.z where mAngMom.x belongs
    f32 half = 0.5f;
    f32 mz, my, mx;
    mx = mAngMom.x;
    my = mAngMom.y;
    mz = mAngMom.z;
    f32 t0, t1, t2;
    f32 xy = my * mInvInertia.m[0][1];
    t0 = mx * mInvInertia.m[0][0] + xy +
         mz * mInvInertia.m[0][2];
    t1 = my * mInvInertia.m[1][0] + my * mInvInertia.m[1][1] +
         mz * mInvInertia.m[1][2];
    t2 = mz * mInvInertia.m[2][0] + my * mInvInertia.m[2][1] +
         mz * mInvInertia.m[2][2];

    f32 qz = half * t2;
    f32 qy = half * t1;
    f32 qx = half * t0;
    pQuat->x = qx;
    pQuat->y = qy;
    pQuat->z = qz;
    pQuat->w = 1.0f;
}

/**
 * @brief Writes the orientation and position of the rigid body as a matrix
 *
 * @param[out] pMtx Output matrix
 */
void RPUtlRigid::GetMatrix(Mtx* pMtx) const {
    nw4r::math::VEC3 offset;

    RotateByQuat(mQuat, mCenter, offset);

    PSMTXQuat(*pMtx, &mQuat);

    f32 x = mPos.x + offset.x;
    f32 y = mPos.y + offset.y;
    f32 z = mPos.z + offset.z;

    (*pMtx)[0][3] = x;
    (*pMtx)[1][3] = y;
    (*pMtx)[2][3] = z;
}

/**
 * @brief Reads the orientation and position of the rigid body from a matrix
 *
 * @param pMtx Transformation matrix
 */
void RPUtlRigid::SetMatrix(const Mtx* pMtx) {
    nw4r::math::VEC3 vec;

    nw4r::math::VEC3TransformNormal(&vec, (const nw4r::math::MTX34*)pMtx,
                                    &mCenter);
    C_QUATMtx(&mQuat, *pMtx);

    mPos.x = (*pMtx)[0][3] - vec.x;
    mPos.y = (*pMtx)[1][3] - vec.y;
    mPos.z = (*pMtx)[2][3] - vec.z;
}

/**
 * @brief Moves the orientation and position of the rigid body a step towards a
 * matrix
 *
 * @param[out] pOut Output matrix
 * @param t Interpolation factor
 * @param pIn Target matrix
 */
void RPUtlRigid::Interpolate(Mtx* pOut, f32 t, const Mtx* pIn) {
    nw4r::math::VEC3 offset;

    RotateByQuat(mQuat, mCenter, offset);

    Quaternion quat;
    C_QUATMtx(&quat, *pIn);
    C_QUATSlerp(&quat, &mQuat, &mQuat, t);
    PSMTXQuat(*pOut, &mQuat);

    nw4r::math::VEC3 out(mPos.x + offset.x, mPos.y + offset.y,
                         mPos.z + offset.z);
    nw4r::math::VEC3 pos;
    pos.x = (*pIn)[0][3];
    pos.y = (*pIn)[1][3];
    pos.z = (*pIn)[2][3];
    BlendVec(&pos, pos, out, t);

    (*pOut)[0][3] = pos.x;
    (*pOut)[1][3] = pos.y;
    (*pOut)[2][3] = pos.z;

    mPos.x = pos.x - offset.x;
    mPos.y = pos.y - offset.y;
    mPos.z = pos.z - offset.z;
}

/**
 * @brief Sets the inertia of the rigid body from a box
 *
 * @param pObj Rigid body
 * @param x Extent along the X axis
 * @param y Extent along the Y axis
 * @param z Extent along the Z axis
 * @param mass Mass of the rigid body
 */
extern "C" void fn_801BA6B0(RPUtlRigid* pObj, f32 x, f32 y, f32 z, f32 mass) {
    f32 sq[3];
    f32 scale = mass / 12.0f;

    sq[0] = x * x;
    sq[1] = y * y;
    sq[2] = z * z;

    PSMTXIdentity(pObj->mInertia);
    pObj->mInertia[0][0] = scale * (sq[1] + sq[2]);
    pObj->mInertia[1][1] = scale * (sq[0] + sq[2]);
    pObj->mInertia[2][2] = scale * (sq[0] + sq[1]);
    // @bug Copies the matrix onto itself
    PSMTXCopy(pObj->mInertia, pObj->mInertia);
    PSMTXInverse(pObj->mInertia, pObj->mInertiaInv);
}

/**
 * @brief Sets the inertia of the rigid body from a sphere
 *
 * @param pObj Rigid body
 * @param radius Radius of the sphere
 * @param mass Mass of the rigid body
 */
extern "C" void fn_801BA634(RPUtlRigid* pObj, f32 radius, f32 mass) {
    f32 inertia = 2.0f * (radius * radius) * mass / 5.0f;

    PSMTXIdentity(pObj->mInertia);
    pObj->mInertia[0][0] = inertia;
    pObj->mInertia[1][1] = inertia;
    pObj->mInertia[2][2] = inertia;
    // @bug Copies the matrix onto itself
    PSMTXCopy(pObj->mInertia, pObj->mInertia);
    PSMTXInverse(pObj->mInertia, pObj->mInertiaInv);
}

/**
 * @brief Applies a collision response to the rigid body
 *
 * @param pObj Rigid body
 * @param pA Contact position
 * @param linearScale Scale of the linear response
 * @param angularScale Scale of the angular response
 * @param pB Contact velocity
 */
// TODO(fork): 97.16% registers: instruction schedule matches, FPR allocation differs.
extern "C" void fn_801BA41C(RPUtlRigid* pObj, const nw4r::math::VEC3* pA,
                            f32 linearScale, f32 angularScale,
                            const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3 n;
    n.x = -pA->x;
    n.y = -pA->y;
    n.z = -pA->z;

    f32 magSq = n.x * n.x + n.y * n.y + n.z * n.z;
    if (magSq > 1e-22f) {
        f32 mag = nw4r::math::FSqrt(magSq);
        f32 inv = 1.0f / mag;
        n.x *= inv;
        n.y *= inv;
        n.z *= inv;

        f32 dot = n.x * pB->x + n.y * pB->y + n.z * pB->z;
        nw4r::math::VEC3 v;
        v.x = n.x * dot;
        v.y = n.y * dot;
        v.z = n.z * dot;

        if (linearScale > 0.0f) {
            pObj->mForce.x += linearScale * v.x;
            pObj->mForce.y += linearScale * v.y;
            pObj->mForce.z += linearScale * v.z;
        }

        if (angularScale > 0.0f) {
            v.x = pB->x - v.x;
            v.y = pB->y - v.y;
            v.z = pB->z - v.z;

            pObj->mTorque.x += angularScale * (v.y * n.z - v.z * n.y);
            pObj->mTorque.y += angularScale * (v.z * n.x - v.x * n.z);
            pObj->mTorque.z += angularScale * (v.x * n.y - v.y * n.x);
        }
    } else {
        pObj->mForce.x += linearScale * pB->x;
        pObj->mForce.y += linearScale * pB->y;
        pObj->mForce.z += linearScale * pB->z;
    }
}

// TODO(fork): 75.53% registers: FPR allocation and the vtable call's
// argument register differ from retail.
/**
 * @brief Resolves a collision at a point of the rigid body
 *
 * @param pObj Rigid body
 * @param pA Collision normal
 * @param pB Collision point
 * @param restitution Restitution coefficient
 * @param friction Friction coefficient
 * @param scale Scale applied to the tangential impulse
 * @param spinA First angular factor
 * @param spinB Second angular factor
 */
extern "C" void fn_801B9EC0(RPUtlRigid* pObj, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, f32 restitution,
                            f32 friction, f32 scale, f32 spinA, f32 spinB) {
    f32 len = PSVECMag((Vec*)pA);
    if (!(len > 0.0f)) {
        return;
    }

    nw4r::math::VEC3 n;
    nw4r::math::VEC3Scale(&n, pA, 1.0f / len);

    f32 dot = nw4r::math::VEC3Dot(&n, &pObj->mVel);

    nw4r::math::VEC3 v;
    v.x = dot * n.x - pObj->mVel.x;
    v.y = dot * n.y - pObj->mVel.y;
    v.z = dot * n.z - pObj->mVel.z;

    pObj->mForce.x += v.x * friction;
    pObj->mForce.y += v.y * friction;
    pObj->mForce.z += v.z * friction;

    f32 d = -nw4r::math::VEC3Dot(&n, &pObj->mVel);
    if (d <= 0.0f) {
        return;
    }

    f32 impulse = d * (1.0f + restitution);
    pObj->mForce.x += n.x * impulse;
    pObj->mForce.y += n.y * impulse;
    pObj->mForce.z += n.z * impulse;

    nw4r::math::VEC3 t;
    t.x = d * v.x * scale;
    t.y = d * v.y * scale;
    t.z = d * v.z * scale;

    nw4r::math::VEC3 u;
    Quaternion r;
    pObj->GetRotStep(&r);

    Quaternion q;
    q.y = r.w * n.y + (r.z * n.x - r.x * n.z);
    q.x = r.w * n.x + (r.y * n.z - r.z * n.y);
    q.z = r.w * n.z + (r.x * n.y - r.y * n.x);
    q.w = -(r.x * n.x + r.y * n.y + r.z * n.z);

    u.x = q.w * -r.x + q.x * r.w + q.y * -r.z - q.z * -r.y;
    u.y = q.w * -r.y - q.x * -r.z + q.y * r.w + q.z * -r.x;
    u.z = q.w * -r.z + q.x * -r.y - q.y * -r.x + q.z * r.w;

    f32 uDotN = nw4r::math::VEC3Dot(&u, &n);
    u.x -= uDotN * n.x;
    u.y -= uDotN * n.y;
    u.z -= uDotN * n.z;

    f32 mag = PSVECMag((Vec*)&u);
    if (mag > 0.0f) {
        f32 a = d * spinA / mag;
        f32 b = d * spinB / mag;

        pObj->mForce.x += u.x * a;
        pObj->mForce.y += u.y * a;
        pObj->mForce.z += u.z * a;

        t.x += u.x * b;
        t.y += u.y * b;
        t.z += u.z * b;
    }

    nw4r::math::VEC3 diff;
    diff.x = pB->x - pObj->mPos.x;
    diff.y = pB->y - pObj->mPos.y;
    diff.z = pB->z - pObj->mPos.z;

    fn_801BA41C(pObj, &diff, 0.0f, 1.0f, &t);
}

/**
 * @brief Applies the specified impulse to the rigid body
 *
 * @param pObj Rigid body
 * @param pDelta Impulse direction and magnitude
 * @param restitution Restitution factor
 * @param friction Friction factor
 * @param scale Scale applied to the position delta
 */
// TODO(fork): 95.29% registers: the instruction sequence now matches retail's,
// dot - zero included; the paired-single dot chains still colour their
// temporaries one register off retail's allocation.
extern "C" void fn_801BA284(RPUtlRigid* pObj, const nw4r::math::VEC3* pDelta,
                            f32 restitution, f32 friction, f32 scale) {
    pObj->mPos.x += pDelta->x * scale;
    pObj->mPos.y += pDelta->y * scale;
    pObj->mPos.z += pDelta->z * scale;

    f32 mag = PSVECMag((const Vec*)pDelta);
    if (mag > 0.0f) {
        f32 zero = 0.0f;
        f32 t = friction - 1.0f;
        nw4r::math::VEC3 n;
        nw4r::math::VEC3ScaleReg(&n, pDelta, 1.0f / mag);
        f32 dot = nw4r::math::VEC3Dot(&n, &pObj->mVel);
        nw4r::math::VEC3 impulse;
        nw4r::math::VEC3 fric;
        impulse.x = pObj->mVel.x - (dot - zero) * n.x;
        impulse.y = pObj->mVel.y - (dot - zero) * n.y;
        impulse.z = pObj->mVel.z - (dot - zero) * n.z;

        nw4r::math::VEC3Scale(&fric, &impulse, t);

        f32 dot2 = nw4r::math::VEC3Dot(&n, &pObj->mVel);
        if (dot2 < zero) {
            f32 k = -dot2 * (1.0f + restitution);
            fric.x += n.x * k;
            fric.y += n.y * k;
            fric.z += n.z * k;
        }

        nw4r::math::VEC3Add(&pObj->mVel, &fric, &pObj->mVel);
    }
}
