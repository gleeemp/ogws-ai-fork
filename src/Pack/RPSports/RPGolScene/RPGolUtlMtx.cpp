#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of functions defined in other units
extern "C" void fn_802A3758(const Vec* pIn, Vec* pOut, f32 angle);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn,
                           nw4r::math::VEC3* pOut);

/**
 * @brief Rebuilds the second and third axes of a matrix
 *
 * @param pMtx Destination, nine floats
 */
extern "C" void fn_80295B24(f32* pMtx) {
    PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[3]),
                      reinterpret_cast<const Vec*>(&pMtx[6]),
                      reinterpret_cast<Vec*>(&pMtx[0]));

    fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[0]),
                reinterpret_cast<nw4r::math::VEC3*>(&pMtx[0]));

    PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[0]),
                      reinterpret_cast<const Vec*>(&pMtx[3]),
                      reinterpret_cast<Vec*>(&pMtx[6]));
}

/**
 * @brief Builds a basis from two vectors around a third one
 *
 * @param pMtx Destination, nine floats
 * @param pVecA First vector
 * @param pVecB Second vector
 */
extern "C" void fn_80295680(f32* pMtx, const Vec* pVecA, const Vec* pVecB) {
    pMtx[6] = pVecA->x;
    pMtx[7] = pVecA->y;
    pMtx[8] = pVecA->z;

    PSVECCrossProduct(pVecB, reinterpret_cast<const Vec*>(&pMtx[6]),
                      reinterpret_cast<Vec*>(&pMtx[0]));

    fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[0]),
                reinterpret_cast<nw4r::math::VEC3*>(&pMtx[0]));

    PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[6]),
                      reinterpret_cast<const Vec*>(&pMtx[0]),
                      reinterpret_cast<Vec*>(&pMtx[3]));
}

/**
 * @brief Builds a rotation about the Y axis
 *
 * @param pMtx Destination, nine floats
 * @param angle Rotation angle in radians
 */
extern "C" void fn_802956EC(f32* pMtx, f32 angle) {
    f32 sin, cos;
    nw4r::math::SinCosFIdx(&sin, &cos, 40.743664f * angle);
    f32 negSin = -sin;

    pMtx[0] = cos;
    pMtx[1] = 0.0f;
    pMtx[2] = negSin;

    pMtx[3] = 0.0f;
    pMtx[4] = 1.0f;
    pMtx[5] = 0.0f;

    f32 c2 = cos;

    pMtx[6] = sin;
    pMtx[7] = 0.0f;
    pMtx[8] = c2;
}

/**
 * @brief Orthonormalizes a matrix around a rotated vector
 *
 * @param pMtx Destination, nine floats
 * @param pVec Vector the third axis is built from
 * @param angle Rotation angle in radians
 */
extern "C" void fn_802957E4(f32* pMtx, const Vec* pVec, f32 angle) {
    fn_802A3758(pVec, reinterpret_cast<Vec*>(&pMtx[6]), angle);

    f32 y = pMtx[7];
    y = y > 0.0f ? y : -y;

    if (1.4142135f * y < 1.0f) {
        f32 x = pMtx[8];
        f32 neg = -pMtx[6];

        pMtx[0] = x;
        pMtx[1] = 0.0f;
        pMtx[2] = neg;

        fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[0]),
                    reinterpret_cast<nw4r::math::VEC3*>(&pMtx[0]));

        PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[6]),
                          reinterpret_cast<const Vec*>(&pMtx[0]),
                          reinterpret_cast<Vec*>(&pMtx[3]));
    } else {
        f32 x = pMtx[8];
        f32 neg = -pMtx[7];

        pMtx[3] = 0.0f;
        pMtx[4] = x;
        pMtx[5] = neg;

        fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[3]),
                    reinterpret_cast<nw4r::math::VEC3*>(&pMtx[3]));

        PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[3]),
                          reinterpret_cast<const Vec*>(&pMtx[6]),
                          reinterpret_cast<Vec*>(&pMtx[0]));
    }
}

/**
 * @brief Orthonormalizes a matrix around the specified vector
 *
 * @param pMtx Destination, nine floats
 * @param pVec Vector the third axis is built from
 */
extern "C" void fn_802958B8(f32* pMtx, const Vec* pVec) {
    pMtx[6] = pVec->x;
    pMtx[7] = pVec->y;
    pMtx[8] = pVec->z;

    f32 y = pMtx[7];
    y = y > 0.0f ? y : -y;

    if (1.4142135f * y < 1.0f) {
        f32 x = pMtx[8];
        f32 neg = -pMtx[6];

        pMtx[0] = x;
        pMtx[1] = 0.0f;
        pMtx[2] = neg;

        fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[0]),
                    reinterpret_cast<nw4r::math::VEC3*>(&pMtx[0]));

        PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[6]),
                          reinterpret_cast<const Vec*>(&pMtx[0]),
                          reinterpret_cast<Vec*>(&pMtx[3]));
    } else {
        f32 x = pMtx[8];
        f32 neg = -pMtx[7];

        pMtx[3] = 0.0f;
        pMtx[4] = x;
        pMtx[5] = neg;

        fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[3]),
                    reinterpret_cast<nw4r::math::VEC3*>(&pMtx[3]));

        PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[3]),
                          reinterpret_cast<const Vec*>(&pMtx[6]),
                          reinterpret_cast<Vec*>(&pMtx[0]));
    }
}

/**
 * @brief Builds a rotation from the third axis of the matrix
 *
 * @param pMtx Destination, nine floats
 */
extern "C" void fn_80295B78(f32* pMtx) {
    f32 y = pMtx[7];
    y = y > 0.0f ? y : -y;

    if (1.4142135f * y < 1.0f) {
        f32 x = pMtx[8];
        f32 neg = -pMtx[6];

        pMtx[0] = x;
        pMtx[1] = 0.0f;
        pMtx[2] = neg;

        fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[0]),
                    reinterpret_cast<nw4r::math::VEC3*>(&pMtx[0]));

        PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[6]),
                          reinterpret_cast<const Vec*>(&pMtx[0]),
                          reinterpret_cast<Vec*>(&pMtx[3]));
    } else {
        f32 x = pMtx[8];
        f32 neg = -pMtx[7];

        pMtx[3] = 0.0f;
        pMtx[4] = x;
        pMtx[5] = neg;

        fn_8029605C(reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[3]),
                    reinterpret_cast<nw4r::math::VEC3*>(&pMtx[3]));

        PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[3]),
                          reinterpret_cast<const Vec*>(&pMtx[6]),
                          reinterpret_cast<Vec*>(&pMtx[0]));
    }
}

// Data used by the matrix helpers below
extern const f32 lbl_804C3FA8;
extern const f32 lbl_804C3FAC;
extern const f32 lbl_804C3FB0;

/**
 * @brief Converts a quaternion to a transposed 3x3 matrix
 *
 * @param pOut Destination, nine floats
 * @param pQuat Quaternion
 */
extern "C" void fn_8029528C(f32* pOut, const Quaternion* pQuat) {
    Mtx mtx;

    PSMTXQuat(mtx, pQuat);

    f32 a, b, c;

    a = mtx[0][0];
    b = mtx[1][0];
    c = mtx[2][0];
    pOut[0] = a;
    pOut[1] = b;
    pOut[2] = c;

    a = mtx[0][1];
    b = mtx[1][1];
    c = mtx[2][1];
    pOut[3] = a;
    pOut[4] = b;
    pOut[5] = c;

    a = mtx[0][2];
    b = mtx[1][2];
    c = mtx[2][2];
    pOut[6] = a;
    pOut[7] = b;
    pOut[8] = c;
}

/**
 * @brief Converts a transposed 3x3 matrix to a quaternion
 *
 * @param pOut Quaternion
 * @param pMtx Source, nine floats
 */
extern "C" void fn_80295304(Quaternion* pOut, const f32* pMtx) {
    Mtx mtx;

    mtx[0][1] = pMtx[3];
    mtx[0][0] = pMtx[0];
    mtx[0][2] = pMtx[6];
    mtx[0][3] = lbl_804C3FB0;
    mtx[1][0] = pMtx[1];
    mtx[1][1] = pMtx[4];
    mtx[1][2] = pMtx[7];
    mtx[1][3] = lbl_804C3FB0;
    mtx[2][0] = pMtx[2];
    mtx[2][1] = pMtx[5];
    mtx[2][2] = pMtx[8];
    mtx[2][3] = lbl_804C3FB0;

    C_QUATMtx(pOut, mtx);
}

/**
 * @brief Builds an X rotation matrix
 *
 * @param pMtx Destination, nine floats
 * @param angle Rotation angle in radians
 */
extern "C" void fn_80295768(f32* pMtx, f32 angle) {
    f32 sin, cos;

    nw4r::math::SinCosFIdx(&sin, &cos, lbl_804C3FAC * angle);

    f32 zero = lbl_804C3FA8;
    f32 one = lbl_804C3FB0;

    pMtx[1] = zero;
    pMtx[0] = one;
    pMtx[2] = zero;
    pMtx[3] = zero;
    pMtx[4] = sin;
    pMtx[5] = cos;
    pMtx[6] = zero;
    pMtx[7] = -cos;
    pMtx[8] = sin;
}

/**
 * @brief Builds a matrix from two components of a vector
 *
 * @param pMtx Destination, nine floats
 * @param pVec Source vector
 */
extern "C" void fn_80295994(f32* pMtx, const f32* pVec) {
    f32 one, zero, negX, x, y;

    x = pVec[0];
    zero = lbl_804C3FA8;
    negX = -x;
    y = pVec[1];
    one = lbl_804C3FB0;

    pMtx[6] = x;
    pMtx[7] = zero;
    pMtx[8] = y;
    pMtx[0] = y;
    pMtx[1] = zero;
    pMtx[2] = negX;
    pMtx[3] = zero;
    pMtx[4] = one;
    pMtx[5] = zero;
}

//! Storage and registration node of the global identity matrix
extern f32 lbl_804A893C[9];
extern u8 lbl_804A8930[0xC];

extern "C" void fn_8029043C(void* pObj, int freeFlag);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

/**
 * @brief Initializes and registers the global identity matrix
 */
extern "C" void fn_80295C40() {
    nw4r::math::VEC3 ones(lbl_804C3FB0, lbl_804C3FB0, lbl_804C3FB0);

    lbl_804A893C[0] = ones.x;
    lbl_804A893C[1] = lbl_804C3FA8;
    lbl_804A893C[2] = lbl_804C3FA8;
    lbl_804A893C[3] = lbl_804C3FA8;
    lbl_804A893C[4] = ones.y;
    lbl_804A893C[5] = lbl_804C3FA8;
    lbl_804A893C[6] = lbl_804C3FA8;
    lbl_804A893C[7] = lbl_804C3FA8;
    lbl_804A893C[8] = ones.z;
    __register_global_object(lbl_804A893C, (void*)fn_8029043C, lbl_804A8930);
}

