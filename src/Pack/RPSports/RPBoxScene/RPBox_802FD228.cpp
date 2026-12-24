#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

#include <nw4r/math/math_types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpModelResManager.h>

#include <egg/gfx.h>

#include <nw4r/g3d.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <revolution/MTX.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPGraphics/RPGrpShadowTexture.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBallUtl.h>

// TODO(fork): placeholder names for the tables; fn_802F77C8 of another unit
// reads the first three
extern const f32 lbl_80390DF0[3] = {-10.0f, 0.0f, 10.0f};
extern const f32 lbl_80390DFC[3] = {2.0f, 3.0f, 2.0f};

// TODO(fork): placeholder names; the functions below still read the curves
// through their address names
static RPBoxCurve sCurve0(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve1(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve2(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, -1.0f);
static RPBoxCurve sCurve3(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurveTable0[6] = {
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f),
    RPBoxCurve(0.0f, 0.0f, 0.01f, 1.0f, 1.0f, 3.0f),
    RPBoxCurve(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f),
    RPBoxCurve(0.0f, 0.0f, 0.3f, 1.0f, 1.0f, 3.0f),
    RPBoxCurve(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3.0f),
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f),
};
static RPBoxCurve sCurveTable1[6] = {
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f),
    RPBoxCurve(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f),
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f),
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 2.0f),
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f),
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f),
};
static RPBoxCurve sCurveTable2[6] = {
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f),
    RPBoxCurve(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f),
    RPBoxCurve(0.0f, 0.0f, 2.0f, 1.0f, 0.0f, -2.0f),
    RPBoxCurve(0.0f, 0.0f, 50.0f, 1.0f, -15.0f, -30.0f),
    RPBoxCurve(0.0f, 0.0f, 50.0f, 1.0f, 0.0f, -40.0f),
    RPBoxCurve(0.0f, 0.0f, 15.0f, 1.0f, 1.0f, -10.0f),
};
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB) DECOMP_DONT_INLINE;
extern "C" void fn_802FE1F8(RPBoxBallPunch* pObj) DECOMP_DONT_INLINE;
DECOMP_DELETING_DTOR(fn_802FE3E8)
extern "C" void PSMTXIdentity(Mtx m);
extern u8 lbl_803C9A70[];
extern u8 lbl_803C9AAC[];
extern u8 lbl_803C9AB8[];
extern f32 lbl_804BDC30;

extern f32 lbl_804BDC30;

/**
 * @brief Initializes this object
 */
extern "C" void fn_802FE3A0(void* p, u32 a) {
    RPBoxBallPunch* pObj = (RPBoxBallPunch*)p;
    f32 value = 0.0f;
    pObj->mpUnkVtbl140 = lbl_803C9AAC;
    pObj->mUnk0 = a;
    pObj->mState.mpUnkVtbl = lbl_803C9AB8;
    pObj->mState.mNextState = ERPBoxState_None;
    pObj->mState.mPrevState = ERPBoxState_None;
    pObj->mState.mLastState = ERPBoxState_None;
    pObj->mState.mState = ERPBoxState_None;
    pObj->mState.mLastTimer = value;
    pObj->mState.mTimer = value;
    pObj->mState.mUnk18 = 0;
}
extern f32 lbl_804BDC30;

extern RPBoxBallPunchParam lbl_80391348[];

DECL_SECTION(".sdata2") extern s8 lbl_804C5578[];

//! Blends two phases the short way round
static inline f32 LerpPhase(f32 start, f32 end, f32 t) {
    return WrapPhase(t * WrapPhase(end - start) + start);
}

extern f32 lbl_804BDC2C;

RPBoxBallCurveTable lbl_804A9958;

extern f32 lbl_804BDC2C;

/**
 * @brief Resets the puncher
 */
// TODO(fork): 98.11% codegen: the order of two stores at the start differs
extern "C" void fn_802FE1F8(RPBoxBallPunch* pObj) {
    pObj->mUnk28 = 0.0f;
    pObj->mState.Reset(ERPBoxState_1);
    pObj->mKind = 0;

    pObj->mAxis = RPUtlDohMath::AXIS_ZP;

    pObj->mUnk44 = pObj->mUnk50 = RPUtlDohMath::VEC3_ZERO;

    pObj->mUnk74 = 0.0f;
    PSMTXIdentity(pObj->mMtx);

    pObj->mUnkAC = 0.0f;
    pObj->mUnkB0 = 0.0f;

    pObj->mUnkC0 = RPUtlDohMath::VEC3_ZERO;

    pObj->mUnkCC = 0;

    pObj->mUnkD0 = 0.0f;
    pObj->mUnkD4 = 0.0f;
    pObj->mUnkD8 = 0.0f;
    pObj->mUnkDC = 0.0f;
    pObj->mUnkE0 = 0.0f;
    pObj->mUnkE4 = 0.0f;
    pObj->mUnkE8 = 0.0f;
    pObj->mUnkEC = 0.0f;
    pObj->mUnkF0 = 0.0f;
    pObj->mUnk100 = 1.0f;
    pObj->mUnkF4 = 0.0f;
    pObj->mUnkF8 = 0.0f;
    pObj->mUnkFC = 0.0f;
    pObj->mUnk104 = 0.0f;
    pObj->mUnk108 = 0.0f;
    pObj->mFlags = 0;
    pObj->mUnk78 = 0;
    pObj->mUnk10E = 0;
    pObj->mMode = 0;
    pObj->mStrength = 0;

    pObj->mUnk118 = pObj->mUnk130 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk124 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk5C = RPUtlDohMath::VEC3_ZERO;

    pObj->mpTarget = NULL;
    pObj->mUnk68 = 0.0f;
    pObj->mUnk6C = 0.0f;
}

/**
 * @brief Runs the state machine of the puncher
 */
extern "C" void fn_802FE090(RPBoxBallPunch* pObj) {
    pObj->mState.Calc(lbl_804BDC2C * lbl_804BDC30);
    f32 timer = pObj->mState.mTimer;

    switch (pObj->mState.mState) {
    case ERPBoxState_0:
        if (timer >= (f32)pObj->mUnkCC) {
            pObj->mState.mNextState = ERPBoxState_1;
        }
        break;
    case ERPBoxState_1:
        break;
    case ERPBoxState_2:
        break;
    case ERPBoxState_4:
        break;
    case ERPBoxState_3:
        if ((f32)pObj->mUnk10E > 0.0f) {
            pObj->mUnk108 = (timer / (f32)pObj->mUnk10E) *
                            lbl_80391348[pObj->mKind].mUnk14;
        } else {
            pObj->mUnk108 = 1.0f;
        }
        if (pObj->mUnk108 >= 1.0f) {
            pObj->mUnk108 = 1.0f;
            pObj->mState.mNextState = ERPBoxState_4;
        }
        break;
    }
}

/**
 * @brief Starts a punch
 */
// TODO(fork): 85.49% registers: the pStart/pEnd copies and the Lerp store come out in another
// order, so the six vector values take f0-f5 where retail has f3-f8 and the tail follows
extern "C" void fn_802FDBCC(RPBoxBallPunch* pObj, s32 kind,
                            const nw4r::math::VEC3* pTarget,
                            const nw4r::math::VEC3* pStart,
                            const nw4r::math::VEC3* pEnd,
                            const nw4r::math::MTX34* pMtx, int flag, u16 type,
                            f32 power, f32 weight, f32 rate) {
    pObj->mFlags = 0;
    pObj->mUnk5C = *pTarget;

    nw4r::math::VEC3 up;
    up.x = pMtx->m[0][1];
    up.y = pMtx->m[1][1];
    up.z = pMtx->m[2][1];

    nw4r::math::VEC3Sub(&pObj->mAxis, pEnd, pStart);

    pObj->mUnkD4 = 1.0f / PSVECMag(pObj->mAxis);
    nw4r::math::VEC3Scale(&pObj->mAxis, &pObj->mAxis, pObj->mUnkD4);

    if (flag != 0) {
        pObj->mFlags |= 0x20;
    }

    power *= rate;
    pObj->mUnk74 = rate;
    if (power <= 0.1f) {
        power = 0.1f;
    }
    if (kind == 5) {
        weight = power = 1.0f;
    }

    RPBoxBallPunchParam* pParam = &lbl_80391348[pObj->mKind];
    pObj->mUnk70 = Lerp(0.02f, pParam->mUnk18, weight);
    pObj->mUnk28 = power;
    pObj->mUnk44 = *pStart;
    pObj->mUnk50 = *pEnd;
    pObj->mUnk78 = type;

    f32 scale = 1.0f;
    if (type == 0 && kind == 1) {
        pObj->mFlags |= 4;
        if (flag == 0) {
            kind = 0;
        }
        if (flag != 0) {
            scale = 0.5f;
        }
    }

    PSMTXIdentity(pObj->mMtx);
    SetMtxAxis(&pObj->mMtx, &up, 1);
    SetMtxAxis(&pObj->mMtx, &pObj->mAxis, 2);
    RPUtlDohMath::MTX34Normalize(&pObj->mMtx, &pObj->mMtx,
                                 RPUtlDohMath::AxisOrder_ZY);

    RPBoxBallPunchParam* pNext = &lbl_80391348[kind];
    pObj->mKind = kind;
    pObj->mUnkDC = 0.0f;
    pObj->mUnkF0 = 0.0f;
    pObj->mUnk100 = 1.0f;
    pObj->mUnkF4 = 0.0f;
    pObj->mUnkF8 = 0.0f;
    pObj->mUnkFC = 0.0f;
    pObj->mUnkD0 = scale * pNext->mUnk0;
    pObj->mUnkD8 = 1.0f;
    pObj->mMode = 0;
    pObj->mStrength = 0;
    pObj->mUnkCC = 0;
    pObj->mUnkE0 = 0.0f;
    pObj->mUnk108 = 0.0f;
    pObj->mUnk124 = pObj->mUnk118 = pObj->mUnk130 = RPUtlDohMath::VEC3_ZERO;
    pObj->mState.mNextState = ERPBoxState_2;
    pObj->mUnkE4 = 0.0f;
    pObj->mUnkE8 = 1.8f;
    pObj->mUnkEC = 0.8f;
    pObj->mUnk104 = 0.0f;
    pObj->mUnk10E = 3;
    pObj->mpTarget = NULL;

    f32 ratio =
        ClampedRatio(pObj->mUnk5C.y, pNext->mHeightLow, pNext->mHeightHigh);
    pObj->mUnk68 = LerpPhase(pNext->mAngleBLow, pNext->mAngleBHigh, ratio);

    pParam = &lbl_80391348[pObj->mKind];
    pObj->mUnk6C = LerpPhase(pParam->mAngleALow, pParam->mAngleAHigh, ratio);

    nw4r::math::MTX34 rot;
    PSMTXRotRad(rot, 'z',
                NW4R_MATH_PI *
                    ((f32)lbl_804C5578[pObj->mUnk0] * pObj->mUnk6C));
    nw4r::math::VEC3TransformNormal(&pObj->mUnkB4, &rot,
                                    &RPUtlDohMath::AXIS_YP);

    pObj->mUnkC0 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnkAC = 0.0f;
}

/**
 * @brief Builds and normalizes a rotation matrix from the axis at 0x2C
 */
extern "C" void fn_802FDA94(void* pArg, Mtx pOut) {
    RPBoxBallPunch* p = (RPBoxBallPunch*)pArg;
    nw4r::math::VEC3 v;
    nw4r::math::MTX34 m;
    nw4r::math::MTX34* pMtxOut = (nw4r::math::MTX34*)pOut;

    v.x = p->mMtx.m[0][1];
    v.y = p->mMtx.m[1][1];
    v.z = p->mMtx.m[2][1];

    PSMTXRotAxisRad(m.mtx, (Vec*)&p->mAxis,
                    3.1415927f *
                        ((f32)-lbl_804C5578[p->mUnk0] * p->mUnk68));
    nw4r::math::VEC3Scale(&v, &v, (f32)lbl_804C5578[p->mUnk0]);
    nw4r::math::VEC3TransformNormal(&v, &m, &v);

    SetMtxAxis(pMtxOut, &v, 0);
    SetMtxAxis(pMtxOut, &p->mAxis, 2);

    RPUtlDohMath::MTX34Normalize(pMtxOut, pMtxOut, RPUtlDohMath::AxisOrder_ZX);
}

//! Linear interpolation
/**
 * @brief Advances the swing and gives the blend rates of its animation
 */
// TODO(fork): 86.17% registers: retail keeps one more float temporary, so the curve values take
// other registers and stack offsets
extern "C" void fn_802FD5A8(RPBoxBallPunch* pObj, f32* pTime, f32* pBlend,
                            f32* pRate, f32 minTime) {
    f32 step = lbl_804BDC2C * lbl_804BDC30;
    f32 advance = pObj->mUnkE4 * pObj->mUnkD4 * step;

    const RPBoxBallCurveTable& rTable = lbl_804A9958;

    switch (pObj->mState.mState) {
    case ERPBoxState_2: {
        RPBoxBallPunchParam* pParam = &lbl_80391348[pObj->mKind];
        f32 power = pObj->mUnk28;

        pObj->mUnkE4 = Lerp(pObj->mUnkE4, pObj->mUnkE8 * pParam->mUnkC,
                            pObj->mUnk70);
        *pTime = *pTime + advance * Lerp(0.4f, 1.0f, power);

        *pBlend = rTable.mBlend[pObj->mKind].Calc(*pTime);
        pObj->mUnkAC =
            lbl_80391348[pObj->mKind].mUnk34 *
            rTable.mOffset[pObj->mKind].Calc(
                rTable.mOffsetPhase[pObj->mKind].Calc(*pBlend));
        *pRate = ClampedRatio(*pTime, 0.0f, 0.4f);

        pObj->mUnkF4 = *pTime;
        pObj->mUnkF8 = *pBlend;
        pObj->mUnkFC = *pRate;
        pObj->mUnkB0 = pObj->mUnkAC;
        break;
    }
    case 3:
        if (pObj->mMode == 0) {
            *pBlend = 0.1f * rTable.mHold.Calc(pObj->mUnk108) +
                      pObj->mUnkF8;
            *pRate = pObj->mUnkFC;
        }
        break;
    case 4:
        if (pObj->mUnkF4 > 0.0f) {
            f32 t = *pTime / pObj->mUnkF4;

            pObj->mUnkE4 =
                pObj->mUnkEC * lbl_80391348[pObj->mKind].mUnk10;
            *pTime = *pTime - advance;
            if (*pTime <= minTime) {
                *pTime = minTime;
            }

            pObj->mUnkAC =
                pObj->mUnkB0 * rTable.mPushOffset.Calc(t);
            *pBlend = pObj->mUnkF8 * rTable.mPushBlend.Calc(t);
            *pRate = pObj->mUnkFC * rTable.mPushRate.Calc(t);
        }
        break;
    }

    if (pObj->mMode == 5) {
        *pBlend = -*pTime * (*pTime - 2.0f);
        *pRate = *pTime;
    }

    nw4r::math::VEC3Scale(&pObj->mUnkC0, &pObj->mUnkB4, pObj->mUnkAC);
    nw4r::math::VEC3TransformNormal(&pObj->mUnkC0, &pObj->mMtx,
                                    &pObj->mUnkC0);
}

extern "C" void fn_802FD5A4(RPBoxBallPunch* pObj) {
    fn_802FE1F8(pObj);
}

extern "C" void fn_802FD504(RPBoxBallPunch* pObj, void*) {
    int result = 0;

    pObj->mFlags &= ~0x100;
    if (pObj->mpTarget != NULL) {
        RPBoxBallPunchParam* pParam = &lbl_80391348[pObj->mKind];
        result = pObj->mpTarget->unk0C(pObj, pParam, 10.0f * pParam->mUnk4,
                                       pParam->mUnk8);
        pObj->mpTarget = NULL;
    }
    if (result != 0) {
        pObj->mFlags |= 0x100;
    }
}

/**
 * @brief Resets the timer when the object is in state 2
 */
extern "C" void fn_802FD4E4(void* p) {
    RPBoxBallPunch* pObj = (RPBoxBallPunch*)p;
    if (pObj->mState.mState != ERPBoxState_2) {
        return;
    }
    f32 value = 0.8f;
    pObj->mUnk10E = 0;
    pObj->mUnkEC = value;
}

/**
 * @brief Updates the flags at 0x10C
 */
extern "C" void fn_802FD4C8(void* p) {
    RPBoxBallPunch* pObj = (RPBoxBallPunch*)p;
    pObj->mFlags |= 0x40;
    pObj->mUnk10E = pObj->mUnk10E << 1;
}

/**
 * @brief Starts a punch and blends its parameters
 *
 * @return 1 when the puncher accepted the punch, 0 otherwise
 */
// TODO(fork): 97.50% registers: the 1.0f constant and the two vector arguments take
// other float registers, and retail reloads mFlags before the & 4 test
extern "C" int fn_802FD318(RPBoxBallPunch* pObj,
                           RPBoxBallPunchTarget* pTarget, u32 mode, f32 f,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB) {
    if (pObj->mKind == 5 || pObj->mpTarget != NULL || mode == 0) {
        return 0;
    }

    f32 one = 1.0f;
    f32 rate = 0.1f * (one - f) + one * f;
    f32 power = pObj->mUnkD0 * (pObj->mUnk28 * rate) + pObj->mUnkE0;

    pObj->mMode = mode;
    pObj->mState.mNextState = ERPBoxState_3;
    pObj->mpTarget = pTarget;
    pObj->mUnkF0 = rate;
    pObj->mUnk130.x = pB->x;
    pObj->mUnk130.y = pB->y;
    pObj->mUnk130.z = pB->z;
    pObj->mUnk118.x = pA->x;
    pObj->mUnk118.y = pA->y;
    pObj->mUnk118.z = pA->z;
    nw4r::math::VEC3Scale(&pObj->mUnk124, &pObj->mAxis, pObj->mUnkD8);
    pObj->mUnk10E = 1.5f * power;

    switch (mode) {
    case 0:
        break;
    case 1:
        pObj->mUnkEC = 0.6f;
        break;
    case 6:
        pObj->mUnk10E = 8;
        break;
    case 3:
    case 4:
    case 9:
    case 10:
        pObj->mUnkEC = one;
        if ((pObj->mFlags & 8) || (pObj->mFlags & 0x80)) {
            pObj->mStrength = 4;
        } else if ((pObj->mFlags & 4) || power <= 3.0f) {
            pObj->mStrength = 1;
        } else if (power <= 7.0f) {
            pObj->mStrength = 2;
        } else {
            pObj->mStrength = 3;
        }
        break;
    case 7:
    case 8:
        pObj->mUnk10E = 10;
        pObj->mUnkEC = 0.8f;
        break;
    case 2:
        pObj->mUnkEC = 0.6f;
        break;
    case 5:
        pObj->mUnk10E = 1;
        pObj->mUnkEC = 0.2f;
        break;
    }

    return 1;
}

/**
 * @brief Tests whether the value at 0x110 is 6
 */
extern "C" u32 fn_802FD2F4(void* p) {
    RPBoxBallPunch* pObj = (RPBoxBallPunch*)p;
    return (pObj->mMode != 6) ? 0 : 0xFFFF;
}

/**
 * @brief Returns one of two constants
 */
extern "C" f32 fn_802FD2DC(void*, int flag) {
    return flag ? 4.0f : 18.0f;
}

/**
 * @brief Returns a scaled value selected by a flag at 0x10C
 */
extern "C" f32 fn_802FD2B8(void* p) {
    RPBoxBallPunch* pObj = (RPBoxBallPunch*)p;
    return ((pObj->mFlags & 0x20) ? 1.0f : 0.8f) * 0.02f;
}
DECOMP_DELETING_DTOR(fn_802FD278)

/**
 * @brief Initializes this object
 */
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB) {
    pObj->mpBody[0] = pBodyA;
    pObj->mpUnk60 = lbl_803C9A70;
    pObj->mpBody[1] = pBodyB;
    pObj->mOffset[0].x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mOffset[0].y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mOffset[0].z = RPUtlDohMath::VEC3_ZERO.z;
    pObj->mOffset[1].x = RPUtlDohMath::VEC3_ZERO.x;
    pObj->mOffset[1].y = RPUtlDohMath::VEC3_ZERO.y;
    pObj->mOffset[1].z = RPUtlDohMath::VEC3_ZERO.z;
    return pObj;
}
