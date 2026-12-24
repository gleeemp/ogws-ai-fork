#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPKernel/RPSysLayout.h>

#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <egg/gfxe.h>

#include <nw4r/lyt.h>

#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPUtility/RPUtlFrameStep.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytExFunc.h>

// Extern Data
extern const s8 lbl_804C4E08[];
extern const f32 lbl_804C5968;
extern const f32 lbl_804C5970;
extern const f32 lbl_804C5978;
extern const f32 lbl_804C5980;
extern const f32 lbl_804C5984;
extern const f32 lbl_804C5990;
extern const f32 lbl_804C59B4;
//! Curve with a static destructor
RPBoxCurve lbl_804A9DCC(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);

// Extern Data
extern u32 lbl_803CA148[];
extern u32 lbl_803CA160[];
extern u32 lbl_803CA154[];
extern u32 lbl_803C1900[];

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_803111D4(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80311194(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80311154(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Initializes the layout object
 *
 * @param pObj Object to initialize
 * @param pOwner Owner object
 */
extern "C" Unk80311040* fn_80311040(Unk80311040* pObj,
                                    Unk80311040Owner* pOwner) {
    pObj->unk148 = lbl_803CA148;
    pObj->mpOwner = pOwner;
    pObj->mpBlock = NULL;
    pObj->unk0C = NULL;
    pObj->unk10.mpVtbl = lbl_803CA160;
    pObj->unk10.Clear();
    pObj->unk30.mpVtbl = lbl_803CA154;
    pObj->unk30.Clear();
    pObj->unk60 = lbl_803C1900;
    pObj->unk51 = 0xFF;
    pObj->unk53 = 0xFF;
    pObj->unk52 = 0xFF;
    pObj->unk50 = 0xFF;
    pObj->unk58 = 0.0f;
    pObj->unk54 = 0.0f;
    pObj->unk5C = 0;
    pObj->unk84 = 0.0f;

    if (pOwner->mpState->unk14 == 2) {
        RPBoxBallUnkFC* pBlock = new RPBoxBallUnkFC;
        if (pBlock != NULL) {
            pBlock = fn_802FFC18(pBlock);
        }
        pObj->unk0C = pBlock;
    }

    pObj->mpBlock = &pOwner->unk24;
    pObj->mpPrevBlock = &pOwner->unk54;
    return pObj;
}

/**
 * @brief Registers the global object of this unit
 */
// fabricated
//! Linear blend of two parameter bytes
static inline f32 BlendParam(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

// fabricated
//! Linear interpolation from a to b
static inline f32 ParamLerp(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

struct Unk804BF958B4 {
    u8 pad00[0x29]; // at 0x00
    u8 unk29;       // at 0x29
    u8 pad2A[0x1A]; // at 0x2A
    u32 unk44;      // at 0x44
};

//! Global manager of the layout objects
struct Unk804BF958Mgr {
    u8 pad00[0xAC];       // at 0x00
    void* unkAC;          // at 0xAC (scene mode)
    u8 padB0[0xB4 - 0xB0]; // at 0xB0
    Unk804BF958B4* unkB4; // at 0xB4
};
extern Unk804BF958Mgr* lbl_804BF958;

extern "C" BOOL fn_802CB9C4(void* pObj);

/**
 * @brief Random number between zero and the given limit
 *
 * @param max Upper limit
 */
inline f32 RandomUpTo(f32 max) {
    return max * RPUtlRandom::getF32();
}

extern "C" void fn_802FFB2C(void* pBlock);
extern "C" void fn_8030FECC(void* pObj);
extern "C" int fn_802D98BC(void* pObj, int arg);

extern const Unk80311040Entry lbl_8039200C[];
extern const u8 lbl_80391F98[];

extern const s16 lbl_804C5610;
extern const s16 lbl_804C5612;
extern const s16 lbl_804C5614;
extern "C" void fn_802FF6D8(RPBoxBallUnkFC* pObj, u16 frame);

/**
 * @brief Updates the frame counters and the animation entries of the layout
 *
 * @param pObj Object to update
 */
// TODO(fork): 99.73% registers: the first loop keeps the element array base and
// the element offset in other registers than retail.
// fabricated
//! Tests whether the state is idle
static inline bool IsIdle(const RPBoxStateRaw& rState) {
    return rState.mState == ERPBoxState_0 ||
           rState.mNextState == ERPBoxState_0;
}
extern "C" RPBoxLytPoseFunc lbl_80392088[4];
extern "C" RPBoxLytScaleFunc lbl_803920B8[4];

extern "C" void fn_8030F8C4(Unk80311040* pObj);

extern "C" void fn_80310E40(void* pObjV);

/**
 * @brief Resets the state of the layout object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_80310FA8(Unk80311040* pObj) {
    void* pBlock = pObj->unk0C;

    pObj->unk10.Reset();
    pObj->unk30.Reset();

    if (pBlock != NULL) {
        fn_802FFB2C(pBlock);
    }

    pObj->unk88 = 0;
    pObj->unk8C = 0.0f;
    fn_80310E40(pObj);
}

/**
 * @brief Resets the animation state of the layout object
 *
 * @param pObj Object to reset
 */
// TODO(fork): 93.17% registers: the copies follow retail's store order now, but retail loads the
// zero vector into f4/f3 and re-rounds it into f2/f1 (two frsp instructions we do not emit) and
// keeps the VEC2_ZERO base in r4, so pObj->unk00 is not hoisted into r4 as it is here.
extern "C" void fn_80310E40(void* pObjV) {
    Unk80311040* pObj = (Unk80311040*)pObjV;
    pObj->unk98 = 0;
    pObj->unkA4 = 0.0f;
    pObj->unk9C = 0.0f;
    pObj->unkA0 = 0.0f;
    pObj->unk99 = 0;
    pObj->unkC0 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkB8 = pObj->unkC0;
    pObj->unkB0 = pObj->unkC0;
    pObj->unkD8 = pObj->unkC0;
    pObj->unkD0 = pObj->unkC0;
    pObj->unkC8 = pObj->unkC0;
    pObj->unkF0 = pObj->unkC0;
    pObj->unkE0 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkE8 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk128[0][0] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk118[0] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk108[0] = RPUtlDohMath::VEC2_ZERO;
    pObj->unkF8[0] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk128[1][0] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk128[0][1] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk118[1] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk108[1] = RPUtlDohMath::VEC2_ZERO;
    pObj->unkF8[1] = RPUtlDohMath::VEC2_ZERO;
    pObj->unk128[1][1] = RPUtlDohMath::VEC2_ZERO;
    u16 bits = pObj->mpOwner->mpState->unk1E;
    u32 flag = ((bits >> 6) & 1) ^ 1;
    pObj->unk80 = 0.005f;
    pObj->unk7C = 0.0f;
    pObj->unk90 = 0.0f;
    pObj->unkAC = flag != 0;
    pObj->unkA8 = flag != 0;
    pObj->unk94 = 0.0f;
    fn_8030FECC(pObj);
}

/**
 * @brief Updates the pose animation of the box layout
 *
 * @param pObj Object to update
 */
// TODO(fork): 73.86% registers: the frame is 0x20 short (retail keeps a VEC2,
// a VEC3 and two u8-to-double scratch pairs on the stack, and one FPR fewer
// live), so every stack offset shifts, and the float registers differ through
// the body. The unk128[flag][0] index below now uses retail's 0x10 stride
// (retail writes 0x13c, the old flat unk128[flag] wrote 0x134). A later pass swept
// bool/BOOL, the clamp as ternaries and the old VEC2 as two floats: 2
// instructions at best, no percent.
extern "C" void fn_80310350(Unk80311040* pObj) {
    f32 t = (f32)pObj->mParam[2] / 255.0f;
    nw4r::math::_VEC2 oldE8 = pObj->unkE8;
    f32 v = (f32)(s32)(pObj->unk77.unk2 - 0x80) * 0.0078125f;

    pObj->unkF0.y = 0.0f;
    pObj->unkF0.x = 0.0f;
    pObj->unk94 = 0.0f;
    pObj->unkE8 = RPUtlDohMath::VEC2_ZERO;

    pObj->unk128[0][0].x =
        (f32)(-lbl_804C4E08[0]) *
        ParamLerp(-0.12f, 0.35f, t);
    f32 f1 = v >= 0.0f ? 0.3f : 0.6f;
    pObj->unk128[0][0].y = -v * f1;

    t = (f32)pObj->mParam[2] / 255.0f;
    pObj->unk128[0][1].x =
        (f32)(-lbl_804C4E08[1]) *
        ParamLerp(-0.12f, 0.35f, t);
    f1 = v >= 0.0f ? 0.3f : 0.6f;
    pObj->unk128[0][1].y = -v * f1;

    f32 s = nw4r::math::SinFIdx(
        40.743664f * (3.1415927f * (2.0f * pObj->unk7C)));
    f32 k;
    if (s <= 0.0f) {
        k = 0.0f;
    } else if (s >= 1.0f) {
        k = 1.0f;
    } else {
        k = s;
    }

    bool flag = ((pObj->mpOwner->mpState->unk1E >> 6) & 1) == 0;
    pObj->unk128[flag][0].y += 0.35f * (2.0f * k);

    f32 inc = pObj->unk80 * 0.99f + 0.00005f;
    f32 phase = pObj->unk7C + inc;
    pObj->unk80 = inc;
    while (phase > 1.0f) {
        phase -= 2.0f;
    }
    while (phase < -1.0f) {
        phase += 2.0f;
    }
    pObj->unk7C = phase;
    fn_8030F8C4(pObj);

    pObj->unk10.Calc(1.0f);
    if (pObj->unk10.mTimer == 0.0f) {
        pObj->unk53 = 0xFF;
        pObj->unk52 = 0xFF;
        pObj->unk58 = 0.0f;
        pObj->unk54 = 0.0f;
        pObj->unk5C = 0;
        pObj->unk51 = 0;
        pObj->unk50 = 0;
    }

    pObj->unk30.Calc(1.0f);
    f32 rate = 45.0f * ((f32)pObj->mParam[18] / 255.0f);
    if (!((lbl_804BF958->unkB4->unk44 & 1) != 0 &&
          (lbl_804BF958->unkB4->unk44 & 0x20) == 0)) {
        rate = 45.0f;
    }

    f32 f18 = 1.0f;
    if (rate > 0.0f) {
        f32 cur = pObj->unk30.mTimer;
        if (cur <= 0.0f) {
            f18 = 0.0f;
        } else if (cur >= rate) {
            f18 = 1.0f;
        } else {
            f18 = cur / rate;
        }
    }
    (pObj->*lbl_803920B8[pObj->unk30.mState])(pObj->unk30.mTimer, f18);
    if (f18 >= 1.0f && pObj->unk30.mState != ERPBoxLytState_0) {
        pObj->unk30.mNextState = ERPBoxLytState_0;
    }

    pObj->unk58 = pObj->unk54;
    if (pObj->unk51 != 0xFF) {
        if (pObj->unk51 != pObj->unk50) {
            pObj->unk52 = pObj->unk50;
            pObj->unk50 = pObj->unk51;
        }
        pObj->unk51 = 0xFF;
    }
    if (pObj->unk50 != pObj->unk52) {
        pObj->unk53 = pObj->unk52;
        pObj->unk58 = 0.0f;
        pObj->unk54 = 0.0f;
        pObj->unk5C = 0;
    } else {
        pObj->unk54 += 1.0f;
    }
    pObj->unk52 = pObj->unk50;

    (pObj->*lbl_80392088[pObj->unk10.mState])(
        pObj->unk50, pObj->unk10.mTimer, pObj->unk54);

    f32 e8 = pObj->unkE8.x;
    if (e8 * oldE8.x < 0.0f) {
        pObj->unkE8.x = e8 * 0.2f + oldE8.x * 0.8f;
    }

    for (int i = 0; i < 2; i++) {
        f32 wx = 0.03f * (lbl_804BDC30 * RPUtlRandom::getF32()) +
                 pObj->unk118[i].x;
        while (wx > 1.0f) {
            wx -= 2.0f;
        }
        while (wx < -1.0f) {
            wx += 2.0f;
        }
        pObj->unk118[i].x = wx;
        f32 wy = 0.03f * (lbl_804BDC30 * RPUtlRandom::getF32()) +
                 pObj->unk118[i].y;
        while (wy > 1.0f) {
            wy -= 2.0f;
        }
        while (wy < -1.0f) {
            wy += 2.0f;
        }
        pObj->unk118[i].y = wy;
    }

    pObj->unk90 =
        pObj->unk90 * 0.9f +
        (((lbl_804BF958->unkB4->unk44 & 1) != 0 &&
          (lbl_804BF958->unkB4->unk44 & 0x20) == 0)
             ? 1.0f
             : 0.0f) *
            0.1f;

    Unk80311040Node* pNode = pObj->mpOwner->mpState->unkFC->unkC4;
    f32 c4 = pNode->unkC4;
    f32 cc2 = 2.0f * -pNode->unkCC;
    f32 a4 = nw4r::math::FAbs(c4);
    f32 a2 = nw4r::math::FAbs(cc2);
    f32 v1 = a4 * ((c4 > 0.0f ? 1.0f : -1.0f) * (2.0f - a4));
    f32 v2 = a2 * ((cc2 > 0.0f ? 1.0f : -1.0f) * (2.0f - a2));

    f32 qx = (1.0f - nw4r::math::FAbs(pObj->unkF0.x));
    qx = qx * qx;
    qx = qx * qx;
    f32 qy = (1.0f - nw4r::math::FAbs(pObj->unkF0.y));
    qy = qy * qy;
    qy = qy * qy;
    f32 r20 = 1.0f - qx;
    f32 r19 = 1.0f - qy;
    f32 invx = 1.0f - r20;
    f32 invy = 1.0f - r19;
    f32 ex = pObj->unk94 * pObj->unkE0.x;
    f32 ey = pObj->unk94 * pObj->unkE0.y;

    for (int i = 0; i < 2; i++) {
        bool okLoop = (lbl_804BF958->unkB4->unk44 & 1) != 0 &&
                      (lbl_804BF958->unkB4->unk44 & 0x20) == 0;
        f32 bx = pObj->unk128[0][i].x *
                 ParamLerp(1.0f, 0.0f, nw4r::math::FAbs(pObj->unkF0.x));
        f32 by = pObj->unk128[0][i].y *
                 ParamLerp(1.0f, 0.0f, nw4r::math::FAbs(pObj->unkF0.y));
        if (!okLoop) {
            by = -0.2f;
        }
        f32 sx = pObj->unkF8[i].x * pObj->unk108[i].x;
        f32 sy = pObj->unkF8[i].y * pObj->unk108[i].y;

        nw4r::math::VEC3 vec;
        vec.x = ParamLerp(pObj->unkE8.x, ex + pObj->unkD8.x + sx, invx);
        vec.z = ParamLerp(-pObj->unkE8.y, sy + ey, invy);
        vec.y = 0.0f;

        f32 c1 = nw4r::math::CosFIdx(
            40.743664f * (3.1415927f * pObj->unk118[i].x));
        vec.x = ParamLerp(ex + sx, vec.x, pObj->unk90) + bx + 0.05f * c1;
        vec.y = ParamLerp(0.0f, vec.y, pObj->unk90);
        f32 c2 = nw4r::math::CosFIdx(
            40.743664f * (3.1415927f * pObj->unk118[i].y));
        vec.z = ParamLerp(ey + sy, vec.z, pObj->unk90) + by + 0.05f * c2;

        f32 mag = nw4r::math::VEC3Len(&vec);
        if (mag > 1.0f) {
            nw4r::math::VEC3Scale(&vec, &vec, 1.0f / mag);
            mag = 1.0f;
        }
        vec.y = nw4r::math::FSqrt(1.0f - mag * mag);

        f32 t4 = lbl_804BDC30 * 0.95f;
        f32 inv = 1.0f - t4;
        pObj->mpBlock[i].unk0 = pObj->mpPrevBlock[i].unk0 * inv + vec.x * t4;
        pObj->mpBlock[i].unk4 = pObj->mpPrevBlock[i].unk4 * inv + vec.y * t4;
        pObj->mpBlock[i].unk8 = pObj->mpPrevBlock[i].unk8 * inv + vec.z * t4;
    }
}

extern "C" void fn_80310078(Unk80311040* pObj) {
    for (int i = 0; i < 2; i++) {
        u32 flags = pObj->mpOwner->mpState->unkE8[i]->unk680;
        if (flags & 0x01000000) {
            bool b = !(pObj->unk0C->mElem[(u8)i].mUnk64 & 2) &&
                     (pObj->unk0C->mElem[(u8)i].mUnk64 & 8);
            if (b) {
                if (!IsIdle(pObj->unk0C->mState)) {
                    pObj->mpOwner->unk4 += lbl_804C5610;
                }
            }
            pObj->unk0C->mElem[(u8)i].mUnk64 |= 0x12;
        } else if (flags & 0x02000000) {
            if (!IsIdle(pObj->unk0C->mState)) {
                pObj->mpOwner->unk6 += lbl_804C5614;
            }
            pObj->unk0C->mUnkF2 |= 1;
        }
    }

    if (fn_802D98BC(pObj->mpOwner->mpState, 0xD)) {
        if (!IsIdle(pObj->unk0C->mState)) {
            pObj->mpOwner->unk6 += lbl_804C5612;
        }
        pObj->unk0C->mUnkF2 |= 1;
    }

    pObj->mpOwner->unk0 =
        (f32)(pObj->mpOwner->unk4 - pObj->mpOwner->unk6);
    if (pObj->mpOwner->unk0 < 0.0f) {
        pObj->mpOwner->unk0 = 0.0f;
    }
    fn_802FF6D8(pObj->unk0C, (u16)pObj->mpOwner->unk0);

    for (int i = 0; i < 2; i++) {
        RPBoxBallElem68* pElem = &pObj->unk0C->mElem[(u8)i];
        Unk80311040Block* pBlock = &pObj->mpBlock[i];
        pBlock->unk0 = pElem->mUnk20.x;
        pBlock->unk4 = pElem->mUnk20.y;
        pBlock->unk8 = pElem->mUnk20.y;
        bool b = !(pObj->unk0C->mElem[(u8)i].mUnk64 & 2) &&
                 (pObj->unk0C->mElem[(u8)i].mUnk64 & 8);
        if (b) {
            pObj->mpBlock[i].unkC |= 0x10;
        }
    }
}

/**
 * @brief Sets the state of the block the layout extension holds
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310068(Unk80311040* pObj) {
    pObj->unk0C->mState.mNextState = ERPBoxState_3;
}

/**
 * @brief Clears the state of the block the layout extension holds
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310058(Unk80311040* pObj) {
    pObj->unk0C->mState.mNextState = ERPBoxState_0;
}

extern "C" void fn_8030C014(u8* pDst, const u8* pA, const u8* pB, f32 t);

/**
 * @brief Blends one keyframe record of the layout animation into the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_8030FECC(void* pObjV) {
    Unk80311040* pObj = (Unk80311040*)pObjV;
    f32 v;
    f32 t1 = 0.1f;
    f32 t2 = 0.33333334f;
    f32 t3 = 0.6666667f;
    u16 index = pObj->unk88;
    v = pObj->unk8C;
    const Unk80311040Entry* pEntry = &lbl_8039200C[index];
    pObj->unk77 = *pEntry;

    if (v < t1) {
        f32 t = v <= lbl_804C59B4 ? lbl_804C59B4
              : v >= t1 ? lbl_804C5990
              : (v - lbl_804C59B4) / (t1 - lbl_804C59B4);
        fn_8030C014(pObj->mParam, lbl_80391F98, lbl_80391F98 + 0x13, t);
    } else if (v < t2) {
        f32 t = v <= t1 ? lbl_804C59B4
              : v >= t2 ? lbl_804C5990
              : (v - t1) / (t2 - t1);
        fn_8030C014(pObj->mParam, lbl_80391F98 + 0x13, lbl_80391F98 + 0x26, t);
    } else if (v < t3) {
        f32 t = v <= t2 ? lbl_804C59B4
              : v >= t3 ? lbl_804C5990
              : (v - t2) / (t3 - t2);
        fn_8030C014(pObj->mParam, lbl_80391F98 + 0x26, lbl_80391F98 + 0x39, t);
    } else if (v < lbl_804C5990) {
        f32 t = v <= t3 ? lbl_804C59B4
              : v >= lbl_804C5990 ? lbl_804C5990
              : (v - t3) / (lbl_804C5990 - t3);
        fn_8030C014(pObj->mParam, lbl_80391F98 + 0x39, lbl_80391F98 + 0x4C, t);
    } else {
        fn_8030C014(pObj->mParam, lbl_80391F98 + 0x5F, lbl_80391F98 + 0x5F,
                    lbl_804C59B4);
    }
}
// sdata2 constants of this unit
extern "C" const f32 lbl_804C5910 = 1.0f;
extern "C" const double lbl_804C5918 = 4503601774854144.0;

//! Manager of the layout objects

/**
 * @brief Updates the state machine of the box layout
 *
 * @param pObj Object to update
 */
// TODO(fork): 90.43% registers: the two lerps are this file's ParamLerp inline
// and the frame counter divides by 255; the state compares and the second
// 0..1 clamp read as retail now (constant on the left, no second negation).
// What is left is the FPR ladder: retail keeps the int-to-float bias double in
// f4 where we hold it in f3, and its temps start one register higher, so the
// lerp blocks and the two getF32 comparisons schedule differently. The float
// constants stay extern: spelling them as literals costs 1.45.
// The aligned opcode streams differ in one place only (retail materialises the
// second clamp's bool into a bit and ANDs two bits, we branch); four spellings
// of it move the count by at most one instruction, so the wall is the FPR map.
extern "C" void fn_8030F8C4(Unk80311040* pObj) {
    f32 f1 = pObj->mpOwner->mpState->unk84;

    switch (pObj->mpOwner->mpState->unk74) {
    case 1: {
        bool ok = (lbl_804BF958->unkB4->unk44 & 1) != 0 &&
                  (lbl_804BF958->unkB4->unk44 & 0x20) == 0;
        if (ok) {
        if (lbl_804C59B4 == f1 && pObj->mpOwner->mpState->unk80 != 2) {
            pObj->unk10.mNextState = ERPBoxLytState_0;
        }

        if (lbl_804BF958->unkB4->unk29 &
            (1 << pObj->mpOwner->mpState->unk18)) {
            if ((f32)pObj->mParam[12] / lbl_804C5984 > RPUtlRandom::getF32()) {
                pObj->unk10.mNextState = ERPBoxLytState_1;
            }
        }

        if (fn_802D98BC(pObj->mpOwner->mpState, 0xD)) {
            if ((f32)pObj->mParam[16] / lbl_804C5984 > RPUtlRandom::getF32()) {
                Unk80311040Node* pNode =
                    pObj->mpOwner->mpState->unkFC->unkC4;
                f32 a = -pNode->unkC4;
                f32 b = pObj->mpOwner->mpState->unkC4->unkC4;
                f32 t = (f32)pObj->mParam[13] / lbl_804C5984;
                f32 u = nw4r::math::FAbs(a);
                f32 d = b - a;
                f32 e = ParamLerp(2.0f, 1.0f, t);
                f32 thresh = ParamLerp(0.1f, 0.2f, u) * e;
                if (nw4r::math::FAbs(d) > thresh) {
                    pObj->unk10.mNextState = ERPBoxLytState_1;
                } else {
                    pObj->unk10.mNextState = ERPBoxLytState_2;
                }
            }
        } else if (fn_802D98BC(pObj->mpOwner->mpState->unkFC, 0x10)) {
            s32 frame = (pObj->unk77.unk0 - 0x80) / 255;
            f32 f31 = (f32)frame;
            f32 s = nw4r::math::SinFIdx(40.743664f *
                                       (3.1415927f * (lbl_804C5980 * pObj->unk7C)));

            f32 k = -s;
            if (k <= lbl_804C59B4) {
                k = lbl_804C59B4;
            } else if (k >= lbl_804C5990) {
                k = lbl_804C5990;
            } else {
                k = (k - lbl_804C59B4) / lbl_804C5990;
            }

            if (lbl_804C5980 * k > lbl_804C59B4 && f31 > lbl_804C59B4) {
                pObj->unk80 = lbl_804C5980 * (0.005f * f31) + pObj->unk80;
            } else {
                f32 s2 = nw4r::math::SinFIdx(
                    40.743664f *
                    (3.1415927f * (lbl_804C5980 * pObj->unk7C)));

                f32 k2 = s2;
                if (k2 <= lbl_804C59B4) {
                    k2 = lbl_804C59B4;
                } else if (k2 >= lbl_804C5990) {
                    k2 = lbl_804C5990;
                } else {
                    k2 = (k2 - lbl_804C59B4) / lbl_804C5990;
                }

                bool flag =
                    f31 < lbl_804C59B4 && lbl_804C5980 * k2 > lbl_804C59B4;
                if (flag) {
                    pObj->unk80 =
                        pObj->unk80 - lbl_804C5980 * (0.005f * f31);
                }
            }
        } else if (pObj->mpOwner->mpState->unkFC->unk3CC > lbl_804C5990) {
            Unk80311040Sub* pNode =
                *(Unk80311040Sub**)((u8*)pObj->mpOwner->mpState->unkFC +
                                    pObj->mpOwner->mpState->unkFC->unk3D4 * 4 +
                                    0xE8);
            if (pNode->unk3E0 == 0) {
                f32 a = (f32)pObj->unk77.unk0 / lbl_804C5984;
                f32 b = (f32)pObj->mParam[3] / lbl_804C5984;
                if (lbl_804C5980 * ((1.0f - a) + b) != lbl_804C59B4) {
                    pObj->unk10.mNextState = ERPBoxLytState_1;
                }
            }
        }

        {
            f32 r = RPUtlRandom::getF32();
            if (pObj->mpOwner->mpState->unkFC->unk10C <=
                (f32)pObj->mParam[0] / lbl_804C5984 * r) {
                f32 r2 = RPUtlRandom::getF32();
                if ((f32)pObj->mParam[5] / lbl_804C5984 > r2) {
                    f32 t = (f32)pObj->mParam[13] / lbl_804C5984;
                    Unk80311040Node* pNode =
                        pObj->mpOwner->mpState->unkFC->unkC4;
                    f32 a = -pNode->unkC4;
                    f32 b = pObj->mpOwner->mpState->unkC4->unkC4;
                    f32 u = nw4r::math::FAbs(a);
                    f32 d = b - a;
                    f32 e = ParamLerp(2.0f, 1.0f, t);
                    f32 thresh = ParamLerp(0.1f, 0.2f, u) * e;
                    if (d <= thresh) {
                        pObj->unk10.mNextState = ERPBoxLytState_1;
                    }
                }
            }
        }
        } else {
            pObj->unk10.mNextState = ERPBoxLytState_3;
        }
        break;
    }
    case 4:
    case 5:
    case 6:
    case 8:
        if (lbl_804C59B4 == f1) {
            pObj->unk10.mNextState = ERPBoxLytState_3;
        }
        break;
    case 7:
        if (lbl_804C59B4 == f1) {
            pObj->unk10.mNextState = ERPBoxLytState_0;
        }
        break;
    }
}

extern "C" f32 fn_802D0DE8(Unk80311040Sub* pSub);

extern "C" void fn_8030C9A0(Unk80311040* pObj, int index, int flag, f32 value);

extern "C" void fn_8030C7DC(Unk80311040* pObj, int index, int flag, f32 value);

/**
 * @brief Updates the random pose of the box layout
 *
 * @param pObj Object to update
 * @param arg Animation mode
 * @param value Animation value
 */
// TODO(fork): 73.60% registers: the pose-delta pair is retail's VEC2, which
// put the two floats back at 0x8/0xc and the declarations in retail's register
// order. Retail's frame is still 0x20 larger: it saves f29-f31 where we save
// f31 alone, because it keeps 0.1f and the two lerp bounds live across the case
// bodies, and the u8-to-float scratch slots land in another order. The case 3
// block, where retail addresses the pooled lerp bounds as a pair off one base
// register, is the largest remaining region.
// `BOOL flag` instead of `bool` scored worse (72.99).
extern "C" void fn_8030EA60(Unk80311040* pObj, int arg, f32 value) {
    f32 t = (f32)pObj->mParam[3] / 255.0f;
    f32 target = ParamLerp(120.0f, 60.0f, t);
    bool flag = value >= target * ((1.0f + RandomUpTo(0.2f)) - 0.1f);

    bool updateAngle = true;
    bool updatePose = true;
    bool updated = false;

    switch (arg) {
    case 0:
        if (value == 0.0f) {
            f32 t1 = (f32)pObj->mParam[1] / 255.0f;
            f32 t2 = (f32)pObj->unk77.unk1 / 255.0f;
            pObj->unkA0 = ParamLerp(0.6f, 1.0f, t1) *
                          ParamLerp(0.1f, 0.8f, t2) *
                          ((1.0f + RandomUpTo(0.2f)) - 0.1f);

            f32 r = RPUtlRandom::getF32();
            f32 s = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
            pObj->unk9C =
                s * (ParamLerp(0.02f, 0.08f, (f32)pObj->mParam[13] / 255.0f) *
                     ((1.0f + 0.2f * r) - 0.1f));

            nw4r::math::VEC2 d;
            r = RPUtlRandom::getF32();
            s = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
            d.y = s * ParamLerp(0.2f, 0.8f, r);
            r = RPUtlRandom::getF32();
            s = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
            d.x = s * ParamLerp(0.2f, 0.8f, r);

            f32 k = (f32)pObj->mParam[15] / 255.0f;
            if (k > 1.0f) {
                k = 1.0f;
            }
            pObj->unkD8.x += d.x * k;
            while (pObj->unkD8.x > 1.0f) {
                pObj->unkD8.x -= 2.0f;
            }
            while (pObj->unkD8.x < -1.0f) {
                pObj->unkD8.x += 2.0f;
            }

            k = (f32)pObj->mParam[15] / 255.0f;
            if (k > 1.0f) {
                k = 1.0f;
            }
            pObj->unkD8.y += d.y * (0.3f * k);
            while (pObj->unkD8.y > 1.0f) {
                pObj->unkD8.y -= 2.0f;
            }
            while (pObj->unkD8.y < -1.0f) {
                pObj->unkD8.y += 2.0f;
            }

            updated = true;
        }
        if (flag) {
            f32 v = nw4r::math::SinFIdx(
                40.743664f * (3.1415927f * (2.0f * pObj->unk7C)));
            f32 k;
            if (v <= 0.0f) {
                k = 0.0f;
            } else if (v >= 1.0f) {
                k = 1.0f;
            } else {
                k = v;
            }
            if (2.0f * k != 0.0f) {
                pObj->unk51 = 2;
            } else {
                pObj->unk51 = 1;
            }
        }
        break;
    case 1:
        if (value == 0.0f) {
            pObj->unkD0.x = pObj->mpOwner->mpState->unkC4->unkC4;
            pObj->unkD0.y = 2.0f * -pObj->mpOwner->mpState->unkC4->unkCC;
        } else if (flag) {
            pObj->unk51 = 0;
        }
        fn_8030C9A0(pObj, -pObj->mParam[13], 0,
                    -pObj->mpOwner->mpState->unkFC->unkC4->unkC4);
        break;
    case 2:
        fn_8030C9A0(pObj, pObj->mParam[13], 0,
                    -pObj->mpOwner->mpState->unkFC->unkC4->unkC4);
        if (flag) {
            pObj->unk51 = 0;
        }
        updateAngle = false;
        break;
    case 3:
        if (value == 0.0f) {
            f32 k = (f32)pObj->mParam[15] / 255.0f;
            if (k > 1.0f) {
                k = 1.0f;
            }
            pObj->unkB0.x = pObj->mpOwner->mpState->unkC4->unkC4;
            pObj->unkB0.y = 2.0f * -pObj->mpOwner->mpState->unkC4->unkCC;
            pObj->unkD0.x = pObj->mpOwner->mpState->unkC4->unkC4;
            pObj->unkD0.y = 2.0f * -pObj->mpOwner->mpState->unkC4->unkCC;

            f32 r = RPUtlRandom::getF32();
            f32 s = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
            pObj->unkB8.x = s * ParamLerp(ParamLerp(0.3f, 1.0f, k),
                                         ParamLerp(0.2f, 0.5f, k), r);

            r = RPUtlRandom::getF32();
            s = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
            pObj->unkB8.y = s * ParamLerp(ParamLerp(0.2f, 0.5f, k), 1.0f, r);

            f32 wx =
                2.0f * (pObj->unkB8.x + pObj->mpOwner->mpState->unkC4->unkC4);
            while (wx > 1.0f) {
                wx -= 2.0f;
            }
            while (wx < -1.0f) {
                wx += 2.0f;
            }
            pObj->unkB8.x = wx * 0.5f;

            f32 wy = 2.0f * (pObj->unkB8.y +
                            2.0f * -pObj->mpOwner->mpState->unkC4->unkCC);
            while (wy > 1.0f) {
                wy -= 2.0f;
            }
            while (wy < -1.0f) {
                wy += 2.0f;
            }
            pObj->unkB8.y = wy * 0.5f;
        }
        fn_8030C9A0(pObj, pObj->mParam[13], 0, pObj->unkB8.x);
        fn_8030C7DC(pObj, pObj->mParam[13], 0, pObj->unkB8.y);
        if (flag &&
            (nw4r::math::FAbs(pObj->mpOwner->mpState->unkC4->unkC4 -
                              pObj->unkB8.x) <= 0.1f ||
             nw4r::math::FAbs(2.0f * -pObj->mpOwner->mpState->unkC4->unkCC -
                              pObj->unkB8.y) <= 0.1f)) {
            pObj->unk51 = 4;
        }
        updatePose = false;
        break;
    case 4:
        fn_8030C9A0(pObj, pObj->mParam[13], 0, pObj->unkB0.x);
        fn_8030C7DC(pObj, pObj->mParam[13], 0, pObj->unkB0.y);
        if (nw4r::math::FAbs(pObj->mpOwner->mpState->unkC4->unkC4 -
                             pObj->unkB0.x) <= 0.1f ||
            nw4r::math::FAbs(2.0f * -pObj->mpOwner->mpState->unkC4->unkCC -
                             pObj->unkB0.y) <= 0.1f ||
            flag) {
            updated = true;
            pObj->unk51 = 0;
        }
        updatePose = false;
        break;
    }

    if (updated) {
        f32 k = (f32)pObj->mParam[15] / 255.0f;
        if (k > 1.0f) {
            k = 1.0f;
        }
        if (0.03f * k >= RPUtlRandom::getF32()) {
            pObj->unk51 = 3;
        }
    }
    if (updatePose) {
        fn_8030C7DC(pObj, pObj->mParam[14], 0,
                    2.0f * -pObj->mpOwner->mpState->unkFC->unkC4->unkCC);
    }
    if (updateAngle) {
        f32 cos =
            nw4r::math::CosFIdx(40.743664f * (3.1415927f * pObj->unkA4));
        f32 sin = nw4r::math::SinFIdx(
            40.743664f * (0.5f * (3.1415927f * cos)));

        f32 eval;
        if (sin > 0.0f) {
            eval = lbl_804A9DCC.Eval(sin);
        } else {
            eval = -lbl_804A9DCC.Eval(-sin);
        }
        pObj->unkE0.x = eval * pObj->unkA0;

        f32 a = pObj->unk9C * ((1.0f + RandomUpTo(0.2f)) - 0.1f) *
                    GetFrameStep() +
                pObj->unkA4;
        while (a > 1.0f) {
            a -= 2.0f;
        }
        while (a < -1.0f) {
            a += 2.0f;
        }
        pObj->unkA4 = a;
        pObj->unk94 = 1.0f;
    }

    bool hit = false;
    f32 handT = (f32)pObj->mParam[13] / 255.0f;
    f32 other = -pObj->mpOwner->mpState->unkFC->unkC4->unkC4;
    f32 span = ParamLerp(0.1f, 0.2f, nw4r::math::FAbs(other)) *
               ParamLerp(2.0f, 1.0f, handT);
    f32 ratio = 1.0f - nw4r::math::FAbs(
                           pObj->mpOwner->mpState->unkC4->unkC4 - other) /
                           span;
    if (ratio > 0.0f) {
        if (0.99f * (f32)pObj->mParam[5] / 255.0f * ratio >
            RPUtlRandom::getF32()) {
            hit = true;
        }
    } else {
        if (0.99f * (f32)pObj->mParam[6] / 255.0f > RPUtlRandom::getF32()) {
            hit = true;
        }
    }
    if (hit) {
        f32 v = nw4r::math::SinFIdx(
            40.743664f * (3.1415927f * (2.0f * pObj->unk7C)));
        f32 k;
        if (v <= 0.0f) {
            k = 0.0f;
        } else if (v >= 1.0f) {
            k = 1.0f;
        } else {
            k = v;
        }
        if (2.0f * k > 0.0f) {
            pObj->unk10.mNextState = ERPBoxLytState_1;
        }
    }
}

/**
 * @brief Updates the animation state of the box layout
 *
 * @param pObj Object to update
 * @param arg Animation mode
 * @param time Animation time
 * @param value Animation value
 */
// TODO(fork): 89.63% registers: the pose-delta pair is retail's VEC2, which
// brought the frame to retail's 0x70 and the two floats back to 0x8/0xc; the
// call set and the structure agree. What is left is float register numbering
// and the order in which the u8-to-float conversions take their scratch slots,
// which follows a different statement order through the case bodies.
extern "C" void fn_8030DD08(Unk80311040* pObj, int arg, f32 time, f32 value) {
    if (time == 0.0f) {
        pObj->unk98 = 0;
        pObj->unk99 = -1;
        pObj->unkC0.x = pObj->mpOwner->mpState->unkC4->unkC4;
        pObj->unkC0.y =
            2.0f * -pObj->mpOwner->mpState->unkC4->unkCC;
        pObj->unkD0.x = pObj->mpOwner->mpState->unkC4->unkC4;
        pObj->unkD0.y =
            2.0f * -pObj->mpOwner->mpState->unkC4->unkCC;
    }

    s32 sum = pObj->mParam[10] + pObj->mParam[0];
    f32 t = (f32)pObj->mParam[0] / 255.0f;
    f32 f30 = t * (1.0f - pObj->mpOwner->mpState->unkFC->unk10C) + 1.0f;
    if (pObj->unk98 != 0) {
        RPUtlRandom::getU32();
    }
    fn_8030C9A0(pObj, (s32)((f32)sum * f30), 0,
                -pObj->mpOwner->mpState->unkFC->unkC4->unkC4);
    fn_8030C7DC(pObj, -(s32)((f32)sum * f30), 0,
                2.0f * -pObj->mpOwner->mpState->unkFC->unkC4->unkCC);

    switch (arg) {
    case 0:
        if (lbl_804BF958->unkB4->unk29 & (1 << pObj->mpOwner->mpState->unk18)) {
            if ((f32)pObj->mParam[3] / 255.0f > RPUtlRandom::getF32()) {
                if (value >= 13.0f) {
                    pObj->unk51 = 2;
                }
            }
        } else {
            f32 u = (f32)pObj->mParam[13] / 255.0f;
            f32 a = -pObj->mpOwner->mpState->unkFC->unkC4->unkC4;
            f32 b = pObj->mpOwner->mpState->unkC4->unkC4;
            f32 e = 2.0f * (1.0f - u) + u;
            f32 thresh = (0.1f * (1.0f - nw4r::math::FAbs(a)) +
                          0.2f * nw4r::math::FAbs(a)) * e;
            if (nw4r::math::FAbs(b - a) <= thresh) {
                pObj->unk51 = 1;
            } else {
                f32 u2 = (f32)pObj->mParam[0] / 255.0f;
                f32 thresh2 = (90.0f * (1.0f - u2) + 30.0f * u2) *
                              ((1.0f + RandomUpTo(0.2f)) - 0.1f);
                if (value >= thresh2) {
                    if ((f32)pObj->unk77.unk0 / 255.0f >
                        RPUtlRandom::getF32()) {
                        pObj->unk51 = 1;
                    } else {
                        pObj->unk51 = 5;
                    }
                }
            }
        }
        break;
    case 1:
        if (value == 0.0f) {
            if (pObj->unk98 == 0) {
                bool flag =
                    ((pObj->mpOwner->mpState->unk1E >> 6) & 1) != 1;
                if (!((f32)pObj->mParam[7] / 255.0f >
                      RPUtlRandom::getF32())) {
                    flag = !flag;
                }
                pObj->unkAC = flag;
                pObj->unkA8 = flag;
                pObj->unk30.mNextState =
                    static_cast<ERPBoxLytState>((s32)(4.0f * RPUtlRandom::getF32()));
            } else {
                if ((f32)pObj->mParam[0] / 255.0f > RPUtlRandom::getF32()) {
                    nw4r::math::VEC2 d;
                    f32 r1 = ParamLerp(0.2f, 0.8f, RPUtlRandom::getF32());
                    f32 s1 = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
                    d.y = s1 * r1;
                    f32 r2 = ParamLerp(0.2f, 0.8f, RPUtlRandom::getF32());
                    f32 s2 = RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;
                    d.x = s2 * r2;
                    f32 step = (f32)pObj->mParam[15] / 255.0f;
                    if (step > 1.0f) {
                        step = 1.0f;
                    }
                    f32 x = d.x * step + pObj->unkD8.x;
                    while (x > 1.0f) {
                        x -= 2.0f;
                    }
                    while (x < -1.0f) {
                        x += 2.0f;
                    }
                    pObj->unkD8.x = x;
                    f32 step2 = (f32)pObj->mParam[15] / 255.0f;
                    if (step2 > 1.0f) {
                        step2 = 1.0f;
                    }
                    f32 y = d.y * (0.3f * step2) + pObj->unkD8.y;
                    while (y > 1.0f) {
                        y -= 2.0f;
                    }
                    while (y < -1.0f) {
                        y += 2.0f;
                    }
                    pObj->unkD8.y = y;
                }
                pObj->unk51 = 2;
                pObj->unkA8 = ((s8)pObj->unk99 == 0);
            }
        } else if (pObj->unk30.mState == ERPBoxLytState_0 &&
                   pObj->unk30.mNextState == ERPBoxLytState_None) {
            pObj->unk51 = 2;
        }
        break;
    case 2: {
        pObj->unk99 = (u8)pObj->unkA8;
        pObj->mpBlock[pObj->unkA8].unkC |= 8;
        pObj->mpBlock[pObj->unkA8].unk14 =
            (f32)pObj->mParam[4] / 255.0f *
            ((1.0f + RandomUpTo(0.2f)) - 0.1f);
        if (pObj->mpBlock[pObj->unkA8].unk14 < 0.0f) {
            pObj->mpBlock[pObj->unkA8].unk14 = 0.0f;
        } else if (pObj->mpBlock[pObj->unkA8].unk14 > 1.0f) {
            pObj->mpBlock[pObj->unkA8].unk14 = 1.0f;
        }
        if (pObj->unk88 == 0 && fn_802CB9C4(lbl_804BF958->unkAC) != 0) {
            pObj->mpBlock[pObj->unkA8].unk14 *= 1.8f;
        }
        f32 scale = pObj->unk98 == 0 ? 0.5f : 1.0f;
        if ((f32)pObj->mParam[11] / 255.0f * scale >
            RPUtlRandom::getF32()) {
            pObj->mpBlock[pObj->unkA8].unkC |= 0x40;
        }
        pObj->unk51 = 3;
        pObj->unk98++;
        break;
    }
    case 3: {
        f32 t3 = (f32)pObj->mParam[3] / 255.0f;
        s8 idx = (s8)pObj->unk99;
        Unk80311040Sub* pSub = pObj->mpOwner->mpState->unkE8[idx];
        f32 blend = ParamLerp(0.99f, 0.01f, t3);
        f30 = 2.0f * blend + 1.0f;
        f32 res = fn_802D0DE8(pSub);
        bool flag3 = false;
        bool flag4 = false;
        if (pObj->mpOwner->mpState->unkFC->unk3CC == 0.0f || res > f30 ||
            pSub->unk4D4 == 1) {
            if (pSub->unk3E0 == 4) {
                flag3 = true;
            } else if (pSub->unk3E0 == 3) {
                flag3 = true;
            } else if (pSub->unk3E0 == 1) {
                flag4 = true;
                pObj->unk98 = 0;
            } else {
                if ((f32)pObj->mParam[0] / 255.0f >
                    RPUtlRandom::getF32()) {
                    pObj->unk10.mNextState = ERPBoxLytState_2;
                } else {
                    flag4 = true;
                    pObj->unk98 = 0;
                }
            }
        }
        if (flag3) {
            if ((f32)pObj->mParam[9] / 255.0f > RPUtlRandom::getF32()) {
                pObj->unk51 = 1;
            } else {
                pObj->unk51 = 5;
            }
            break;
        }
        if (flag4) {
            f32 v3 = -nw4r::math::SinFIdx(
                40.743664f * (3.1415927f * (2.0f * pObj->unk7C)));
            f32 k3;
            if (v3 <= 0.0f) {
                k3 = 0.0f;
            } else if (v3 >= 1.0f) {
                k3 = 1.0f;
            } else {
                k3 = v3;
            }
            if (2.0f * k3 > RPUtlRandom::getF32()) {
                pObj->unk51 = 5;
                break;
            }
            if ((f32)pObj->mParam[8] / 255.0f > RPUtlRandom::getF32()) {
                f32 v4 = nw4r::math::SinFIdx(
                    40.743664f * (3.1415927f * (2.0f * pObj->unk7C)));
                f32 k4;
                if (v4 <= 0.0f) {
                    k4 = 0.0f;
                } else if (v4 >= 1.0f) {
                    k4 = 1.0f;
                } else {
                    k4 = v4;
                }
                if (2.0f * k4 != 0.0f) {
                    pObj->unk51 = 0;
                    break;
                }
            }
            pObj->unk51 = 5;
        }
        break;
    }
    case 5:
        pObj->unk10.mNextState = ERPBoxLytState_0;
        break;
    }
}

/**
 * @brief Updates the pose state of the box layout
 *
 * @param pObj Object to update
 * @param arg Animation mode
 * @param value Animation value
 */
// TODO(fork): 84.06% registers: case 4 is in place now (the random pose delta
// pair and the state reset); what is left is the float register numbering
// through the whole body, the order of the inlined curve evaluation and one
// eight-byte stack slot the two deltas take in retail.
extern "C" void fn_8030D208(Unk80311040* pObj, int arg, f32, f32 value) {
    s32 sum = pObj->mParam[1] + pObj->mParam[13];
    f32 t = (f32)pObj->mParam[1] / 255.0f;
    f32 f31 = 120.0f * (1.0f - t) + 60.0f * t;

    fn_8030C7DC(pObj, sum, 0,
                2.0f *
                    -pObj->mpOwner->mpState->unkFC->unkC4->unkCC);

    f32 cos = nw4r::math::CosFIdx(40.743664f *
                                 (3.1415927f * pObj->unkA4));
    f32 sin = nw4r::math::SinFIdx(
        40.743664f * (0.5f * (3.1415927f * cos)));

    f32 res;
    if (sin > 0.0f) {
        res = lbl_804A9DCC.Eval(sin);
    } else {
        res = -lbl_804A9DCC.Eval(-sin);
    }

    pObj->unkE0.x = res * pObj->unkA0;

    f32 v = pObj->unk9C * ((1.0f + RandomUpTo(0.2f)) -
                          0.1f) *
                GetFrameStep() +
            pObj->unkA4;
    while (v > 1.0f) {
        v -= 2.0f;
    }
    while (v < -1.0f) {
        v += 2.0f;
    }
    pObj->unkA4 = v;
    pObj->unk94 = 1.0f;

    switch (arg) {
    case 0:
        if (value == 0.0f) {
            pObj->unkC8.x =
                -pObj->mpOwner->mpState->unkFC->unkC4->unkC4;
        }
        if (pObj->mpOwner->mpState->unk74 == 2) {
            if ((f32)pObj->mParam[1] / 255.0f > RPUtlRandom::getF32()) {
                f32 sign = RPUtlRandom::getF32() - 0.5f > 0.0f
                               ? 1.0f
                               : -1.0f;
                pObj->unk51 = 3;
                pObj->unkD8.x =
                    0.5f *
                        ((f32)pObj->mParam[12] / 255.0f * sign) +
                    pObj->mpOwner->mpState->unkFC->unkC4->unkC4;
            } else {
                pObj->unk51 = 1;
            }
        } else {
            if ((f32)pObj->unk77.unk2 / 255.0f > RPUtlRandom::getF32()) {
                pObj->unk51 = 2;
            } else {
                pObj->unk51 = 1;
            }
        }
        break;
    case 1:
        if (value == 0.0f) {
            pObj->unkD0.x =
                pObj->mpOwner->mpState->unkFC->unkC4->unkC4;
            pObj->unkD0.y =
                2.0f *
                -pObj->mpOwner->mpState->unkFC->unkC4->unkCC;
        }
        fn_8030C9A0(pObj, -sum, 0,
                    -pObj->mpOwner->mpState->unkFC->unkC4->unkC4);
        if (value >=
            f31 * ((1.0f + RandomUpTo(0.2f)) -
                   0.1f)) {
            pObj->unk51 = 4;
        }
        break;
    case 2:
        fn_8030C9A0(pObj, sum, 0,
                    -pObj->mpOwner->mpState->unkFC->unkC4->unkC4);
        if (fn_802D98BC(pObj->mpOwner->mpState, 0x1B) == 0) {
            if (value >=
                f31 * ((1.0f + RandomUpTo(0.2f)) -
                       0.1f)) {
                pObj->unk51 = 4;
            }
        }
        break;
    case 3:
        if (value == 0.0f) {
            f32 t1 = (f32)pObj->unk77.unk1 / 255.0f;
            f32 t2 = (f32)pObj->mParam[1] / 255.0f;
            f32 r = RandomUpTo(0.2f);
            pObj->unkA0 =
                value * (0.6f * (value - t1) + value * t1) *
                (0.1f * (value - t2) + 0.8f * t2) *
                ((value + r) - 0.1f);

            f32 t3 = (f32)pObj->mParam[13] / 255.0f;
            f32 r2 = RandomUpTo(0.2f);
            f32 r3 = RPUtlRandom::getF32();
            f32 s = r3 - 0.5f > 0.0f ? 1.0f : -1.0f;
            f32 e = 0.1f * (value - t3) + 0.8f * t3;
            pObj->unk9C =
                (s > 0.0f ? value : 0.02f) * (value * e) *
                ((1.0f + r2) - 0.1f);
        }
        break;
    case 4: {
        f32 ra = RPUtlRandom::getF32();
        f32 rb = RPUtlRandom::getF32();
        f32 dx = (rb - 0.5f > 0.0f ? 1.0f : -1.0f) *
                 ParamLerp(0.2f, 0.8f, ra);

        f32 rc = RPUtlRandom::getF32();
        f32 rd = RPUtlRandom::getF32();
        f32 dy = (rd - 0.5f > 0.0f ? 1.0f : -1.0f) *
                 ParamLerp(0.2f, 0.8f, rc);

        f32 rate = (f32)pObj->mParam[15] / 255.0f;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        f32 x = pObj->unkD8.x + dx * rate;
        while (x > 1.0f) {
            x -= 2.0f;
        }
        while (x < -1.0f) {
            x += 2.0f;
        }
        pObj->unkD8.x = x;

        f32 rate2 = (f32)pObj->mParam[15] / 255.0f;
        if (rate2 > 1.0f) {
            rate2 = 1.0f;
        }
        f32 y = pObj->unkD8.y + dy * (0.3f * rate2);
        while (y > 1.0f) {
            y -= 2.0f;
        }
        while (y < -1.0f) {
            y += 2.0f;
        }
        pObj->unkD8.y = y;
        pObj->unk10.mNextState = ERPBoxLytState_0;
        break;
    }
    }

    if (nw4r::math::FAbs(
            pObj->unkC8.x - -pObj->mpOwner->mpState->unkFC->unkC4->unkC4) <=
        0.3f) {
        if ((f32)pObj->mParam[1] / 255.0f > RPUtlRandom::getF32()) {
            pObj->unk51 = 4;
        }
    }
}

/**
 * @brief Updates the layout scale state
 *
 * @param pObj Object to update
 * @param zero First argument
 * @param arg Second argument
 */
// TODO(fork): 98.09% scheduling: the curve's member loads come in retail's order
// except the slope at 0x14, which we hoist two slots early, and the index roll's
// <= on two floats costs a cror where retail branches on greater alone.
extern "C" void fn_8030CB84(Unk80311040* pObj, f32, f32 arg) {
    if (0.0f == arg) {
        pObj->unkA0 = 0.1f;
        pObj->unkE0.y = 0.0f;
        pObj->unkE0.x = 0.0f;
        f32 r1 = RandomUpTo(0.2f);
        f32 r2 = RPUtlRandom::getF32();
        f32 s = r2 - 0.5f > 0.0f ? 1.0f : -1.0f;
        pObj->unk9C = s * (0.02f * ((1.0f + r1) - 0.1f));
    }

    f32 cos = nw4r::math::CosFIdx(40.743664f * (3.1415927f * pObj->unkA4));
    f32 sin = nw4r::math::SinFIdx(40.743664f * (0.5f * (3.1415927f * cos)));

    f32 res;
    if (sin > 0.0f) {
        res = lbl_804A9DCC.Eval(sin);
    } else {
        res = -lbl_804A9DCC.Eval(-sin);
    }
    pObj->unkE0.x = res * pObj->unkA0;

    f32 r = RandomUpTo(0.2f);
    f32 phase = pObj->unkA4;
    f32 v = pObj->unk9C * ((1.0f + r) - 0.1f) * lbl_804BDC30 + phase;
    while (v > 1.0f) {
        v -= 2.0f;
    }
    while (v < -1.0f) {
        v += 2.0f;
    }
    pObj->unkA4 = v;
    pObj->unk94 = 1.0f;

    if (!(lbl_804BF958->unkB4->unk44 & 0x20) && pObj->unk30.mState == ERPBoxLytState_0) {
        if (RPUtlRandom::getF32() < 0.005f) {
            int idx = (pObj->mpOwner->mpState->unk1E >> 6 & 1 ^ 1) != 0;
            r = RPUtlRandom::getF32();
            if (pObj->mParam[7] / 255.0f <= r) {
                idx = !idx;
            }
            pObj->unkA8 = idx;
            pObj->unk99 = idx;
            pObj->mpBlock[idx].unkC |= 8;

            r = RandomUpTo(0.2f);
            pObj->mpBlock[pObj->unkA8].unk14 =
                pObj->mParam[4] / 255.0f * ((1.0f + r) - 0.1f);
            if (pObj->mpBlock[pObj->unkA8].unk14 < 0.0f) {
                pObj->mpBlock[pObj->unkA8].unk14 = 0.0f;
            } else if (pObj->mpBlock[pObj->unkA8].unk14 > 1.0f) {
                pObj->mpBlock[pObj->unkA8].unk14 = 1.0f;
            }

            if (pObj->unk88 == 0 && fn_802CB9C4(lbl_804BF958->unkAC)) {
                pObj->mpBlock[pObj->unkA8].unk14 *= 1.8f;
            }

            f32 scale = pObj->unk98 == 0 ? 0.5f : 1.0f;
            r = RPUtlRandom::getF32();
            if (pObj->mParam[11] / 255.0f * scale > r) {
                pObj->mpBlock[pObj->unkA8].unkC |= 0x40;
            }
        }
    }

    if (RPUtlRandom::getF32() < 0.01f && pObj->unk30.mState == ERPBoxLytState_0) {
        f32 time = RandomUpTo(4.0f);
        f32 r2 = RPUtlRandom::getF32();
        pObj->unkAC = r2 > 0.5f ? FALSE : TRUE;
        pObj->unk30.mNextState = static_cast<ERPBoxLytState>(static_cast<s32>(time));
    }

    bool ok = (lbl_804BF958->unkB4->unk44 & 1) &&
              !(lbl_804BF958->unkB4->unk44 & 0x20);
    if (ok) {
        pObj->unk10.mNextState = ERPBoxLytState_0;
    }
}

/**
 * @brief Blends one scale value of the box layout towards the given index
 *
 * @param pObj Object to update
 * @param index Frame index
 * @param flag Not read; handed on to the mirrored call
 * @param value Value to blend
 */
extern "C" void fn_8030C9A0(Unk80311040* pObj, int index, int flag, f32 value) {
    if (nw4r::math::FAbs((f32)index) > 255.0f) {
        index = (int)(255.0f *
                      ((f32)index > 0.0f ? 1.0f : -1.0f));
    }

    f32 center = pObj->mpOwner->mpState->unkC4->unkC4;

    if (index >= 0) {
        f32 av = nw4r::math::FAbs(value);
        f32 k = ParamLerp(ParamLerp(0.2f, 1.2f, av), 1.2f,
                          (f32)index / 255.0f);
        if (k > 1.0f) {
            k = 1.0f;
        }

        f32 x = k * (value - center);
        if (x < -1.0f) {
            x = -1.0f;
        } else if (x > 1.0f) {
            x = 1.0f;
        }

        pObj->unkF0.x = x;
        pObj->unkE8.x = center + x;
    } else {
        f32 cur = pObj->unkD0.x;
        f32 t = nw4r::math::FAbs((f32)index) / 255.0f;
        f32 diff = cur - value;
        f32 d = nw4r::math::FAbs(diff);
        f32 k = 0.3f * (1.0f - t) + 0.5f * t;
        if (d < 2.0f * k) {
            f32 v = k * (diff > 0.0f ? 1.0f : -1.0f) + value;
            while (v > 1.0f) {
                v -= 2.0f;
            }
            while (v < -1.0f) {
                v += 2.0f;
            }
            pObj->unkD0.x = v;
        }
        fn_8030C9A0(pObj, -index, flag, pObj->unkD0.x);
    }
}

/**
 * @brief Blends one scale value towards the animation of the given index
 *
 * @param pObj Object to update
 * @param index Frame index
 * @param flag Not read; handed on to the mirrored call
 * @param value Value to blend
 */
extern "C" void fn_8030C7DC(Unk80311040* pObj, int index, int flag, f32 value) {
    f32 y;
    if (nw4r::math::FAbs((f32)index) > 255.0f) {
        index = (int)(255.0f *
                      ((f32)index > 0.0f ? 1.0f : -1.0f));
    }

    f32 innerF = pObj->mpOwner->mpState->unkC4->unkCC;
    f32 scale = 2.0f * -innerF;

    if (index >= 0) {
        f32 k = ParamLerp(0.2f, 1.2f, (f32)index / 255.0f);
        if (k > 1.0f) {
            k = 1.0f;
        }

        f32 x = k * (value - scale);
        if (x < -1.0f) {
            x = -1.0f;
        } else if (x > 1.0f) {
            x = 1.0f;
        }

        pObj->unkF0.y = x;
        y = scale - x;
        if (y < -0.6f) {
            y = -0.6f;
        }
        pObj->unkE8.y = y;
        pObj->unkF0.y = k;
    } else {
        f32 k = ParamLerp(0.3f, 0.5f, nw4r::math::FAbs((f32)index) / 255.0f);
        f32 cur = pObj->unkD0.y;
        f32 d = nw4r::math::FAbs(cur - value);
        if (d < 2.0f * k) {
            pObj->unkD0.y = k * -(value > 0.0f ? 1.0f : -1.0f);
        }
        fn_8030C7DC(pObj, -index, flag, pObj->unkD0.y);
    }
}

/**
 * @brief Randomizes the four scale pairs of the layout
 *
 * @param pObj Object to update
 */
extern "C" void fn_8030C6E8(Unk80311040* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->unk108[i].x = 0.0f;
        pObj->unk108[i].y = 0.0f;
        f32 r = RPUtlRandom::getF32() - 0.5f;
        pObj->unkF8[i].x = r > 0.0f ? 1.0f : -1.0f;
        r = RPUtlRandom::getF32() - 0.5f;
        pObj->unkF8[i].y = r > 0.0f ? 1.0f : -1.0f;
    }
}

/**
 * @brief Sets the four scale pairs of the layout
 *
 * @param pObj Object to update
 * @param angle Angle
 */
// TODO(fork): 81.21% scheduling: retail interleaves the two int-to-float
// conversions of the sign table differently and keeps 1.0 in f2 where we keep it
// in f5; literal 1.0f stores beat a named local (80.68%).
extern "C" void fn_8030C608(Unk80311040* pObj, f32, f32 angle) {
    f32 s = nw4r::math::SinRad(0.5f * (3.1415927f * angle));
    s = nw4r::math::SinRad(3.1415927f * s);
    const f32* pConst = &lbl_804C5968;
    s8 v0 = lbl_804C4E08[0];
    s8 v1 = lbl_804C4E08[1];
    f32 a = s * pConst[0];
    f32 b = s * pConst[1];
    pObj->unk108[0].y = b;
    pObj->unk108[0].x = v0 * a;
    pObj->unkF8[0].x = 1.0f;
    pObj->unkF8[0].y = 1.0f;
    pObj->unk108[1].x = v1 * a;
    pObj->unk108[1].y = b;
    pObj->unkF8[1].x = 1.0f;
    pObj->unkF8[1].y = 1.0f;
}

/**
 * @brief Sets the cosine and sine scale of the current index
 *
 * @param pObj Object to update
 * @param angle Angle
 */
extern "C" void fn_8030C530(Unk80311040* pObj, f32, f32 angle) {
    f32 c = nw4r::math::CosRad(2.0f * (3.1415927f * angle));
    const f32* pConst = &lbl_804C5978;
    s8 v = lbl_804C4E08[pObj->unkAC];
    pObj->unk108[pObj->unkAC].x = v * (pConst[0] * c);
    pObj->unk108[pObj->unkAC].y =
        pConst[1] * nw4r::math::SinRad(2.0f * (3.1415927f * angle));
}

/**
 * @brief Sets the sine scale of the current index
 *
 * @param pObj Object to update
 * @param angle Angle
 */
// TODO(fork): 99.04% registers: retail loads pi and multiplies before loading 0.5,
// and numbers the conversion registers differently.
extern "C" void fn_8030C460(Unk80311040* pObj, f32, f32 angle) {
    f32 s = nw4r::math::SinRad(0.5f * (3.1415927f * angle));
    s = nw4r::math::SinRad(3.1415927f * s);
    const f32* pConst = &lbl_804C5970;
    s8 v = lbl_804C4E08[pObj->unkAC];
    f32 fv = v;
    f32 a = s * pConst[0];
    f32 b = s * pConst[1];
    f32 one = 1.0f;
    pObj->unk108[pObj->unkAC].x = fv * a;
    pObj->unk108[pObj->unkAC].y = b;
    pObj->unkF8[pObj->unkAC].y = one;
}

/**
 * @brief Blends one 19-byte keyframe record between two others
 *
 * @param pDst Destination record
 * @param pA First record
 * @param pB Second record
 * @param t Blend factor
 */
extern "C" void fn_8030C014(u8* pDst, const u8* pA, const u8* pB, f32 t) {
    pDst[0] = BlendParam(pA[0], pB[0], t);
    pDst[1] = BlendParam(pA[1], pB[1], t);
    pDst[2] = BlendParam(pA[2], pB[2], t);
    pDst[3] = BlendParam(pA[3], pB[3], t);
    pDst[4] = BlendParam(pA[4], pB[4], t);
    pDst[5] = BlendParam(pA[5], pB[5], t);
    pDst[6] = BlendParam(pA[6], pB[6], t);
    pDst[7] = BlendParam(pA[7], pB[7], t);
    pDst[8] = BlendParam(pA[8], pB[8], t);
    pDst[9] = BlendParam(pA[9], pB[9], t);
    pDst[10] = BlendParam(pA[10], pB[10], t);
    pDst[11] = BlendParam(pA[11], pB[11], t);
    pDst[12] = BlendParam(pA[12], pB[12], t);
    pDst[13] = BlendParam(pA[13], pB[13], t);
    pDst[14] = BlendParam(pA[14], pB[14], t);
    pDst[15] = BlendParam(pA[15], pB[15], t);
    pDst[16] = BlendParam(pA[16], pB[16], t);
    pDst[17] = BlendParam(pA[17], pB[17], t);
    pDst[18] = BlendParam(pA[18], pB[18], t);
}
