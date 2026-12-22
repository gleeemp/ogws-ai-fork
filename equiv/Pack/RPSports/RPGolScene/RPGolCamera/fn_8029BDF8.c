// Behaviour-equivalent tier: tells whether another position lies within a radius of the camera's.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

/**
 * @brief Tests whether a position lies within radius pRadius of the camera's
 *        position
 *
 * @param pObj Camera
 * @param pPos Position to test
 * @param pRadius Radius squared by the caller
 *
 * @return Whether the distance is within the radius
 */
extern "C" bool fn_8029BDF8(RPGolCamera* pObj, const nw4r::math::VEC3* pPos,
                            f32 pRadius) {
    f32 radius2 = pRadius * pRadius;

    f32 dx = pObj->mpPos->x - pPos->x;
    f32 dy = pObj->mpPos->y - pPos->y;
    f32 dz = pObj->mpPos->z - pPos->z;

    f32 dist2 = dx * dx + dy * dy + dz * dz;
    return dist2 < radius2;
}
