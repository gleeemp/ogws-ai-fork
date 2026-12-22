#include <Pack/RPUtility.h>

#include <egg/geom/eggPlane.h>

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
    f32 unk1C;                 // at 0x1C
    f32 unk20;                 // at 0x20
    f32 unk24;                 // at 0x24
    u8 pad28[0x34 - 0x28];     // at 0x28
    EGG::Vector3f unk34[3];    // at 0x34
    u8 pad58[0x64 - 0x58];     // at 0x58
    f32 unk64;                 // at 0x64
    u8 pad68[0x6C - 0x68];     // at 0x68
    f32 unk6C;                 // at 0x6C
    u8 pad70[0x80 - 0x70];     // at 0x70
    EGG::Matrix34f unk80;      // at 0x80
    EGG::Matrix34f unkB0;      // at 0xB0
    f32 unkE0;                 // at 0xE0
    f32 unkE4;                 // at 0xE4
    f32 unkE8;                 // at 0xE8
};

struct Unk801C5240_Bounds;

extern "C" const f32 lbl_804C1B88;

extern "C" void fn_801C4C38(Unk801C4FE0* pSelf, EGG::Vector3f* pOutA, EGG::Vector3f* pOutB,
                            const EGG::Vector3f* pVec1, const EGG::Vector3f* pVec2, f32 arg6,
                            f32 arg7, f32 arg8);

extern "C" void fn_801C4FB0(EGG::Vector3f* pOut, const EGG::Vector3f* pIn, f32 value) DECOMP_DONT_INLINE;

extern "C" void fn_801C3250(nw4r::math::VEC3* pOut, const nw4r::math::MTX34* pMtx,
                           const nw4r::math::VEC3* pVec);

extern "C" const f32 lbl_804C1B8C;
extern "C" const f32 lbl_804C1B90;
extern "C" const f32 lbl_804C1B94;

extern "C" EGG::Vector3f fn_801C32B4(const Unk801C5240_Bounds* pBounds);

/**
 * @brief Object holding three basis vectors and a reference vector
 */
/**
 * @brief Min/max vector pair // fabricated
 */
struct Unk801C5240_Bounds {
    EGG::Vector3f min; // at 0x0
    EGG::Vector3f max; // at 0xC
};

/**
 * @brief Per-element input for fn_801C5240 // fabricated
 */
struct Unk801C5240_Elem {
    EGG::Vector3f vec0; // at 0x0
    EGG::Vector3f vecC; // at 0xC
    f32 unk18;          // at 0x18
    f32 unk1C;          // at 0x1C
};

/**
 * @brief Per-element output for fn_801C5240 // fabricated
 */
struct Unk801C5240_Out {
    bool flag;             // at 0x0
    u8 pad1[3];            // at 0x1
    EGG::Vector3f vec4;    // at 0x4
    f32 unk10;             // at 0x10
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
    u8 padEC[0xFC - 0xEC];     // at 0xEC
    Unk801C5240_Bounds* mpFC;  // at 0xFC
    Unk801C5240_Bounds* mp100; // at 0x100
    Unk801C5240_Bounds* mp104; // at 0x104
};

// TODO(fork): 79.12% scheduling: the missing instructions are the nine frsp narrowings when
// storing the second matrix; all loads and stores otherwise match.
extern "C" void fn_801C5E38(Unk801C4B7C* pSelf) {
    pSelf->mMtx80(0, 0) = pSelf->mBasis[2].x;
    pSelf->mMtx80(1, 0) = pSelf->mBasis[2].y;
    pSelf->mMtx80(2, 0) = pSelf->mBasis[2].z;
    pSelf->mMtx80(0, 1) = pSelf->mBasis[1].x;
    pSelf->mMtx80(1, 1) = pSelf->mBasis[1].y;
    pSelf->mMtx80(2, 1) = pSelf->mBasis[1].z;
    pSelf->mMtx80(0, 2) = pSelf->mBasis[0].x;
    pSelf->mMtx80(1, 2) = pSelf->mBasis[0].y;
    pSelf->mMtx80(2, 2) = pSelf->mBasis[0].z;
    pSelf->mMtx80(0, 3) = EGG::Vector3f::zero.x;
    pSelf->mMtx80(1, 3) = EGG::Vector3f::zero.y;
    pSelf->mMtx80(2, 3) = EGG::Vector3f::zero.z;

    pSelf->mMtxB0(0, 0) = pSelf->mBasis[2].x;
    pSelf->mMtxB0(0, 1) = pSelf->mBasis[2].y;
    pSelf->mMtxB0(0, 2) = pSelf->mBasis[2].z;
    pSelf->mMtxB0(1, 0) = pSelf->mBasis[1].x;
    pSelf->mMtxB0(1, 1) = pSelf->mBasis[1].y;
    pSelf->mMtxB0(1, 2) = pSelf->mBasis[1].z;
    pSelf->mMtxB0(2, 0) = pSelf->mBasis[0].x;
    pSelf->mMtxB0(2, 1) = pSelf->mBasis[0].y;
    pSelf->mMtxB0(2, 2) = pSelf->mBasis[0].z;
    pSelf->mMtxB0(0, 3) = EGG::Vector3f::zero.x;
    pSelf->mMtxB0(1, 3) = EGG::Vector3f::zero.y;
    pSelf->mMtxB0(2, 3) = EGG::Vector3f::zero.z;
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
    EGG::Vector3f vecC;
    fn_801C3250(&vecC, &pSelf->mMtx80, &pSelf->mVecE0);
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
 * @brief Accumulates bounds and outputs over a list of elements
 *
 * @param pSelf Object holding the basis, matrices and bounds pointers
 * @param count Number of elements
 * @param pElems Element inputs
 * @param pOut Output vectors receiving the three bounds centres
 * @param pOutElems Per-element outputs, or NULL
 * @param arg8 Enables the final sign adjustment
 */
// TODO(fork): 91.41% scheduling: loop structure and calls match; the twelve frsp narrowings of the
// second min/max store and the register allocation around them still differ.
extern "C" void fn_801C5240(Unk801C4B7C* pSelf, s32 count, Unk801C5240_Elem* pElems,
                            EGG::Vector3f* pOut, Unk801C5240_Out* pOutElems, s32 arg8) {
    Unk801C5240_Bounds* pBounds = pSelf->mpFC;
    pBounds->max = EGG::Vector3f::zero;
    pBounds->min = EGG::Vector3f::zero;

    pBounds = pSelf->mp100;
    pBounds->max = EGG::Vector3f::zero;
    pBounds->min = EGG::Vector3f::zero;

    pBounds = pSelf->mp104;
    pBounds->max = EGG::Vector3f::zero;
    pBounds->min = EGG::Vector3f::zero;

    for (s32 i = 0; i < count; i++) {
        EGG::Vector3f vecA = pElems->vecC * pElems->unk18;
        Unk801C5240_Bounds* boundsFC = pSelf->mpFC;

        if (vecA.x < boundsFC->min.x) {
            boundsFC->min.x = vecA.x;
        }
        if (vecA.y < boundsFC->min.y) {
            boundsFC->min.y = vecA.y;
        }
        if (vecA.z < boundsFC->min.z) {
            boundsFC->min.z = vecA.z;
        }
        if (vecA.x > boundsFC->max.x) {
            boundsFC->max.x = vecA.x;
        }
        if (vecA.y > boundsFC->max.y) {
            boundsFC->max.y = vecA.y;
        }
        if (vecA.z > boundsFC->max.z) {
            boundsFC->max.z = vecA.z;
        }

        if (pSelf->unk1C.dot(pElems->vecC) >= lbl_804C1B90) {
            if (pOutElems != NULL) {
                pOutElems->flag = false;
            }
        } else {
            EGG::Vector3f vecAQ = EGG::Vector3f::zero;
            EGG::Vector3f vecAR = EGG::Vector3f::zero;
            EGG::Plane3f plane(pElems->vecC, EGG::Vector3f::zero);
            EGG::Vector3f vecProj = plane.project(pSelf->unk1C);

            s32 result = fn_801C507C(pSelf, &pElems->vecC, NULL);
            EGG::Vector3f vecB = -pElems->vecC;
            EGG::Vector3f vecC2 = vecB * pSelf->unk6C;
            EGG::Vector3f vecD;
            fn_801C3250(&vecD, &pSelf->mMtx80, &pSelf->mVecE0);
            EGG::Vector3f vecE2 = vecD.cross(vecC2);
            EGG::Vector3f vecF = vecProj + vecE2;
            f32 lenF = vecF.length();
            EGG::Vector3f vecG = pElems->vecC * pSelf->unk1C.dot(pElems->vecC);
            EGG::Vector3f vecH = -vecG;
            EGG::Vector3f vecI = -pElems->vecC;
            f32 lenH = vecH.length();
            f32 scale = (lbl_804C1B8C + pElems->vec0.x) * -lenH /
                        (lbl_804C1B8C / pSelf->unk64 + lbl_804C1B90);
            f32 elemComp = pElems->vec0.y;
            if (result == 1) {
                elemComp = pElems->vec0.z;
            }

            EGG::Vector3f vecJ = EGG::Vector3f::zero;
            if (result == 2) {
                vecJ = vecProj;
            } else {
                vecJ = vecF;
            }
            vecJ.normalise();
            EGG::Vector3f vecK = vecI * scale;
            EGG::Vector3f vecL = vecJ * elemComp;
            EGG::Vector3f vecM = vecL * scale;
            EGG::Vector3f vecN = vecK + vecM;
            EGG::Vector3f vecO;
            fn_801C4FB0(&vecO, &vecN, pSelf->unk64);
            EGG::Vector3f vecP = vecC2.cross(vecN);
            EGG::Vector3f vecQ;
            fn_801C4FB0(&vecQ, &vecP, pSelf->mVecE0.z);
            EGG::Vector3f vecR = plane.project(vecO);
            f32 denom = vecR.length();
            if (denom <= lbl_804C1B88) {
                denom = lbl_804C1B88;
            }
            if (result == 2) {
                vecQ *= lbl_804C1B94;
            }
            EGG::Vector3f vecS;
            fn_801C3250(&vecS, &pSelf->mMtxB0, &vecQ);

            if (result == 2) {
                EGG::Vector3f vecT = pSelf->unk1C + vecO;
                EGG::Vector3f vecU = plane.project(vecT);
                if (vecProj.dot(vecU) < lbl_804C1B90) {
                    EGG::Vector3f vecV = -vecProj;
                    EGG::Vector3f vecW = vecV * vecO.dot(pElems->vecC);
                    vecO = vecV + vecW;
                    EGG::Vector3f vecR2 = plane.project(vecO);
                    vecS *= vecR2.length() / denom;
                }
            }

            if (result == 1) {
                EGG::Vector3f vecY = vecQ.cross(vecC2);
                EGG::Vector3f vecZ = vecO + vecY;
                vecZ = plane.project(vecZ);
                f32 lenZ = vecZ.length();
                if (lenZ > lenF) {
                    if (lenZ <= lbl_804C1B88) {
                        EGG::Vector3f vecAB = -vecProj;
                        EGG::Vector3f vecAC = vecAB * vecO.dot(pElems->vecC);
                        vecO = vecAB + vecAC;
                        EGG::Vector3f vecAE = plane.project(vecO);
                        vecS *= vecAE.length() / denom;
                    } else {
                        EGG::Vector3f vecAF = plane.project(vecO);
                        vecO -= vecAF * (lbl_804C1B8C - lenF / lenZ);
                        EGG::Vector3f vecAI = plane.project(vecO);
                        vecS *= vecAI.length() / denom;
                    }
                }
            }

            EGG::Vector3f vecAJ;
            fn_801C3250(&vecAJ, &pSelf->mMtxB0, &pElems->vecC);
            EGG::Vector3f vecAK = vecAJ * pSelf->mVecE0.dot(vecAJ);

            if (result == 0) {
                EGG::Vector3f vecAL = pElems->vecC * pSelf->unk1C.dot(pElems->vecC);
                EGG::Vector3f vecAM = vecAL - pSelf->unk1C;
                vecO += vecAM;
                vecS = vecAK - pSelf->mVecE0;
            }

            EGG::Vector3f vecAP = vecAK;
            f32 lenAP = vecAP.normalise();
            if (lenAP <= pElems->unk1C) {
                vecAQ -= vecAK;
            } else {
                vecAQ -= vecAP * pElems->unk1C;
            }
            vecAR += vecO;
            vecAQ += vecS;

            Unk801C5240_Bounds* bounds100 = pSelf->mp100;
            if (vecAR.x < bounds100->min.x) {
                bounds100->min.x = vecAR.x;
            }
            if (vecAR.y < bounds100->min.y) {
                bounds100->min.y = vecAR.y;
            }
            if (vecAR.z < bounds100->min.z) {
                bounds100->min.z = vecAR.z;
            }
            if (vecAR.x > bounds100->max.x) {
                bounds100->max.x = vecAR.x;
            }
            if (vecAR.y > bounds100->max.y) {
                bounds100->max.y = vecAR.y;
            }
            if (vecAR.z > bounds100->max.z) {
                bounds100->max.z = vecAR.z;
            }

            Unk801C5240_Bounds* bounds104 = pSelf->mp104;
            if (vecAQ.x < bounds104->min.x) {
                bounds104->min.x = vecAQ.x;
            }
            if (vecAQ.y < bounds104->min.y) {
                bounds104->min.y = vecAQ.y;
            }
            if (vecAQ.z < bounds104->min.z) {
                bounds104->min.z = vecAQ.z;
            }
            if (vecAQ.x > bounds104->max.x) {
                bounds104->max.x = vecAQ.x;
            }
            if (vecAQ.y > bounds104->max.y) {
                bounds104->max.y = vecAQ.y;
            }
            if (vecAQ.z > bounds104->max.z) {
                bounds104->max.z = vecAQ.z;
            }

            if (pOutElems != NULL) {
                pOutElems->flag = true;
                EGG::Vector3f vecAU = pSelf->unk10 + vecC2;
                pOutElems->vec4 = vecAU;
                pOutElems->unk10 = pSelf->unk64 * vecAU.length();
            }
        }

        pElems++;
        pOutElems++;
    }

    EGG::Vector3f center1 = fn_801C32B4(pSelf->mpFC);
    pOut[0] = center1;
    EGG::Vector3f center2 = fn_801C32B4(pSelf->mp100);
    pOut[1] = center2;
    EGG::Vector3f center3 = fn_801C32B4(pSelf->mp104);
    pOut[2] = center3;

    if (arg8 != 0) {
        f32 sum = pSelf->unk1C.y + pOut[1].y;
        if (sum > lbl_804C1B90 && sum <= pSelf->unk68) {
            pOut[1].y = -pSelf->unk1C.y;
        }
    }
}


/**
 * @brief Computes the cross product of a transformed reference vector with another vector
 *
 * @param pObj Object holding the basis and reference vector
 * @param rOther Other vector
 * @return Cross product
 *
 * TODO(fork): 82.98% scheduling: the 12 loads and the 12 stores match retail, but mwcc keeps the
 * prologue register saves ahead of them where retail interleaves each save with a load.
 */
extern "C" EGG::Vector3f fn_801C4B7C(Unk801C4B7C* pObj, const EGG::Vector3f& rOther) {
    f32 t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;

    EGG::Matrix34f mtx;
    EGG::Vector3f vec;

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

    fn_801C3250(&vec, &mtx, &pObj->mVecE0);
    return vec.cross(rOther);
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
// TODO(fork): 94.96% scheduling: only the nine frsp narrowings in the second matrix build and the
// epsilon-test materialisation differ; every call, load and store otherwise matches.
extern "C" void fn_801C4C38(Unk801C4FE0* pSelf, EGG::Vector3f* pOutA, EGG::Vector3f* pOutB,
                            const EGG::Vector3f* pVec1, const EGG::Vector3f* pVec2, f32 arg6,
                            f32 arg7, f32 arg8) {
    EGG::Vector3f vecA = pSelf->unk10 - *pVec1;
    vecA.normalise();
    EGG::Vector3f vecC = vecA;
    vecA *= pSelf->unk6C;
    EGG::Vector3f vecB = *pVec2;
    vecB.normalise();

    bool isNearZero = vecB.squaredLength() <= 0.00000011920929f;
    if (isNearZero) {
        EGG::Vector3f vecD = vecC * pVec2->dot(vecC);
        EGG::Vector3f vecE = vecB * vecD.dot(vecB);
        EGG::Vector3f vecF = vecD - vecE;
        EGG::Vector3f vecG = vecF * arg8;
        vecE += vecG;
        EGG::Vector3f vecI = vecE * arg6;
        EGG::Vector3f vecJ;
        fn_801C4FB0(&vecJ, &vecI, pSelf->unk64);
        *pOutA = vecJ;

        EGG::Vector3f vecK = *pVec2 - vecD;
        vecK *= arg7;

        pSelf->unk80(0, 0) = pSelf->unk34[2].x;
        pSelf->unk80(1, 0) = pSelf->unk34[2].y;
        pSelf->unk80(2, 0) = pSelf->unk34[2].z;
        pSelf->unk80(0, 1) = pSelf->unk34[1].x;
        pSelf->unk80(1, 1) = pSelf->unk34[1].y;
        pSelf->unk80(2, 1) = pSelf->unk34[1].z;
        pSelf->unk80(0, 2) = pSelf->unk34[0].x;
        pSelf->unk80(1, 2) = pSelf->unk34[0].y;
        pSelf->unk80(2, 2) = pSelf->unk34[0].z;
        pSelf->unk80(0, 3) = EGG::Vector3f::zero.x;
        pSelf->unk80(1, 3) = EGG::Vector3f::zero.y;
        pSelf->unk80(2, 3) = EGG::Vector3f::zero.z;

        pSelf->unkB0(0, 0) = pSelf->unk34[2].x;
        pSelf->unkB0(0, 1) = pSelf->unk34[2].y;
        pSelf->unkB0(0, 2) = pSelf->unk34[2].z;
        pSelf->unkB0(1, 0) = pSelf->unk34[1].x;
        pSelf->unkB0(1, 1) = pSelf->unk34[1].y;
        pSelf->unkB0(1, 2) = pSelf->unk34[1].z;
        pSelf->unkB0(2, 0) = pSelf->unk34[0].x;
        pSelf->unkB0(2, 1) = pSelf->unk34[0].y;
        pSelf->unkB0(2, 2) = pSelf->unk34[0].z;
        pSelf->unkB0(0, 3) = EGG::Vector3f::zero.x;
        pSelf->unkB0(1, 3) = EGG::Vector3f::zero.y;
        pSelf->unkB0(2, 3) = EGG::Vector3f::zero.z;

        EGG::Vector3f vecL;
        fn_801C3250(&vecL, &pSelf->unkB0, &vecK);
        EGG::Vector3f vecM = -vecA;
        EGG::Vector3f vecN;
        fn_801C3250(&vecN, &pSelf->unkB0, &vecM);
        EGG::Vector3f vecO = vecN.cross(vecL);
        EGG::Vector3f vecP;
        fn_801C4FB0(&vecP, &vecO, pSelf->unkE8);
        *pOutB = vecP;
    }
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
 * @brief Accumulates the two offsets computed by fn_801C4C38
 *
 * @param pSelf Target object
 */
extern "C" void fn_801C4FE0(Unk801C4FE0* pSelf, const EGG::Vector3f* pVec1,
                            const EGG::Vector3f* pVec2, f32 arg4, f32 arg5, f32 arg6) {
    EGG::Vector3f vecB;
    EGG::Vector3f vecA;

    fn_801C4C38(pSelf, &vecB, &vecA, pVec1, pVec2, arg4, arg5, arg6);

    pSelf->unk1C += vecB.x;
    pSelf->unk20 += vecB.y;
    pSelf->unk24 += vecB.z;
    pSelf->unkE0 += vecA.x;
    pSelf->unkE4 += vecA.y;
    pSelf->unkE8 += vecA.z;
}
