#include <Pack/RPUtility/RPSportsUtlModelRigid.h>
#include <egg/geom/eggPlane.h>
#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>

/**
 * @brief Three-component vector
 */
struct Unk801C4FB0_Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Object whose accumulated positions fn_801C4FE0 updates
 */
struct Unk801C4FE0 {
    u8 pad00[0x10];            // at 0x00
    EGG::Vector3f unk10;       // at 0x10
    EGG::Vector3f unk1C;       // at 0x1C
    u8 pad28[0x34 - 0x28];     // at 0x28
    EGG::Vector3f unk34[3];    // at 0x34
    u8 pad58[0x64 - 0x58];     // at 0x58
    f32 unk64;                 // at 0x64
    f32 unk68;                 // at 0x68
    f32 unk6C;                 // at 0x6C
    f32 unk70;                 // at 0x70 position tolerance of IsAtRest
    f32 unk74;                 // at 0x74
    f32 unk78;                 // at 0x78
    u8 pad7C[0x80 - 0x7C];     // at 0x7C
    EGG::Matrix34f unk80;      // at 0x80
    EGG::Matrix34f unkB0;      // at 0xB0
    EGG::Vector3f unkE0;       // at 0xE0
    f32 unkEC;                 // at 0xEC
    EGG::Vector3f unkF0;       // at 0xF0
};

struct Unk801C5240_Bounds;

extern "C" void fn_801C4C38(Unk801C4FE0* pSelf, EGG::Vector3f* pOutA, EGG::Vector3f* pOutB,
                            const EGG::Vector3f* pVec1, const EGG::Vector3f* pVec2, f32 arg6,
                            f32 arg7, f32 arg8);

extern "C" void fn_801C4FB0(EGG::Vector3f* pOut, const EGG::Vector3f* pIn, f32 value) DECOMP_DONT_INLINE;

extern "C" EGG::Vector3f fn_801C3250(const EGG::Matrix34f& rMtx, const EGG::Vector3f& rVec);

extern "C" EGG::Vector3f fn_801C32B4(const Unk801C5240_Bounds* pBounds);

/**
 * @brief Object holding three basis vectors and a reference vector
 */
/**
 * @brief Accumulator of 3D offsets: per-axis most negative and most positive value
 */
struct Unk801C5240_Bounds {
    void Reset() {
        mMin = mMax = EGG::Vector3f::zero;
    }

    void Extend(const EGG::Vector3f& rVec) {
        if (rVec.x < mMin.x) {
            mMin.x = rVec.x;
        }
        if (rVec.y < mMin.y) {
            mMin.y = rVec.y;
        }
        if (rVec.z < mMin.z) {
            mMin.z = rVec.z;
        }
        if (rVec.x > mMax.x) {
            mMax.x = rVec.x;
        }
        if (rVec.y > mMax.y) {
            mMax.y = rVec.y;
        }
        if (rVec.z > mMax.z) {
            mMax.z = rVec.z;
        }
    }

    EGG::Vector3f mMin; // at 0x0 min(0, values)
    EGG::Vector3f mMax; // at 0xC max(0, values)
};

/**
 * @brief Per-element input for fn_801C5240 // fabricated
 */
struct Unk801C5240_Elem {
    EGG::Vector3f mParam; // at 0x0 restitution, friction, friction while sliding
    EGG::Vector3f mPoint; // at 0xC contact normal
    f32 mDepth;           // at 0x18
    f32 mSpinLimit;       // at 0x1C
};

/**
 * @brief Per-element output for fn_801C5240 // fabricated
 */
struct Unk801C5240_Out {
    bool mHit;          // at 0x0
    u8 pad1[3];         // at 0x1
    EGG::Vector3f mPos; // at 0x4
    f32 mSpeed;         // at 0x10
};

/**
 * @brief Position, velocity and angular velocity change from a collision
 */
struct SphereImpulse {
    EGG::Vector3f mPos;    // at 0x0
    EGG::Vector3f mVel;    // at 0xC
    EGG::Vector3f mAngVel; // at 0x18
};

struct Unk801C4B7C {
    u8 pad00[0x10];            // at 0x00
    EGG::Vector3f unk10;       // at 0x10
    EGG::Vector3f unk1C;       // at 0x1C
    u8 pad28[0x34 - 0x28];     // at 0x28
    EGG::Vector3f mBasis[3];   // at 0x34
    u8 pad58[0x64 - 0x58];     // at 0x58
    f32 unk64;                 // at 0x64
    f32 unk68;                 // at 0x68
    f32 unk6C;                 // at 0x6C
    u8 pad70[0x74 - 0x70];     // at 0x70
    f32 unk74;                 // at 0x74
    u8 pad78[0x80 - 0x78];     // at 0x78
    EGG::Matrix34f mMtx80;     // at 0x80
    EGG::Matrix34f mMtxB0;     // at 0xB0
    EGG::Vector3f mVecE0;      // at 0xE0
    f32 unkEC;                 // at 0xEC inertia
    EGG::Vector3f unkF0;       // at 0xF0 previous position
    Unk801C5240_Bounds* mpContactA; // at 0xFC position push-outs of a step
    Unk801C5240_Bounds* mpContactB; // at 0x100 velocity changes of a step
    Unk801C5240_Bounds* mpContactC; // at 0x104 angular velocity changes of a step
};

extern "C" int fn_801C507C(Unk801C4B7C* pSelf, const EGG::Vector3f* pVec, EGG::Vector3f* pOut);

/**
 * @brief Whether a vector is too short to normalise
 *
 * @param rVec Vector to test
 */
static inline bool IsTiny(const EGG::Vector3f& rVec) {
    return rVec.squaredLength() <= 0.00000011920929f;
}

/**
 * @brief Whether the sphere is at rest: its speeds under the rest speed
 *
 * @param pSelf Sphere state
 * @param checkMoved Also require the position to have barely moved
 */
static inline bool IsAtRest(const Unk801C4FE0* pSelf, bool checkMoved) {
    if (pSelf->unk1C.length() > pSelf->unk74) {
        return false;
    }
    if (pSelf->unkE0.length() > pSelf->unk74 / pSelf->unk64) {
        return false;
    }
    if (!checkMoved) {
        return true;
    }
    EGG::Vector3f moved = pSelf->unkF0 - pSelf->unk10;
    if (moved.length() > pSelf->unk70) {
        return false;
    }
    return true;
}

RPSportsUtlModelRigid::RPSportsUtlModelRigid(const Param& rParam) {
    mParam = rParam;
    mSpin = EGG::Vector3f::zero;
    mInertia = 0.4f * mParam.mMass * mParam.mRadius * mParam.mRadius;

    mPos = EGG::Vector3f::zero;
    mVec1C = EGG::Vector3f::zero;
    mAxisX = EGG::Vector3f(1.0f, 0.0f, 0.0f);
    mAxisY = EGG::Vector3f(0.0f, 1.0f, 0.0f);
    mAxisZ = EGG::Vector3f(0.0f, 0.0f, 1.0f);

    mRotation.setBase(0, mAxisX);
    mRotation.setBase(1, mAxisY);
    mRotation.setBase(2, mAxisZ);
    mRotation.setTranslation(EGG::Vector3f::zero);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            mRotationInv(i, j) = mRotation(j, i);
        }
    }
    mRotationInv.setTranslation(EGG::Vector3f::zero);

    mpUnkFC = new History;
    mpUnk100 = new History;
    mpUnk104 = new History;
}

/**
 * @brief Advances the sphere one step, spinning its basis and rebuilding both matrices
 *
 * @param pSelf Sphere state
 */
extern "C" void fn_801C5F04(Unk801C4FE0* pSelf) {
    pSelf->unkF0 = pSelf->unk10;
    if (IsAtRest(pSelf, false)) {
        pSelf->unk1C = EGG::Vector3f::zero;
        pSelf->unkE0 = EGG::Vector3f::zero;
    }
    pSelf->unk1C -= pSelf->unk1C * pSelf->unk78;
    pSelf->unkE0 -= pSelf->unkE0 * pSelf->unk78;
    pSelf->unk1C.y -= pSelf->unk68;
    pSelf->unk10 += pSelf->unk1C;

    EGG::Matrix34f mtx;
    mtx(0, 0) = pSelf->unk34[2].x;
    mtx(1, 0) = pSelf->unk34[2].y;
    mtx(2, 0) = pSelf->unk34[2].z;
    mtx(0, 1) = pSelf->unk34[1].x;
    mtx(1, 1) = pSelf->unk34[1].y;
    mtx(2, 1) = pSelf->unk34[1].z;
    mtx(0, 2) = pSelf->unk34[0].x;
    mtx(1, 2) = pSelf->unk34[0].y;
    mtx(2, 2) = pSelf->unk34[0].z;
    EGG::Vector3f axis = fn_801C3250(mtx, pSelf->unkE0);
    f32 angle = axis.normalise();
    if (angle > 0.00000011920929f) {
        EGG::Matrix34f rot;
        rot.setAxisRotation(axis, angle);
        EGG::Vector3f x;
        EGG::Vector3f y;
        EGG::Vector3f z;
        x = fn_801C3250(rot, pSelf->unk34[2]);
        y = fn_801C3250(rot, pSelf->unk34[1]);
        z = fn_801C3250(rot, pSelf->unk34[0]);

        z.normalise();
        if (IsTiny(z)) {
            z = pSelf->unk34[0];
        }
        y.normalise();
        if (IsTiny(y)) {
            y = pSelf->unk34[1];
        }
        x = y.cross(z);
        x.normalise();
        if (IsTiny(x)) {
            x = EGG::Vector3f(-z.z, 0.0f, z.x);
            x.normalise();
            y = z.cross(x);
            x = y.cross(z);
            x.normalise();
        } else {
            y = z.cross(x);
        }

        pSelf->unk34[2] = x;
        pSelf->unk34[1] = y;
        pSelf->unk34[0] = z;
    }

    pSelf->unk80.setBase(0, pSelf->unk34[2]);
    pSelf->unk80.setBase(1, pSelf->unk34[1]);
    pSelf->unk80.setBase(2, pSelf->unk34[0]);
    pSelf->unk80.setTranslation(EGG::Vector3f::zero);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pSelf->unkB0(i, j) = pSelf->unk80(j, i);
        }
    }
    pSelf->unkB0.setTranslation(EGG::Vector3f::zero);
}

extern "C" void fn_801C5E38(Unk801C4B7C* pSelf) {
    pSelf->mMtx80.setBase(0, pSelf->mBasis[2]);
    pSelf->mMtx80.setBase(1, pSelf->mBasis[1]);
    pSelf->mMtx80.setBase(2, pSelf->mBasis[0]);
    pSelf->mMtx80.setTranslation(EGG::Vector3f::zero);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pSelf->mMtxB0(i, j) = pSelf->mMtx80(j, i);
        }
    }
    pSelf->mMtxB0.setTranslation(EGG::Vector3f::zero);
}

/**
 * @brief Accumulates bounds and outputs over a list of elements
 *
 * @param pSelf Object holding the basis, matrices and bounds pointers
 * @param count Number of elements
 * @param pElems Element inputs
 * @param pOut Output vectors receiving the three bounds centres
 * @param pOutElems Per-element outputs, or NULL
 * @param arg8 Enables the final sign adjustment
 */
extern "C" void fn_801C5240(Unk801C4B7C* pSelf, s32 count, Unk801C5240_Elem* pElems,
                            SphereImpulse* pImpulse, Unk801C5240_Out* pOutElems, s32 arg8) {
    pSelf->mpContactA->Reset();
    pSelf->mpContactB->Reset();
    pSelf->mpContactC->Reset();
    f32 zero = 0.0f;
    Unk801C5240_Elem* pElem = pElems;
    Unk801C5240_Out* pOutElem = pOutElems;

    for (s32 i = 0; i < count; pElem++, pOutElem++, i++) {
        pSelf->mpContactA->Extend(pElem->mPoint * pElem->mDepth);

        if (pSelf->unk1C.dot(pElem->mPoint) < 0.0f) {
            EGG::Vector3f dVelSum = EGG::Vector3f::zero;
            EGG::Vector3f dAngVelSum = EGG::Vector3f::zero;
            EGG::Plane3f plane(pElem->mPoint, EGG::Vector3f::zero);
            EGG::Vector3f linear = plane.project(pSelf->unk1C);
            s32 contact = fn_801C507C(pSelf, &pElem->mPoint, NULL);
            EGG::Vector3f arm = -pElem->mPoint * pSelf->unk6C;
            EGG::Vector3f angVel = fn_801C3250(pSelf->mMtx80, pSelf->mVecE0);
            EGG::Vector3f spin = angVel.cross(arm);
            f32 spinSpeed = spin.length();
            EGG::Vector3f contactVel = linear + spin;
            f32 contactSpeed = contactVel.length();
            EGG::Vector3f normalVel = pElem->mPoint * pSelf->unk1C.dot(pElem->mPoint);
            EGG::Vector3f relNormalVel = -normalVel;
            EGG::Vector3f normal = -pElem->mPoint;
            f32 impulse = (1.0f + pElem->mParam.x) * -relNormalVel.length() /
                          (1.0f / pSelf->unk64 + zero);
            f32 friction = pElem->mParam.y;
            if (contact == 1) {
                friction = pElem->mParam.z;
            }
            EGG::Vector3f slideDir = EGG::Vector3f::zero;
            if (contact == 2) {
                slideDir = linear;
            } else {
                slideDir = contactVel;
            }
            slideDir.normalise();
            EGG::Vector3f linImpulse = normal * impulse + slideDir * friction * impulse;
            EGG::Vector3f dVel = linImpulse / pSelf->unk64;
            EGG::Vector3f dAngVel = arm.cross(linImpulse) / pSelf->unkEC;
            EGG::Vector3f slideVel = plane.project(dVel);
            f32 slide = slideVel.length();
            if (slide <= 0.00000011920929f) {
                slide = 0.00000011920929f;
            }
            if (contact == 2) {
                dAngVel *= -0.4f;
            }
            EGG::Vector3f dAngVelLocal = fn_801C3250(pSelf->mMtxB0, dAngVel);
            if (contact == 2) {
                EGG::Vector3f newVel = plane.project(pSelf->unk1C + dVel);
                if (linear.dot(newVel) < 0.0f) {
                    dVel = -linear + pElem->mPoint * dVel.dot(pElem->mPoint);
                    dAngVelLocal *= plane.project(dVel).length() / slide;
                }
            }
            if (contact == 1) {
                EGG::Vector3f surfVel = dVel + dAngVel.cross(arm);
                surfVel = plane.project(surfVel);
                f32 surfSpeed = surfVel.length();
                if (surfSpeed > contactSpeed) {
                    if (surfSpeed <= 0.00000011920929f) {
                        dVel = -linear + pElem->mPoint * dVel.dot(pElem->mPoint);
                        dAngVelLocal *= plane.project(dVel).length() / slide;
                    } else {
                        EGG::Vector3f dVelSlide = plane.project(dVel);
                        dVel -= dVelSlide * (1.0f - contactSpeed / surfSpeed);
                        dAngVelLocal *= plane.project(dVel).length() / slide;
                    }
                }
            }
            EGG::Vector3f normalLocal = fn_801C3250(pSelf->mMtxB0, pElem->mPoint);
            EGG::Vector3f normalSpin = normalLocal * pSelf->mVecE0.dot(normalLocal);
            if (contact == 0) {
                dVel += pElem->mPoint * pSelf->unk1C.dot(pElem->mPoint) - pSelf->unk1C;
                dAngVelLocal = normalSpin - pSelf->mVecE0;
            }
            EGG::Vector3f normalSpinDir = normalSpin;
            f32 normalSpinSpeed = normalSpinDir.normalise();
            if (normalSpinSpeed <= pElem->mSpinLimit) {
                dAngVelSum -= normalSpin;
            } else {
                dAngVelSum -= normalSpinDir * pElem->mSpinLimit;
            }
            dVelSum += dVel;
            dAngVelSum += dAngVelLocal;
            pSelf->mpContactB->Extend(dVelSum);
            pSelf->mpContactC->Extend(dAngVelSum);
            if (pOutElems != NULL) {
                pOutElem->mHit = true;
                pOutElem->mPos = pSelf->unk10 + arm;
                pOutElem->mSpeed = pSelf->unk64 * dVelSum.length();
            }
        } else if (pOutElems != NULL) {
            pOutElem->mHit = false;
        }
    }

    pImpulse->mPos = fn_801C32B4(pSelf->mpContactA);
    pImpulse->mVel = fn_801C32B4(pSelf->mpContactB);
    pImpulse->mAngVel = fn_801C32B4(pSelf->mpContactC);

    if (arg8 != 0) {
        f32 vy = pSelf->unk1C.y + pImpulse->mVel.y;
        if (vy > 0.0f && vy <= pSelf->unk68) {
            pImpulse->mVel.y = -pSelf->unk1C.y;
        }
    }
}

/**
 * @brief Projects a vector onto a plane and combines it with a transformed cross product
 *
 * @param pSelf Object holding the plane point, matrices and thresholds
 * @param pVec Vector defining the plane normal through the origin
 * @param pOut Combined vector output, or NULL
 * @return 0, 1 or 2 depending on the combined lengths against the threshold
 */
extern "C" int fn_801C507C(Unk801C4B7C* pSelf, const EGG::Vector3f* pVec, EGG::Vector3f* pOut) {
    EGG::Plane3f plane(*pVec, EGG::Vector3f::zero);
    EGG::Vector3f vecA = plane.project(pSelf->unk1C);
    EGG::Vector3f vecB = -(*pVec) * pSelf->unk6C;
    EGG::Vector3f vecC = fn_801C3250(pSelf->mMtx80, pSelf->mVecE0);
    EGG::Vector3f vecD = vecC.cross(vecB);
    EGG::Vector3f vecE = vecA + vecD;

    if (pOut != NULL) {
        *pOut = vecE;
    }

    f32 lenA = vecA.length();
    f32 lenD = vecD.length();
    if (lenA <= pSelf->unk74 && lenD <= pSelf->unk74) {
        return 0;
    } else {
        f32 lenE = vecE.length();
        if (lenA > pSelf->unk74 && lenD > pSelf->unk74 && lenE <= pSelf->unk74) {
            return 2;
        }
        return 1;
    }
}

/**
 * @brief Accumulates the two offsets computed by fn_801C4C38
 *
 * @param pSelf Target object
 */
extern "C" void fn_801C4FE0(Unk801C4FE0* pSelf, const EGG::Vector3f* pVec1,
                            const EGG::Vector3f* pVec2, f32 arg4, f32 arg5, f32 arg6) {
    EGG::Vector3f vecB;
    EGG::Vector3f vecA;

    fn_801C4C38(pSelf, &vecB, &vecA, pVec1, pVec2, arg4, arg5, arg6);

    pSelf->unk1C += vecB;
    pSelf->unkE0 += vecA;
}

/**
 * @brief Scales a vector by the reciprocal of the specified value
 *
 * @param pOut Output vector
 * @param pIn Input vector
 * @param value Value to divide by
 */
extern "C" void fn_801C4FB0(EGG::Vector3f* pOut, const EGG::Vector3f* pIn, f32 value) {
    f32 scale = 1.0f / value;

    f32 z = pIn->z * scale;
    f32 y = pIn->y * scale;
    f32 x = pIn->x * scale;

    pOut->z = z;
    pOut->x = x;
    pOut->y = y;
}

/**
 * @brief Computes two offset vectors from a reference direction
 *
 * @param pSelf Object holding the basis, matrices and scales
 * @param pOutA First output vector
 * @param pOutB Second output vector
 * @param pVec1 Reference vector subtracted from the object vector at 0x10
 * @param pVec2 Reference vector projected onto the normalised difference
 */
extern "C" void fn_801C4C38(Unk801C4FE0* pSelf, EGG::Vector3f* pOutA, EGG::Vector3f* pOutB,
                            const EGG::Vector3f* pVec1, const EGG::Vector3f* pVec2, f32 arg6,
                            f32 arg7, f32 arg8) {
    const EGG::Vector3f& rImp = *pVec2;
    EGG::Vector3f arm = pSelf->unk10 - *pVec1;
    arm.normalise();
    EGG::Vector3f normal = arm;
    arm *= pSelf->unk6C;
    EGG::Vector3f dir = *pVec2;
    dir.normalise();
    if (IsTiny(dir)) {
        return;
    }
    EGG::Vector3f normalPart = normal * rImp.dot(normal);
    EGG::Vector3f dirPart = dir * normalPart.dot(dir);
    dirPart += (normalPart - dirPart) * arg8;
    EGG::Vector3f product = dirPart * arg6;
    EGG::Vector3f divResult;
    fn_801C4FB0(&divResult, &product, pSelf->unk64);
    *pOutA = divResult;
    EGG::Vector3f tangent = rImp - normalPart;
    tangent *= arg7;
    const EGG::Matrix34f& rotT = pSelf->unkB0;
    pSelf->unk80.setBase(0, pSelf->unk34[2]);
    pSelf->unk80.setBase(1, pSelf->unk34[1]);
    pSelf->unk80.setBase(2, pSelf->unk34[0]);
    pSelf->unk80.setTranslation(EGG::Vector3f::zero);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pSelf->unkB0(i, j) = pSelf->unk80(j, i);
        }
    }
    pSelf->unkB0.setTranslation(EGG::Vector3f::zero);
    EGG::Vector3f tangentLocal = fn_801C3250(rotT, tangent);
    EGG::Vector3f armLocal = fn_801C3250(pSelf->unkB0, -arm);
    EGG::Vector3f cross = armLocal.cross(tangentLocal);
    EGG::Vector3f divResult2;
    fn_801C4FB0(&divResult2, &cross, pSelf->unkEC);
    *pOutB = divResult2;
}

/**
 * @brief Computes the cross product of a transformed reference vector with another vector
 *
 * @param pObj Object holding the basis and reference vector
 * @param rOther Other vector
 * @return Cross product
 */
extern "C" EGG::Vector3f fn_801C4B7C(const Unk801C4B7C* pObj, const EGG::Vector3f& rOther) {
    f32 t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;

    EGG::Matrix34f mtx;

    t11 = pObj->mBasis[2].x;
    t10 = pObj->mBasis[2].y;
    t9 = pObj->mBasis[2].z;
    t8 = pObj->mBasis[1].x;
    t7 = pObj->mBasis[1].y;
    t6 = pObj->mBasis[1].z;
    t5 = pObj->mBasis[0].x;
    t4 = pObj->mBasis[0].y;
    t3 = pObj->mBasis[0].z;
    t2 = EGG::Vector3f::zero.x;
    t1 = EGG::Vector3f::zero.y;
    t0 = EGG::Vector3f::zero.z;

    mtx(0, 0) = t11;
    mtx(1, 0) = t10;
    mtx(2, 0) = t9;
    mtx(0, 1) = t8;
    mtx(1, 1) = t7;
    mtx(2, 1) = t6;
    mtx(0, 2) = t5;
    mtx(1, 2) = t4;
    mtx(2, 2) = t3;
    mtx(0, 3) = t2;
    mtx(1, 3) = t1;
    mtx(2, 3) = t0;

    EGG::Vector3f vec = fn_801C3250(mtx, pObj->mVecE0);
    return vec.cross(rOther);
}
