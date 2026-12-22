// Behaviour-equivalent tier: converts a world position to screen space, offsets it by the
// given screen offset and converts it back to world space through the camera's screen.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

extern "C" void
GetWorldToScreen__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
    void* pThis, nw4r::math::VEC3* pScreenPos, const nw4r::math::VEC3* pWorldPos,
    void* pScreen);
extern "C" void
GetScreenToWorld__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
    void* pThis, nw4r::math::VEC3* pWorldPos, const nw4r::math::VEC3* pScreenPos,
    void* pScreen);

/**
 * @brief Converts a world position to screen space, offsets it and converts it back
 */
extern "C" void fn_802E8C00(void* pObj, nw4r::math::VEC3* pDst,
                            const nw4r::math::VEC3* pSrc,
                            const nw4r::math::VEC3* pOffset) {
    nw4r::math::VEC3 v;
    void* pScreen = *(void**)((u8*)pObj + 0x214);

    GetWorldToScreen__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
        pObj, &v, pSrc, pScreen);
    v.x += pOffset->x;
    v.y += pOffset->y;
    GetScreenToWorld__11RPGrpCameraCFPQ34nw4r4math4VEC3RCQ34nw4r4math4VEC3PC11RPGrpScreen(
        pObj, pDst, &v, *(void**)((u8*)pObj + 0x214));
}
