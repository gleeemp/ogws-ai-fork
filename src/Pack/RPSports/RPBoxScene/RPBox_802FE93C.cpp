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

extern u8 lbl_803C9AFC[];

extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern "C" void* fn_802FFCE4(void* p, int freeFlag);

/**
 * @brief Array deleting destructor
 */
extern "C" void* fn_802FFD9C(void* p, int freeFlag) {
    if (p != NULL) {
        __destroy_arr((u8*)p + 0x20, (void*)fn_802FFCE4, 0x68, 2);
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}
DECOMP_DELETING_DTOR(fn_802FFD5C)

/**
 * @brief Initializes the members of this object
 */
extern "C" void fn_802FFD24(void* p) {
    RPBoxBallElem68* pObj = (RPBoxBallElem68*)p;
    f32 value = 0.0f;
    pObj->mState.mpUnkVtbl = lbl_803C9AFC;
    pObj->mState.mNextState = ERPBoxState_None;
    pObj->mState.mPrevState = ERPBoxState_None;
    pObj->mState.mLastState = ERPBoxState_None;
    pObj->mState.mState = ERPBoxState_None;
    pObj->mState.mLastTimer = value;
    pObj->mState.mTimer = value;
    pObj->mState.mUnk18 = 0;
}
DECOMP_DELETING_DTOR(fn_802FFCE4)
DECOMP_DELETING_DTOR(fn_802FFCA4)
extern f32 lbl_804BDC30;

//! Left-right sign of each hand
extern s8 lbl_804C4E08[];

extern f32 lbl_804BDC30;

extern "C" void fn_802FF068(RPBoxBallUnkFC* pObj);

//! Interpolates between two points, exact at both ends
static inline void LerpPos(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3& rStart,
                           const nw4r::math::VEC3& rEnd, f32 t) {
    if (0.0f == t) {
        *pOut = rStart;
    } else if (1.0f == t) {
        *pOut = rEnd;
    } else {
        pOut->x = t * (rEnd.x - rStart.x) + rStart.x;
        pOut->y = t * (rEnd.y - rStart.y) + rStart.y;
        pOut->z = t * (rEnd.z - rStart.z) + rStart.z;
    }
}

//! Four values picked by index
// fabricated: name
struct RPBoxBallSwing {
    f32 mValue[4];
};

static inline f32 PickSwing(RPBoxBallSwing table, s32 i) {
    return table.mValue[i];
}

//! A random share of `range`
// fabricated: name
static inline f32 RandomPart(f32 range) {
    return range * RPUtlRandom::getF32();
}

//! Centre of the hit zone, across and up
extern "C" const f32 lbl_804C5608[2];

//! A random point between `centre` and 1
//! fabricated
static inline f32 RandomPlus(f32 centre) {
    return centre + RandomPart(1.0f - centre);
}

//! A random point between -1 and `centre`
//! fabricated
static inline f32 RandomMinus(f32 centre) {
    return centre - RandomPart(centre - -1.0f);
}

//! Start point and per-pattern tables of a throw
// fabricated: names
struct RPBoxBallThrowData {
    f32 mStart[4];
    RPBoxBallSwing mReach;
    RPBoxBallSwing mSwing;
};
extern "C" const RPBoxBallThrowData lbl_80391498;
extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 elemSize, u32 count);
extern u8 lbl_803C9AE4[];
extern u8 lbl_803C9AF0[];

/**
 * @brief Constructor
 */
extern "C" void* fn_802FFC18(RPBoxBallUnkFC* pObj) {
    pObj->mpUnkVtbl = lbl_803C9AE4;
    pObj->mState.mpUnkVtbl = lbl_803C9AF0;
    pObj->mState.mNextState = ERPBoxState_None;
    pObj->mState.mPrevState = ERPBoxState_None;
    pObj->mState.mLastState = ERPBoxState_None;
    pObj->mState.mState = ERPBoxState_None;
    pObj->mState.mLastTimer = 0.0f;
    pObj->mState.mTimer = 0.0f;
    pObj->mState.mUnk18 = 0;
    __construct_array(pObj->mElem, (void*)fn_802FFD24, (void*)fn_802FFCE4,
                      sizeof(RPBoxBallElem68), 2);
    return pObj;
}
extern f32 lbl_804BDC30;

/**
 * @brief Resets the object of two elements
 */
// TODO(fork): 96.61% registers: register colours and load order
extern "C" void fn_802FFB2C(RPBoxBallUnkFC* pObj) {
    pObj->mState.Reset(ERPBoxState_0);
    pObj->mUnkF0 = 0;

    for (int i = 0; i < 2; i++) {
        RPBoxBallElem68* pElem = &pObj->mElem[i];
        pElem->mState.Reset(ERPBoxState_0);
        pElem->mUnk64 = 0;
        pElem->mUnk20 = pElem->mUnk2C = pElem->mUnk38 = pElem->mUnk44 =
            RPUtlDohMath::VEC3_ZERO;
        pElem->mUnk54 = 0.0f;
        pElem->mUnk58 = 0.0f;
        pElem->mUnk50 = 0.0f;
        pElem->mUnk60 = 0.0f;
        pElem->mUnk5C = 0.0f;
    }

    pObj->mUnkF4 = 0;
    pObj->mUnkF2 = 0;
}

/**
 * @brief Updates the two elements for one frame
 */
extern "C" void fn_802FF6D8(RPBoxBallUnkFC* pObj, u16 frame) {
    if (pObj->mUnkF4 == 3 && frame > 40) {
        pObj->mUnkF4 = 4;
    }
    if (pObj->mUnkF4 == 2 && frame > 30) {
        pObj->mUnkF4 = 3;
    }
    if (pObj->mUnkF4 == 1 && frame > 20) {
        pObj->mUnkF4 = 2;
    }
    if (pObj->mUnkF4 == 0 && frame > 10) {
        pObj->mUnkF4 = 1;
    }

    pObj->mState.Calc(lbl_804BDC30);

    f32 timer = pObj->mState.mTimer;
    switch (pObj->mState.mState) {
    case ERPBoxState_0:
        break;
    case ERPBoxState_2:
        if (timer >= pObj->mUnkF0) {
            pObj->mState.mNextState = ERPBoxState_3;
        }
        break;
    case ERPBoxState_3:
        if (0.0f == timer) {
            fn_802FF068(pObj);
        }
        if ((pObj->mElem[0].mUnk64 & 2) && (pObj->mElem[1].mUnk64 & 2)) {
            pObj->mState.mNextState = ERPBoxState_2;
        }
        break;
    }

    for (int i = 0; i < 2; i++) {
        RPBoxBallElem68* pElem = &pObj->mElem[i];
        pElem->mState.Calc(lbl_804BDC30);

        switch (pElem->mState.mState) {
        case ERPBoxState_0: {
            if (pElem->mUnk58 > 0.0f) {
                f32 dt = lbl_804BDC30;
                pElem->mUnk58 -= dt;
                if (pElem->mUnk58 <= 0.0f) {
                    pElem->mUnk58 = 0.0f;
                    pElem->mUnk64 |= 8;
                }
            }

            f32 s = nw4r::math::SinRad(NW4R_MATH_PI * pElem->mUnk5C);
            pElem->mUnk20.x = pElem->mUnk44.x * s + pElem->mUnk38.x;
            pElem->mUnk20.y = pElem->mUnk44.y * s + pElem->mUnk38.y;
            pElem->mUnk20.z = pElem->mUnk44.z * s + pElem->mUnk38.z;

            pElem->mUnk5C = WrapPhase(pElem->mUnk5C + pElem->mUnk60);
            break;
        }
        case 1:
            if (!(pElem->mUnk64 & 1)) {
                f32 dt = lbl_804BDC30;
                pElem->mUnk50 = pElem->mUnk54 * dt + pElem->mUnk50;
                if (pElem->mUnk50 >= 1.0f) {
                    pElem->mUnk50 = 1.0f;
                    pElem->mUnk64 |= 1;
                    pElem->mState.mNextState = ERPBoxState_0;
                }
            }
            LerpPos(&pElem->mUnk20, pElem->mUnk2C, pElem->mUnk38,
                    pElem->mUnk50);
            break;
        }

        pElem->mUnk64 &= ~0x10;
    }
}

extern "C" void fn_802FE93C(RPBoxBallUnkFC*, s32 pattern, s32 kind1, s32 kind2, f32* pX, f32* pY, f32* pTime);

/**
 * @brief Throws the two elements for the pattern of this serve
 */
// TODO(fork): 91.55% registers: the four start values go to other stack slots and the two
// table copies are emitted in another order
extern "C" void fn_802FF068(RPBoxBallUnkFC* pObj) {
    nw4r::math::VEC3 pos[2];
    f32 x[2];
    f32 y[2];
    f32 time[2];
    f32 offset[2];

    const RPBoxBallThrowData& rData = lbl_80391498;

    x[0] = lbl_804C4E08[0] * rData.mStart[0];
    y[0] = rData.mStart[1];
    time[0] = 0.0f;
    pos[0] = RPUtlDohMath::VEC3_ZERO;
    offset[0] = 0.0f;
    x[1] = lbl_804C4E08[1] * rData.mStart[0];
    y[1] = rData.mStart[1];
    time[1] = 0.0f;
    pos[1] = RPUtlDohMath::VEC3_ZERO;
    offset[1] = 0.0f;

    s32 pattern;
    s32 kind1 = 0;
    s32 kind2 = 0;
    s32 swing = 0;
    s32 reach = 0;

    switch (pObj->mUnkF4) {
    case 0:
        pattern = 0;
        break;
    case 1:
        if (RPUtlRandom::getF32() < 0.5f) {
            pattern = 0;
        } else {
            pattern = 1;
        }
        break;
    case 2:
        if (RPUtlRandom::getF32() < 0.5f) {
            pattern = 1;
        } else {
            pattern = 4;
        }
        kind1 = 1;
        kind2 = 1;
        break;
    case 3:
        switch (static_cast<s32>(4.0f * RPUtlRandom::getF32())) {
        case 0:
            pattern = 2;
            break;
        case 1:
            pattern = 4;
            kind1 = 2;
            kind2 = 2;
            break;
        case 2:
            pattern = 3;
            kind1 = 1;
            kind2 = 1;
            break;
        case 3:
            pattern = 4;
            kind1 = 1;
            kind2 = 1;
            swing = 1;
            reach = 1;
            break;
        }
        break;
    case 4:
        switch (static_cast<s32>(2.0f * RPUtlRandom::getF32())) {
        case 0:
            pattern = 5;
            kind2 = 2;
            kind1 = 2;
            break;
        case 1:
            pattern = 3;
            kind2 = 2;
            kind1 = 2;
            swing = 3;
            reach = RPUtlRandom::getF32() > 0.5f ? 3 : 1;
            break;
        }
        break;
    }

    fn_802FE93C(pObj, pattern, kind1, kind2, x, y, time);

    bool visible[2] = {!(time[0] < 0.0f), !(time[1] < 0.0f)};

    f32 sign =
        2.0f * (RPUtlRandom::getF32() - 0.5f) > 0.0f ? 1.0f : -1.0f;

    RPBoxBallSwing reachTable = rData.mReach;
    RPBoxBallSwing swingTable = rData.mSwing;

    for (int i = 0; i < 2; i++) {
        if (visible[i]) {
            pos[i].x = PickSwing(swingTable, swing) * sign * -1.0f;
            pos[i].y = 0.0f;
            pos[i].z = 0.0f;
            offset[i] = PickSwing(reachTable, reach);
        }
    }

    for (int i = 0; i < 2; i++) {
        RPBoxBallElem68* pElem = &pObj->mElem[i];
        pElem->mUnk2C = pElem->mUnk20;
        pElem->mUnk38.x = x[i];
        pElem->mUnk38.y = y[i];
        pElem->mUnk38.z = 0.0f;
        pElem->mUnk58 = time[i];
        pElem->mUnk44 = pos[i];
        pElem->mUnk64 = 0;
        pElem->mUnk50 = 0.0f;
        pElem->mUnk54 = 0.05f;
        pElem->mUnk5C = 0.0f;
        pElem->mUnk60 = offset[i];
        pElem->mState.mNextState = ERPBoxState_1;
        if (!visible[i]) {
            pElem->mUnk64 |= 2;
        }
    }

    pObj->mUnkF0 = 0;
}

/**
 * @brief Places the two balls of one serve pattern
 */
// TODO(fork): 86.68% registers: retail keeps three seeds of the draw walk live at once and saves
// one register more than we do; `!first` (retail's own cntlzw idiom) measures 85.05%, `1 - first`
// 86.68% with one instruction fewer than retail's 459
extern "C" void fn_802FE93C(RPBoxBallUnkFC*, s32 pattern, s32 kind1,
                            s32 kind2, f32* pX, f32* pY, f32* pTime) {
    s32 first = RPUtlRandom::getF32() < 0.5f;
    s32 other = 1 - first;

    f32 xPlus = RandomPlus(lbl_804C5608[0]);
    f32 xMinus = RandomMinus(lbl_804C5608[0]);
    f32 yPlus = RandomPlus(lbl_804C5608[1]);
    f32 yMinus = RandomMinus(lbl_804C5608[1]);

    f32 shift = 0.0f;
    f32 spin = 0.0f;

    switch (kind1) {
    case 0:
        break;
    case 1:
        shift = RPUtlRandom::getF32() < 0.5f ? -0.6f : -0.2f;
        break;
    case 2:
        shift = RPUtlRandom::getF32() < 0.5f ? 0.2f : -0.2f;
        break;
    }

    switch (kind2) {
    case 0:
        break;
    case 1:
        spin = RPUtlRandom::getF32() < 0.5f ? 0.2f : 0.2f;
        break;
    case 2:
        spin = RPUtlRandom::getF32() < 0.5f ? 0.2f : 0.2f;
        break;
    }

    spin *= 2.0f * (RPUtlRandom::getF32() - 0.5f);

    f32 centreA;
    f32 centreB;
    if (RPUtlRandom::getF32() < 0.333f) {
        centreB = centreA = (xMinus + xPlus) * 0.5f;
    } else if (RPUtlRandom::getF32() < 0.5f) {
        centreB = centreA = xPlus;
    } else {
        centreB = centreA = xMinus;
    }

    f32 centreC;
    f32 centreD;
    if (RPUtlRandom::getF32() < 0.5f) {
        centreD = centreC = xPlus;
    } else {
        centreD = centreC = xMinus;
    }

    centreC += shift * 0.5f;
    centreD -= shift * 0.5f;
    centreA += shift * 0.5f;
    centreB -= shift * 0.5f;

    pTime[1] = 0.0f;
    pTime[0] = 0.0f;

    f32 spinA = spin * 0.5f;
    f32 spinB = -spin * 0.5f;

    switch (pattern) {
    case 0:
        pX[first] = lbl_804C4E08[first] * xMinus;
        pY[first] = yPlus;
        pTime[other] = -1.0f;
        break;
    case 1:
        if (RPUtlRandom::getF32() < 0.5f) {
            pX[first] = lbl_804C4E08[first] * xPlus;
            pY[first] = yPlus;
        } else {
            pX[first] = lbl_804C4E08[first] * xMinus;
            pY[first] = yMinus;
        }
        pTime[other] = -1.0f;
        break;
    case 2:
        pX[first] = lbl_804C4E08[first] * xPlus;
        pY[first] = yMinus;
        pTime[other] = -1.0f;
        break;
    case 3:
        pX[0] = centreA;
        pX[1] = centreB;
        pY[first] = yMinus + spinA;
        pY[other] = yMinus + spinB;
        break;
    case 4:
        pX[0] = centreA;
        pX[1] = centreB;
        pY[first] = yPlus + spinA;
        pY[other] = yPlus + spinB;
        break;
    case 5:
        pX[0] = centreC;
        pX[1] = centreD;
        pY[first] = yMinus + spinA;
        pY[other] = yMinus + spinB;
        break;
    case 6:
        pX[0] = centreC;
        pX[1] = centreD;
        pY[first] = yPlus + spinA;
        pY[other] = yPlus + spinB;
        break;
    }

    pTime[first] = 1.0f;
    if (RPUtlRandom::getF32() < 0.4f) {
        pTime[other] = -1.0f;
    }

    if (-1.0f != pTime[other]) {
        f32 dy = pY[0] - pY[1];
        f32 dx = pX[0] - (2.0f + pX[1]);
        f32 dist = nw4r::math::FSqrt(dx * dx + dy * dy);
        f32 t;
        if (dist <= 0.1f) {
            t = 0.0f;
        } else if (dist >= 0.6f) {
            t = 1.0f;
        } else {
            t = (dist - 0.1f) / 0.5f;
        }
        pTime[other] = pTime[first] + (2.0f * (1.0f - t) + 4.0f * t);
    }
}
