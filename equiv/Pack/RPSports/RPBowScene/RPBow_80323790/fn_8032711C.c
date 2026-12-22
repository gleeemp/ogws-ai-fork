// Behaviour-equivalent tier: appends an entry to the given object's array whose first point is the
// one it is given and whose second is the shared float constant at lbl_804C5EFC. Retail builds that
// point out of line with VEC3's (f32, f32, f32) constructor, so the code here goes through it too.
#include <types.h>

struct VEC3 {
    f32 x, y, z;
};

// Functions defined in other units
extern "C" void __ct__Q34nw4r4math4VEC3Ffff(VEC3* pVec, f32 x, f32 y, f32 z);
extern "C" void fn_803547A4(void* pObj, u32 id, const VEC3* pStart, const VEC3* pEnd);

// Data from other units
extern f32 lbl_804C5EFC;

/**
 * @brief Appends an entry to the given object's array from the given position
 *
 * @param pObj Object
 * @param id Identifier of the entry
 * @param pStart First position of the entry
 */
extern "C" void fn_8032711C(void* pObj, u32 id, const VEC3* pStart) {
    VEC3 v;
    __ct__Q34nw4r4math4VEC3Ffff(&v, lbl_804C5EFC, lbl_804C5EFC, lbl_804C5EFC);
    fn_803547A4(pObj, id, pStart, &v);
}
