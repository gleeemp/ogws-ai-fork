#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Forward declarations
struct Unk8029C0A0;
struct Unk804BF870;

// Declarations of functions defined in other units
extern "C" void fn_80297924(void* pObj);
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj,
                                           int freeFlag);
extern "C" void fn_802A37C8(void* pOut, void* pIn);
extern "C" void fn_80296E30(void* pOut, void* pA, void* pB);
extern "C" void fn_80294584(void* pObj);
extern "C" void fn_80292678(void* pObj, void* pArg);

//! Vtable of the object handled by this unit
extern u32 lbl_803C7A60[];

extern "C" {
// Declarations of data defined in other units
Unk804BF870* lbl_804BF870;
f32 lbl_804BF898;
f32 lbl_804BF89C;
f32 lbl_804BF8A0;
f32 lbl_804BF8A4;
f32 lbl_804BF8A8;
f32 lbl_804BF8AC;
u8 lbl_804BF8B0;
void* lbl_804BF868;
f32 lbl_804C4114;
f32 lbl_804C4118;
f32 lbl_804C411C;
f32 lbl_804C4120;
f32 lbl_804C4124;
f32 lbl_804C4128;
f32 lbl_804C412C;
f32 lbl_804C4130;
f32 lbl_804C4134;
f32 lbl_804C4138;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk8029C0A0 {
    // total size: 0x58
    u32 vtable;                   // offset 0x0, size 0x4
    u32 field_0x04;               // offset 0x4, size 0x4
    f32 mtx[4][3];                // offset 0x8, size 0x30
    f32 field_0x38;               // offset 0x38, size 0x4
    nw4r::math::VEC3* pRow_0x3C;  // offset 0x3C, size 0x4
    nw4r::math::VEC3* pPos_0x40;  // offset 0x40, size 0x4
    RPGrpCamera* mpCamera;        // offset 0x44, size 0x4
    u8 pad_0x48[0xC];             // offset 0x48, size 0xC
    bool field_0x54;              // offset 0x54, size 0x1
    u8 field_0x55;                // offset 0x55, size 0x1
};

/**
 * @brief Camera created by this unit, up to its state flags
 */
struct UnkRPGrpCamera {
    // total size: 0x114
    u8 pad_0x00[0x90];             // offset 0x0, size 0x90
    f32 mtx_0x90[3][4];            // offset 0x90, size 0x30
    u8 pad_0xC0[0x40];             // offset 0xC0, size 0x40
    nw4r::math::VEC3 mForward;     // offset 0x100, size 0xC
    s32 field_0x10C;               // offset 0x10C, size 0x4
    u16 field_0x110;               // offset 0x110, size 0x2
};

/**
 * @brief Object that receives the angle calculated by this unit
 */
struct Unk804BF870Obj {
    // total size: 0x28
    u8 pad_0x00[0x24];  // offset 0x0, size 0x24
    f32 field_0x24;     // offset 0x24, size 0x4
};

/**
 * @brief Camera root used by this unit
 */
struct Unk804BF870 {
    // total size: 0xC
    u8 pad_0x00[0x8];         // offset 0x0, size 0x8
    Unk804BF870Obj* pObj_0x8; // offset 0x8, size 0x4
};

/**
 * @brief Context of the camera manager
 */
struct Unk8029C180Ctx {
    // total size: 0x88
    u8 pad_0x00[0x84];  // offset 0x0, size 0x84
    u32 field_0x84;     // offset 0x84, size 0x4
};

/**
 * @brief Root of the camera manager
 */
struct Unk8029C180Root {
    // total size: 0x338
    u8 pad_0x00[0x334];            // offset 0x0, size 0x334
    Unk8029C180Ctx* pContext;      // offset 0x334, size 0x4
};

extern "C" {
Unk8029C180Root* lbl_804BF8D0;
}

/**
 * @brief Tests whether the camera angle is past the half turn
 */
extern "C" s32 fn_8029BBB4() {
    s32 ret = 0;

    if (lbl_804C4114 != lbl_804BF898) {
        if (lbl_804BF8A8 > lbl_804C4118) {
            ret = 1;
        }
    }

    return ret;
}

/**
 * @brief Enables the camera angle update
 */
extern "C" void fn_8029BBE0() {
    lbl_804BF8B0 = 1;
}

/**
 * @brief Steps the camera tilt angle towards its target
 */
// TODO(fork): 95.37% registers: same 54 instructions; mwcc keeps lbl_804BF898 in f3 where
// retail uses f2 and hoists retail's first lfs above the LR store.
extern "C" void fn_8029BBEC() {
    if (lbl_804C4114 != lbl_804BF898) {
        if (lbl_804BF8A8 < lbl_804BF8AC) {
            if (lbl_804BF8A8 < lbl_804C4118) {
                f32 next = lbl_804BF8A8 + lbl_804BF89C;
                lbl_804BF8A8 = next > lbl_804C4118 ? lbl_804C4118 : next;
            } else {
                f32 next = lbl_804BF8A8 + lbl_804BF8A0;
                lbl_804BF8A8 = next > lbl_804C411C ? lbl_804C411C : next;
            }

            f32 cos = nw4r::math::CosFIdx(lbl_804BF8A8 * lbl_804C4120);
            lbl_804BF8A4 = lbl_804BF898 * -(1.0f - cos) * lbl_804C4128;
        } else {
            lbl_804BF8A4 = lbl_804BF8A4 +
                           (lbl_804C412C + lbl_804BF898 - lbl_804BF8A4) *
                               lbl_804C4130;
        }
    }
}

/**
 * @brief Stores the camera angle parameters
 *
 * @param f1 Unknown parameter
 * @param f2 Unknown parameter
 * @param f3 Unknown parameter
 * @param f4 Unknown parameter
 */
extern "C" void fn_8029BCC4(f32 f1, f32 f2, f32 f3, f32 f4) {
    if (lbl_804BF8B0 == 0) {
        return;
    }

    if (lbl_804C4114 != lbl_804BF898) {
        return;
    }

    lbl_804BF898 = f1;
    lbl_804BF89C = f2;
    lbl_804BF8A0 = f3;
    lbl_804BF8A4 = lbl_804C4114;
    lbl_804BF8A8 = lbl_804C4114;
    lbl_804BF8AC = f4;
}

/**
 * @brief Clears the camera angle parameters
 */
extern "C" void fn_8029BCFC() {
    lbl_804BF8B0 = 0;
    lbl_804BF898 = lbl_804C4114;
    lbl_804BF89C = lbl_804C4114;
    lbl_804BF8A0 = lbl_804C4114;
    lbl_804BF8A4 = lbl_804C4114;
    lbl_804BF8A8 = lbl_804C4114;
    lbl_804BF8AC = lbl_804C4114;
}

/**
 * @brief Passes the object on to another function
 *
 * @param pObj Object
 */
extern "C" void fn_8029BD24(void* pObj) {
    fn_80297924(pObj);
}

/**
 * @brief Computes the negated camera-space vector of the camera forward
 *
 * @param pThis Camera object
 * @param pVec Vector to write
 */
extern "C" void fn_8029BD28(Unk8029C0A0* pThis, nw4r::math::VEC3* pVec) {
    UnkRPGrpCamera* pCamera = (UnkRPGrpCamera*)pThis->mpCamera;
    nw4r::math::VEC3 vec = pCamera->mForward;

    fn_802A37C8(pVec, &vec);

    pVec->x = -pVec->x;
    pVec->y = -pVec->y;
}

/**
 * @brief Computes the tilt-scaled dot product of a direction with the camera
 *
 * @param pThis Camera object
 * @param pArg Direction argument
 * @return Scaled dot product
 */
extern "C" f32 fn_8029BD90(Unk8029C0A0* pThis, void* pArg) {
    nw4r::math::VEC3 vec;

    fn_80296E30(&vec, pThis->pPos_0x40, pArg);

    f32 dot = nw4r::math::VEC3Dot(&vec, pThis->pRow_0x3C + 2);
    f32 scale = pThis->field_0x38;

    return dot * scale * lbl_804C4134;
}

/**
 * @brief Tests whether a point is within the given radius on the ground plane
 *
 * @param pThis Camera object
 * @param pSrc Point to test
 * @param radius Radius to test against
 * @return Whether the point is inside the radius
 */
extern "C" bool fn_8029BDF8(Unk8029C0A0* pThis, const nw4r::math::VEC3* pSrc,
                            f32 radius) {
    f32 r2 = radius * radius;
    nw4r::math::VEC2 diff;
    diff.x = pThis->pPos_0x40->x - pSrc->x;
    diff.y = pThis->pPos_0x40->z - pSrc->z;

    return diff.x * diff.x + diff.y * diff.y < r2;
}

/**
 * @brief Computes a tilt-scaled squared distance between two points
 *
 * @param pThis Camera object
 * @param pSrc Point to measure from
 * @return Scaled squared distance
 */
extern "C" f32 fn_8029BE40(Unk8029C0A0* pThis, const nw4r::math::VEC3* pSrc) {
    nw4r::math::VEC2 diff;

    diff.y = pThis->pPos_0x40->z - pSrc->z;
    diff.x = pThis->pPos_0x40->x - pSrc->x;

    f32 scale = lbl_804C4134 * pThis->field_0x38;

    return scale * (scale * (diff.x * diff.x + diff.y * diff.y));
}

/**
 * @brief Transposes the camera matrix into the camera and recalculates it
 *
 * @param pObj Object
 */
extern "C" void fn_8029BE8C(Unk8029C0A0* pObj) {
    nw4r::math::MTX34 mtx;

    mtx.m[0][0] = pObj->mtx[0][0];
    mtx.m[0][1] = pObj->mtx[1][0];
    mtx.m[0][2] = pObj->mtx[2][0];
    mtx.m[0][3] = pObj->mtx[3][0];

    mtx.m[1][0] = pObj->mtx[0][1];
    mtx.m[1][1] = pObj->mtx[1][1];
    mtx.m[1][2] = pObj->mtx[2][1];
    mtx.m[1][3] = pObj->mtx[3][1];

    mtx.m[2][0] = pObj->mtx[0][2];
    mtx.m[2][1] = pObj->mtx[1][2];
    mtx.m[2][2] = pObj->mtx[2][2];
    mtx.m[2][3] = pObj->mtx[3][2];

    if (lbl_804BF870 != NULL && lbl_804BF870->pObj_0x8 != NULL) {
        lbl_804BF870->pObj_0x8->field_0x24 = lbl_804C4138 * lbl_804BF8A4;
    }

    UnkRPGrpCamera* pCamera = (UnkRPGrpCamera*)pObj->mpCamera;
    PSMTXCopy(mtx, pCamera->mtx_0x90);
    pObj->mpCamera->CalcMatrix();
}

/**
 * @brief Copies the camera matrix of the specified object
 *
 * @param pDst Object to copy to
 * @param pSrc Object to copy from
 */
extern "C" void fn_8029BF54(Unk8029C0A0* __restrict pDst,
                            const Unk8029C0A0* __restrict pSrc) {
    pDst->mtx[0][0] = pSrc->mtx[0][0];
    pDst->mtx[0][1] = pSrc->mtx[0][1];
    pDst->mtx[0][2] = pSrc->mtx[0][2];
    pDst->mtx[1][0] = pSrc->mtx[1][0];
    pDst->mtx[1][1] = pSrc->mtx[1][1];
    pDst->mtx[1][2] = pSrc->mtx[1][2];
    pDst->mtx[2][0] = pSrc->mtx[2][0];
    pDst->mtx[2][1] = pSrc->mtx[2][1];
    pDst->mtx[2][2] = pSrc->mtx[2][2];
    pDst->mtx[3][0] = pSrc->mtx[3][0];
    pDst->mtx[3][1] = pSrc->mtx[3][1];
    pDst->mtx[3][2] = pSrc->mtx[3][2];
    pDst->field_0x38 = pSrc->field_0x38;
}

/**
 * @brief Reinitializes the camera matrix and notifies the camera manager
 *
 * @param pObj Object
 */
extern "C" void fn_8029BFC0(Unk8029C0A0* pObj) {
    f32 angle = lbl_804C4138;
    f32 zero = lbl_804C4114;
    f32 one = lbl_804C4124;

    pObj->mtx[0][0] = one;
    pObj->mtx[0][1] = zero;
    pObj->mtx[0][2] = zero;
    pObj->mtx[1][0] = zero;
    pObj->mtx[1][1] = one;
    pObj->mtx[1][2] = zero;
    pObj->mtx[2][0] = zero;
    pObj->mtx[2][1] = zero;
    pObj->mtx[2][2] = one;
    pObj->mtx[3][0] = zero;
    pObj->mtx[3][1] = zero;
    pObj->mtx[3][2] = zero;
    pObj->field_0x38 = angle;

    ((UnkRPGrpCamera*)pObj->mpCamera)->field_0x110 &= ~0x8;

    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
}

/**
 * @brief Reinitializes the camera matrix
 *
 * @param pObj Object
 */
extern "C" void fn_8029C04C(Unk8029C0A0* pObj) {
    f32 angle;
    f32 zero;
    f32 one;

    zero = lbl_804C4114;
    one = lbl_804C4124;
    angle = lbl_804C4138;

    pObj->mtx[0][0] = one;
    pObj->mtx[0][1] = zero;
    pObj->mtx[0][2] = zero;
    pObj->mtx[1][0] = zero;
    pObj->mtx[1][1] = one;
    pObj->mtx[1][2] = zero;
    pObj->mtx[2][0] = zero;
    pObj->mtx[2][1] = zero;
    pObj->mtx[2][2] = one;
    pObj->mtx[3][0] = zero;
    pObj->mtx[3][1] = zero;
    pObj->mtx[3][2] = zero;
    pObj->field_0x38 = angle;

    ((UnkRPGrpCamera*)pObj->mpCamera)->field_0x110 &= ~0x8;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" Unk8029C0A0* fn_8029C0A0(Unk8029C0A0* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj);

    pObj->vtable = (u32)lbl_803C7A60;
    pObj->pRow_0x3C = (nw4r::math::VEC3*)pObj->mtx[0];
    pObj->pPos_0x40 = (nw4r::math::VEC3*)pObj->mtx[3];
    pObj->field_0x04 = 0;
    pObj->mpCamera = new RPGrpCamera();
    ((UnkRPGrpCamera*)pObj->mpCamera)->field_0x10C = 1;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_8029C11C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Returns the flag at the end of the specified object
 *
 * @param pObj Object
 */
extern "C" u8 fn_8029C178(Unk8029C0A0* pObj) {
    return pObj->field_0x55;
}

/**
 * @brief Toggles the camera sound of the local player
 *
 * @param pObj Object
 */
extern "C" void fn_8029C180(Unk8029C0A0* pObj) {
    if (pObj->field_0x54 != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x1F, 1 << lbl_804BF8D0->pContext->field_0x84);

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x20, 1 << lbl_804BF8D0->pContext->field_0x84);
    } else {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x21, 1 << lbl_804BF8D0->pContext->field_0x84);

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            0x22, 1 << lbl_804BF8D0->pContext->field_0x84);
    }

    pObj->field_0x54 = !pObj->field_0x54;
}
