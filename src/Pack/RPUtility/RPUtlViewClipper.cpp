#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of data defined in this unit
extern "C" nw4r::math::VEC3 lbl_804A4770;
extern "C" const f32 lbl_804C1A38;
extern "C" const f32 lbl_804C1A3C;
extern "C" const f32 lbl_804C1A40;
extern "C" const f32 lbl_804C1A44;
extern "C" const f32 lbl_804C1A48;
extern "C" const f32 lbl_804C1A4C;

/**
 * @brief Transforms the specified point and stores the extent radius
 */
extern "C" void fn_801BE7C0(void* pObj, Mtx pMtx, const Vec* pVec, f32 radius) {
    PSMTXMultVec(pMtx, pVec, (Vec*)((u8*)pObj + 0x38));
    *(f32*)((u8*)pObj + 0x44) = radius;
    *(u32*)((u8*)pObj + 0x48) = 0;
}

/**
 * @brief Initializes the basis vectors of the specified clipper
 */
extern "C" void fn_801BE9BC(void* pObj) {
    nw4r::math::VEC3* p = (nw4r::math::VEC3*)((u8*)pObj + 0x2C);
    nw4r::math::VEC3* pRows = (nw4r::math::VEC3*)((u8*)pObj + 0x08);

    *(f32*)((u8*)pObj + 0x0) = lbl_804C1A38;
    *(f32*)((u8*)pObj + 0x4) = lbl_804C1A38;

    do {
        *p = lbl_804A4770;
    } while (--p >= pRows);

    *(nw4r::math::VEC3*)((u8*)pObj + 0x38) = lbl_804A4770;
    *(f32*)((u8*)pObj + 0x44) = lbl_804C1A38;
    *(u32*)((u8*)pObj + 0x48) = 0;
}
