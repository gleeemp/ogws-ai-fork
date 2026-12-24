#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of functions defined in other units
extern "C" void fn_802A3758(const Vec* pIn, Vec* pOut, f32 angle);
extern "C" f32 fn_8029605C(const nw4r::math::VEC3* pIn,
                           nw4r::math::VEC3* pOut);

//! Storage and registration node of the global identity matrix
f32 lbl_804A893C[9];
extern u8 lbl_804A8930[0xC];

extern "C" void fn_8029043C(void* pObj, int freeFlag);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

/**
 * @brief Initializes and registers the global identity matrix
 */
extern "C" void fn_80295C40() {
    nw4r::math::VEC3 ones(1.0f, 1.0f, 1.0f);

    lbl_804A893C[0] = ones.x;
    lbl_804A893C[1] = 0.0f;
    lbl_804A893C[2] = 0.0f;
    lbl_804A893C[3] = 0.0f;
    lbl_804A893C[4] = ones.y;
    lbl_804A893C[5] = 0.0f;
    lbl_804A893C[6] = 0.0f;
    lbl_804A893C[7] = 0.0f;
    lbl_804A893C[8] = ones.z;
    __register_global_object(lbl_804A893C, (void*)fn_8029043C, lbl_804A8930);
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
 * @brief Multiplies a transposed matrix by another
 *
 * @param pOut Destination, nine floats
 * @param pMtxA Matrix transposed in the product
 * @param pMtxB Matrix multiplied on the right
 */
// TODO(fork): 89.79% registers: FPR allocation inside the products; sequential statement order scored 80.40%, so this order stays
extern "C" void fn_802959D0(f32* pOut, const f32* pMtxA, const f32* pMtxB) {
    pOut[2] = pMtxB[0] * pMtxA[2] + pMtxB[3] * pMtxA[5] + pMtxB[6] * pMtxA[8];

    pOut[1] = pMtxB[0] * pMtxA[1] + pMtxB[3] * pMtxA[4] + pMtxB[6] * pMtxA[7];

    pOut[0] = pMtxB[0] * pMtxA[0] + pMtxB[3] * pMtxA[3] + pMtxB[6] * pMtxA[6];

    pOut[3] = pMtxB[1] * pMtxA[0] + pMtxB[4] * pMtxA[3] + pMtxB[7] * pMtxA[6];

    pOut[4] = pMtxB[1] * pMtxA[1] + pMtxB[4] * pMtxA[4] + pMtxB[7] * pMtxA[7];

    pOut[5] = pMtxB[1] * pMtxA[2] + pMtxB[4] * pMtxA[5] + pMtxB[7] * pMtxA[8];

    pOut[8] = pMtxB[2] * pMtxA[2] + pMtxB[5] * pMtxA[5] + pMtxB[8] * pMtxA[8];

    pOut[6] = pMtxB[2] * pMtxA[0] + pMtxB[5] * pMtxA[3] + pMtxB[8] * pMtxA[6];

    pOut[7] = pMtxB[2] * pMtxA[1] + pMtxB[5] * pMtxA[4] + pMtxB[8] * pMtxA[7];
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
    zero = 0.0f;
    negX = -x;
    y = pVec[1];
    one = 1.0f;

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
 * @brief Builds an X rotation matrix
 *
 * @param pMtx Destination, nine floats
 * @param angle Rotation angle in radians
 */
extern "C" void fn_80295768(f32* pMtx, f32 angle) {
    f32 c1;
    f32 sin, cos;

    nw4r::math::SinCosFIdx(&sin, &cos, 40.743664f * angle);

    f32 zero = 0.0f;
    f32 one = 1.0f;

    pMtx[1] = zero;
    pMtx[0] = one;
    pMtx[2] = zero;
    f32 s1 = sin;
    c1 = cos;
    pMtx[3] = zero;
    pMtx[4] = c1;
    pMtx[5] = s1;
    f32 c2 = cos;
    f32 s2 = sin;
    pMtx[6] = zero;
    pMtx[7] = -s2;
    pMtx[8] = c2;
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
 * @brief Builds the first two rows of a basis from two vectors
 *
 * @param pMtx Destination, row 1 and row 2 are input/output
 * @param pVecA Axis vector
 * @param pVecB Vector projected on the plane of the axis
 */
// TODO(fork): 86.75% registers: FPR allocation inside the VEC3 inlines; a 48-combination sweep (member order, dot local, scale inline, sub spelling) found nothing better
extern "C" void fn_802955D0(nw4r::math::VEC3* pMtx, const Vec* pVecA, const Vec* pVecB) {
    pMtx[1].x = pVecA->x;
    pMtx[1].y = pVecA->y;
    pMtx[1].z = pVecA->z;

    nw4r::math::VEC3Scale(&pMtx[2], &pMtx[1],
                          nw4r::math::VEC3Dot(
                              reinterpret_cast<const nw4r::math::VEC3*>(pVecB), &pMtx[1]));
    nw4r::math::VEC3Sub(&pMtx[2], reinterpret_cast<const nw4r::math::VEC3*>(pVecB),
                        &pMtx[2]);

    fn_8029605C(&pMtx[2], &pMtx[2]);

    PSVECCrossProduct(reinterpret_cast<const Vec*>(&pMtx[1]),
                      reinterpret_cast<const Vec*>(&pMtx[2]),
                      reinterpret_cast<Vec*>(pMtx));
}

/**
 * @brief Inverts an affine matrix
 *
 * @param pMtx Source rotation, nine floats
 * @param pVec Translation
 * @param pOut Destination, twelve floats
 */
extern "C" void fn_80295520(f32* pMtx, const nw4r::math::VEC3* pVec, Mtx pOut) {
    pOut[0][0] = pMtx[0];
    pOut[0][1] = pMtx[1];
    pOut[0][2] = pMtx[2];
    pOut[0][3] = -nw4r::math::VEC3Dot(
        reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[0]), pVec);

    pOut[1][0] = pMtx[3];
    pOut[1][1] = pMtx[4];
    pOut[1][2] = pMtx[5];
    pOut[1][3] = -nw4r::math::VEC3Dot(
        reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[3]), pVec);

    pOut[2][0] = pMtx[6];
    pOut[2][1] = pMtx[7];
    pOut[2][2] = pMtx[8];
    pOut[2][3] = -nw4r::math::VEC3Dot(
        reinterpret_cast<const nw4r::math::VEC3*>(&pMtx[6]), pVec);
}

/**
 * @brief Multiplies a transposed 3x3 matrix by another 3x3 matrix
 *
 * @param pMtx Destination and left matrix, nine floats
 * @param pMtx2 Right matrix, 3x3 with a 0x10 row stride
 */
// TODO(fork): 85.25% registers: the input copy's FPR allocation; MTX member style and four statement orders scored lower
extern "C" void fn_80295388(f32* pMtx, const f32* pMtx2) {
    f32 a[9];

    a[0] = pMtx[0];
    a[1] = pMtx[3];
    a[2] = pMtx[6];
    a[3] = pMtx[1];
    a[4] = pMtx[4];
    a[5] = pMtx[7];
    a[6] = pMtx[2];
    a[7] = pMtx[5];
    a[8] = pMtx[8];

    f32 b0 = pMtx2[0], b1 = pMtx2[1], b2 = pMtx2[2];
    f32 b4 = pMtx2[4], b5 = pMtx2[5], b6 = pMtx2[6];
    f32 b8 = pMtx2[8], b9 = pMtx2[9], b10 = pMtx2[10];

    f32 o1 = a[3] * b0 + a[4] * b4 + a[5] * b8;
    f32 o2 = a[6] * b0 + a[7] * b4 + a[8] * b8;
    f32 o0 = a[0] * b0 + a[1] * b4 + a[2] * b8;
    f32 o4 = a[3] * b1 + a[4] * b5 + a[5] * b9;
    f32 o5 = a[6] * b1 + a[7] * b5 + a[8] * b9;
    f32 o3 = a[0] * b1 + a[1] * b5 + a[2] * b9;
    f32 o8 = a[6] * b2 + a[7] * b6 + a[8] * b10;
    f32 o6 = a[0] * b2 + a[1] * b6 + a[2] * b10;
    f32 o7 = a[3] * b2 + a[4] * b6 + a[5] * b10;

    pMtx[1] = o1;
    pMtx[2] = o2;
    pMtx[0] = o0;
    pMtx[4] = o4;
    pMtx[5] = o5;
    pMtx[3] = o3;
    pMtx[8] = o8;
    pMtx[6] = o6;
    pMtx[7] = o7;
}

/**
 * @brief Converts a transposed 3x3 matrix to a quaternion
 *
 * @param pOut Quaternion
 * @param pMtx Source, nine floats
 */
extern "C" void fn_80295304(const f32* pMtx, Quaternion* pOut) {
    Mtx mtx;

    mtx[0][1] = pMtx[3];
    mtx[0][0] = pMtx[0];
    mtx[0][2] = pMtx[6];
    mtx[0][3] = 1.0f;
    mtx[1][0] = pMtx[1];
    mtx[1][1] = pMtx[4];
    mtx[1][2] = pMtx[7];
    mtx[1][3] = 1.0f;
    mtx[2][0] = pMtx[2];
    mtx[2][1] = pMtx[5];
    mtx[2][2] = pMtx[8];
    mtx[2][3] = 1.0f;

    C_QUATMtx(pOut, mtx);
}

// Data used by the matrix helpers below

//! Stores three values as a vector
static inline void SetVec(f32* pOut, f32 x, f32 y, f32 z) {
    pOut[0] = x;
    pOut[1] = y;
    pOut[2] = z;
}

/**
 * @brief Converts a quaternion to a transposed 3x3 matrix
 *
 * @param pOut Destination, nine floats
 * @param pQuat Quaternion
 */
extern "C" void fn_8029528C(f32* pOut, const Quaternion* pQuat) {
    Mtx mtx;

    PSMTXQuat(mtx, pQuat);

    SetVec(pOut + 0, mtx[0][0], mtx[1][0], mtx[2][0]);
    SetVec(pOut + 3, mtx[0][1], mtx[1][1], mtx[2][1]);
    SetVec(pOut + 6, mtx[0][2], mtx[1][2], mtx[2][2]);
}
