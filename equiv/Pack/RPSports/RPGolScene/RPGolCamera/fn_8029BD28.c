// Behaviour-equivalent tier: the camera's forward vector in normalized screen space, with its x and y flipped.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

#include <nw4r/math.h>

// Declarations of functions defined in other units
extern "C" void fn_802A37C8(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pIn);

/**
 * @brief Computes the negated camera-space vector of the camera forward
 *
 * @param pThis Camera object
 * @param pVec Vector to write
 */
extern "C" void fn_8029BD28(RPGolCamera* pThis, nw4r::math::VEC3* pVec) {
    nw4r::math::VEC3 vec = pThis->mpCamera->mForward;

    fn_802A37C8((nw4r::math::VEC2*)pVec, &vec);

    pVec->x = -pVec->x;
    pVec->y = -pVec->y;
}
