#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C5B10.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>
#include <nw4r/ut.h>

// Declarations of functions defined in other units
extern "C" {
void fn_8029C0A0(void* pObj);
nw4r::math::VEC3* fn_80292294(void* pArg);
f32 fn_80295D74(const nw4r::math::VEC3* pArg1, const nw4r::math::VEC3* pArg2,
                void* pArg3);
nw4r::math::VEC3* fn_80296E30(nw4r::math::VEC3* pOut,
                              const nw4r::math::VEC3* pA,
                              const nw4r::math::VEC3* pB);
void fn_8029BF54(void* pObj, void* pSrc);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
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
extern "C" u32 lbl_803C88D8[];
extern "C" Unk8029C180Root* lbl_804BF8D0;
extern "C" void* lbl_804BF868;
extern "C" void* lbl_804BF908;
extern "C" u8 lbl_804A89CC[];

/**
 * @brief Maps a value from one range to another
 * @details fabricated: a local helper whose inlining leaves the zero offset
 * subtractions in the result.
 */
static inline f32 MapRange(f32 value, f32 inMin, f32 inMax, f32 outMin,
                           f32 outMax) {
    f32 range = inMax - inMin;

    return range == 0.0f
               ? outMin
               : outMin + (outMax - outMin) * (value - inMin) / range;
}

/**
 * @brief Mixes two values by a fraction
 * @details fabricated: a local helper matching RPGolPowerBar.cpp's Mix.
 */
static inline f32 Mix(f32 value, f32 low, f32 high) {
    return value * (high - low) + low;
}

/**
 * @brief Camera object operated on by this unit
 */
struct Unk802C5B10 {
    u32* pVtbl;      // at 0x0
    u32 field_0x04;  // at 0x4
    u8 pad_08[0x34]; // at 0x8
};

/**
 * @brief Returns the distance this unit keeps from the ball
 */
extern "C" f32 fn_802C5B10() {
    return 1000.0f;
}

/**
 * @brief Constructor
 *
 * @param pObj Camera object
 * @return Camera object
 */
extern "C" Unk802C5B10* fn_802C6800(Unk802C5B10* pObj) {
    fn_8029C0A0(pObj);

    pObj->field_0x04 = 5;
    pObj->pVtbl = lbl_803C88D8;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified camera object
 *
 * @param pObj Camera object
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802C6844(Unk802C5B10* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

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

    dist = MapRange(pos.y, 0.0f, span, dist, 0.0f);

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
 *
 * @param pObj Camera object
 */
// TODO(fork): 89.63% scheduling: the dot/flat block and several store orders
// are scheduled differently from retail; the logic and calls are complete.
extern "C" void fn_802C5C78(RPGolCameraC5B10* pObj) {
    RPGolSimulateManagerObj* pGol = lbl_804BF890->pCurrent;
    nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);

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
        pObj->mUnk78 = *pGol->mpUnk4C;
    } else {
        pObj->mUnk78.x = pGol->mpUnk4C->x;
        pObj->mUnk78.z = pGol->mpUnk4C->z;
    }

    fn_80296E30(&diff, pMark, &pObj->mUnk78);

    nw4r::math::VEC2 flat(diff.x, diff.z);

    f32 dot1 = nw4r::math::VEC3Dot(&diff, &pObj->mpRow[1]);
    f32 dot0 = nw4r::math::VEC3Dot(&diff, &pObj->mpRow[0]);
    dot1 = dot1 > 0.0f ? dot1 : -dot1;
    dot0 = dot0 > 0.0f ? dot0 : -dot0;

    f32 flatLen = nw4r::math::VEC2Len(&flat);
    f32 spread = flatLen + (0.7f * dot0 + 1.4f * dot1);
    f32 t = Clamp(0.0f, 1.0f,
                  MapRange(pObj->mUnk8C, 0.0f, 80.0f, 0.0f, 1.0f));

    if (pObj->mUnkA0 != 0) {
        f32 ratio = (spread - pObj->mUnk8C) / (10.0f - pObj->mUnk8C);

        pObj->mUnkB0 = -pObj->mUnkA8;
        pObj->mUnkB4 = -pObj->mUnkAC;

        f32 targetA = Curve(spread, pObj->mUnk8C, 10.0f, 0.0f, t, 0.6f);
        f32 targetB = Curve(spread, pObj->mUnk8C, 10.0f, 0.0f, t, 0.2f);

        pObj->mUnkA8 = Clamp(0.0f, t, targetA);
        pObj->mUnkAC = Clamp(0.0f, t, targetB);
        pObj->mUnkB0 += targetA;
        pObj->mUnkB4 += targetB;
    } else {
        pObj->mUnkA8 = Clamp(0.0f, 1.0f, pObj->mUnkA8 + pObj->mUnkB0);
        pObj->mUnkAC = Clamp(0.0f, 1.0f, pObj->mUnkAC + pObj->mUnkB4);
        pObj->mUnkB0 *= 0.985f;
        pObj->mUnkB4 *= 0.985f;
    }

    s32 field58 = pGol->field_58;
    BOOL onCourse = pGol->field_138 == 0 && pGol->field_114 >= 0;
    if ((onCourse && field58 > pGol->field_118) || pObj->mUnkA8 == t) {
        pObj->mUnkA0 = 0;
    }

    pObj->mUnk54.x = -pObj->mUnk48.x;
    pObj->mUnk54.y = -pObj->mUnk48.y;
    pObj->mUnk54.z = -pObj->mUnk48.z;

    nw4r::math::VEC3Lerp(&target, &pObj->mUnk78, pMark, pObj->mUnkAC);
    target.y = pObj->mUnk78.y +
               (pObj->mUnk94 + pObj->mUnkA8 * (0.5f - pObj->mUnk94));

    rate.x = 0.035f;
    rate.y = 0.05f;
    rate.z = 0.035f;
    pObj->mUnk48.x = Mix(rate.x, pObj->mUnk48.x, target.x);
    pObj->mUnk48.y = Mix(rate.y, pObj->mUnk48.y, target.y);
    pObj->mUnk48.z = Mix(rate.z, pObj->mUnk48.z, target.z);

    nw4r::math::VEC3Add(&pObj->mUnk54, &pObj->mUnk54, &pObj->mUnk48);
    pObj->mUnk54.y = 0.0f;

    if (pObj->mUnkA0 == 0) {
        nw4r::math::VEC3Add(&pObj->mUnk48, &pObj->mUnk48, &pObj->mUnk54);
        nw4r::math::VEC3Scale(&pObj->mUnk54, &pObj->mUnk54, 0.95f);
    }

    if (pObj->mUnkA0 != 0) {
        pObj->mUnk6C.x = -pObj->mUnk60.x;
        pObj->mUnk6C.y = -pObj->mUnk60.y;
        pObj->mUnk6C.z = -pObj->mUnk60.z;

        fn_802A39BC(&dir, &pObj->mUnk60, &pObj->mUnk48);

        f32 radius = MapRange(pObj->mUnkA8, 1.0f, 0.25f, 35.0f,
                              pObj->mUnk88);
        radius = Clamp(35.0f, pObj->mUnk88, radius);

        f32 len = fn_802A38E0(&dir);
        if (len - radius > 0.0f) {
            pObj->mUnk60.x += dir.x * (len - radius);
            pObj->mUnk60.z += dir.y * (len - radius);
        }

        nw4r::math::VEC3Add(&pObj->mUnk6C, &pObj->mUnk6C, &pObj->mUnk60);
        pObj->mUnk6C.y = 0.0f;
    } else {
        nw4r::math::VEC3Add(&pObj->mUnk60, &pObj->mUnk60, &pObj->mUnk6C);
        nw4r::math::VEC3Scale(&pObj->mUnk6C, &pObj->mUnk6C, 0.95f);
    }

    if (pGol->field_90 == 10) {
        pObj->mUnkA2 = 1;
    }

    if (pObj->mUnkA0 == 0) {
        BOOL inPlay = pGol->field_138 == 0 && pGol->field_114 >= 0;

        if (inPlay) {
            pObj->mUnkA4 = fn_802C58D4(pObj);

            if (pObj->mUnkA4 > 0.98f) {
                if (pObj->mUnkA2 != 0) {
                    pObj->mUnkA1 = 1;
                } else {
                    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

                    toTarget.y = pContext->mPos.z - pObj->mUnk78.z;
                    toMark.y = pContext->mPos.z - pMark->z;
                    toTarget.x = pContext->mPos.x - pObj->mUnk78.x;
                    toMark.x = pContext->mPos.x - pMark->x;

                    if (toTarget.x * toTarget.x +
                            toTarget.y * toTarget.y >
                        toMark.x * toMark.x + toMark.y * toMark.y) {
                        pObj->mUnkA1 = 1;
                    }
                }
            }
        }
    }

    if (pObj->mUnkA0 != 0) {
        pObj->mUnk9C = -pObj->mFovY;
        f32 targetFov = Mix(pObj->mUnkAC, pObj->mUnk98, 18.0f);
        f32 delta =
            Clamp(-0.5f, 0.5f, Mix(1.0f, pObj->mFovY, targetFov) - pObj->mFovY);
        pObj->mFovY += delta;
        pObj->mUnk9C += pObj->mFovY;
    } else {
        if (pObj->mUnkA1 != 0) {
            f32 step = pObj->mUnkA4 * (0.00025f * (55.0f - pObj->mFovY));
            step = nw4r::ut::Min(step, 0.0065f);
            pObj->mUnk9C += step;
        }

        pObj->mFovY += pObj->mUnk9C;
        pObj->mUnk9C *= 0.95f;
        pObj->mFovY = Clamp(18.0f, 55.0f, pObj->mFovY);
    }

    if (pObj->mUnkA0 != 0) {
        pObj->mUnk60.y = pObj->mUnk78.y +
                         Mix(pObj->mUnkA8, pObj->mUnk90, 7.0f);
    } else if (pObj->mUnkA1 != 0) {
        pObj->mUnk60.y += 0.01f * pObj->mUnkA4;
    }

    fn_802A39E0(&pos, &pObj->mUnk60);

    if (fn_802A3DE4(lbl_804BF908, &pos, &hit, 0, 0, 0) != 0) {
        f32 y = 7.0f + hit.y;
        if (y > pObj->mUnk60.y) {
            pObj->mUnk60.y = y;
        }
    }

    f32 blendRate = pObj->mUnk84 + 0.002f;
    blendRate = nw4r::ut::Min(blendRate, 0.05f);
    pObj->mUnk84 = blendRate;

    blend.x = blendRate;
    blend.y = 0.02f;
    blend.z = blendRate;
    nw4r::math::VEC3* pPos = pObj->mpPos;
    pPos->x = Mix(blend.x, pPos->x, pObj->mUnk60.x);
    pPos->y = Mix(blend.y, pPos->y, pObj->mUnk60.y);
    pPos->z = Mix(blend.z, pPos->z, pObj->mUnk60.z);

    fn_80296E30(&look, pObj->mpPos, &pObj->mUnk48);
    pObj->mpRow[2] = look;
    fn_8029605C(&pObj->mpRow[2], &pObj->mpRow[2]);
    fn_80295B78(pObj->mpRow);
}

/**
 * @brief Updates a tracking object from the ball and world state
 *
 * @param pObj Object
 * @param pSrc Source transform copied into the object
 */
// TODO(fork): 97.14% registers: pWorld and pMark take swapped callee-saved
// registers, and the first VEC2Len block assigns f2/f3 differently.
extern "C" void fn_802C6594(RPGolCameraC5B10* pObj, u8* pSrc) {
    fn_8029BF54(pObj, pSrc);

    Unk8029C180Ctx* pWorld;
    nw4r::math::VEC3* pMark;
    RPGolSimulateManagerObj* pGol;

    pMark = fn_80292294(lbl_804BF868);
    pGol = lbl_804BF890->pCurrent;
    pWorld = lbl_804BF8D0->pContext;

    f32* pTarget = (f32*)pObj->mpPos;

    pObj->mUnk78 = *pGol->mpUnk4C;
    pObj->mUnk84 = 0.0f;

    nw4r::math::VEC2 toTarget;
    nw4r::math::VEC2 toMark;
    nw4r::math::VEC2 matDir;
    nw4r::math::VEC2 toWorld;

    toTarget.y = pObj->mUnk78.z - pTarget[2];
    toTarget.x = pObj->mUnk78.x - pTarget[0];
    pObj->mUnk88 = nw4r::math::VEC2Len(&toTarget);

    toMark.y = pObj->mUnk78.z - pMark->z;
    toMark.x = pObj->mUnk78.x - pMark->x;
    pObj->mUnk8C = nw4r::math::VEC2Len(&toMark);

    matDir.y = pObj->mpRow[2].z;
    matDir.x = pObj->mpRow[2].x;
    f32 horiz = nw4r::math::VEC2Len(&matDir);

    pTarget = (f32*)pObj->mpPos;

    pObj->mUnk90 = pTarget[1] - pWorld->mPos.y;

    toWorld.y = pWorld->mPos.z - pTarget[2];
    toWorld.x = pWorld->mPos.x - pTarget[0];
    f32 dist = nw4r::math::VEC2Len(&toWorld);

    f32 pitch = pObj->mUnk90 - pObj->mpRow[2].y * dist / horiz;

    pObj->mUnk9C = 0.0f;
    pObj->mUnk98 = pObj->mFovY;
    pTarget = (f32*)pObj->mpPos;
    pObj->mUnk94 = pitch;

    pObj->mUnk60.x = pTarget[0];
    pObj->mUnk60.y = pTarget[1];
    pObj->mUnk60.z = pTarget[2];
    pObj->mUnk6C.x = 0.0f;
    pObj->mUnk6C.y = 0.0f;
    pObj->mUnk6C.z = 0.0f;

    pObj->mUnk48.x = pWorld->mPos.x;
    pObj->mUnk48.y = pWorld->mPos.y;
    pObj->mUnk48.z = pWorld->mPos.z;
    pObj->mUnk48.y += pitch;
    pObj->mUnk54.x = 0.0f;
    pObj->mUnk54.y = 0.0f;
    pObj->mUnk54.z = 0.0f;

    pObj->mUnkA0 = 1;
    pObj->mUnkA1 = 0;
    pObj->mUnkA2 = 0;
    pObj->mUnkA4 = 0.0f;
    pObj->mUnkA8 = 0.0f;
    pObj->mUnkAC = 0.0f;
    pObj->mUnkB0 = 0.0f;
    pObj->mUnkB4 = 0.0f;
}
