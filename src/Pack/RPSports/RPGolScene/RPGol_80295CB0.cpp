#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolArrayEntry12.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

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
