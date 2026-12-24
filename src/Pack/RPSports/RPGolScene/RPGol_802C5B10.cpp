#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C5B10.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>
#include <nw4r/ut.h>

// Declarations of functions defined in other units
extern "C" {
nw4r::math::VEC3* fn_80292294(void* pArg);
f32 fn_80295D74(const nw4r::math::VEC3* pArg1, const nw4r::math::VEC3* pArg2,
                void* pArg3);
nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                              const nw4r::math::VEC3* pA,
                              const nw4r::math::VEC3* pB);
s32 fn_802978F0(RPGolSimulateManagerObj* pObj);
s32 fn_80297124(RPGolSimulateManagerObj* pObj);
f32 fn_802A3CF4(f32 base, f32 value);
void fn_802A39BC(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pVecA,
                 const nw4r::math::VEC3* pVecB);
void fn_802A39E0(nw4r::math::VEC2* pOut, const nw4r::math::VEC3* pIn);
f32 fn_802A38E0(nw4r::math::VEC2* pVec);
s32 fn_802A3DE4(void* pObj, const nw4r::math::VEC2* pPos,
                nw4r::math::VEC3* pOut, s32 arg4, s32 arg5, s32 arg6);
f32 fn_8029605C(const nw4r::math::VEC3* pIn, nw4r::math::VEC3* pOut);
void fn_80295B78(nw4r::math::VEC3* pRow);
f64 fn_802C58D4(RPGolCameraC5B10* pObj);
}

// Declarations of data defined in other units
extern "C" Unk8029C180Root* lbl_804BF8D0;
extern "C" void* lbl_804BF868;
extern "C" void* lbl_804BF908;
extern "C" u8 lbl_804A89CC[];

/**
 * @brief Mixes two values by a fraction
 * @details fabricated: a local helper matching RPGolPowerBar.cpp's Mix.
 */
static inline f32 Mix(f32 value, f32 low, f32 high) {
    return value * (high - low) + low;
}

/**
 * @brief Returns the distance this unit keeps from the ball
 */
f32 RPGolCameraC5B10::unk0C(void* /* pObj */) {
    return 1000.0f;
}

/**
 * @brief Constructor
 */
RPGolCameraC5B10::RPGolCameraC5B10() {
    mState = 5;
}

/**
 * @brief Destructor
 */
RPGolCameraC5B10::~RPGolCameraC5B10() {}

/**
 * @brief Tests whether a position is close enough to the ball
 *
 * @param pArg1 First position
 * @param pArg2 Subtracted position
 * @param radius Radius of the ball
 * @param span Span of the allowed range
 */
extern "C" u32 fn_802C68A4(const nw4r::math::VEC3* pArg1,
                           const nw4r::math::VEC3* pArg2, f32 radius, f32 span) {
    nw4r::math::VEC2 flat;
    nw4r::math::VEC3 pos;
    f32 dist = radius;

    fn_80296E30(&pos, pArg1, pArg2);

    if (pos.y > span) {
        return 0;
    }

    if (pos.y < 0.0f) {
        return 0;
    }

    dist = Remap(dist, 0.0f, 0.0f, span, pos.y);

    flat.y = pos.z;
    flat.x = pos.x;

    if (flat.x * flat.x + flat.y * flat.y > dist * dist) {
        return 0;
    }

    return 1;
}

/**
 * @brief Tests whether this unit is in position to hit the ball
 *
 * @param pObj Object
 * @return Result code
 */
extern "C" s32 fn_802C5B18(RPGolCamera* pObj) {
    Unk8029C180Ctx* pWorld = lbl_804BF8D0->pContext;
    nw4r::math::VEC3* pPos;
    nw4r::math::VEC3* pMark;
    u16 state = pWorld->mUnk6C;
    BOOL flag = state == 6 || state == 10 || state == 11;

    if (!flag) {
        return 2;
    }

    RPGolSimulateManagerObj* pGol = lbl_804BF890->pCurrent;

    if (pGol->field_5C == 0) {
        return 0;
    }

    pPos = &pWorld->mPos;
    pMark = fn_80292294(lbl_804BF868);
    nw4r::math::VEC3 v;

    fn_80296E30(&v, pPos, pMark);

    f32 angle = fn_80295D74(pObj->mpRow + 2, &v, &lbl_804A89CC);

    angle = angle > 0.0f ? angle : -angle;

    if (angle > 0.7853982f) {
        return 2;
    }

    struct Vec2 {
        f32 x;
        f32 z;
    } d;

    d.z = pPos->z - pMark->z;
    d.x = pPos->x - pMark->x;

    BOOL near = d.x * d.x + d.z * d.z < 1225.0f;
    if (near) {
        return 2;
    }

    return pGol->field_58 >= 10;
}

/**
 * @brief Updates this camera towards the ball and its mark
 */
// TODO(fork): 92.70% registers: retail holds pMark in r31, this in r30 and pGol in
// r29, and this body always comes out pMark r31, pGol r30, this r29, so nearly every
// member access reads through the other register (266 of 583 instructions differ).
// A named local for the camera is folded back into this, and moving the position
// pointer up with the other pointers gives pGol r29 as retail but a fourth saved
// register (260 differ). The float register map of the spread, negation and rate
// blocks follows that assignment.
void RPGolCameraC5B10::unk1C() {
    nw4r::math::VEC3* pMark;
    RPGolSimulateManagerObj* pGol = lbl_804BF890->pCurrent;
    pMark = fn_80292294(lbl_804BF868);

    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 target;
    nw4r::math::VEC3 hit;
    nw4r::math::VEC3 rate;
    nw4r::math::VEC3 blend;
    nw4r::math::VEC3 look;
    nw4r::math::VEC2 dir;
    nw4r::math::VEC2 pos;
    nw4r::math::VEC2 toTarget;
    nw4r::math::VEC2 toMark;

    if (fn_802978F0(pGol) == 0 && fn_80297124(pGol) == 0) {
        mUnk78 = *pGol->mpUnk4C;
    } else {
        mUnk78.x = pGol->mpUnk4C->x;
        mUnk78.z = pGol->mpUnk4C->z;
    }

    fn_80296E30(&diff, pMark, &mUnk78);

    nw4r::math::VEC2 flat(diff.x, diff.z);

    f32 dot0 = nw4r::math::VEC3Dot(&diff, &mpRow[0]);
    f32 dot1 = nw4r::math::VEC3Dot(&diff, &mpRow[1]);
    dot1 = dot1 > 0.0f ? dot1 : -dot1;
    dot0 = dot0 > 0.0f ? dot0 : -dot0;

    f32 flatLen = nw4r::math::VEC2Len(&flat);
    f32 spread = flatLen + (0.7f * dot0 + 1.4f * dot1);
    f32 t = Clamp(0.0f, 1.0f,
                  Remap(0.0f, 1.0f, 0.0f, 80.0f, mUnk8C));

    if (mUnkA0 != 0) {
        f32 ratio = (spread - mUnk8C) / (10.0f - mUnk8C);

        mUnkB0 = -mUnkA8;
        mUnkB4 = -mUnkAC;

        f32 targetA = Curve(spread, mUnk8C, 10.0f, 0.0f, t, 0.6f);
        f32 targetB = Curve(spread, mUnk8C, 10.0f, 0.0f, t, 0.2f);

        mUnkA8 = Clamp(0.0f, t, targetA);
        mUnkAC = Clamp(0.0f, t, targetB);
        mUnkB0 += targetA;
        mUnkB4 += targetB;
    } else {
        mUnkA8 = Clamp(0.0f, 1.0f, mUnkA8 + mUnkB0);
        mUnkAC = Clamp(0.0f, 1.0f, mUnkAC + mUnkB4);
        mUnkB0 *= 0.985f;
        mUnkB4 *= 0.985f;
    }

    s32 field58 = pGol->field_58;
    BOOL onCourse = pGol->field_138 == 0 && pGol->field_114 >= 0;
    if ((onCourse && field58 > pGol->field_118) || mUnkA8 == t) {
        mUnkA0 = 0;
    }

    mUnk54.x = -mUnk48.x;
    mUnk54.y = -mUnk48.y;
    mUnk54.z = -mUnk48.z;

    nw4r::math::VEC3Lerp(&target, &mUnk78, pMark, mUnkAC);
    target.y = mUnk78.y +
               (mUnk94 + mUnkA8 * (0.5f - mUnk94));

    rate.x = 0.035f;
    rate.y = 0.05f;
    rate.z = 0.035f;
    mUnk48.x = Mix(rate.x, mUnk48.x, target.x);
    mUnk48.y = Mix(rate.y, mUnk48.y, target.y);
    mUnk48.z = Mix(rate.z, mUnk48.z, target.z);

    nw4r::math::VEC3Add(&mUnk54, &mUnk54, &mUnk48);
    mUnk54.y = 0.0f;

    if (mUnkA0 == 0) {
        nw4r::math::VEC3Add(&mUnk48, &mUnk48, &mUnk54);
        nw4r::math::VEC3Scale(&mUnk54, &mUnk54, 0.95f);
    }

    if (mUnkA0 != 0) {
        mUnk6C.x = -mUnk60.x;
        mUnk6C.y = -mUnk60.y;
        mUnk6C.z = -mUnk60.z;

        fn_802A39BC(&dir, &mUnk60, &mUnk48);

        f32 radius = Remap(35.0f, mUnk88, 1.0f, 0.25f, mUnkA8);
        radius = Clamp(35.0f, mUnk88, radius);

        f32 len = fn_802A38E0(&dir);
        if (len - radius > 0.0f) {
            mUnk60.x += dir.x * (len - radius);
            mUnk60.z += dir.y * (len - radius);
        }

        nw4r::math::VEC3Add(&mUnk6C, &mUnk6C, &mUnk60);
        mUnk6C.y = 0.0f;
    } else {
        nw4r::math::VEC3Add(&mUnk60, &mUnk60, &mUnk6C);
        nw4r::math::VEC3Scale(&mUnk6C, &mUnk6C, 0.95f);
    }

    if (pGol->field_90 == 10) {
        mUnkA2 = 1;
    }

    if (mUnkA0 == 0) {
        BOOL inPlay = pGol->field_138 == 0 && pGol->field_114 >= 0;

        if (inPlay) {
            mUnkA4 = fn_802C58D4(this);

            if (mUnkA4 > 0.98f) {
                if (mUnkA2 != 0) {
                    mUnkA1 = 1;
                } else {
                    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

                    toTarget.y = pContext->mPos.z - mUnk78.z;
                    toMark.y = pContext->mPos.z - pMark->z;
                    toTarget.x = pContext->mPos.x - mUnk78.x;
                    toMark.x = pContext->mPos.x - pMark->x;

                    if (toTarget.x * toTarget.x +
                            toTarget.y * toTarget.y >
                        toMark.x * toMark.x + toMark.y * toMark.y) {
                        mUnkA1 = 1;
                    }
                }
            }
        }
    }

    if (mUnkA0 != 0) {
        mUnk9C = -mFovY;
        f32 targetFov = Mix(mUnkAC, mUnk98, 18.0f);
        f32 delta =
            Clamp(-0.5f, 0.5f, Mix(1.0f, mFovY, targetFov) - mFovY);
        mFovY += delta;
        mUnk9C += mFovY;
    } else {
        if (mUnkA1 != 0) {
            f32 step = mUnkA4 * (0.00025f * (55.0f - mFovY));
            step = nw4r::ut::Min(step, 0.0065f);
            mUnk9C += step;
        }

        mFovY += mUnk9C;
        mUnk9C *= 0.95f;
        mFovY = Clamp(18.0f, RPGolCamera::scDefaultFovY, mFovY);
    }

    if (mUnkA0 != 0) {
        mUnk60.y = mUnk78.y +
                         Mix(mUnkA8, mUnk90, 7.0f);
    } else if (mUnkA1 != 0) {
        mUnk60.y += 0.01f * mUnkA4;
    }

    fn_802A39E0(&pos, &mUnk60);

    if (fn_802A3DE4(lbl_804BF908, &pos, &hit, 0, 0, 0) != 0) {
        f32 y = 7.0f + hit.y;
        if (y > mUnk60.y) {
            mUnk60.y = y;
        }
    }

    f32 blendRate = mUnk84 + 0.002f;
    blendRate = nw4r::ut::Min(blendRate, 0.05f);
    mUnk84 = blendRate;

    blend.x = blendRate;
    blend.y = 0.02f;
    blend.z = blendRate;
    nw4r::math::VEC3* pPos = mpPos;
    pPos->x = Mix(blend.x, pPos->x, mUnk60.x);
    pPos->y = Mix(blend.y, pPos->y, mUnk60.y);
    pPos->z = Mix(blend.z, pPos->z, mUnk60.z);

    fn_80296E30(&look, mpPos, &mUnk48);
    mpRow[2] = look;
    fn_8029605C(&mpRow[2], &mpRow[2]);
    fn_80295B78(mpRow);
}

/**
 * @brief Updates a tracking object from the ball and world state
 *
 * @param pSrc Source transform copied into the object
 */
// TODO(fork): 99.06% registers: pWorld and pMark take swapped callee-saved
// registers (retail pMark r30, pWorld r31; declaration order, constness and
// void* spellings do not move them), and the first VEC2Len block colours the
// 0.0 constant and the z difference f2/f3 the other way round.
void RPGolCameraC5B10::unk18(const RPGolCamera* pSrc) {
    RPGolCamera::unk18(pSrc);

    Unk8029C180Ctx* pWorld;
    nw4r::math::VEC3* pMark;
    RPGolSimulateManagerObj* pGol;

    pMark = fn_80292294(lbl_804BF868);
    pGol = lbl_804BF890->pCurrent;
    pWorld = lbl_804BF8D0->pContext;

    f32* pTarget = (f32*)mpPos;

    mUnk78 = *pGol->mpUnk4C;
    mUnk84 = 0.0f;

    nw4r::math::VEC2 toTarget;
    nw4r::math::VEC2 toMark;
    nw4r::math::VEC2 matDir;
    nw4r::math::VEC2 toWorld;

    toTarget.y = mUnk78.z - pTarget[2];
    toTarget.x = mUnk78.x - pTarget[0];
    mUnk88 = nw4r::math::VEC2Len(&toTarget);

    toMark.y = mUnk78.z - pMark->z;
    toMark.x = mUnk78.x - pMark->x;
    mUnk8C = nw4r::math::VEC2Len(&toMark);

    matDir.y = mpRow[2].z;
    matDir.x = mpRow[2].x;
    f32 horiz = nw4r::math::VEC2Len(&matDir);

    pTarget = (f32*)mpPos;

    mUnk90 = pTarget[1] - pWorld->mPos.y;

    toWorld.y = pWorld->mPos.z - pTarget[2];
    toWorld.x = pWorld->mPos.x - pTarget[0];
    f32 dist = nw4r::math::VEC2Len(&toWorld);

    f32 pitch = mUnk90 - mpRow[2].y * dist / horiz;

    mUnk98 = mFovY;
    mUnk9C = 0.0f;
    pTarget = (f32*)mpPos;
    mUnk94 = pitch;

    mUnk60.x = pTarget[0];
    mUnk60.y = pTarget[1];
    mUnk60.z = pTarget[2];
    mUnk6C.x = 0.0f;
    mUnk6C.y = 0.0f;
    mUnk6C.z = 0.0f;

    mUnk48.x = pWorld->mPos.x;
    mUnk48.y = pWorld->mPos.y;
    mUnk48.z = pWorld->mPos.z;
    mUnk48.y += pitch;
    mUnk54.x = 0.0f;
    mUnk54.y = 0.0f;
    mUnk54.z = 0.0f;

    mUnkA0 = 1;
    mUnkA1 = 0;
    mUnkA2 = 0;
    mUnkA4 = 0.0f;
    mUnkA8 = 0.0f;
    mUnkAC = 0.0f;
    mUnkB0 = 0.0f;
    mUnkB4 = 0.0f;
}
