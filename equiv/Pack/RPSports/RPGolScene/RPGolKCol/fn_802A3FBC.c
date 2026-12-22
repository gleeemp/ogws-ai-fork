// Behaviour-equivalent tier: computes the destination point for a segment
// against a direction, written from the disassembly; certified by equiv_test,
// not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>

#include <nw4r/math/math_types.h>

extern "C" f32 lbl_804C4318;

/**
 * @brief Computes the destination point for a segment against a direction
 *
 * @param pDst Destination point
 * @param pObj Collision object (unused)
 * @param pA First point
 * @param pB Second point and base
 * @param pDir Direction
 */
extern "C" void fn_802A3FBC(nw4r::math::VEC3* pDst, RPGolClub7E88*,
                            const nw4r::math::VEC3* pA, const nw4r::math::VEC3* pB,
                            const nw4r::math::VEC3* pDir) {
    if (pDir->y == lbl_804C4318) {
        pDst->y = pB->y;
        pDst->x = pA->x;
        pDst->z = pA->y;
        return;
    }

    f32 dy = pA->y - pB->z;
    f32 dx = pA->x - pB->x;
    f32 t = -(pDir->x * dx + pDir->z * dy);
    t /= pDir->y;
    pDst->x = pA->x;
    pDst->z = pA->y;
    pDst->y = pB->y + t;
}
