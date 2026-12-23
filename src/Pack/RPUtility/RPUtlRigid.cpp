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
    rOut.z = t.w * -rQuat.z +
             (t.z * rQuat.w + (t.x * -rQuat.y - t.y * -rQuat.x));
    rOut.y = t.w * -rQuat.y +
             (t.z * -rQuat.x + (-t.x * -rQuat.z + t.y * rQuat.w));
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
 * @brief Calculates the inverse inertia of the specified rigid body
 *
 * @param pObj Rigid body
 * @param pDest[out] Destination matrix
 */
// TODO(fork): 89.03% registers: the instruction sequence matches retail, only
// the FPR numbers differ.
extern "C" void fn_801BAAF4(Unk801B9EC0* pObj, f32 (*pDest)[4]) {
    f32 t0 = pObj->mVec80.x * pObj->mMtx33.m[0][0] +
             pObj->mVec80.y * pObj->mMtx33.m[0][1] +
             pObj->mVec80.z * pObj->mMtx33.m[0][2];
    f32 t1 = pObj->mVec80.y * pObj->mMtx33.m[1][0] +
             pObj->mVec80.y * pObj->mMtx33.m[1][1] +
             pObj->mVec80.z * pObj->mMtx33.m[1][2];
    f32 t2 = pObj->mVec80.z * pObj->mMtx33.m[2][0] +
             pObj->mVec80.y * pObj->mMtx33.m[2][1] +
             pObj->mVec80.z * pObj->mMtx33.m[2][2];

    pDest[0][3] = 1.0f;
    pDest[0][0] = 0.5f * t0;
    pDest[0][1] = 0.5f * t1;
    pDest[0][2] = 0.5f * t2;
}

/**
 * @brief Builds the transformation matrix of the specified rigid body
 *
 * @param pObj Rigid body
 * @param[out] pMtx Output matrix
 */
// TODO(fork): 60.07% registers: the prologue saves are hoisted and the rotate
// block's FPR allocation differs.
extern "C" void fn_801BA9DC(Unk801B9EC0* pObj, Mtx* pMtx) {
    nw4r::math::VEC3 offset;

    RotateByQuat(pObj->mQuatA4, pObj->mVecB4, offset);

    PSMTXQuat(*pMtx, &pObj->mQuatA4);

    f32 x = pObj->mVec68.x + offset.x;
    f32 y = pObj->mVec68.y + offset.y;
    f32 z = pObj->mVec68.z + offset.z;

    (*pMtx)[0][3] = x;
    (*pMtx)[1][3] = y;
    (*pMtx)[2][3] = z;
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
 * @brief Interpolates the orientation and position of the specified rigid
 * body towards the specified matrix
 *
 * @param pObj Rigid body
 * @param[out] pOut Output matrix
 * @param t Interpolation factor
 * @param pIn Target matrix
 */
// TODO(fork): 95.37% registers: the frame and instruction sequence match, only
// the FPR allocation inside the rotate block differs.
extern "C" void fn_801BA758(Unk801B9EC0* pObj, Mtx* pOut, f32 t,
                            const Mtx* pIn) {
    nw4r::math::VEC3 offset;

    RotateByQuat(pObj->mQuatA4, pObj->mVecB4, offset);

    Quaternion quat;
    C_QUATMtx(&quat, *pIn);
    C_QUATSlerp(&quat, &pObj->mQuatA4, &pObj->mQuatA4, t);
    PSMTXQuat(*pOut, &pObj->mQuatA4);

    nw4r::math::VEC3 out(pObj->mVec68.x + offset.x,
                         pObj->mVec68.y + offset.y,
                         pObj->mVec68.z + offset.z);
    nw4r::math::VEC3 pos((*pIn)[0][3], (*pIn)[1][3], (*pIn)[2][3]);
    BlendVec(&pos, pos, out, t);

    (*pOut)[0][3] = pos.x;
    (*pOut)[1][3] = pos.y;
    (*pOut)[2][3] = pos.z;

    pObj->mVec68.x = pos.x - offset.x;
    pObj->mVec68.y = pos.y - offset.y;
    pObj->mVec68.z = pos.z - offset.z;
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
 * @brief Applies a collision response to the specified rigid body
 *
 * @param pObj Rigid body
 * @param pA Contact position
 * @param linearScale Scale of the linear response
 * @param angularScale Scale of the angular response
 * @param pB Contact velocity
 */
// TODO(fork): 97.16% registers: instruction schedule matches, FPR allocation differs.
extern "C" void fn_801BA41C(Unk801B9EC0* pObj, const nw4r::math::VEC3* pA,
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
            pObj->mVec8C.x += linearScale * v.x;
            pObj->mVec8C.y += linearScale * v.y;
            pObj->mVec8C.z += linearScale * v.z;
        }

        if (angularScale > 0.0f) {
            v.x = pB->x - v.x;
            v.y = pB->y - v.y;
            v.z = pB->z - v.z;

            pObj->mVec98.x += angularScale * (v.y * n.z - v.z * n.y);
            pObj->mVec98.y += angularScale * (v.z * n.x - v.x * n.z);
            pObj->mVec98.z += angularScale * (v.x * n.y - v.y * n.x);
        }
    } else {
        pObj->mVec8C.x += linearScale * pB->x;
        pObj->mVec8C.y += linearScale * pB->y;
        pObj->mVec8C.z += linearScale * pB->z;
    }
}

// TODO(fork): 75.53% registers: FPR allocation and the vtable call's
// argument register differ from retail.
/**
 * @brief Resolves a collision at a point of the specified rigid body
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
extern "C" void fn_801B9EC0(Unk801B9EC0* pObj, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB, f32 restitution,
                           f32 friction, f32 scale, f32 spinA, f32 spinB) {
    f32 len = PSVECMag((Vec*)pA);
    if (!(len > 0.0f)) {
        return;
    }

    nw4r::math::VEC3 n;
    nw4r::math::VEC3Scale(&n, pA, 1.0f / len);

    f32 dot = nw4r::math::VEC3Dot(&n, &pObj->mVec74);

    nw4r::math::VEC3 v;
    v.x = dot * n.x - pObj->mVec74.x;
    v.y = dot * n.y - pObj->mVec74.y;
    v.z = dot * n.z - pObj->mVec74.z;

    pObj->mVec8C.x += v.x * friction;
    pObj->mVec8C.y += v.y * friction;
    pObj->mVec8C.z += v.z * friction;

    f32 d = -nw4r::math::VEC3Dot(&n, &pObj->mVec74);
    if (d <= 0.0f) {
        return;
    }

    f32 impulse = d * (1.0f + restitution);
    pObj->mVec8C.x += n.x * impulse;
    pObj->mVec8C.y += n.y * impulse;
    pObj->mVec8C.z += n.z * impulse;

    nw4r::math::VEC3 t;
    t.x = d * v.x * scale;
    t.y = d * v.y * scale;
    t.z = d * v.z * scale;

    nw4r::math::VEC3 u;
    Quaternion r;
    ((Unk801BAB70_Iface*)pObj)->vfn_0x24((nw4r::math::VEC3*)&r);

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

        pObj->mVec8C.x += u.x * a;
        pObj->mVec8C.y += u.y * a;
        pObj->mVec8C.z += u.z * a;

        t.x += u.x * b;
        t.y += u.y * b;
        t.z += u.z * b;
    }

    nw4r::math::VEC3 diff;
    diff.x = pB->x - pObj->mVec68.x;
    diff.y = pB->y - pObj->mVec68.y;
    diff.z = pB->z - pObj->mVec68.z;

    fn_801BA41C(pObj, &diff, 0.0f, 1.0f, &t);
}

/**
 * @brief Applies the specified impulse to the specified rigid body
 *
 * @param pObj Rigid body
 * @param pDelta Impulse direction and magnitude
 * @param restitution Restitution factor
 * @param friction Friction factor
 * @param scale Scale applied to the position delta
 */
// TODO(fork): 93.10% registers: the instruction sequence matches retail, only
// the FPR allocation differs.
extern "C" void fn_801BA284(Unk801B9EC0* pObj, const nw4r::math::VEC3* pDelta,
                            f32 restitution, f32 friction, f32 scale) {
    pObj->mVec68.x += pDelta->x * scale;
    pObj->mVec68.y += pDelta->y * scale;
    pObj->mVec68.z += pDelta->z * scale;

    f32 mag = PSVECMag((const Vec*)pDelta);
    if (mag > 0.0f) {
        f32 t = friction - 1.0f;
        nw4r::math::VEC3 n;
        nw4r::math::VEC3Scale(&n, pDelta, 1.0f / mag);
        f32 dot = nw4r::math::VEC3Dot(&pObj->mVec74, &n);
        nw4r::math::VEC3 impulse;
        impulse.x = pObj->mVec74.x - dot * n.x;
        impulse.y = pObj->mVec74.y - dot * n.y;
        impulse.z = pObj->mVec74.z - dot * n.z;

        nw4r::math::VEC3 fric;
        nw4r::math::VEC3Scale(&fric, &impulse, t);

        f32 dot2 = nw4r::math::VEC3Dot(&pObj->mVec74, &n);
        if (dot2 < 0.0f) {
            f32 k = -dot2 * (1.0f + restitution);
            fric.x += n.x * k;
            fric.y += n.y * k;
            fric.z += n.z * k;
        }

        nw4r::math::VEC3Add(&pObj->mVec74, &fric, &pObj->mVec74);
    }
}
