#include <Pack/types_pack.h>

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
extern Unk804BF870* lbl_804BF870;
f32 lbl_804BF898;
f32 lbl_804BF89C;
f32 lbl_804BF8A0;
f32 lbl_804BF8A4;
f32 lbl_804BF8A8;
f32 lbl_804BF8AC;
u8 lbl_804BF8B0;
extern void* lbl_804BF868;

extern Unk8029C180Root* lbl_804BF8D0;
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
 * @brief Field of view a camera starts with, in degrees
 */
const f32 RPGolCamera::scDefaultFovY = 55.0f;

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
 * @brief Reinitializes the camera matrix
 */
void RPGolCamera::Reset() {
    f32 angle = scDefaultFovY;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    mMtx[0].x = one;
    mMtx[0].y = zero;
    mMtx[0].z = zero;
    mMtx[1].x = zero;
    mMtx[1].y = one;
    mMtx[1].z = zero;
    mMtx[2].x = zero;
    mMtx[2].y = zero;
    mMtx[2].z = one;
    mMtx[3].x = zero;
    mMtx[3].y = zero;
    mMtx[3].z = zero;
    mFovY = angle;

    mpCamera->mFlags &= ~0x8; // at 0x110, clears the rotation sync flag
}

/**
 * @brief Reinitializes the camera matrix and notifies the camera manager
 */
void RPGolCamera::unk14() {
    f32 angle = scDefaultFovY;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    mMtx[0].x = one;
    mMtx[0].y = zero;
    mMtx[0].z = zero;
    mMtx[1].x = zero;
    mMtx[1].y = one;
    mMtx[1].z = zero;
    mMtx[2].x = zero;
    mMtx[2].y = zero;
    mMtx[2].z = one;
    mMtx[3].x = zero;
    mMtx[3].y = zero;
    mMtx[3].z = zero;
    mFovY = angle;

    mpCamera->mFlags &= ~0x8; // at 0x110, clears the rotation sync flag

    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, this);
}

/**
 * @brief Copies the camera matrix of the specified object
 *
 * @param pSrc Object to copy from
 */
void RPGolCamera::unk18(const RPGolCamera* pSrc) {
    mMtx[0].x = pSrc->mMtx[0].x;
    mMtx[0].y = pSrc->mMtx[0].y;
    mMtx[0].z = pSrc->mMtx[0].z;
    mMtx[1].x = pSrc->mMtx[1].x;
    mMtx[1].y = pSrc->mMtx[1].y;
    mMtx[1].z = pSrc->mMtx[1].z;
    mMtx[2].x = pSrc->mMtx[2].x;
    mMtx[2].y = pSrc->mMtx[2].y;
    mMtx[2].z = pSrc->mMtx[2].z;
    mMtx[3].x = pSrc->mMtx[3].x;
    mMtx[3].y = pSrc->mMtx[3].y;
    mMtx[3].z = pSrc->mMtx[3].z;
    mFovY = pSrc->mFovY;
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
        lbl_804BF870->pObj_0x8->mUnk24 = RPGolCamera::scDefaultFovY * lbl_804BF8A4;
    }

    PSMTXCopy(mtx, pObj->mpCamera->mDirectWorldMtx);
    pObj->mpCamera->CalcMatrix();
}

/**
 * @brief Computes a tilt-scaled squared distance between two points
 *
 * @param pThis Camera object
 * @param pSrc Point to measure from
 * @return Scaled squared distance
 */
extern "C" f32 fn_8029BE40(RPGolCamera* pThis, nw4r::math::VEC3* pSrc) {
    nw4r::math::VEC2 diff;

    diff.y = pThis->mpPos->z - pSrc->z;
    diff.x = pThis->mpPos->x - pSrc->x;

    f32 scale = pThis->GetFovY() * (1.0f / RPGolCamera::scDefaultFovY);

    return scale * (scale * (diff.x * diff.x + diff.y * diff.y));
}

/**
 * @brief Tests whether a point is within the given radius on the ground plane
 *
 * @param pThis Camera object
 * @param pSrc Point to test
 * @param radius Radius to test against
 * @return Whether the point is inside the radius
 */
extern "C" bool fn_8029BDF8(RPGolCamera* pThis, nw4r::math::VEC3* pSrc,
                            f32 radius) {
    nw4r::math::VEC2 diff;
    diff.y = pThis->mpPos->z - pSrc->z;
    diff.x = pThis->mpPos->x - pSrc->x;

    return diff.x * diff.x + diff.y * diff.y < radius * radius;
}

/**
 * @brief Computes the tilt-scaled dot product of a direction with the camera
 *
 * @param pThis Camera object
 * @param pArg Direction argument
 * @return Scaled dot product
 */
extern "C" f32 fn_8029BD90(const RPGolCamera* pThis, void* pArg) {
    nw4r::math::VEC3 vec;

    fn_80296E30(&vec, pThis->mpPos, pArg);

    f32 dot = nw4r::math::VEC3Dot(&vec, pThis->mpRow + 2);
    f32 scale = pThis->mFovY;

    return dot * scale * (1.0f / RPGolCamera::scDefaultFovY);
}

/**
 * @brief Computes the negated camera-space vector of the camera forward
 *
 * @param pThis Camera object
 * @param pVec Vector to write
 */
extern "C" void fn_8029BD28(const RPGolCamera* pThis, nw4r::math::VEC3* pVec) {
    nw4r::math::VEC3 vec = pThis->mpCamera->mForward;

    fn_802A37C8(pVec, &vec);

    pVec->x = -pVec->x;
    pVec->y = -pVec->y;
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
 * @brief Clears the camera angle parameters
 */
extern "C" void fn_8029BCFC() {
    lbl_804BF8B0 = 0;
    lbl_804BF898 = 0.0f;
    lbl_804BF89C = 0.0f;
    lbl_804BF8A0 = 0.0f;
    lbl_804BF8A4 = 0.0f;
    lbl_804BF8A8 = 0.0f;
    lbl_804BF8AC = 0.0f;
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

    if (0.0f != lbl_804BF898) {
        return;
    }

    lbl_804BF898 = f1;
    lbl_804BF89C = f2;
    lbl_804BF8A0 = f3;
    lbl_804BF8A4 = 0.0f;
    lbl_804BF8A8 = 0.0f;
    lbl_804BF8AC = f4;
}

/**
 * @brief Steps the camera tilt angle towards its target
 */
// TODO(fork): 95.37% registers: same 54 instructions; mwcc keeps lbl_804BF898 in f3 where
// retail uses f2 and hoists retail's first lfs above the LR store.
extern "C" void fn_8029BBEC() {
    if (0.0f != lbl_804BF898) {
        if (lbl_804BF8A8 < lbl_804BF8AC) {
            if (lbl_804BF8A8 < NW4R_MATH_PI) {
                f32 next = lbl_804BF8A8 + lbl_804BF89C;
                lbl_804BF8A8 = next > NW4R_MATH_PI ? NW4R_MATH_PI : next;
            } else {
                f32 next = lbl_804BF8A8 + lbl_804BF8A0;
                lbl_804BF8A8 = next > (2.0f * NW4R_MATH_PI) ? 2.0f * NW4R_MATH_PI : next;
            }

            f32 cos = nw4r::math::CosRad(lbl_804BF8A8);
            lbl_804BF8A4 = lbl_804BF898 * -(1.0f - cos) * 0.5f;
        } else {
            lbl_804BF8A4 = lbl_804BF8A4 +
                           (0.25f + lbl_804BF898 - lbl_804BF8A4) *
                               0.03f;
        }
    }
}

/**
 * @brief Enables the camera angle update
 */
extern "C" void fn_8029BBE0() {
    lbl_804BF8B0 = 1;
}

/**
 * @brief Tests whether the camera angle is past the half turn
 */
extern "C" s32 fn_8029BBB4() {
    s32 ret = 0;

    if (0.0f != lbl_804BF898) {
        if (lbl_804BF8A8 > NW4R_MATH_PI) {
            ret = 1;
        }
    }

    return ret;
}
