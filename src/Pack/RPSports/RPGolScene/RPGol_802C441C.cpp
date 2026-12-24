#include <Pack/types_pack.h>
#include <egg/math/eggVector.h>
#include <nw4r/math/math_arithmetic.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <string.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

// Extern Functions
//! Depth of a point along the camera's view (RPGolCamera.cpp)
extern "C" f32 fn_8029BD90(RPGolCamera* pThis, const nw4r::math::VEC3* pPos);

//! Constructor of the camera base class (RPGolCamera.cpp)
extern "C" RPGolCamera* fn_8029C0A0(RPGolCamera* pThis);

//! Converts a 3D point to 2D (RPGolMath.cpp)
extern "C" void fn_802A39E0(nw4r::math::VEC2* pOut, const Vec* pIn);

//! Computes the 2D direction between two points (RPGolMath.cpp)
extern "C" void fn_802A3998(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB);

//! Computes the 2D direction between two 3D vectors (RPGolMath.cpp)
extern "C" void fn_802A39BC(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB);

//! Computes the angle between two 2D vectors (RPGolMath.cpp)
extern "C" f32 fn_802A3560(const nw4r::math::VEC2* pVecA,
                           const nw4r::math::VEC2* pVecB);

//! Tests whether the ball of the simulation object may be hit (RPGolMapObjBall.cpp)
extern "C" s32 fn_80297124(RPGolSimulateManagerObj* pObj);

//! Tests whether the object's state turns the view (RPGolMapObjBall.cpp)
extern "C" s32 fn_80297088(RPGolSimulateManagerObj* pObj);

//! Returns the factor the view is turned with (RPGolMapObjTee.cpp)
extern "C" f32 fn_8029792C();

//! Normalizes a 2D vector (RPGolMath.cpp)
extern "C" f32 fn_802A38E0(nw4r::math::VEC2* pVec);

//! Rotates a 2D vector (RPGolMath.cpp)
extern "C" void fn_802A36E0(const nw4r::math::VEC2* pIn,
                            nw4r::math::VEC2* pOut, f32 rad);

//! Computes the 2D direction between two points (RPGolMath.cpp)
extern "C" void fn_802A3974(nw4r::math::VEC2* pOut, const Vec* pVecA,
                            const Vec* pVecB);

//! Difference of two points (RPGolMapObjTree.cpp)
extern "C" void fn_80296E30(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB);

//! Scales the specified value by a power of the base (RPGolMathTrig.cpp)
extern "C" f32 fn_802A3CF4(f32 base, f32 value);

//! Intersects a segment with the collision (RPGolKCol.cpp)
extern "C" s32 fn_802A3DE4(void* pObj, const nw4r::math::VEC2* pPos,
                           void* pOutPos, s32 a4, s32 a5, s32 a6);

//! Returns the course name (RPGolCourseSelectScene.cpp)
extern "C" char* fn_8029D978();

//! Gets a point of the golf field (RPGolCameraStatic.cpp)
extern "C" nw4r::math::VEC3* fn_80292294(void* pArg);

//! Updates the draw manager with the camera (RPGolCamera.cpp)
extern "C" void fn_80294584(RPGolDrawManager* pObj);

//! Sets the camera of the field manager (RPGolFieldManager.cpp)
extern "C" void fn_80292678(void* pObj, void* pArg);

//! Updates the field manager (RPGolCameraStatic.cpp)
extern "C" void fn_80290CFC(void* pObj);

//! Selects the camera position from the ball and its velocity (defined below)
extern "C" s32 fn_802C44B4(Vec* pOut, const Vec* pPos, const Vec* pVel,
                           s32 flag);

//! Lerps two points (defined below)
extern "C" void fn_802C442C(nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB) DECOMP_DONT_INLINE;

// Extern Data
//! Root of the camera manager (RPGolCamera.cpp)
extern "C" Unk8029C180Root* lbl_804BF8D0;

//! Player object the golf scene drives (RPGolPlayer.cpp)
extern RPGolPlayerUnk900* lbl_804BF900;

//! Golf configuration (RPGolConfig.cpp)
extern "C" RPGolConfig* lbl_804BF8C4;

//! State the camera units pass to the collision checks (RPGolFieldManager.cpp)
extern "C" void* lbl_804BF908;

//! Draw manager of the golf scene (RPGolCameraTilt.cpp)
extern "C" RPGolDrawManager* lbl_804BF870;

//! State reached through lbl_804BF868
extern "C" void* lbl_804BF868;

//! Up vector of the view matrix (RPGolMapObjBase.cpp)
extern "C" u8 lbl_804A89CC[];

//! Name of the current course (RPGol_802C445C.cpp)
//! Sets one column of a camera matrix
// fabricated: the inlined helper is inferred from the call's argument order
static inline void SetColumn(f32* p, f32 x, f32 y, f32 z) {
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

//! Squared radius the camera keeps away from the ball
//! State the collision check uses (RPGolCameraStatic.cpp)

/**
 * @brief Destructor
 */
RPGolCameraC445C::~RPGolCameraC445C() {}

/**
 * @brief Constructor
 */
RPGolCameraC445C::RPGolCameraC445C() {
    mState = 4;
}

/**
 * @brief Updates this camera's target and view
 */
// TODO(fork): 96.50% registers: the manager is read before the two member
// resets now, which puts the config pointer and the start of the mode test in
// retail's registers; what is left is that retail adds 0.0f to the input of
// the distance factor's curve (one extra fadds, not writable as source), the
// float temporaries of the field-of-view remap, and this camera itself sitting
// in r30 where retail keeps it in r31.
void RPGolCameraC445C::unk14() {
    Mtx mtx;
    Vec pos;
    Vec v1c;
    Vec v10;
    s32 flag = 1;

    RPGolSimulateManagerObj* pMgr = lbl_804BF890->pCurrent;

    mUnk74 = 0;
    mpUnk78 = NULL;

    if (!(pMgr->field_124 == 1 || pMgr->field_124 == 3)) {
        u16 v = pMgr->field_120;
        s32 b = 0;

        if ((u16)(v + 0xFFFD) <= 0xD && ((1 << (v + 0xFFFD)) & 0x2003)) {
            b = 1;
        }
        if (!b) {
            flag = 0;
        }
    }

    fn_802C44B4(&pos, (const Vec*)&pMgr->field_D8, (const Vec*)&pMgr->field_E4,
                flag);

    nw4r::math::VEC3* pVec40 = mpPos;
    pVec40->x = pos.x;
    pVec40->y = pos.y;
    pVec40->z = pos.z;

    s32 posI = pMgr->field_58;
    s32 center = pMgr->field_10C;
    s32 limit = pMgr->field_114;
    s32 bMode = 0;
    if (lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8) {
        bMode = 1;
    }

    f32 f0 = bMode ? 50.0f : 25.0f;
    f32 f1 = bMode ? 100.0f : 50.0f;
    f32 f5 = 0.5f * (f1 - f0);

    if (posI < center) {
        s32 diff = limit - center;
        f32 f4 = LimitedRemap(0.0f, f5, 0.0f, 200.0f, (f32)diff);

        nw4r::math::VEC3* pPos = mpPos;
        mUnk6C = pPos->y + f4;
        mUnk70 = pPos->y - f4;
    } else {
        f32 v = mpPos->y - f5;
        mUnk6C = v;
        mUnk70 = v;
    }

    mpPos->y = mUnk6C;

    {
        nw4r::math::VEC3* p4c = pMgr->mpUnk4C;
        mUnk48.x = p4c->x;
        mUnk48.y = p4c->y;
        mUnk48.z = p4c->z;
    }
    mUnk60.x = pMgr->field_78.x;
    mUnk60.y = pMgr->field_78.y;
    mUnk60.z = pMgr->field_78.z;

    f32 f1b;
    bMode = 0;
    if (lbl_804BF8C4->field_94 == 5 || lbl_804BF8C4->field_94 == 8) {
        bMode = 1;
    }
    if (bMode) {
        f1b = 0.0f;
    } else {
        nw4r::math::VEC3* p4c2 = lbl_804BF890->pCurrent->mpUnk4C;
        f32 sq = PSVECSquareDistance(
            (const Vec*)p4c2, (const Vec*)fn_80292294(lbl_804BF868));
        f32 dist = nw4r::math::FSqrt(sq);
        f32 radius = 1.0f + dist;

        nw4r::math::VEC2 flat(mUnk60.x, mUnk60.z);
        nw4r::math::VEC2Len(&flat);

        f1b = Clamp(0.0f, 1.0f,
                    Curve(radius, 300.0f, 5.0f, 0.0f, 1.0f, 0.15f));
    }

    nw4r::math::VEC3* p4c = lbl_804BF890->pCurrent->mpUnk4C;
    if (mpUnk78 != NULL) {
        nw4r::math::VEC3Lerp(&mUnk54, p4c, mpUnk78, mUnk7C);
        mUnk54.y = mpUnk78->y;
        mUnk7C = 0.02f * (1.0f - mUnk7C) + mUnk7C;
    } else if (mUnk74 > 5) {
        fn_802C442C((nw4r::math::VEC3*)&v10, p4c,
                    fn_80292294(lbl_804BF868));
        mUnk54.x = v10.x;
        mUnk54.y = v10.y;
        mUnk54.z = v10.z;
    } else {
        f32 t = 0.8f * f1b;
        nw4r::math::VEC3Lerp(&mUnk54, p4c,
                             fn_80292294(lbl_804BF868), t);
    }

    fn_80296E30((nw4r::math::VEC3*)&v1c, &mUnk54, mpPos);
    f32 mag = PSVECMag((const Vec*)&v1c);

    f32 f1c = LimitedRemap(42.0f, RPGolCamera::scDefaultFovY, 1000.0f, 100.0f, mag);
    mFovY = f1c;

    C_MTXLookAt(mtx, (const Vec*)mpPos, (const Vec*)lbl_804A89CC,
                (const Vec*)&mUnk54);
    PSMTXInverse(mtx, mtx);

    SetColumn(&mMtx[0].x, mtx[0][0], mtx[1][0], mtx[2][0]);
    SetColumn(&mMtx[1].x, mtx[0][1], mtx[1][1], mtx[2][1]);
    SetColumn(&mMtx[2].x, mtx[0][2], mtx[1][2], mtx[2][2]);
    SetColumn(&mMtx[3].x, mtx[0][3], mtx[1][3], mtx[2][3]);

    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, this);
    fn_80290CFC(lbl_804BF868);
}

/**
 * @brief Runs this camera's update for a target that has none
 */
void RPGolCameraC445C::unk18(const RPGolCamera* /* pSrc */) {
    unk14();
}

// TODO(fork): 96.77% layout/types: retail saves the look target it had before
// the step with three word moves out of mUnk54 (a _VEC3 holding a _VEC3, at
// 0x78 of its frame) while ours copies the three members as floats, and it
// keeps the sector angle and the distance factor in the other float register
// of the pair; retail also adds 0.0f to the curve input of the distance
// factor, which no honest spelling produces. Casting the copy's source to
// _VEC3 and typing the local VEC3 both compile the same as this body.
/**
 * @brief Updates the view of the camera from the ball and the target point
 */
void RPGolCameraC445C::unk1C() {
    RPGolSimulateManagerObj* pMgr = lbl_804BF890->pCurrent;
    nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);
    Mtx mtx;
    nw4r::math::VEC3 pos;
    nw4r::math::_VEC3 old;
    nw4r::math::VEC3 delta;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 rate;
    nw4r::math::VEC3 diff48;
    nw4r::math::VEC3 diff3C;
    nw4r::math::VEC3 tmp;
    nw4r::math::VEC2 dirMark;
    nw4r::math::VEC2 dirBall;
    nw4r::math::VEC2 dirLook;
    nw4r::math::VEC2 flatPos;
    nw4r::math::VEC2 flat;

    nw4r::math::VEC3* pBall = pMgr->mpUnk4C;
    s32 posFrame = pMgr->field_58;
    s32 centerFrame = pMgr->field_10C;
    s32 limitFrame = pMgr->field_114;

    fn_802A39BC(&dirMark, (const Vec*)mpPos, (const Vec*)pMark);
    fn_802A39BC(&dirBall, (const Vec*)mpPos,
                (const Vec*)pBall);
    f32 angle = fn_802A3560(&dirBall, &dirMark);
    f32 angleMark = 57.29578f * (angle > 0.0f ? angle : -angle);

    fn_802A39BC(&dirLook, (const Vec*)mpPos,
                (const Vec*)&mUnk54);
    angle = fn_802A3560(&dirLook, &dirMark);
    f32 angleLook = 57.29578f * (angle > 0.0f ? angle : -angle);

    if (pMgr->field_5C == 0 && pMgr->field_98 == 0 &&
        mUnk74 == 0) {
        f32 dist = nw4r::math::FSqrt(
            PSVECSquareDistance((const Vec*)pBall, (const Vec*)pMark));
        if (dist < 450.0f && angleMark < 67.5f) {
            if (angleLook > 0.5f * (0.9f * mFovY)) {
                s32 bMode = 0;
                if (lbl_804BF8C4->field_94 == 5 ||
                    lbl_804BF8C4->field_94 == 8) {
                    bMode = 1;
                }
                if (!bMode) {
                    mUnk74 = 1;
                }
            }
        }
    }

    if (mUnk74 > 0) {
        mUnk74 += 1;
    }

    f32 f30;
    s32 bMode = 0;
    if (lbl_804BF8C4->field_94 == 5 ||
        lbl_804BF8C4->field_94 == 8) {
        bMode = 1;
    }
    if (bMode) {
        f30 = 0.0f;
    } else {
        nw4r::math::VEC3* p4c = lbl_804BF890->pCurrent->mpUnk4C;
        f32 sq = PSVECSquareDistance(
            (const Vec*)p4c, (const Vec*)fn_80292294(lbl_804BF868));
        f32 dist = nw4r::math::FSqrt(sq);
        f32 radius = 1.0f + dist;

        nw4r::math::VEC2 flatBall(mUnk60.x, mUnk60.z);
        nw4r::math::VEC2Len(&flatBall);

        f30 = Clamp(0.0f, 1.0f,
                    Curve(radius, 300.0f, 5.0f, 0.0f, 1.0f, 0.15f));
    }

    nw4r::math::VEC3* p4c = lbl_804BF890->pCurrent->mpUnk4C;
    if (mpUnk78 != NULL) {
        nw4r::math::VEC3Lerp(&pos, p4c, mpUnk78, mUnk7C);
        pos.y = mpUnk78->y;
        mUnk7C = 0.02f * (1.0f - mUnk7C) + mUnk7C;
    } else if (mUnk74 > 5) {
        fn_802C442C(&tmp, p4c, fn_80292294(lbl_804BF868));
        pos.x = tmp.x;
        pos.y = tmp.y;
        pos.z = tmp.z;
    } else {
        f32 t = 0.8f * f30;
        nw4r::math::VEC3Lerp(&pos, p4c, fn_80292294(lbl_804BF868), t);
    }

    if (mUnk74 > 5) {
        f32 factor = LimitedRemap(0.0f, 0.007f, 0.0f, 45.0f,
                                  (f32)(mUnk74 - 5));
        mFovY = factor * (angleMark / 0.9f - mFovY) +
                      mFovY;
    } else {
        fn_80296E30(&diff, &mUnk54, mpPos);
        f32 mag = PSVECMag((const Vec*)&diff);
        f32 target = f30 * (300.0f / (1.0f + mag) - RPGolCamera::scDefaultFovY) + RPGolCamera::scDefaultFovY;
        if (target < 10.0f) {
            target = 10.0f;
        } else if (target > RPGolCamera::scDefaultFovY) {
            target = RPGolCamera::scDefaultFovY;
        }
        f32 f = mFovY > target ? 0.02f : 0.008f;
        mFovY = f * (target - mFovY) + mFovY;
    }

    bool pastCenter = posFrame > centerFrame;
    if (pastCenter) {
        s32 bMode2 = 0;
        if (lbl_804BF8C4->field_94 == 5 ||
            lbl_804BF8C4->field_94 == 8) {
            bMode2 = 1;
        }
        if (bMode2) {
            pos.y = pMgr->field_DC;
        } else if (pMgr->field_92 != 12) {
            fn_802A39E0(&flatPos, (const Vec*)&pos);
            if (fn_802A3DE4(lbl_804BF908, &flatPos, &pos, 0, 0, 0) != 0) {
                pos.y += fn_8029792C();
            }
        }

        s32 limit = (s32)(limitFrame - 0.65f * centerFrame) + 1;
        s32 span = posFrame - centerFrame;
        if (span <= limit) {
            f32 yTarget = -5.0f * f30 + mUnk70;
            f32 y = Remap(mUnk6C, yTarget, 0.0f, (f32)limit,
                          (f32)span);
            mpPos->y = 0.04f * (y - mpPos->y) + mpPos->y;
        }
        f32 offset = Remap(10.0f, 0.0f, 0.0f, (f32)limit, (f32)span);
        pos.y += offset;
    } else {
        pos.y += 10.0f;
    }

    if (!pastCenter || limitFrame - posFrame > 60) {
        rate.x = 0.5f;
        rate.y = 0.1f;
        rate.z = 0.5f;
        old = mUnk54;
        mUnk54.x =
            rate.x * (pos.x - mUnk54.x) + mUnk54.x;
        mUnk54.y =
            rate.y * (pos.y - mUnk54.y) + mUnk54.y;
        mUnk54.z =
            rate.z * (pos.z - mUnk54.z) + mUnk54.z;
        mUnk60.x = mUnk54.x - old.x;
        mUnk60.y = 0.0f;
        mUnk60.z = mUnk54.z - old.z;
    } else {
        u16 state = pMgr->field_90;
        f32 scale = 0.988f;
        fn_80296E30(&diff48, pBall, pMark);
        s32 behind;
        bool ahead = nw4r::math::VEC3Dot(&diff48, &mUnk60) > 0.0f;
        behind = fn_80297124(pMgr);
        if (behind != 0) {
            fn_80296E30(&diff3C, pMark, &mUnk54);
            behind = nw4r::math::VEC3Dot(&diff3C, &mUnk60) < 0.0f;
        }
        if (fn_80297124(pMgr) != 0 || state == 3) {
            scale = behind ? 0.9f : 0.95f;
        } else if (fn_80297088(pMgr) != 0 || ahead) {
            scale = 0.975f;
        }
        nw4r::math::VEC3Scale(&mUnk60, &mUnk60, scale);
        nw4r::math::VEC3Add(&mUnk54, &mUnk54, &mUnk60);
        if (mUnk74 > 5) {
            fn_80296E30(&delta, &pos, &mUnk54);
            f32 factor = LimitedRemap(0.0f, 0.007f, 0.0f, 45.0f,
                                      (f32)(mUnk74 - 5));
            nw4r::math::VEC3Scale(&delta, &delta, factor);
            if (behind) {
                nw4r::math::VEC3Scale(&delta, &delta, 3.0f);
            } else {
                delta.y = 0.0f;
            }
            nw4r::math::VEC3Add(&mUnk54, &mUnk54, &delta);
        }
    }

    C_MTXLookAt(mtx, (const Vec*)mpPos, (const Vec*)lbl_804A89CC,
                (const Vec*)&mUnk54);
    PSMTXInverse(mtx, mtx);

    SetColumn(&mMtx[0].x, mtx[0][0], mtx[1][0], mtx[2][0]);
    SetColumn(&mMtx[1].x, mtx[0][1], mtx[1][1], mtx[2][1]);
    SetColumn(&mMtx[2].x, mtx[0][2], mtx[1][2], mtx[2][2]);
    SetColumn(&mMtx[3].x, mtx[0][3], mtx[1][3], mtx[2][3]);
}

/**
 * @brief Tests whether the camera may be moved to the ball this frame
 * @details Refuses the move while the ball is short of the shot's mark, inside
 * the two windows around the shot's centre line, past the shot's limit, or
 * within 100 units of the camera.
 *
 * @return Whether the camera may be moved
 */
extern "C" s32 fn_802C4818(void) {
    RPGolSimulateManagerObj* pObj =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;
    s32 flag = 0;

    if (pObj->field_138 == 0 && pObj->field_114 >= 0) {
        flag = 1;
    }
    if (!flag) {
        return 0;
    }
    if (pObj->field_124 == 2) {
        return 0;
    }

    s32 pos = pObj->field_58;
    s32 center = pObj->field_10C;
    s32 limit = pObj->field_114;
    s32 minPos = 0x2D;
    s32 margin = 0x14;

    if (pObj->field_128 != 0 && lbl_804BF900->mUnk1C == 0) {
        minPos = 0x1E;
        margin = 0x1C;
    }

    if (pos < minPos) {
        return 0;
    }
    if (pos > center - margin && pos < center + 0x14) {
        return 0;
    }
    if (pos > limit - 0x3C) {
        return 0;
    }
    if (pos < center - 0x78) {
        return 0;
    }
    if (pos > center && pos < center + 0x1E && pos < limit - 0x15) {
        return 0;
    }

    nw4r::math::VEC3* pPos = &lbl_804BF8D0->pContext->mPos;
    nw4r::math::VEC2 diff;

    diff.y = pPos->z - pObj->field_E4.z;
    diff.x = pPos->x - pObj->field_E4.x;

    return !(diff.x * diff.x + diff.y * diff.y < 10000.0f);
}

/**
 * @brief Selects the camera position from the ball and its velocity
 *
 * @param pOut Destination vector
 * @param pPos Position the camera looks at
 * @param pVel Velocity of the ball
 * @param flag Whether the wider spread is used
 * @return Whether the camera is in the wider mode
 */
extern "C" s32 fn_802C44B4(Vec* pOut, const Vec* pPos, const Vec* pVel,
                          s32 flag) {
    nw4r::math::VEC3 tmp50; // at 0x50
    nw4r::math::VEC2 tmp48; // at 0x48
    nw4r::math::VEC2 dir40; // at 0x40
    nw4r::math::VEC2 a38;   // at 0x38
    nw4r::math::VEC2 a30;   // at 0x30
    nw4r::math::VEC2 pos28; // at 0x28
    nw4r::math::VEC2 dir20; // at 0x20
    nw4r::math::VEC2 v18;   // at 0x18
    nw4r::math::VEC2 v10;   // at 0x10
    nw4r::math::VEC2 d;     // at 0x08
    f32 lenA;
    f32 lenB;

    Vec* pWorldPos = (Vec*)&lbl_804BF8D0->pContext->mPos;
    RPGolSimulateManagerObj* pMgr = lbl_804BF890->pCurrent;

    fn_802A39E0(&tmp48, pPos);
    fn_802A3998(&dir40, pWorldPos, (const Vec*)&tmp48);
    fn_802A38E0(&dir40);
    fn_80296E30(&tmp50, (const nw4r::math::VEC3*)pVel,
                (const nw4r::math::VEC3*)pPos);
    fn_802A39E0(&dir20, (const Vec*)&tmp50);

    f32 dot = dir40.x * dir20.x + dir40.y * dir20.y;
    f32 angle = 0.5235988f;
    s32 inCourt = 0;

    if (pMgr->field_138 == 0 && pMgr->field_114 >= 0) {
        inCourt = 1;
    }
    if (inCourt) {
        if (pMgr->field_128 != 0 && lbl_804BF900->mUnk1C == 0) {
            flag = 1;
            angle += 3.1415927f;
        }
    }

    fn_802A36E0(&dir40, &a38, angle);
    fn_802A36E0(&dir40, &a30, -angle);

    f32 scale = dot * (flag ? 0.9f : 0.5f);

    if (scale < 200.0f) {
        scale = 200.0f;
    } else if (scale > 500.0f) {
        scale = 500.0f;
    }

    a38.x = a38.x * scale + tmp48.x;
    a38.y = a38.y * scale + tmp48.y;
    a30.x = a30.x * scale + tmp48.x;
    a30.y = a30.y * scale + tmp48.y;
    pos28.x = a38.x;
    pos28.y = a38.y;

    fn_802A3974(&v18, (const Vec*)&a38, pVel);
    lenA = v18.x * v18.x + v18.y * v18.y;
    fn_802A3974(&v10, (const Vec*)&a30, pVel);
    lenB = v10.x * v10.x + v10.y * v10.y;

    s32 bNear = lenA < lenB;
    if (bNear) {
        pos28.x = a30.x;
        pos28.y = a30.y;
    }

    if (strcmp(fn_8029D978(), "fc9") == 0) {
        pMgr = lbl_804BF890->pCurrent;
        Vec* pMark = (Vec*)fn_80292294(lbl_804BF868);

        d.y = pMgr->field_F8 - pMark->z;
        d.x = pMgr->field_F0 - pMark->x;

        f32 mag = nw4r::math::FSqrt(d.x * d.x + d.y * d.y);

        if (mag < 300.0f) {
            pos28.x = a30.x;
            pos28.y = a30.y;
        }
    }

    if (fn_802A3DE4(lbl_804BF908, &pos28, pOut, 0, 0, 0) == 0) {
        f32 x;
        f32 y2;
        f32 z;
        z = pos28.y;
        x = pos28.x;
        y2 = pPos->y;

        pOut->x = x;
        pOut->y = y2;
        pOut->z = z;
    }

    bool bMode = (lbl_804BF8C4->field_94 == 5 ||
                  lbl_804BF8C4->field_94 == 8);

    f32 posY = pPos->y;
    f32 velY = pVel->y;
    f32 y = (velY > posY) ? velY : posY;
    y = (pOut->y > y) ? pOut->y : y;

    f32 c0 = bMode ? 50.0f : 25.0f;
    f32 c1 = bMode ? 100.0f : 50.0f;

    f32 offset = 0.5f * (c1 + c0);

    pOut->y = y + offset;

    return bMode;
}

/**
 * @brief Gets the larger of the object's depth and this camera's own
 *
 * @param pArg Object whose position is measured, the ball
 * @return The larger of the two depths
 */
f32 RPGolCameraC445C::unk0C(void* pArg) {
    f32 a = fn_8029BD90(this, &((RPGolSimulateManagerObj*)pArg)->field_E4);
    f32 b = fn_8029BD90(this, &mUnk48);

    return (b > a) ? b : a;
}

extern "C" void fn_802C442C(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    nw4r::math::VEC3Lerp(pOut, pA, pB, 0.5f);
}

/**
 * @brief Sets an object's field and clears its float
 *
 * @param pObj Object
 * @param value Value stored in the object
 */
extern "C" void fn_802C441C(RPGolCameraObj* pObj, void* value) {
    pObj->m78 = value;
    pObj->m7C = 0.0f;
}
