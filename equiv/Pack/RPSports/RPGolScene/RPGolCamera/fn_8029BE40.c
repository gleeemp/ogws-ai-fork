// Behaviour-equivalent tier: the squared distance to a position, scaled by the field of view.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

extern "C" {
// Data defined in this unit
extern f32 lbl_804C4134;
}

/**
 * @brief Measures a position against the camera's position, weighted by its
 *        field of view
 *
 * @param pObj Camera
 * @param pPos Position to test
 *
 * @return The squared distance scaled by the field of view twice
 */
extern "C" f32 fn_8029BE40(RPGolCamera* pObj, const nw4r::math::VEC3* pPos) {
    f32 dx = pObj->mpPos->x - pPos->x;
    f32 dy = pObj->mpPos->y - pPos->y;
    f32 dz = pObj->mpPos->z - pPos->z;

    f32 dist2 = dx * dx + dy * dy + dz * dz;
    f32 scale = lbl_804C4134 * pObj->mFovY;
    return scale * (scale * dist2);
}
