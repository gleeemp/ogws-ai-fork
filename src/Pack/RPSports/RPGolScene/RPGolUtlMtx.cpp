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
// TODO(fork): 80.40% registers: the operand order of the sums is unconfirmed
extern "C" void fn_802959D0(f32* pOut, const f32* pMtxA, const f32* pMtxB) {
    pOut[0] = pMtxB[0] * pMtxA[0] + pMtxB[3] * pMtxA[3] + pMtxB[6] * pMtxA[6];
    pOut[1] = pMtxB[0] * pMtxA[1] + pMtxB[3] * pMtxA[4] + pMtxB[6] * pMtxA[7];
    pOut[2] = pMtxB[0] * pMtxA[2] + pMtxB[3] * pMtxA[5] + pMtxB[6] * pMtxA[8];

    pOut[3] = pMtxB[1] * pMtxA[0] + pMtxB[4] * pMtxA[3] + pMtxB[7] * pMtxA[6];
    pOut[4] = pMtxB[1] * pMtxA[1] + pMtxB[4] * pMtxA[4] + pMtxB[7] * pMtxA[7];
    pOut[5] = pMtxB[1] * pMtxA[2] + pMtxB[4] * pMtxA[5] + pMtxB[7] * pMtxA[8];

    pOut[6] = pMtxB[2] * pMtxA[0] + pMtxB[5] * pMtxA[3] + pMtxB[8] * pMtxA[6];
    pOut[7] = pMtxB[2] * pMtxA[1] + pMtxB[5] * pMtxA[4] + pMtxB[8] * pMtxA[7];
    pOut[8] = pMtxB[2] * pMtxA[2] + pMtxB[5] * pMtxA[5] + pMtxB[8] * pMtxA[8];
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
// TODO(fork): 84.00% scheduling: sin/cos stores now follow the loads (0x8 is cos, 0xC is sin), was 84.10% with them swapped
extern "C" void fn_80295768(f32* pMtx, f32 angle) {
    f32 sin, cos;

    nw4r::math::SinCosFIdx(&sin, &cos, 40.743664f * angle);

    f32 zero = 0.0f;
    f32 one = 1.0f;

    pMtx[1] = zero;
    pMtx[0] = one;
    pMtx[2] = zero;
    pMtx[3] = zero;
    pMtx[4] = cos;
    pMtx[5] = sin;
    pMtx[6] = zero;
    pMtx[7] = -sin;
    pMtx[8] = cos;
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
// TODO(fork): 86.75% registers: the row registers differ; the VEC3 calls are the rest of the draft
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
// TODO(fork): 35.02% registers: the loop form does not schedule like the original; the draft is kept as the closest shape
extern "C" void fn_80295520(const f32* pMtx, const nw4r::math::VEC3* pVec, Mtx pOut) {
    for (int i = 0; i < 3; i++) {
        pOut[i][0] = pMtx[0];
        pOut[i][1] = pMtx[1];
        pOut[i][2] = pMtx[2];
        pOut[i][3] = -nw4r::math::VEC3Dot(
            reinterpret_cast<const nw4r::math::VEC3*>(pMtx), pVec);
        pMtx += 3;
    }
}

/**
 * @brief Multiplies a transposed 3x3 matrix by another 3x3 matrix
 *
 * @param pMtx Destination and left matrix, nine floats
 * @param pMtx2 Right matrix, 3x3 with a 0x10 row stride
 */
// TODO(fork): 70.55% registers: the right matrix is read with the 0x10 row stride of a Mtx
extern "C" void fn_80295388(f32* pMtx, const f32* pMtx2) {
    f32 a0 = pMtx[0], a1 = pMtx[1], a2 = pMtx[2];
    f32 a3 = pMtx[3], a4 = pMtx[4], a5 = pMtx[5];
    f32 a6 = pMtx[6], a7 = pMtx[7], a8 = pMtx[8];
    f32 b0 = pMtx2[0], b1 = pMtx2[1], b2 = pMtx2[2];
    f32 b4 = pMtx2[4], b5 = pMtx2[5], b6 = pMtx2[6];
    f32 b8 = pMtx2[8], b9 = pMtx2[9], b10 = pMtx2[10];

    pMtx[0] = a0 * b0 + a3 * b4 + a6 * b8;
    pMtx[1] = a0 * b1 + a3 * b5 + a6 * b9;
    pMtx[2] = a0 * b2 + a3 * b6 + a6 * b10;
    pMtx[3] = a1 * b0 + a4 * b4 + a7 * b8;
    pMtx[4] = a1 * b1 + a4 * b5 + a7 * b9;
    pMtx[5] = a1 * b2 + a4 * b6 + a7 * b10;
    pMtx[6] = a2 * b0 + a5 * b4 + a8 * b8;
    pMtx[7] = a2 * b1 + a5 * b5 + a8 * b9;
    pMtx[8] = a2 * b2 + a5 * b6 + a8 * b10;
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
