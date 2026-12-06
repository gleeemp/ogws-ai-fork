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
};

// Extern Data
extern f32 lbl_804BDF04;
extern f32 lbl_804C3408;
extern f32 lbl_804C340C;
extern f32 lbl_804C3410;
extern f32 lbl_804C3414;
extern f32 lbl_804C3418;

// Extern Functions
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx);
extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut, const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 t);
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
