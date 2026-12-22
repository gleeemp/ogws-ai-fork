// Behaviour-equivalent tier: builds the swing matrix from a parameter block, truncating two angles to 16 bits
// before converting them back to float.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

using nw4r::math::VEC3;

// Declarations of functions defined in this unit
extern "C" void fn_802B6398(u8* pObj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f,
                            f32 g, f32 h);

extern "C" {
// Data defined in this unit
extern f64 lbl_804C48E8;
}

/**
 * @brief Passes the block's swing angles, truncated to 16 bits, to the matrix
 *        builder
 *
 * @param pObj Object
 * @param pParams Parameter block, a vector of three floats at 0x08 followed by
 *                four more at 0x18
 * @param f Scale passed three times
 */
extern "C" void fn_802B6544(u8* pObj, const f32* pParams, f32 f) {
    const VEC3* pVec = (const VEC3*)pParams;

    f32 s = (f32)(u16)pVec->y;
    f32 p = (f32)(u16)pVec->z;
    fn_802B6398(pObj, p, s, *(const f32*)(pParams + 4),
                *(const f32*)(pParams + 6), *(const f32*)(pParams + 7), f, f, f);
}
