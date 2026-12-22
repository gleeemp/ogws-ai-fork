// Behaviour-equivalent tier: constructs a nw4r VEC3 in the caller's storage from the three floats
// it is given, and returns the destination. Retail calls VEC3F's (f32, f32, f32) constructor
// instead of storing the components itself and returns without waiting for it, so the code here
// goes through the same out of line constructor with the same three floats.
#include <types.h>

struct VEC3 {
    f32 x, y, z;
};

extern "C" void __ct__Q34nw4r4math4VEC3Ffff(VEC3* pVec, f32 x, f32 y, f32 z);

extern "C" VEC3* fn_80325108(VEC3* pVec, f32* pSrc) {
    __ct__Q34nw4r4math4VEC3Ffff(pVec, pSrc[0], pSrc[1], pSrc[2]);
    return pVec;
}
