#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraTilt.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>
#include <nw4r/ut.h>

// Extern Functions
//! Depth of a point along the camera's view (RPGolCamera.cpp)
extern "C" f32 fn_8029BD90(RPGolCamera* pThis, const nw4r::math::VEC3* pPos);
//! Copies the matrix and field of view of a camera (RPGolCamera.cpp)
//! Scales a vector into the given one (RPGolUtlMtx.cpp)
extern "C" void fn_8029859C(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn, f32 scale);
//! Difference of two points (RPGolUtlMtx.cpp)
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);
//! Length of a vector (RPGolUtlMtx.cpp)
extern "C" f32 fn_8029605C(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pIn);
//! Sets the angles of a camera row and returns its scale (RPGolUtlMtx.cpp)
extern "C" f32 fn_802A3CF4(const nw4r::math::VEC3* pRow, f32 angle, f32 scale);
//! Overrides the view of a camera row with a scaled offset (RPGolUtlMtx.cpp)
extern "C" void fn_80295B78(const nw4r::math::VEC3* pRow);
//! Clamps a value between a minimum and a maximum (RPGolUtlMtx.cpp)
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
//! Tests whether the ball of the simulation object is in its shot (RPGolMapObjBall.cpp)
extern "C" s32 fn_802978F0(RPGolSimulateManagerObj* pObj);
//! Tests whether the ball of the simulation object may be hit (RPGolMapObjBall.cpp)
extern "C" s32 fn_80297124(RPGolSimulateManagerObj* pObj);
//! Returns the factor the view is turned with (RPGolMapObjTee.cpp)
extern "C" f32 fn_8029792C();
//! Sets the frame the object of RPGol_802B614C.cpp turns a point with
extern "C" void fn_802B6544(void* pObj, void* pVec, f32 f);
//! Turns a point with the object of RPGol_802B614C.cpp, returning its scale
extern "C" f32 fn_802B65D0(void* pObj, void* pMtx, void* pVec, f32 f);
//! Constructor of the object the tilt keeps at 0x64 (RPGol_802B614C.cpp)
extern "C" void* fn_802B6658(void* pMem);

// Declarations of data defined in other units
//! Root of the camera manager (RPGolCamera.cpp)
extern "C" Unk8029C180Root* lbl_804BF8D0;
//! Draw manager of the golf scene (RPGolDrawManager.cpp)
extern "C" RPGolDrawManager* lbl_804BF870;

extern const f32 lbl_804C4340;
extern const f32 lbl_804C4354;

// Declarations of data defined in this unit
extern f32 lbl_804BF8F8;

/**
 * @brief Initializes the scale the tilt offset is built with
 */
extern "C" void fn_802A79EC() {
    lbl_804BF8F8 = RPGolCamera::scDefaultFovY;
}

/**
 * @brief Destructor
 */
RPGolCameraTilt::~RPGolCameraTilt() {}

/**
 * @brief Constructor
 */
RPGolCameraTilt::RPGolCameraTilt() {
    mState = 2;

    void* pObj = ::operator new(0x4C);
    if (pObj != NULL) {
        pObj = fn_802B6658(pObj);
    }
    mpUnk64 = pObj;
}

/**
 * @brief Copies the camera to update and resets the tilt to the ball
 *
 * @param pSrc Camera to copy
 */
void RPGolCameraTilt::unk18(const RPGolCamera* pSrc) {
    RPGolCamera::unk18(pSrc);

    mUnk48.x = 0.0f;
    mUnk48.y = mpPos->y;

    // Modes 6, 10 and 11 tilt the view towards the ball
    bool flag = false;
    u32 idx = lbl_804BF8D0->pContext->mUnk6C + 0xFFFA;
    if ((u16)idx <= 5 && ((1 << idx) & 0x31) != 0) {
        flag = true;
    }
    f32 f2 = flag ? -18.0f : -8.0f;

    f32 sum = mpPos->y + f2;
    mUnk54 = 0.0f;
    mUnk48.z = sum;

    nw4r::math::VEC3* pPos =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent->mpUnk4C;
    mBallPos.x = pPos->x;
    mBallPos.y = pPos->y;
    mBallPos.z = pPos->z;
}

/**
 * @brief Steps the tilt towards the ball and applies it to the view
 */
// TODO(fork): 98.26% registers: every instruction is present, but MWCC colours the FPRs of
// the three delta multiplies differently, keeps the lerp's row pointer folded into the load
// where retail adds 0x18 to it once, and gives the fov denominator its own register where
// retail reuses the dead scale
void RPGolCameraTilt::unk1C() {
    RPGolSimulateManagerObj* pObj =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;

    // Modes 6, 10 and 11 tilt the view towards the ball
    bool flag = false;
    u32 idx = lbl_804BF8D0->pContext->mUnk6C + 0xFFFA;
    if ((u16)idx <= 5 && ((1 << idx) & 0x31) != 0) {
        flag = true;
    }

    fn_802B6544(mpUnk64, lbl_804BF870->mpUnk08, 0.95f);
    void* pCamera = mpCamera;
    f32 turn = fn_8029792C();
    f32 f31 = fn_802B65D0(mpUnk64, pCamera, &pObj->field_FC, turn);

    if (pObj->field_5C != 0) {
        if (0.05f > mUnk54) {
            mUnk54 = nw4r::ut::Min(mUnk54 + lbl_804C4340, 0.05f);
        } else {
            mUnk54 = nw4r::ut::Max(mUnk54 - lbl_804C4340, 0.05f);
        }

        f32 step = mUnk54;
        f32 limit = mUnk48.z;
        if (limit > mUnk48.y) {
            mUnk48.y = nw4r::ut::Min(mUnk48.y + step, limit);
        } else {
            mUnk48.y = nw4r::ut::Max(mUnk48.y - step, limit);
        }
    }

    f32 y = mUnk48.y;
    nw4r::math::VEC3* pPosRow = mpPos;
    f32 rate = flag ? 0.01f : 0.06f;
    pPosRow->y += rate * (y - pPosRow->y);

    if (pObj->field_98 != 0) {
        return;
    }

    // The ball moves on for the frames its state gives it, at most a second
    s32 frames = (pObj->field_10C >= 0 ? pObj->field_10C : pObj->field_108) -
                 pObj->field_58;
    f32 f30 = (f32)(frames < 0x3C ? frames : 0x3C);

    nw4r::math::VEC3 vec = *pObj->mpUnk4C;
    nw4r::math::VEC3 diff;
    if (f30 > 0.0f) {
        nw4r::math::VEC3 delta;
        fn_8029859C(&delta, &pObj->field_78, 4.0f);
        vec.x = delta.x * f30 + vec.x;
        vec.y = delta.y * f30 + vec.y;
        vec.z = delta.z * f30 + vec.z;
    }

    if (flag) {
        if (fn_802978F0(pObj) == 0 && fn_80297124(pObj) == 0) {
            mBallPos.x = vec.x;
            mBallPos.y = vec.y;
            mBallPos.z = vec.z;
        } else {
            mBallPos.x = vec.x;
            mBallPos.z = vec.z;
        }
    } else {
        mBallPos.x = vec.x;
        mBallPos.y = vec.y;
        mBallPos.z = vec.z;
    }

    fn_80296E30(&diff, mpPos, &mBallPos);
    if (flag) {
        diff.y -= lbl_804C4354;
    }

    f32 len = fn_8029605C(&diff, &diff);
    if (len > 0.0f) {
        nw4r::math::VEC3* pRow = &mpRow[2];
        f32 step = f31 > 0.0f ? lbl_804C4340 : 0.0002f;
        mUnk48.x = nw4r::ut::Min(mUnk48.x + step, 0.03f);

        // Turns the third row of the view towards the ball
        nw4r::math::VEC3Lerp(&diff, pRow, &diff, mUnk48.x);

        if (fn_8029605C(&diff, &diff) > 0.0f) {
            fn_80295B78(mpRow);
        }
    }

    if (len > 0.0f) {
        f32 scale = fn_802A3CF4(mpRow, 0.0001f, mpRow[1].y);
        f32 rate2 = flag ? 20.0f : 40.0f;
        f32 dist = len * scale;
        f32 v = lbl_804BF8F8 * rate2 / dist;
        v = pObj->field_84 * lbl_804C4354 + v;
        v = fn_8029683C(v, 35.0f, lbl_804BF8F8);

        f32 rate3 = flag ? 0.01f : 0.02f;
        mFovY = mFovY + rate3 * (v - mFovY);
    }
}

/**
 * @brief Depth of the point the camera parameters select
 *
 * @param pObj Camera parameters
 * @return Depth of the selected point
 */
f32 RPGolCameraTilt::unk0C(void* pObj) {
    RPGolCameraTiltParam* pParam = (RPGolCameraTiltParam*)pObj;

    const nw4r::math::VEC3* pPos =
        pParam->mFlags >= 0 ? &pParam->mUnkD8 : &pParam->mUnkCC;

    return fn_8029BD90(this, pPos);
}
