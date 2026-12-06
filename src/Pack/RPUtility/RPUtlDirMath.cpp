#include <Pack/RPUtility.h>

#include <nw4r/math.h>

/**
 * @brief Extracts the translation and rotation (transposed) of a 3x4 matrix
 *
 * @param pTrans Output translation
 * @param pRot Output rotation matrix (transposed)
 * @param pMtx Input matrix
 */
extern "C" void fn_801BD8C0(nw4r::math::VEC3* pTrans, nw4r::math::MTX33* pRot,
                           const nw4r::math::MTX34* pMtx) {
    pTrans->x = pMtx->m[0][3];
    pTrans->y = pMtx->m[1][3];
    pTrans->z = pMtx->m[2][3];

    pRot->m[0][0] = pMtx->m[0][0];
    pRot->m[0][1] = pMtx->m[1][0];
    pRot->m[0][2] = pMtx->m[2][0];
    pRot->m[1][0] = pMtx->m[0][1];
    pRot->m[1][1] = pMtx->m[1][1];
    pRot->m[1][2] = pMtx->m[2][1];
    pRot->m[2][0] = pMtx->m[0][2];
    pRot->m[2][1] = pMtx->m[1][2];
    pRot->m[2][2] = pMtx->m[2][2];
}

/**
 * @brief Transforms a vector by a 3x3 matrix
 *
 * @param pOut Output vector
 * @param pMtx Matrix
 * @param pVec Input vector
 */
extern "C" void fn_801BD990(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX33* pMtx,
                           const nw4r::math::VEC3* pVec) {
    pOut->x = pMtx->m[0][0] * pVec->x + pMtx->m[0][1] * pVec->y +
              pMtx->m[0][2] * pVec->z;
    pOut->y = pMtx->m[1][0] * pVec->x + pMtx->m[1][1] * pVec->y +
              pMtx->m[1][2] * pVec->z;
    pOut->z = pMtx->m[2][0] * pVec->x + pMtx->m[2][1] * pVec->y +
              pMtx->m[2][2] * pVec->z;
}

/**
 * @brief Transforms a vector by the transpose of a 3x3 matrix
 *
 * @param pOut Output vector
 * @param pMtx Matrix
 * @param pVec Input vector
 */
extern "C" void fn_801BD9F4(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX33* pMtx,
                           const nw4r::math::VEC3* pVec) {
    pOut->x = pMtx->m[0][0] * pVec->x + pMtx->m[1][0] * pVec->y +
              pMtx->m[2][0] * pVec->z;
    pOut->y = pMtx->m[0][1] * pVec->x + pMtx->m[1][1] * pVec->y +
              pMtx->m[2][1] * pVec->z;
    pOut->z = pMtx->m[0][2] * pVec->x + pMtx->m[1][2] * pVec->y +
              pMtx->m[2][2] * pVec->z;
}

/**
 * @brief Builds a 3x4 matrix from a 3x3 rotation and a translation
 *
 * @param pOut Output matrix
 * @param pTrans Translation
 * @param pRot Rotation matrix
 */
extern "C" void fn_801BE098(nw4r::math::MTX34* pOut,
                           const nw4r::math::VEC3* pTrans,
                           const nw4r::math::MTX33* pRot) {
    pOut->m[0][0] = pRot->m[0][0];
    pOut->m[1][0] = pRot->m[0][1];
    pOut->m[2][0] = pRot->m[0][2];
    pOut->m[0][1] = pRot->m[1][0];
    pOut->m[1][1] = pRot->m[1][1];
    pOut->m[2][1] = pRot->m[1][2];
    pOut->m[0][2] = pRot->m[2][0];
    pOut->m[1][2] = pRot->m[2][1];
    pOut->m[2][2] = pRot->m[2][2];
    pOut->m[0][3] = pTrans->x;
    pOut->m[1][3] = pTrans->y;
    pOut->m[2][3] = pTrans->z;
}

/**
 * @brief Builds a 3x4 matrix from a scaled 3x3 rotation and a translation
 *
 * @param pOut Output matrix
 * @param pTrans Translation
 * @param pRot Rotation matrix
 * @param pScale Scale
 */
extern "C" void fn_801BE004(nw4r::math::MTX34* pOut,
                           const nw4r::math::VEC3* pTrans,
                           const nw4r::math::MTX33* pRot,
                           const nw4r::math::VEC3* pScale) {
    pOut->m[0][0] = pRot->m[0][0] * pScale->x;
    pOut->m[1][0] = pRot->m[0][1] * pScale->x;
    pOut->m[2][0] = pRot->m[0][2] * pScale->x;
    pOut->m[0][1] = pRot->m[1][0] * pScale->y;
    pOut->m[1][1] = pRot->m[1][1] * pScale->y;
    pOut->m[2][1] = pRot->m[1][2] * pScale->y;
    pOut->m[0][2] = pRot->m[2][0] * pScale->z;
    pOut->m[1][2] = pRot->m[2][1] * pScale->z;
    pOut->m[2][2] = pRot->m[2][2] * pScale->z;
    pOut->m[0][3] = pTrans->x;
    pOut->m[1][3] = pTrans->y;
    pOut->m[2][3] = pTrans->z;
}

/**
 * @brief Normalizes a 2D vector
 *
 * @param pOut Output vector
 * @param pIn Input vector
 * @return Whether the input vector could be normalized
 */
extern "C" int fn_801BE0FC(nw4r::math::VEC2* pOut,
                           const nw4r::math::VEC2* pIn) {
    f32 len = nw4r::math::FSqrt(pIn->x * pIn->x + pIn->y * pIn->y);

    if (len == 0.0f) {
        return 0;
    }

    f32 inv = 1.0f / len;
    pOut->x = pIn->x * inv;
    pOut->y = pIn->y * inv;
    return 1;
}

/**
 * @brief Normalizes a 3D vector
 *
 * @param pOut Output vector
 * @param pIn Input vector
 * @return Whether the input vector could be normalized
 */
extern "C" int fn_801BE1A8(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn) {
    f32 len = nw4r::math::VEC3Len(pIn);

    if (len == 0.0f) {
        return 0;
    }

    f32 inv = 1.0f / len;
    pOut->x = pIn->x * inv;
    pOut->y = pIn->y * inv;
    pOut->z = pIn->z * inv;
    return 1;
}

/**
 * @brief Orthonormalizes a 3x3 matrix from its first two rows
 *
 * @param pOut Output matrix
 * @param pIn Input matrix
 */
extern "C" void fn_801BD924(nw4r::math::MTX33* pOut,
                           const nw4r::math::MTX33* pIn) {
    nw4r::math::VEC3Normalize(reinterpret_cast<nw4r::math::VEC3*>(pOut->m[0]),
                             reinterpret_cast<const nw4r::math::VEC3*>(
                                 pIn->m[0]));
    nw4r::math::VEC3Cross(reinterpret_cast<nw4r::math::VEC3*>(pOut->m[2]),
                         reinterpret_cast<nw4r::math::VEC3*>(pOut->m[0]),
                         reinterpret_cast<const nw4r::math::VEC3*>(pIn->m[1]));
    nw4r::math::VEC3Normalize(reinterpret_cast<nw4r::math::VEC3*>(pOut->m[2]),
                             reinterpret_cast<nw4r::math::VEC3*>(pOut->m[2]));
    nw4r::math::VEC3Cross(reinterpret_cast<nw4r::math::VEC3*>(pOut->m[1]),
                         reinterpret_cast<nw4r::math::VEC3*>(pOut->m[2]),
                         reinterpret_cast<nw4r::math::VEC3*>(pOut->m[0]));
}

/**
 * @brief Builds the transposed 3x4 matrix of the specified matrix
 *
 * @param pOut Output matrix
 * @param pIn Input matrix
 */
extern "C" void fn_801BDF7C(nw4r::math::MTX34* pOut,
                            const nw4r::math::MTX34* pIn) {
    pOut->m[0][0] = pIn->m[0][0];
    pOut->m[1][0] = pIn->m[0][1];
    pOut->m[2][0] = pIn->m[0][2];
    pOut->m[0][1] = pIn->m[1][0];
    pOut->m[1][1] = pIn->m[1][1];
    pOut->m[2][1] = pIn->m[1][2];
    pOut->m[0][2] = pIn->m[2][0];
    pOut->m[1][2] = pIn->m[2][1];
    pOut->m[2][2] = pIn->m[2][2];

    pOut->m[0][3] = pIn->m[1][3] * pIn->m[1][0] + pIn->m[0][3] * pIn->m[0][0] -
                    pIn->m[2][3] * pIn->m[2][0];
    pOut->m[1][3] = pIn->m[1][3] * pIn->m[1][1] + pIn->m[0][3] * pIn->m[0][1] -
                    pIn->m[2][3] * pIn->m[2][1];
    pOut->m[2][3] = pIn->m[1][3] * pIn->m[1][2] + pIn->m[0][3] * pIn->m[0][2] -
                    pIn->m[2][3] * pIn->m[2][2];
}

/**
 * @brief Interpolates a vector with a cubic curve
 *
 * @param pOut Output vector
 * @param pA First control point
 * @param pB Second control point
 * @param pC Third control point
 * @param pD Fourth control point
 * @param t Interpolation factor
 */
extern "C" void fn_801BD7E0(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB,
                            const nw4r::math::VEC3* pC,
                            const nw4r::math::VEC3* pD, f32 t) {
    f32 t2 = t * t;
    f32 s = 1.0f - t;
    f32 s2 = s * s;
    f32 t3 = 3.0f * t;

    f32 w0 = t * s2;
    f32 w1 = (1.0f + t3) * s2;
    f32 w2 = -t2 * s;
    f32 w3 = (2.0f - t3) * t2;

    pOut->x = pC->x * w0 + pA->x * w1 + pD->x * w2 + pB->x * w3;
    pOut->y = pC->y * w0 + pA->y * w1 + pD->y * w2 + pB->y * w3;
    pOut->z = pC->z * w0 + pA->z * w1 + pD->z * w2 + pB->z * w3;
}
