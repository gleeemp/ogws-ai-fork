#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of functions defined in other units
extern "C" void fn_802A3758(const Vec* pIn, Vec* pOut, f32 angle);


/**
 * @brief Multiplies two matrices, keeping the translation of the second one
 *
 * @param pMtxA First matrix
 * @param pMtxB Second matrix, also the destination
 */
extern "C" void fn_80295CB0(Mtx pMtxA, Mtx pMtxB) {
    f32 tx = pMtxB[0][3];
    f32 ty = pMtxB[1][3];
    f32 tz = pMtxB[2][3];

    PSMTXConcat(pMtxA, pMtxB, pMtxB);

    pMtxB[0][3] = tx;
    pMtxB[1][3] = ty;
    pMtxB[2][3] = tz;
}

/**
 * @brief Builds a matrix from a vector
 *
 * @param a First axis value
 * @param b Second axis value
 * @param pVec Translation of the matrix
 * @param pMtx Destination matrix
 */
extern "C" void fn_80295D28(f32 a, f32 b, const Vec* pVec, Mtx pMtx) {
    pMtx[0][0] = -b;
    pMtx[1][1] = -a;
    pMtx[2][2] = b;

    pMtx[0][2] = 0.0f;
    pMtx[0][1] = 0.0f;
    pMtx[1][2] = 0.0f;
    pMtx[1][0] = 0.0f;
    pMtx[2][1] = 0.0f;
    pMtx[2][0] = 0.0f;

    pMtx[0][3] = pVec->x;
    pMtx[1][3] = pVec->y;
    pMtx[2][3] = pVec->z;
}

/**
 * @brief Computes the angle between two vectors, oriented by a third one
 *
 * @param pVecA First vector
 * @param pVecB Second vector
 * @param pVecC Vector used to pick the sign
 * @return Angle in index units
 */
extern "C" f32 fn_80295D74(const Vec* pVecA, const Vec* pVecB, const Vec* pVecC) {
    Vec cross;
    PSVECCrossProduct(pVecA, pVecB, &cross);

    f32 angle = nw4r::math::Atan2FIdx(PSVECMag(&cross),
                                      nw4r::math::VEC3Dot((const nw4r::math::VEC3*)pVecA,
                                                          (const nw4r::math::VEC3*)pVecB));

    angle = 0.024543693f * angle;
    angle = angle > 0.0f ? angle : -angle;

    f32 side = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)pVecC,
                                   (const nw4r::math::VEC3*)&cross);

    return side > 0.0f ? angle : -angle;
}

/**
 * @brief Interpolates between two vectors
 *
 * @param pVecA Start vector
 * @param t Interpolation factor
 * @param pVecB End vector
 * @param pOut Interpolated vector
 */
extern "C" void fn_80295E44(const Vec* pVecA, f32 t, const Vec* pVecB, Vec* pOut) {
    f32 dx = pVecA->x - pVecB->x;
    f32 dy = pVecA->y - pVecB->y;
    f32 dz = pVecA->z - pVecB->z;

    f32 k = 2.0f * t - 3.0f;

    pOut->x = pVecA->x + k * (t * (t * dx));
    pOut->y = pVecA->y + k * (t * (t * dy));
    pOut->z = pVecA->z + k * (t * (t * dz));
}

/**
 * @brief Offsets a vector along a rotated one
 *
 * @param pVecA Offset vector
 * @param pVecB Vector to rotate
 * @param scale Scale applied to the rotated vector
 * @param angle Rotation angle
 * @param pOut Destination vector
 */
extern "C" void fn_80295EA8(const Vec* pVecA, const Vec* pVecB, f32 scale, f32 angle,
                            Vec* pOut) {
    Vec rot;
    fn_802A3758(pVecB, &rot, angle);

    *pOut = *pVecA;

    pOut->x += rot.x * scale;
    pOut->y += rot.y * scale;
    pOut->z += rot.z * scale;
}

/**
 * @brief Builds a vector from the specified one
 *
 * @param pIn Source vector
 * @param pOut Destination vector
 * @return Length of the source vector
 */
extern "C" f32 fn_80295F3C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut) {
    nw4r::math::VEC3Scale(pOut, pIn, -pIn->y);
    f32 lenSq = nw4r::math::VEC3LenSq(pIn);

    pOut->y += lenSq;

    f32 mag = PSVECMag((const Vec*)pOut);

    if (mag < 1.1754944e-38f) {
        mag = 0.0f;
    } else {
        f32 k = 1.0f / mag;
        nw4r::math::VEC3Scale(pOut, pOut, k);
    }

    return mag;
}

/**
 * @brief Scales the specified vector to the given length
 *
 * @param pIn Source vector
 * @param pOut Destination vector
 * @param scale Length of the result
 * @return Length of the source vector
 */
extern "C" f32 fn_80295FE0(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut,
                           f32 scale) {
    f32 mag = PSVECMag((const Vec*)pIn);

    if (mag < 1.1754944e-38f) {
        mag = 0.0f;
    } else {
        f32 k = scale / mag;
        nw4r::math::VEC3Scale(pOut, pIn, k);
    }

    return mag;
}

/**
 * @brief Normalizes the specified vector
 *
 * @param pIn Source vector
 * @param pOut Destination vector
 * @return Length of the source vector
 */
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut) {
    f32 mag = PSVECMag((const Vec*)pIn);

    if (mag < 1.1754944e-38f) {
        mag = 0.0f;
    } else {
        f32 k = 1.0f / mag;
        nw4r::math::VEC3Scale(pOut, pIn, k);
    }

    return mag;
}
