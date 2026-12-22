// Behaviour-equivalent tier: builds the target's matrix from the bound point
// and the pitch, and copies it into the target's render matrix.
// RULE-EXCEPTION: R4/R13, the caller objects are opaque here (the unit hands
// fn_802717CC an object whose holder and target it does not name itself), so
// the holder is reached at 0x100 and the target's matrix at 0x7C by offset.
#include <Pack/types_pack.h>
#include <nw4r/math/math_types.h>

extern "C" f32 lbl_804BE344;
extern "C" f32 lbl_804C3838;
extern "C" f32 lbl_804C3864;

extern "C" void fn_80257418(nw4r::math::VEC3* pOut, void* pEntry, s32 index);
extern "C" void fn_801BEB18(nw4r::math::MTX34* pMtx);
extern "C" void fn_801BEB00(nw4r::math::MTX34* pMtx, f32 rx, f32 ry, f32 rz);

/**
 * @brief Places the target on its bound point and stores the matrix
 *
 * @param pObj Object holding the bound entry at 0x100
 * @param pTarget Target whose matrix at 0x7C receives the result
 */
extern "C" void fn_802717CC(void* pObj, void* pTarget) {
    nw4r::math::VEC3 pos;
    nw4r::math::MTX34 mtx;
    void* pHolder = *(void**)((u8*)pObj + 0x100);

    fn_80257418(&pos, *(void**)pHolder, 1);
    fn_801BEB18(&mtx);

    if (((u8*)pTarget)[0xF5] != 0) {
        fn_801BEB00(&mtx, lbl_804C3838, lbl_804C3864 + lbl_804BE344,
                    lbl_804C3838);
    } else {
        fn_801BEB00(&mtx, lbl_804C3838, lbl_804BE344, lbl_804C3838);
    }

    f32* pMatrix = (f32*)((u8*)pTarget + 0x7C);

    pMatrix[0] = mtx[0][0];
    pMatrix[1] = mtx[0][1];
    pMatrix[2] = mtx[0][2];
    pMatrix[3] = pos.x;
    pMatrix[4] = mtx[1][0];
    pMatrix[5] = mtx[1][1];
    pMatrix[6] = mtx[1][2];
    pMatrix[7] = pos.y;
    pMatrix[8] = mtx[2][0];
    pMatrix[9] = mtx[2][1];
    pMatrix[10] = mtx[2][2];
    pMatrix[11] = pos.z;
}
