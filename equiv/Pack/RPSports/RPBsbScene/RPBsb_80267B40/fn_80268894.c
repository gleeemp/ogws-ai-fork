// Behaviour-equivalent tier: places the object's box at a position. It stores the position at 0x154, builds a
// yaw/pitch matrix at 0xF4 (identity, the XYZ rotation, then the position in its translation column), and keeps
// the inverse of that matrix at 0x124. The translation is the position plus a setback built from two constants.
#include <Pack/types_pack.h>

#include <nw4r/math/math_types.h>
#include <revolution/MTX/vec.h>

// Extern Data
extern "C" f32 lbl_804C36E4; // Scale (1.0)
extern "C" f32 lbl_804C36E8; // Angle
extern "C" f32 lbl_804C36F4; // Rotation step
extern "C" f32 lbl_804BE1D0; // Offset
extern "C" f32 lbl_804BE1D4; // Offset
extern "C" f32 lbl_804BE1E0; // Offset (0.0)

// Extern Functions
extern "C" u32 fn_801BEABC(Mtx pOut, const Mtx pIn);
extern "C" void fn_801BEB00(Mtx pMtx, f32 rx, f32 ry, f32 rz);
extern "C" void fn_801BEB18(Mtx pMtx);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);

/**
 * @brief Object the unit operates on; only the matrices and the position vector are read here
 *
 * TODO(fork): local view of the object (src/Pack/RPSports/RPBsbScene/RPBsb_80267B40.cpp).
 */
struct Unk80267B40 {
    char unk000[0xF4]; // at 0x0
    Mtx mMtxF4;        // at 0xF4
    Mtx mMtx124;       // at 0x124
    Vec mPos154;       // at 0x154
};

/**
 * @brief Builds the orientation matrix of the object from the position and orientation of its box
 *
 * @param pObj Object
 * @param pPos Box position
 */
extern "C" void fn_80268894(Unk80267B40* pObj, const Vec* pPos) {
    Vec offset;
    Vec translation;

    pObj->mPos154 = *pPos;

    offset.x = lbl_804BE1E0;
    offset.y = lbl_804C36E8 * (lbl_804BE1D4 + lbl_804BE1D0);
    offset.z = lbl_804BE1E0;

    fn_801BEB18(pObj->mMtxF4);
    fn_801BEB00(pObj->mMtxF4, lbl_804C36E4, lbl_804C36F4, lbl_804C36E4);

    fn_801BF308(&translation, pPos, &offset);
    pObj->mMtxF4[0][3] = translation.x;
    pObj->mMtxF4[1][3] = translation.y;
    pObj->mMtxF4[2][3] = translation.z;

    fn_801BEABC(pObj->mMtx124, pObj->mMtxF4);
}
