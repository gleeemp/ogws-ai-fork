// Behaviour-equivalent tier (plan 96): the inverse inertia of the rigid body's
// current transform, half of it, written into the given matrix row.
#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// The rigid body this unit works on: its transform (mMtxInv) and the position
// and orientation it tracks (mVec80, mQuatA4).
struct Unk801B9EC0 {
    f32 unk00;                       // at 0x000
    Mtx mMtx;                        // at 0x004
    f32 unk34;                       // at 0x034
    Mtx mMtxInv;                     // at 0x038
    nw4r::math::VEC3 mVec68;         // at 0x068
    nw4r::math::VEC3 mVec74;         // at 0x074
    nw4r::math::VEC3 mVec80;         // at 0x080
    nw4r::math::VEC3 mVec8C;         // at 0x08C
    nw4r::math::VEC3 mVec98;         // at 0x098
    Quaternion mQuatA4;              // at 0x0A4
    nw4r::math::VEC3 mVecB4;         // at 0x0B4
    nw4r::math::MTX33 mMtx33;        // at 0x0C0
};

/**
 * @brief Calculates the inverse inertia of the specified rigid body
 *
 * @param pObj Rigid body
 * @param pDest[out] Destination matrix
 */
extern "C" void fn_801BAAF4(Unk801B9EC0* pObj, f32 (*pDest)[4]) {
    f32 t0 = pObj->mVec80.y * pObj->mMtx33.m[0][1];
    f32 t1 = pObj->mVec80.y * pObj->mMtx33.m[1][1];
    f32 t2 = pObj->mVec80.y * pObj->mMtx33.m[2][1];

    t0 = pObj->mVec80.x * pObj->mMtx33.m[0][0] + t0;
    t0 = pObj->mVec80.z * pObj->mMtx33.m[0][2] + t0;

    t1 = pObj->mVec80.y * pObj->mMtx33.m[1][0] + t1;
    t1 = pObj->mVec80.y * pObj->mMtx33.m[1][2] + t1;

    t2 = pObj->mVec80.z * pObj->mMtx33.m[2][0] + t2;
    t2 = pObj->mVec80.z * pObj->mMtx33.m[2][2] + t2;

    pDest[0][3] = 1.0f;
    pDest[0][0] = 0.5f * t0;
    pDest[0][1] = 0.5f * t1;
    pDest[0][2] = 0.5f * t2;
}
