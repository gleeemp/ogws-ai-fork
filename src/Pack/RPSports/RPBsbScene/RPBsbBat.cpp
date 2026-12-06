#include <types.h>
#include <nw4r/math.h>
#include <Pack/RPKernel/RPSysKokeshi.h>

// Forward declarations
struct UnkBat;

/**
 * @brief Object operated on by this unit
 */
struct UnkBat {
    u8 pad_00[0x40];        // at 0x0
    RPSysKokeshi* mpBody;   // at 0x40
    u8 pad_44[0xB1];        // at 0x44
    u8 field_0xF5;          // at 0xf5
    u8 pad_F6[0x2E];        // at 0xf6
    u8 field_0x124;         // at 0x124
    f32 field_0x128;        // at 0x128
    u8 pad_12C[0x1C];        // at 0x12c
    nw4r::math::MTX34 field_0x148; // at 0x148
};

// Extern Data
extern f32 lbl_804BDEF4;
extern f32 lbl_804BDF04;
extern f32 lbl_804C3408;
extern f32 lbl_804C340C;
extern f32 lbl_804C3410;
extern f32 lbl_804C3414;
extern f32 lbl_804C3418;
extern f32 lbl_804C341C;
extern f32 lbl_804BDEF8;
extern f32 lbl_804BDEFC;
extern f32 lbl_804BDF00;

// Extern Functions
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx);
extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut, const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 t);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" f32 fn_801BF354(const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB,
                           nw4r::math::VEC3* pOut);
extern "C" void fn_801BEC50(nw4r::math::VEC3* pOut, const Mtx pMtx,
                           const nw4r::math::VEC3* pVec);
extern "C" void fn_80258D64(UnkBat* pObj, const nw4r::math::MTX34* pA,
                           nw4r::math::MTX34* pB);

/**
 * @brief Computes the bat's head matrix and copies it to the output
 *
 * @param pObj Object
 * @param pOut Output matrix
 */
extern "C" void fn_80258BE4(UnkBat* pObj, nw4r::math::MTX34* pOut) {
    nw4r::math::MTX34 headMtx;
    pObj->mpBody->GetHeadJointMtx(
        reinterpret_cast<EGG::Matrix34f*>(&headMtx));

    if (pObj->field_0xF5) {
        nw4r::math::VEC3 vec;
        fn_801BEC2C(&vec, &headMtx, 2);
        vec.x *= lbl_804C340C;
        vec.y *= lbl_804C340C;
        vec.z *= lbl_804C340C;
        headMtx.m[0][2] = vec.x;
        headMtx.m[1][2] = vec.y;
        headMtx.m[2][2] = vec.z;
    }

    nw4r::math::MTX34 swingMtx;
    fn_80258D64(pObj, &headMtx, &swingMtx);

    nw4r::math::MTX34 outMtx;
    fn_801BEFC4(&outMtx, &headMtx, &swingMtx, pObj->field_0x128);

    pOut->m[0][0] = outMtx.m[0][0];
    pOut->m[0][1] = outMtx.m[0][1];
    pOut->m[0][2] = outMtx.m[0][2];
    pOut->m[0][3] = outMtx.m[0][3];
    pOut->m[1][0] = outMtx.m[1][0];
    pOut->m[1][1] = outMtx.m[1][1];
    pOut->m[1][2] = outMtx.m[1][2];
    pOut->m[1][3] = outMtx.m[1][3];
    pOut->m[2][0] = outMtx.m[2][0];
    pOut->m[2][1] = outMtx.m[2][1];
    pOut->m[2][2] = outMtx.m[2][2];
    pOut->m[2][3] = outMtx.m[2][3];
}

/**
 * @brief Computes the bat's head matrix against the given matrix
 *
 * @param pObj Object
 * @param pMtxIn Input matrix
 * @param pOut Output matrix
 */
extern "C" void fn_80258AC4(UnkBat* pObj, nw4r::math::MTX34* pMtxIn,
                            nw4r::math::MTX34* pOut) {
    nw4r::math::MTX34 headMtx;
    pObj->mpBody->GetHeadJointMtx(
        reinterpret_cast<EGG::Matrix34f*>(&headMtx));

    if (pObj->field_0xF5) {
        nw4r::math::VEC3 vec;
        fn_801BEC2C(&vec, &headMtx, 2);
        vec.x *= lbl_804C340C;
        vec.y *= lbl_804C340C;
        vec.z *= lbl_804C340C;
        headMtx.m[0][2] = vec.x;
        headMtx.m[1][2] = vec.y;
        headMtx.m[2][2] = vec.z;
    }

    nw4r::math::MTX34 swingMtx;
    fn_80258D64(pObj, pMtxIn, &swingMtx);

    nw4r::math::MTX34 outMtx;
    fn_801BEFC4(&outMtx, &headMtx, &swingMtx, pObj->field_0x128);

    pOut->m[0][0] = outMtx.m[0][0];
    pOut->m[0][1] = outMtx.m[0][1];
    pOut->m[0][2] = outMtx.m[0][2];
    pOut->m[0][3] = outMtx.m[0][3];
    pOut->m[1][0] = outMtx.m[1][0];
    pOut->m[1][1] = outMtx.m[1][1];
    pOut->m[1][2] = outMtx.m[1][2];
    pOut->m[1][3] = outMtx.m[1][3];
    pOut->m[2][0] = outMtx.m[2][0];
    pOut->m[2][1] = outMtx.m[2][1];
    pOut->m[2][2] = outMtx.m[2][2];
    pOut->m[2][3] = outMtx.m[2][3];
}

/**
 * @brief Updates the bat's swing value towards its target
 *
 * @param pObj Object
 * @param f1 Swing amount
 */
extern "C" void fn_80258CF8(UnkBat* pObj, f32 f1) {
    if (pObj->field_0x124) {
        f32 max = lbl_804C3408;
        f32 limit = lbl_804C3410;
        f32 cur = pObj->field_0x128;
        f1 = f1 * ((max - cur) * lbl_804BDF04) + cur;
        pObj->field_0x128 = f1;
        if (f1 > limit) {
            pObj->field_0x128 = max;
        }
    } else {
        f32 limit = lbl_804C3414;
        f32 cur = pObj->field_0x128;
        f1 = f1 * (-cur * lbl_804BDF04) + cur;
        pObj->field_0x128 = f1;
        if (f1 < limit) {
            pObj->field_0x128 = lbl_804C3418;
        }
    }
}

/**
 * @brief Builds the bat swing basis matrix from the head matrix
 *
 * @param pObj Object
 * @param pA Head matrix
 * @param pB Output matrix
 */
extern "C" void fn_80258D64(UnkBat* pObj, const nw4r::math::MTX34* pA,
                           nw4r::math::MTX34* pB) {
    nw4r::math::VEC3 v0;
    fn_801BEC2C(&v0, pA, 0);

    nw4r::math::VEC3 v1;
    fn_801BEC2C(&v1, pA, 1);

    nw4r::math::VEC3 v3;
    fn_801BEC2C(&v3, pA, 3);

    nw4r::math::VEC3 tmp;
    tmp.x = lbl_804BDEF4;
    tmp.y = lbl_804C3418;
    tmp.z = lbl_804C3418;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3 proj2;
    nw4r::math::VEC3 side;
    nw4r::math::VEC3 up;
    nw4r::math::VEC3 tmp2;

    fn_801BEC50(&tmp2, pA->mtx, &tmp);
    tmp = tmp2;
    fn_801BF1CC(&dir, (nw4r::math::VEC3*)&pObj->field_0x148, &tmp);

    nw4r::math::VEC3 d1;
    nw4r::math::VEC3 d2;
    nw4r::math::VEC3 d3;

    bool shortDir = dir.LenSq() <= lbl_804C341C;
    if (shortDir) {
        dir.x = v1.x;
        dir.y = v1.y;
        dir.z = v1.z;
    } else {
        PSVECNormalize(dir, dir);
    }

    cross.x = v1.x;
    cross.y = v1.y;
    cross.z = v1.z;
    f32 dot = fn_801BF354(&dir, &cross, &proj2);
    if (dot < lbl_804BDF00) {
        cross.x *= lbl_804BDF00;
        cross.y *= lbl_804BDF00;
        cross.z *= lbl_804BDF00;

        fn_801BF1CC(&d1, &cross, &proj2);
        dir.x += d1.x;
        dir.y += d1.y;
        dir.z += d1.z;
        PSVECNormalize(dir, dir);
    }

    cross.x = v0.x;
    cross.y = v0.y;
    cross.z = v0.z;
    dot = fn_801BF354(&dir, &cross, &proj2);
    if (dot > lbl_804BDEFC) {
        cross.x *= lbl_804BDEFC;
        cross.y *= lbl_804BDEFC;
        cross.z *= lbl_804BDEFC;

        fn_801BF1CC(&d2, &cross, &proj2);
        dir.x += d2.x;
        dir.y += d2.y;
        dir.z += d2.z;
        PSVECNormalize(dir, dir);
    } else if (dot < lbl_804BDEF8) {
        cross.x *= lbl_804BDEF8;
        cross.y *= lbl_804BDEF8;
        cross.z *= lbl_804BDEF8;

        fn_801BF1CC(&d3, &cross, &proj2);
        dir.x += d3.x;
        dir.y += d3.y;
        dir.z += d3.z;
        PSVECNormalize(dir, dir);
    }

    side.x = v0.x;
    side.y = v0.y;
    side.z = v0.z;

    PSVECCrossProduct(side, dir, up);
    PSVECNormalize(up, up);
    PSVECCrossProduct(dir, up, side);

    pB->m[0][0] = side.x;
    pB->m[1][0] = side.y;
    pB->m[2][0] = side.z;
    pB->m[0][1] = dir.x;
    pB->m[1][1] = dir.y;
    pB->m[2][1] = dir.z;
    pB->m[0][2] = up.x;
    pB->m[1][2] = up.y;
    pB->m[2][2] = up.z;
    pB->m[0][3] = v3.x;
    pB->m[1][3] = v3.y;
    pB->m[2][3] = v3.z;
}
