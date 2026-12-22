#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Forward declarations
struct Unk804BF870;

// Declarations of functions defined in other units
extern "C" f32 fn_80297924();
extern "C" void fn_802A37C8(void* pOut, void* pIn);
extern "C" void fn_80296E30(void* pOut, void* pA, void* pB);
extern "C" void fn_80294584(void* pObj);
extern "C" void fn_80292678(void* pObj, void* pArg);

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

Unk8029C180Root* lbl_804BF8D0;
}

/**
 * @brief Object that receives the angle calculated by this unit
 */
struct Unk804BF870Obj {
    // total size: 0x28
    char unk00[0x24]; // at 0x0
    f32 mUnk24;       // at 0x24 (angle fn_8029BE8C stores)
};

/**
 * @brief Camera root used by this unit
 */
struct Unk804BF870 {
    // total size: 0xC
    char unk00[0x8];          // at 0x0
    Unk804BF870Obj* pObj_0x8; // at 0x8, size 0x4
};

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
 * @brief Depth of the parameter, the base implementation
 *
 * @return The camera's default depth
 */
f32 RPGolCamera::unk0C(void*) {
    return fn_80297924();
}

/**
 * @brief Computes the negated camera-space vector of the camera forward
 *
 * @param pThis Camera object
 * @param pVec Vector to write
 */
extern "C" void fn_8029BD28(RPGolCamera* pThis, nw4r::math::VEC3* pVec) {
    nw4r::math::VEC3 vec = pThis->mpCamera->mForward;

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
extern "C" f32 fn_8029BD90(RPGolCamera* pThis, void* pArg) {
    nw4r::math::VEC3 vec;

    fn_80296E30(&vec, pThis->mpPos, pArg);

    f32 dot = nw4r::math::VEC3Dot(&vec, pThis->mpRow + 2);
    f32 scale = pThis->mFovY;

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
extern "C" bool fn_8029BDF8(RPGolCamera* pThis, const nw4r::math::VEC3* pSrc,
                            f32 radius) {
    f32 r2 = radius * radius;
    nw4r::math::VEC2 diff;
    diff.x = pThis->mpPos->x - pSrc->x;
    diff.y = pThis->mpPos->z - pSrc->z;

    return diff.x * diff.x + diff.y * diff.y < r2;
}

/**
 * @brief Computes a tilt-scaled squared distance between two points
 *
 * @param pThis Camera object
 * @param pSrc Point to measure from
 * @return Scaled squared distance
 */
extern "C" f32 fn_8029BE40(RPGolCamera* pThis, const nw4r::math::VEC3* pSrc) {
    nw4r::math::VEC2 diff;

    diff.y = pThis->mpPos->z - pSrc->z;
    diff.x = pThis->mpPos->x - pSrc->x;

    f32 scale = lbl_804C4134 * pThis->mFovY;

    return scale * (scale * (diff.x * diff.x + diff.y * diff.y));
}

/**
 * @brief Transposes the camera matrix into the camera and recalculates it
 *
 * @param pObj Object
 */
extern "C" void fn_8029BE8C(RPGolCamera* pObj) {
    nw4r::math::MTX34 mtx;

    mtx._00 = pObj->mMtx[0].x;
    mtx._01 = pObj->mMtx[1].x;
    mtx._02 = pObj->mMtx[2].x;
    mtx._03 = pObj->mMtx[3].x;

    mtx._10 = pObj->mMtx[0].y;
    mtx._11 = pObj->mMtx[1].y;
    mtx._12 = pObj->mMtx[2].y;
    mtx._13 = pObj->mMtx[3].y;

    mtx._20 = pObj->mMtx[0].z;
    mtx._21 = pObj->mMtx[1].z;
    mtx._22 = pObj->mMtx[2].z;
    mtx._23 = pObj->mMtx[3].z;

    if (lbl_804BF870 != NULL && lbl_804BF870->pObj_0x8 != NULL) {
        lbl_804BF870->pObj_0x8->mUnk24 = lbl_804C4138 * lbl_804BF8A4;
    }

    PSMTXCopy(mtx, pObj->mpCamera->mDirectWorldMtx);
    pObj->mpCamera->CalcMatrix();
}

/**
 * @brief Copies the camera matrix of the specified object
 *
 * @param pDst Object to copy to
 * @param pSrc Object to copy from
 */
extern "C" void fn_8029BF54(RPGolCamera* __restrict pDst,
                            const RPGolCamera* __restrict pSrc) {
    pDst->mMtx[0].x = pSrc->mMtx[0].x;
    pDst->mMtx[0].y = pSrc->mMtx[0].y;
    pDst->mMtx[0].z = pSrc->mMtx[0].z;
    pDst->mMtx[1].x = pSrc->mMtx[1].x;
    pDst->mMtx[1].y = pSrc->mMtx[1].y;
    pDst->mMtx[1].z = pSrc->mMtx[1].z;
    pDst->mMtx[2].x = pSrc->mMtx[2].x;
    pDst->mMtx[2].y = pSrc->mMtx[2].y;
    pDst->mMtx[2].z = pSrc->mMtx[2].z;
    pDst->mMtx[3].x = pSrc->mMtx[3].x;
    pDst->mMtx[3].y = pSrc->mMtx[3].y;
    pDst->mMtx[3].z = pSrc->mMtx[3].z;
    pDst->mFovY = pSrc->mFovY;
}

/**
 * @brief Reinitializes the camera matrix and notifies the camera manager
 *
 * @param pObj Object
 */
extern "C" void fn_8029BFC0(RPGolCamera* pObj) {
    f32 angle = lbl_804C4138;
    f32 zero = lbl_804C4114;
    f32 one = lbl_804C4124;

    pObj->mMtx[0].x = one;
    pObj->mMtx[0].y = zero;
    pObj->mMtx[0].z = zero;
    pObj->mMtx[1].x = zero;
    pObj->mMtx[1].y = one;
    pObj->mMtx[1].z = zero;
    pObj->mMtx[2].x = zero;
    pObj->mMtx[2].y = zero;
    pObj->mMtx[2].z = one;
    pObj->mMtx[3].x = zero;
    pObj->mMtx[3].y = zero;
    pObj->mMtx[3].z = zero;
    pObj->mFovY = angle;

    pObj->mpCamera->mFlags &= ~0x8; // at 0x110, clears the rotation sync flag

    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
}

/**
 * @brief Reinitializes the camera matrix
 *
 * @param pObj Object
 */
extern "C" void fn_8029C04C(RPGolCamera* pObj) {
    f32 angle;
    f32 zero;
    f32 one;

    zero = lbl_804C4114;
    one = lbl_804C4124;
    angle = lbl_804C4138;

    pObj->mMtx[0].x = one;
    pObj->mMtx[0].y = zero;
    pObj->mMtx[0].z = zero;
    pObj->mMtx[1].x = zero;
    pObj->mMtx[1].y = one;
    pObj->mMtx[1].z = zero;
    pObj->mMtx[2].x = zero;
    pObj->mMtx[2].y = zero;
    pObj->mMtx[2].z = one;
    pObj->mMtx[3].x = zero;
    pObj->mMtx[3].y = zero;
    pObj->mMtx[3].z = zero;
    pObj->mFovY = angle;

    pObj->mpCamera->mFlags &= ~0x8; // at 0x110, clears the rotation sync flag
}

/**
 * @brief Constructor
 */
RPGolCamera::RPGolCamera() {
    mpRow = mMtx;
    mpPos = &mMtx[3];
    mState = 0;

    mpCamera = new RPGrpCamera();
    //! Camera takes the matrix this class computes, not a G3D animation
    mpCamera->mCameraType = RPGrpCamera::ECameraType_Direct;
}

/**
 * @brief Returns the flag at the end of the specified object
 *
 * @param pObj Object
 */
extern "C" u8 fn_8029C178(RPGolCameraStatic* pObj) {
    return pObj->m55;
}

/**
 * @brief Toggles the camera sound of the local player
 *
 * @param pObj Object
 */
extern "C" void fn_8029C180(RPGolCameraStatic* pObj) {
    if (pObj->m54 != 0) {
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

    pObj->m54 = !pObj->m54;
}
