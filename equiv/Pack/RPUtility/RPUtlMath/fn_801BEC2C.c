// Behaviour-equivalent tier: reads one column of a 3x4 matrix out as a vector.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

/**
 * @brief Gets one column of a 3x4 matrix as a vector
 *
 * @param pOut Output vector
 * @param pMtx Input matrix
 * @param idx Column index
 */
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx) {
    pOut->x = pMtx->m[0][idx];
    pOut->y = pMtx->m[1][idx];
    pOut->z = pMtx->m[2][idx];
}
