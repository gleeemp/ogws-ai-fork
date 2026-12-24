#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpModelScene.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBox_80306A8C.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>
#include <Pack/RPSports/RPBoxScene/RPBoxMainGame.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>
#include <Pack/types_pack.h>
#include <egg/gfx.h>
#include <nw4r/ut.h>
#include <types.h>
#include <Pack/RPUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>
#include <Pack/RPSports/RPBoxScene/RPBoxArm.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>
#include <Pack/RPUtility/RPUtlFrameStep.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX/vec.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <revolution/MTX/mtx.h>
#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <egg/core.h>

// TODO(fork): placeholder names
struct Unk802CF94C;
struct Unk802CF94CAnim;
struct Unk802DAA84;
struct Unk802DA574;
struct Unk802D4E64;
struct UnkBoxAttack;
struct UnkBoxer;
class RPBoxBodyPart;
class RPBoxHead;
class RPBoxTorso;

extern "C" s32 fn_802D98BC(const void* pObj, s32 query);
extern "C" void fn_802FC7F8(void* pObj);
extern "C" void fn_802FD1A4(void* pObj);
extern "C" void fn_802E467C(void* pObj);
extern "C" void fn_802E6A00(void* pObj);
extern "C" void fn_80305BE8(void* pObj, s32 idx, f32 value);
extern "C" void fn_801BA6B0(void* pObj, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_802D8CE4(RPBoxBodyPart* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_802D8C94(RPBoxBodyPart* pThis, const Mtx pMtx, f32 a,
                            f32 b) DECOMP_DONT_INLINE;
extern "C" void fn_802CF94C(Unk802CF94CAnim* pObj);
extern "C" void fn_802D0C84(Unk802CF94C* pObj, int kind);
extern "C" void fn_802D4CB8(Unk802CF94C* pObj);
extern "C" Unk802D4E64* fn_802D4E64(Unk802D4E64* pObj, u32 arg1, s32 arg2);
extern "C" void fn_802D6DEC(RPBoxTorso* pThis);
extern "C" void fn_802D8598(RPBoxHead* pThis);
extern "C" void fn_802DA574(Unk802DA574* pObj);
extern "C" void fn_802DAA84(Unk802DAA84* pObj);
extern "C" void fn_802DB098(Unk802DAA84* pObj);
extern "C" void fn_802DB700(Unk802DAA84* pObj);
extern "C" void fn_802DD00C(UnkBoxer* pObj);
extern "C" int fn_801C01C8(void* pObj, void* pArg, f32 value);
extern "C" s32 fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" void fn_801B9EC0(RPBoxBallBody* pBody, const nw4r::math::VEC3& rForce,
                            const nw4r::math::VEC3& rPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);
const f32 lbl_804C4E00[2] = {0.01f, 0.8f};
extern u8 lbl_803C904C[];
extern u8 lbl_803C9040[];
extern u8 lbl_803C90A0[];

//! The boxing scene
static inline RPBoxScene* GetBoxScene() {
    return static_cast<RPBoxScene*>(lbl_804BF958);
}

//! State of the match, owned by the scene
static inline RPBoxBallHitSource* GetMatchState() {
    return static_cast<RPBoxBallHitSource*>(GetBoxScene()->mpB4);
}

static RPBoxCurve sCurve0(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve1(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve2(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve3(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve4(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.5f);
static RPBoxCurve sCurve5(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve6(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.5f);
static RPBoxCurve sCurve7(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, -4.0f);
static RPBoxCurve sCurve8(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve9(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve10(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, -4.0f);

// ---- 0x802CF94C ----
// Declarations of data defined in this unit
static const s8 sSideSign[2] = {1, -1};
extern "C" f32 lbl_804BDC2C;

// Declarations of functions defined in other units
extern "C" void fn_802FD504(void* pObj);
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d,
                           f32 e, f32 f);
extern "C" s32 fn_80305BCC(void* pObj);
extern "C" u32 fn_802FD2F4(void* pObj);
extern "C" void fn_802FD4C8(void* pObj);
extern "C" void fn_802FD5A8(void* pObj, f32* p1, f32* p2, f32* p3, f32 value);
extern "C" void fn_80306A8C(void* pObj, u32 arg);
extern "C" void fn_80306BD4(void* pObj);
extern "C" void fn_802FE090(void* pObj);
extern "C" void fn_802FD4E4(void* pObj);
extern "C" void fn_802FD5A4(void* pObj);
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_802FDA94(RPBoxBallPunch* pObj, nw4r::math::MTX34* pMtx);
extern "C" void fn_802FFFD0(Unk802CF94CPosed* pObj, Unk802CF94C* pOwner);
extern "C" void fn_802FFE04(Unk802CF94CPosed* pObj, Unk802CF94C* pOwner);
extern "C" void fn_802FE1F8(RPBoxBallPunch* pObj);
const f32 lbl_8038FBC8[3] = {0.0f, 2.75f, 0.0f};
// TODO(fork): placeholder names; how retail grouped these is not known
const f32 lbl_8038FBD4[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
const f32 lbl_8038FBE8[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
const f32 lbl_8038FBFC[3] = {0.0f, 0.0f, -2.0f};
//! The data of a UnkBoxPose, which has constructed vectors and so no
//! initialiser list of its own
struct UnkBoxPoseData {
    Vec mVec[4];
    f32 mAngle[9];
};
// TODO(fork): placeholder names. The three poses are objects of their own
// (one table for all loses fn_802DAA84's load order); how retail split the
// tuning values from 0x8038FD04 on is not known.
const UnkBoxPoseData sPose0 = {{{3.0f, 3.0f, 3.5f}, {-5.4f, 0.0f, 0.0f}, {1.5f, 3.0f, 0.0f}, {4.5f, 3.0f, 0.0f}}, {-0.95f, 0.21f, -0.407f, -0.5f, -0.03f, 0.12f, -0.164f, -0.33f, 0.419f}};
const UnkBoxPoseData sPose1 = {{{2.0f, 3.5f, 3.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.5f, 0.0f}, {0.0f, 0.0f, 0.0f}}, {-0.54f, 0.5f, -0.346f, -0.6f, 0.5f, 0.0f, -0.54f, 0.5f, 0.127f}};
const UnkBoxPoseData sPose2 = {{{2.0f, 3.0f, 3.0f}, {-5.4f, 0.0f, 0.0f}, {1.0f, 3.4f, 0.0f}, {3.5f, 3.0f, 0.0f}}, {-1.0f, 0.079f, -0.407f, -0.61f, 0.03f, 0.127f, -0.103f, 0.066f, 0.261f}};
const f32 lbl_8038FD04[3] = {4.0f, 7.0f, 0.0f};
const f32 lbl_804C4DF0[2] = {0.985f, 0.95f};
const f32 lbl_804C4DF8[2] = {0.988f, 0.96f};

/**
 * @brief Clears a field and notifies the object at 0x154
 */
extern "C" void fn_802D3758(Unk802CF94C* pObj) {
    pObj->mUnk138 = 0;
    pObj->mpUnk154->vf02();
}

/**
 * @brief Scales six fields and notifies the object at 0x140
 */
extern "C" void fn_802D0D60(Unk802CF94C* pObj, f32 f1, f32 f2) {
    f32 k = 1.0f;

    pObj->mpUnk140->mVelocity.x *= f1;
    pObj->mpUnk140->mVelocity.y *= f1;
    pObj->mpUnk140->mVelocity.z *= f1;
    pObj->mpUnk140->mRotSpeed.x *= f2;
    pObj->mpUnk140->mRotSpeed.y *= f2;
    pObj->mpUnk140->mRotSpeed.z *= f2;

    pObj->mpUnk140->unk10(k * (lbl_804BDC2C * lbl_804BDC30));
}

/**
 * @brief Updates a field of the object at 0x140 from a scale factor
 */
extern "C" void fn_802D3774(Unk802CF94C* pObj, f32 scale) {
    bool flag = false;

    if (fn_802D98BC(pObj->mpUnk0, 8) != 0 || pObj->vf14(6) != 0) {
        flag = true;
    }

    f32 value;

    if (flag) {
        value = 1.0f;
    } else {
        value = pObj->mpUnk0->m260;
    }

    RPBoxBallBody* pSub = pObj->mpUnk140;
    pSub->mForce.y += value * (scale * pSub->mMass);
}

/**
 * @brief Calls a virtual function of this unit's object
 */
extern "C" void fn_802D4CA8(Unk802CF94C* pObj) {
    pObj->vf03();
}

/**
 * @brief Gets a float value
 */
extern "C" f32 fn_802D0C78(Unk802CF94C* pObj) {
    return pObj->mpUnk53C->m4;
}

/**
 * @brief Tests whether a state is not 3
 */
extern "C" u32 fn_802D2154(Unk802CF94C* pObj) {
    return pObj->mState2B0.mState != 3;
}

/**
 * @brief Sets bits in two fields
 */
extern "C" void fn_802D244C(Unk802CF94C* pObj, u32 mask) {
    pObj->mUnk138 |= mask;
    pObj->mUnk13C |= mask;
}

/**
 * @brief Blends two values by a weight
 */
static inline f32 BlendInline(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
}

/**
 * @brief Wraps a value into [-1, 1]
 */
static inline f32 WrapUnit(f32 value) {
    while (value > 1.0f) {
        value -= 2.0f;
    }
    while (value < -1.0f) {
        value += 2.0f;
    }
    return value;
}

/**
 * @brief Gets how far a value is through a range, from 0 to 1
 */
static inline f32 RangeRatioInline(f32 value, f32 min, f32 max) {
    if (value <= min) {
        return 0.0f;
    }
    if (value >= max) {
        return 1.0f;
    }
    return (value - min) / (max - min);
}

extern "C" const u16 lbl_8038FE6C[];
extern "C" f32 fn_802FD2DC(void* pPunch, int flag);
extern "C" void fn_803002A4(Unk803002A4* pObj, f32 value);

/**
 * @brief Gives every part of the boxer the same animation frame
 */
static inline void SetFrameAll(Unk802CF94CAnim* pObj, f32 value) {
    pObj->mpUnk0->mpC4->m134 = value;
    pObj->mpUnk0->mpE4->vf16(value);
    pObj->mpUnk0->mpE0->vf16(value);
    pObj->mpUnk0->mpE8[0]->vf16(value);
    pObj->mpUnk0->mpE8[1]->vf16(value);
    pObj->mpUnk0->mpF0->vf16(value);
    pObj->mpUnk0->mpF4->vf16(value);
}

/**
 * @brief Keeps a value within a range
 */
//! fabricated
static inline f32 ClampInline(f32 value, f32 min, f32 max) {
    return value <= min ? min : value >= max ? max : value;
}

/**
 * @brief Advances the animation of the boxer's parts by one frame
 */
// TODO(fork): 99.6% registers: the frame count lands in r7 where retail has r8,
// and the case-8 owner pointer in r6 where retail has r5, which also turns
// retail's addi+lwzx over mpE8 into an add+lwz here
extern "C" void fn_802CF94C(Unk802CF94CAnim* pObj) {
    pObj->mStateA.Calc(GetFrameStep());

    if (0.0f == pObj->mStateA.GetTimer()) {
        if (pObj->mStateA.mState == 0) {
            pObj->mUnk44 = 0;
            pObj->mStateB.Reset(ERPBoxState_0);
        } else {
            pObj->mStateB.Reset(ERPBoxState_1);
        }

        pObj->mUnk50 = 0.0f;
        pObj->mUnk58 = 1.0f;
        pObj->mUnk4C = -1;
        pObj->mUnk54 = 0.0f;
    }

    pObj->mStateB.Calc(GetFrameStep());

    bool isCustom = false;
    s32 frames = pObj->mUnk4C;
    f32 timer = pObj->mStateB.GetTimer();

    switch (pObj->mStateA.mState) {
    case 1:
    case 3: {
        u32 delay = 30;
        pObj->mUnk48 = 0;
        pObj->mUnk4A = 100;
        if (timer > delay) {
            pObj->mUnk58 = 1.0f;
        } else {
            pObj->mUnk58 = 0.0f;
        }
        frames += delay;
        break;
    }
    case 2: {
        pObj->mUnk58 = 0.0f;
        frames = pObj->mUnk48 + 1;
        break;
    }
    case 5: {
        if (timer == 1.0f) {
            pObj->mUnk50 = pObj->mUnk4C * RPUtlRandom::getF32();
        }
        pObj->mUnk48 = 0;
        pObj->mUnk4A = -1;
        frames = -1;
        break;
    }
    case 6: {
        frames = -1;
        pObj->mUnk48 = 0;
        pObj->mUnk4A = -1;
        pObj->mUnk58 = pObj->mpUnk0->mpBallManager->mUnk338;
        break;
    }
    case 7: {
        frames = -1;
        pObj->mUnk4A = -1;
        pObj->mUnk48 = 0;
        pObj->mUnk58 = 1.0f;
        break;
    }
    case 8: {
        Unk802CF94COwner* pOwner = pObj->mpUnk0;
        isCustom = true;
        f32 rate = pOwner->m3CC;
        s32 kind = pOwner->mpE8[pOwner->m3D4]->mPunch.mKind;
        s32 top = lbl_8038FE6C[kind];
        s32 next = lbl_8038FE6C[kind];
        s32 delta = next - top;
        if (kind == 5) {
            rate = 0.0f;
        }

        if (0.0f == rate) {
            frames = 0;
        } else {
            frames = -1;

            if (rate <= 1.0f) {
                // TODO(fork): retail compares against 0 and 1 and drops
                // both results (an inlined clamp whose value goes unused)
                ClampInline(rate, 0.0f, 1.0f);
                pObj->mUnk50 = rate * top;
            } else if (rate < 2.0f) {
                pObj->mUnk50 = top + (rate - 1.0f) * delta;
            } else {
                pObj->mUnk50 = BlendInline(top, pObj->mUnk4C, rate - 2.0f);
            }

            if (rate < 0.5f) {
                if (pObj->mUnk44 == 8) {
                    pObj->mUnk54 = 1.0f;
                } else {
                    pObj->mUnk54 = RangeRatioInline(rate, 0.0f, 0.5f);
                }
            } else if (rate >= 2.8f) {
                pObj->mUnk54 = 1.0f - RangeRatioInline(rate, 2.8f, 3.0f);
            } else {
                pObj->mUnk54 = 1.0f;
            }
        }

        pObj->mUnk60 = rate;
        break;
    }
    case 11: {
        pObj->mUnk48 = 0;
        pObj->mUnk4A = 9;
        frames = 10;
        break;
    }
    case 12: {
        pObj->mUnk48 = 0;
        pObj->mUnk4A = 10;
        pObj->mUnk58 = 0.0f;
        frames = 10;
        break;
    }
    case 13: {
        pObj->mUnk48 = 0;
        pObj->mUnk4A = 60;
        pObj->mUnk58 = 0.0f;
        frames = 60;
        break;
    }
    case 9: {
        pObj->mUnk4A = 0;
        pObj->mUnk48 = 0;
        frames = -1;
        break;
    }
    case 10: {
        pObj->mUnk48 = 10;
        pObj->mUnk58 = 1.0f;
        break;
    }
    }

    switch (pObj->mStateB.mState) {
    case 0:
        break;
    case 1: {
        if (!isCustom) {
            pObj->mUnk54 = 1.0f;
            pObj->mUnk50 += pObj->mUnk58 * GetFrameStep();

            if (timer < pObj->mUnk48 && pObj->mUnk48 > 0) {
                pObj->mUnk54 = timer / pObj->mUnk48;
            } else if (frames != -1) {
                if (timer >= frames) {
                    if (pObj->mUnk4A >= 0) {
                        pObj->mUnk54 = 0.0f;
                    }
                    pObj->mStateB.mNextState = ERPBoxState_2;
                } else if (timer >= frames - pObj->mUnk4A &&
                           pObj->mUnk4A > 0) {
                    pObj->mUnk54 =
                        (frames - timer) / pObj->mUnk4A;
                }
            }
        } else if (frames == 0) {
            pObj->mStateB.mNextState = ERPBoxState_2;
            pObj->mUnk54 = 0.0f;
        }
        break;
    }
    case 2: {
        pObj->mStateA.mNextState = ERPBoxState_0;
        break;
    }
    }

    switch (pObj->mStateA.mState) {
    case 1:
    case 3: {
        SetFrameAll(pObj, pObj->mUnk54);
        break;
    }
    case 2: {
        f32 value = pObj->mUnk54;
        pObj->mpUnk0->mpE8[0]->vf16(value);
        pObj->mpUnk0->mpE8[1]->vf16(value);
        break;
    }
    case 5:
    case 6:
    case 7:
    case 9:
    case 11: {
        f32 value = pObj->mUnk54;
        pObj->mpUnk0->mpE4->vf16(value);
        pObj->mpUnk0->mpC4->m134 = value;
        pObj->mpUnk0->mpE0->vf16(value);
        pObj->mpUnk0->mpE8[0]->vf16(value);
        pObj->mpUnk0->mpE8[1]->vf16(value);
        pObj->mpUnk0->mpF0->vf16(value);
        pObj->mpUnk0->mpF4->vf16(value);
        break;
    }
    case 8: {
        f32 value = pObj->mUnk54;
        pObj->mpUnk0->mpC4->m134 = value;
        pObj->mpUnk0->mpE4->vf16(value);
        fn_803002A4(reinterpret_cast<Unk803002A4*>(pObj->mpUnk0->mpF0),
                    value);
        fn_803002A4(reinterpret_cast<Unk803002A4*>(pObj->mpUnk0->mpF4),
                    value);
        break;
    }
    case 12:
    case 13: {
        f32 value = pObj->mUnk54;
        if (pObj->mpUnk0->mpE4->mC4 > value) {
            pObj->mpUnk0->mpE4->vf16(value);
        }
        if (pObj->mpUnk0->mpC4->m134 > value) {
            pObj->mpUnk0->mpC4->m134 = value;
        }
        if (pObj->mpUnk0->mpE0->mC4 > value) {
            pObj->mpUnk0->mpE0->vf16(value);
        }
        if (pObj->mpUnk0->mpE8[0]->mWork60.mView.mUnk64 > value) {
            pObj->mpUnk0->mpE8[0]->vf16(value);
        }
        if (pObj->mpUnk0->mpE8[1]->mWork60.mView.mUnk64 > value) {
            pObj->mpUnk0->mpE8[1]->vf16(value);
        }
        if (pObj->mpUnk0->mpF0->mC4 > value) {
            pObj->mpUnk0->mpF0->vf16(value);
        }
        if (pObj->mpUnk0->mpF4->mC4 > value) {
            pObj->mpUnk0->mpF4->vf16(value);
        }
        break;
    }
    case 10: {
        f32 value = pObj->mUnk54;
        pObj->mpUnk0->mpC4->m134 = value;
        pObj->mpUnk0->mpF0->vf16(value);
        pObj->mpUnk0->mpF4->vf16(value);
        break;
    }
    }
}

/**
 * @brief Frees an object if requested
 */
extern "C" void* fn_802D0384(void* pMem, int freeFlag) {
    if (pMem != NULL && freeFlag > 0) {
        ::operator delete(pMem);
    }

    return pMem;
}

/**
 * @brief Frees an object if requested
 */
extern "C" void* fn_802D03C4(void* pMem, int freeFlag) {
    if (pMem != NULL && freeFlag > 0) {
        ::operator delete(pMem);
    }

    return pMem;
}

/**
 * @brief Updates the object at 0x154 from the current state
 */
extern "C" void fn_802D0C84(Unk802CF94C* pObj, int kind) {
    switch (kind) {
    case 0: {
        Unk802D3758Sub* pSub;
        s32 state = pObj->mState4D4.mState;
        f32 scale;
        f32 value = 1.0f;

        if (state == 8) {
            value = 1.9f;
        } else if (state == 1) {
            f32 cube;

            scale = pObj->mpUnk0->m10C;
            cube = scale * scale;

            cube = scale * cube;
            cube = scale * cube;
            value = 0.5f * (2.8f * cube + value);
        }

        pSub = pObj->mpUnk154;
        pSub->m4 = 1;
        pSub->m44 = value;

        if (!(pSub->m0 & 1)) {
            pSub->m1C = value;
            pSub->m18 = value;
            pSub->m14 = value;
        }
        return;
    }
    case 1: {
        Unk802D3758Sub* pSub;
        f32 value;

        if ((pObj->mpUnk0->m1E & 0x80) == 0) {
            value = 1.4f;
        } else {
            value = 0.5f;
        }

        if (pObj->mState4D4.mState == 8) {
            value = 2.1f;
        }

        pSub = pObj->mpUnk154;
        pSub->m4 = 1;
        pSub->m44 = value;

        if (!(pSub->m0 & 1)) {
            pSub->m1C = value;
            pSub->m18 = value;
            pSub->m14 = value;
        }
        return;
    }
    }
}


/**
 * @brief Stores a vector; the arguments are reversed so x is evaluated first
 */
//! fabricated
static inline void VEC3SetInline(nw4r::math::VEC3* p, f32 z, f32 y, f32 x) {
    p->x = x;
    p->y = y;
    p->z = z;
}

/**
 * @brief Reads one column of a matrix
 */
static void MTX34GetColumnInline(const nw4r::math::MTX34* pMtx, int axis,
                                 nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = pMtx->m[0][axis];
        pOut->y = pMtx->m[1][axis];
        pOut->z = pMtx->m[2][axis];
    }
}

/**
 * @brief Removes the part of a point that lies beyond a distance on an axis
 */
static inline void LimitOnAxisInline(nw4r::math::VEC3* pOut,
                                     const nw4r::math::VEC3* pIn,
                                     const nw4r::math::VEC3* pAxis,
                                     f32 limit) {
    f32 excess = nw4r::math::VEC3Dot(pAxis, pIn) - limit;
    pOut->x = pIn->x - excess * pAxis->x;
    pOut->y = pIn->y - excess * pAxis->y;
    pOut->z = pIn->z - excess * pAxis->z;
}

/**
 * @brief Gets the three points the glove reaches to
 */
// TODO(fork): 87.96% the curves are static objects shared with the unit that
// holds their sinit (one base for all of them), and retail converts the side
// sign to float a second time without using it, which makes its frame 0x10
// larger
extern "C" void fn_802D0E5C(Unk802CF94C* pObj, nw4r::math::VEC3* pOut) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 base(pObj->mUnk468.x, pObj->mUnk444.y, pObj->mUnk444.z);
    nw4r::math::VEC3 axisX;
    nw4r::math::VEC3 axisY;
    nw4r::math::VEC3 axisZ;
    MTX34GetColumnInline(&pOwner->mMtx11C, 0, &axisX);
    MTX34GetColumnInline(&pOwner->mMtx11C, 1, &axisY);
    MTX34GetColumnInline(&pOwner->mMtx11C, 2, &axisZ);

    nw4r::math::VEC3 offset;
    nw4r::math::VEC3 stick(
        sSideSign[pObj->mUnk148] *
            BlendInline(-1.0f, 1.0f,
                        sCurve4.Calc(1.0f - pObj->mpUnk0->m108)),
        pObj->mUnk438.y, pObj->mUnk438.z);

    f32 tilt = pObj->mpUnk0->mpCC->m38;
    //! fabricated names
    enum { SIDE_OTHER, SIDE_SAME } side;
    if (tilt >= 0.0f) {
        side = SIDE_SAME;
    } else {
        side = SIDE_OTHER;
    }
    f32 twist = sCurve5.Calc(__fabsf(tilt));
    twist *= tilt > 0.0f ? 1.0f : -1.0f;

    f32 depth = stick.z * pOwner->m2C0 + 100.0f;
    f32 rise = stick.y > 0.0f ? sCurve2.Calc(stick.y)
                              : -sCurve3.Calc(-pObj->mUnk42C.y);
    rise = pOwner->m2BC * rise + pOwner->m2D0;

    f32 gain;
    if (pObj->mUnk148 == side) {
        gain = lbl_8038FD04[0];
    } else {
        gain = lbl_8038FD04[1];
    }
    nw4r::math::VEC3 coef;
    coef.x = stick.x * pOwner->m2B8 + twist * gain;
    coef.y = rise;
    coef.z = depth;

    offset.x = axisZ.x * coef.z + (axisX.x * coef.x + axisY.x * coef.y);
    offset.y = axisZ.y * coef.z + (axisX.y * coef.x + axisY.y * coef.y);
    offset.z = axisZ.z * coef.z + (axisX.z * coef.x + axisY.z * coef.y);
    nw4r::math::VEC3 pos = offset;

    Unk802CF94COwner* pCur = pObj->mpUnk0;
    if (pCur->m70 != 3) {
        Unk802CF94CListener* pListener = NULL;
        Unk802CF94CListenerOwner* pFC =
            reinterpret_cast<Unk802CF94CListenerOwner*>(pCur->mpFC);
        if (pFC != NULL) {
            pListener = pFC;
        }
        if (pListener != NULL) {
            pListener->vf02(&pos, &base, &axisZ);
        }
    }

    f32 reach = pOwner->m30C + fn_802FD2DC(&pObj->mPunch, 0);
    if (pObj->mpUnk0->m70 == 3) {
        reach *= 0.5f;
    }

    f32 limit = nw4r::math::VEC3Dot(&axisZ, &pos);
    if (limit > reach) {
        limit = reach;
    }

    for (int i = 0; i < 3; i++) {
        nw4r::math::VEC3 delta;
        switch (i) {
        case 0:
            LimitOnAxisInline(&delta, &offset, &axisZ, limit);
            break;
        case 1:
            LimitOnAxisInline(&delta, &pos, &axisZ, limit);
            break;
        case 2:
            LimitOnAxisInline(&delta, &offset, &axisZ,
                              pOwner->m30C + fn_802FD2DC(&pObj->mPunch, 1));
            break;
        }
        nw4r::math::VEC3Add(&pOut[i], &base, &delta);
    }
}

/**
 * @brief Turns a stick position into the point the glove goes to
 */
// TODO(fork): 93.13% registers: retail loads stick.y into f1 and this body into
// f2, which renumbers every FPR of the curve inline and of the roll block, and
// the state block takes its two scratch GPRs and the axis column loads in the
// other order. Removing the state block leaves the stick.y register in f2, so
// the difference starts at this function's own head, not in that block.
extern "C" void fn_802D1BD8(Unk802CF94C* pObj, nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 stick = *pIn;

    if (stick.y > 0.0f) {
        stick.y = sCurve0.Calc(stick.y);
    } else {
        stick.y = -sCurve1.Calc(-stick.y);
    }
    if (stick.y < -1.0f) {
        stick.y = -1.0f;
    } else if (stick.y > 1.0f) {
        stick.y = 1.0f;
    }

    f32 lean = pOwner->m10C - pOwner->m270;
    if (lean < 0.0f) {
        lean = 0.0f;
    }
    stick.x += sSideSign[pObj->mUnk148] * (-lean * pOwner->m274);
    if (stick.x < -1.0f) {
        stick.x = -1.0f;
    } else if (stick.x > 1.0f) {
        stick.x = 1.0f;
    }

    nw4r::math::VEC3 axisZ;
    nw4r::math::VEC3 axisX;
    nw4r::math::VEC3 axisY;
    const nw4r::math::MTX34& rMtx = pOwner->mpC4->mMtx34;
    MTX34GetColumnInline(&rMtx, 0, &axisX);
    MTX34GetColumnInline(&rMtx, 1, &axisY);
    MTX34GetColumnInline(&rMtx, 2, &axisZ);

    f32 base = nw4r::math::VEC3Dot(&pObj->mUnk468, &axisZ);
    f32 reach;
    if (stick.z > 0.0f) {
        reach = stick.z *
                (2.5f + (nw4r::math::VEC3Dot(&pObj->mpUnk0->mpE0->mpBody->mPos,
                                             &axisZ) -
                         base));
    } else {
        reach = stick.z *
                (3.5f + (nw4r::math::VEC3Dot(&pObj->mpUnk0->mpE4->mpBody->mPos,
                                             &axisZ) -
                         base));
        if (reach < 0.0f) {
            reach = 0.0f;
        }
    }

    f32 roll = pObj->mpUnk0->mpCC->m4C;
    f32 yScale = stick.y > 0.0f ? pOwner->m410 : pOwner->m404;
    f32 sign = sSideSign[pObj->mUnk148];
    f32 xScale = sign * stick.x > 0.0f ? pOwner->m40C : pOwner->m400;

    f32 extra = 0.0f;
    nw4r::math::VEC3 scale(xScale, yScale, 0.0f);
    if (sSideSign[pObj->mUnk148] * roll >= 0.0f) {
        extra = pOwner->m3F4;
    }

    f32 scaleX = scale.x;
    f32 y = stick.y * scale.y;
    s32 state = pObj->mState2B0.mState;
    f32 x = scaleX * stick.x + roll * extra;

    nw4r::math::VEC3Scale(pOut, &axisX, x);
    pOut->x = axisY.x * y + pOut->x;
    pOut->y = axisY.y * y + pOut->y;
    pOut->z = axisY.z * y + pOut->z;
    pOut->x = axisZ.x * reach + pOut->x;
    pOut->y = axisZ.y * reach + pOut->y;
    pOut->z = axisZ.z * reach + pOut->z;

    if (state == 8 || state == 7 || state == 13) {
        Unk802CF94COwner* pSelf = pObj->mpUnk0;
        const RPBoxBallBody* pTarget =
            pSelf->mpFC->mpE8[pObj->mUnk678]->mpUnk140;
        nw4r::math::VEC3 diff;
        nw4r::math::VEC3 point;
        nw4r::math::VEC3 delta;
        nw4r::math::VEC3 axis(pSelf->mMtx11C.m[0][2], pSelf->mMtx11C.m[1][2],
                              pSelf->mMtx11C.m[2][2]);
        nw4r::math::VEC3Sub(&diff, &pTarget->mPos, &pObj->mpUnk140->mPos);

        f32 dist = nw4r::math::VEC3Dot(&axis, &diff);
        diff.x -= axis.x * dist;
        diff.y -= dist * axis.y;
        diff.z -= dist * axis.z;

        nw4r::math::VEC3Add(&point, &pObj->mpUnk140->mPos, &diff);
        nw4r::math::VEC3Sub(&point, &point, &pObj->mUnk468);

        nw4r::math::VEC3Sub(&delta, &point, pOut);
        f32 len = PSVECMag(delta);
        if (len > pOwner->m39C) {
            f32 rate = pOwner->m39C / len;
            pOut->x = delta.x * rate + pOut->x;
            pOut->y = delta.y * rate + pOut->y;
            pOut->z = delta.z * rate + pOut->z;
        } else {
            pOut->x = point.x;
            pOut->y = point.y;
            pOut->z = point.z;
        }
    }
}

/**
 * @brief Sets one local axis of a matrix from a base vector
 */
static void MTX34SetBaseInline(nw4r::math::MTX34* pMtx, int axis,
                               const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

/**
 * @brief Builds a rotation matrix from an axis vector and this object's angle
 */
extern "C" void fn_802D1A30(Unk802CF94C* pObj, nw4r::math::MTX34* pOut,
                           const nw4r::math::VEC3* pVec) {
    nw4r::math::VEC3 v0;
    v0.x = 0.0f;
    nw4r::math::SinCosFIdx(&v0.z, &v0.y,
                           40.743664f * (3.1415927f * pVec->x));

    nw4r::math::VEC3 v1;
    f32 scale = (f32)sSideSign[pObj->mUnk148];
    f32 zero = 0.0f;
    v1.z = zero;
    nw4r::math::SinCosFIdx(
        &v1.y, &v1.x, 40.743664f * (3.1415927f * (pVec->z * scale)));

    nw4r::math::VEC3Normalize(&v1, &v1);

    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_X, &v1);
    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Y, &v0);
    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Z, &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize(pOut, pOut, RPUtlDohMath::AxisOrder_YX);

    f32 angle = 3.1415927f * ((f32)sSideSign[pObj->mUnk148] * pVec->y);
    f32 zero2 = 0.0f;

    pOut->_23 = zero2;
    pOut->_13 = zero2;
    pOut->_03 = zero2;

    nw4r::math::MTX34 rot;
    PSMTXRotRad(rot.mtx, 'z', angle);
    PSMTXConcat(pOut->mtx, rot.mtx, pOut->mtx);
}

//! fabricated
static inline f32 GetStateTimer(const RPBoxStateRaw& rState) {
    return rState.mTimer;
}

/**
 * @brief Queries a state value by kind
 */
// TODO(fork): 99.9% regalloc: case 8 clears the hit flag before the result
extern "C" int fn_802D216C(Unk802CF94C* pObj, u32 kind) {
    int result;

    switch (kind) {
    case 1: {
        result = 0;
        if (pObj->mState4D4.mState == 2) {
            if (0.0f == GetStateTimer(pObj->mState4D4)) {
                result = 1;
            }
        }
        return result;
    }
    case 2:
        return pObj->mState2B0.mState == 1;
    case 3:
        return pObj->mState2B0.mState == 3;
    case 4: {
        result = 0;
        if (fn_802D98BC(pObj->mpUnk0, 0x1F) != 0 && pObj->mState4D4.mState == 1 &&
            pObj->mState2B0.mState == 0 && fn_802D98BC(pObj->mpUnk0, 1) == 0) {
            result = 1;
        }
        return result;
    }
    case 5: {
        result = 0;
        int ok = 1;
        ERPBoxState state = pObj->mState2B0.GetState();
        if (state != 3 && state != 0) {
            ok = 0;
        }
        if (ok) {
            if ((pObj->mUnk680 & 0x1000) != 0) {
                result = 1;
            }
        }
        return result;
    }
    case 6:
        return pObj->mState2B0.mState == 9;
    case 7:
        return 0;
    case 9: {
        result = 0;
        if (pObj->mState4D4.mState == 9 && 0.0f == GetStateTimer(pObj->mState4D4)) {
            result = 1;
        }
        return result;
    }
    case 10:
        return pObj->mState2B0.mState == 14;
    case 8: {
        int hit;
        hit = result = 0;
        if (pObj->mState2B0.mState == 12 && pObj->mState2B0.mNextState == -1) {
            hit = 1;
        }
        if (hit) {
            if ((pObj->mUnk680 & 0x01000000) == 0) {
                result = 1;
            }
        }
        return result;
    }
    }
    switch (kind) {
    case 0:
        return (pObj->mUnk44 >> 2) & 1;
    default:
        return 0;
    }
}

/**
 * @brief Updates a field from another object's state and notifies this unit's object
 */
// TODO(fork): 96.6% scheduling: retail loads the vtable slot before moving
// the object into r3
extern "C" void fn_802D235C(Unk802CF94C* pObj, Unk802CF94C* pOther) {
    int mode = 2;

    if (pOther->mUnk148 == 0) {
        mode = 1;
    }

    int otherState = pOther->vf14(2);
    if (otherState != 0) {
        if (pObj->mState2B0.mState == 0) {
            Unk802CF94C* pData = pObj->mpUnk0->mpE8[!pObj->mUnk148];

            if (pData->mState2B0.mState == 0 &&
                fn_802D98BC(pObj->mpUnk0, 0x22) != 0) {
                pObj->mState2B0.mNextState = ERPBoxState_8;
            } else {
                pObj->mState2B0.mNextState = ERPBoxState_7;
            }
        } else if (pObj->mState2B0.mState == 12) {
            if ((pObj->mUnk680 & 0x01000000) != 0) {
                pObj->mState2B0.mNextState = ERPBoxState_13;
            }
        }
    }

    pObj->vf12(mode);
}

/**
 * @brief Matrix with four columns, used by the basis helpers below
 */
struct Mat4 {
    f32 m[4][4];
};

/**
 * @brief Reads one column of a matrix into a vector
 */
static void MTX44GetBaseInline(Mat4* pMtx, int axis, nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        VEC3SetInline(pOut, pMtx->m[2][axis], pMtx->m[1][axis],
                      pMtx->m[0][axis]);
    }
}

/**
 * @brief Writes one column of a matrix from a vector
 */
static void MTX44SetBaseInline(Mat4* pMtx, int axis,
                               const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

/**
 * @brief Interpolates two vectors
 */
static void VEC3LerpInline(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB, f32 t) {
    if (0.0f == t) {
        VEC3SetInline(pOut, pA->z, pA->y, pA->x);
    } else if (1.0f == t) {
        VEC3SetInline(pOut, pB->z, pB->y, pB->x);
    } else {
        VEC3SetInline(pOut, pA->z + t * (pB->z - pA->z),
                      pA->y + t * (pB->y - pA->y),
                      pA->x + t * (pB->x - pA->x));
    }
}

/**
 * @brief Interpolates two matrix bases and rebuilds a matrix from them
 */
extern "C" void fn_802D2468(Mat4* pOut, Mat4* pA, Mat4* pB, f32 t1, f32 t2) {
    nw4r::math::VEC3 v1;
    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v3;
    nw4r::math::VEC3 v2;

    VEC3LerpInline((nw4r::math::VEC3*)pOut, (nw4r::math::VEC3*)pA,
                   (nw4r::math::VEC3*)pB, t1);

    MTX44GetBaseInline(pA, 4, &v0);
    MTX44GetBaseInline(pA, 5, &v1);
    MTX44GetBaseInline(pB, 4, &v2);
    MTX44GetBaseInline(pB, 5, &v3);

    VEC3LerpInline(&v0, &v0, &v2, t2);
    nw4r::math::VEC3Normalize(&v0, &v0);
    VEC3LerpInline(&v1, &v1, &v3, t2);
    nw4r::math::VEC3Normalize(&v1, &v1);

    MTX44SetBaseInline(pOut, 4, &v0);
    MTX44SetBaseInline(pOut, 5, &v1);

    RPUtlDohMath::MTX34Normalize(
        (nw4r::math::MTX34*)((u8*)pOut + 0xC),
        (nw4r::math::MTX34*)((u8*)pOut + 0xC), RPUtlDohMath::AxisOrder_ZY);

    pOut->m[1][2] = pOut->m[0][0];
    pOut->m[2][2] = pOut->m[0][1];
    pOut->m[3][2] = pOut->m[0][2];
}

/**
 * @brief Gets the world matrix of a work area
 */
//! fabricated
static inline nw4r::math::MTX34* ViewMtx(Unk802CF94CWork& rWork) {
    return reinterpret_cast<nw4r::math::MTX34*>(&rWork.mView.mMtx34);
}

//! fabricated
static inline bool HasFlag(const Unk802CF94C* p, u32 bit) {
    return p->mUnk680 & bit;
}
//! fabricated
static inline void VEC3LerpMember(nw4r::math::VEC3* pOut,
                                  const nw4r::math::VEC3* pA,
                                  const nw4r::math::VEC3* pB, f32 t) {
    if (0.0f == t) {
        pOut->x = pA->x;
        pOut->y = pA->y;
        pOut->z = pA->z;
    } else if (1.0f == t) {
        pOut->x = pB->x;
        pOut->y = pB->y;
        pOut->z = pB->z;
    } else {
        pOut->x = pA->x + t * (pB->x - pA->x);
        pOut->y = pA->y + t * (pB->y - pA->y);
        pOut->z = pA->z + t * (pB->z - pA->z);
    }
}

/**
 * @brief Updates the flags, the arm matrices and the elbow of this object
 */
// TODO(fork): 99.6% regalloc: float registers of the constants in the last block
extern "C" void fn_802D2718(Unk802CF94C* pObj) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 reach;
    nw4r::math::VEC3 mid;
    nw4r::math::VEC3 bend;
    nw4r::math::VEC3 lower;
    nw4r::math::VEC3 upper;
    nw4r::math::VEC3 side;
    nw4r::math::VEC3 back;
    nw4r::math::VEC3 fore;
    nw4r::math::VEC3 offset;
    VEC3TransformNormal(&offset, &pObj->mMtx108, &pObj->mpUnk140->mUnkB4);

    pObj->mMtx108._03 = offset.x + pObj->mpUnk140->mPos.x;
    pObj->mMtx108._13 = offset.y + pObj->mpUnk140->mPos.y;
    pObj->mMtx108._23 = offset.z + pObj->mpUnk140->mPos.z;
    pObj->mUnk680 &= ~0x780;

    fn_802FD504(&pObj->mPunch);

    if (pObj->mPunch.mFlags & 0x100) {
        pObj->mUnk680 |= 0x200;
    }

    if (HasFlag(pObj, 0x20)) {
        if ((s32)pObj->mPunch.mStrength == 3) {
            pObj->mUnk680 |= 0x400;
        }
        if ((s32)pObj->mPunch.mStrength == 4) {
            if (pObj->mPunch.mFlags & 0x80) {
                pObj->mUnk680 |= 0x100;
            } else {
                pObj->mUnk680 |= 0x80;
            }
        }
    }

    nw4r::math::VEC3Sub(
        &reach, reinterpret_cast<nw4r::math::VEC3*>(&pObj->mPose1E0.mPos),
        &pObj->mpUnk140->mPos);
    if (PSVECMag(reach) <= pOwner->m234) {
        pObj->mUnk680 |= 0x1000;
    } else {
        pObj->mUnk680 &= ~0x1000;
    }

    f32 open = BlendInline(pObj->mWork60.mView.mUnk64, 0.0f, pObj->mUnk4C);
    pObj->mWork5DC.mView.mUnk64 = pObj->mWork540.mView.mUnk64 = open;

    const nw4r::math::MTX34& rBend = pObj->mpUnk0->mpE4->mMtx104;
    bend.x = rBend._02;
    bend.y = rBend._12;
    bend.z = rBend._22;
    bend.x *= -1.0f;
    bend.y *= -1.0f;
    bend.z *= -1.0f;
    RPUtlDohMath::GetMidPoint(&mid, NULL, bend, pObj->mpUnk150->mPos[1],
                              pObj->mpUnk140->mPos, pOwner->m35C, pOwner->m360);

    nw4r::math::VEC3Sub(&upper, &mid, &pObj->mpUnk150->mPos[1]);
    nw4r::math::VEC3Normalize(&upper, &upper);

    nw4r::math::VEC3Sub(&lower, &pObj->mpUnk140->mPos, &mid);
    nw4r::math::VEC3Normalize(&lower, &lower);

    side.x = pObj->mMtx108._00;
    side.y = pObj->mMtx108._10;
    side.z = pObj->mMtx108._20;

    MTX34SetBaseInline(ViewMtx(pObj->mWork5DC), RPUtlDohMath::AxisType_X, &upper);
    MTX34SetBaseInline(ViewMtx(pObj->mWork5DC), RPUtlDohMath::AxisType_Y, &side);
    MTX34SetBaseInline(ViewMtx(pObj->mWork5DC), RPUtlDohMath::AxisType_Z, &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize(ViewMtx(pObj->mWork5DC), ViewMtx(pObj->mWork5DC), RPUtlDohMath::AxisOrder_XY);
    ViewMtx(pObj->mWork5DC)->_03 = pObj->mpUnk150->mPos[1].x;
    ViewMtx(pObj->mWork5DC)->_13 = pObj->mpUnk150->mPos[1].y;
    ViewMtx(pObj->mWork5DC)->_23 = pObj->mpUnk150->mPos[1].z;
    fn_802FC7F8(&pObj->mWork5DC.mView);

    MTX34SetBaseInline(ViewMtx(pObj->mWork540), RPUtlDohMath::AxisType_X, &lower);
    MTX34SetBaseInline(ViewMtx(pObj->mWork540), RPUtlDohMath::AxisType_Y, &side);
    MTX34SetBaseInline(ViewMtx(pObj->mWork540), RPUtlDohMath::AxisType_Z, &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize(ViewMtx(pObj->mWork540), ViewMtx(pObj->mWork540), RPUtlDohMath::AxisOrder_XY);
    ViewMtx(pObj->mWork540)->_03 = mid.x;
    ViewMtx(pObj->mWork540)->_13 = mid.y;
    ViewMtx(pObj->mWork540)->_23 = mid.z;
    fn_802FC7F8(&pObj->mWork540.mView);

    back.x = pObj->mMtx108._02;
    back.y = pObj->mMtx108._12;
    back.z = pObj->mMtx108._22;
    nw4r::math::VEC3Sub(&fore, &mid, &pObj->mpUnk140->mPos);

    f32 len = PSVECMag(fore);
    if (len > 0.0f) {
        nw4r::math::VEC3Scale(&fore, &fore, 1.0f / len);
        back.x *= -1.0f;
        back.y *= -1.0f;
        back.z *= -1.0f;
        VEC3LerpMember(&pObj->mUnk498, &back, &fore, pOwner->m338);
        nw4r::math::VEC3Normalize(&pObj->mUnk498, &pObj->mUnk498);
        f32 scale = pOwner->m334;
        pObj->mUnk48C.x =
            pObj->mUnk498.x * scale + pObj->mpUnk140->mPos.x;
        pObj->mUnk48C.y =
            pObj->mUnk498.y * scale + pObj->mpUnk140->mPos.y;
        pObj->mUnk48C.z =
            pObj->mUnk498.z * scale + pObj->mpUnk140->mPos.z;
    }
}

/**
 * @brief Forwards a position and accumulates it into this object's vector
 */
extern "C" void fn_802D2BF4(Unk802CF94C* pObj) {
    Unk802D3758Sub* pSub = pObj->mpUnk154;
    nw4r::math::VEC3 vec;

    if (pSub->m20 == 1) {
        vec.x = pSub->m24 + pSub->m30;
        vec.y = pSub->m28 + pSub->m34;
        vec.z = pSub->m2C + pSub->m38;
        f32 b = lbl_804C4E00[1];
        fn_801BA284(pObj->mpUnk140, &vec, lbl_804C4E00[0], b, 1.0f);

        if (pObj->mState2B0.mState == 2 && static_cast<s32>(pObj->mPunch.mMode) != 0 && static_cast<s32>(pObj->mPunch.mMode) != 6) {
            nw4r::math::VEC3Add(&pObj->mPose21C.mPos, &vec, &pObj->mPose21C.mPos);
        }
    }
}

/**
 * @brief Builds a scaled vector, transforms it and blends the sub-object size
 */
extern "C" void fn_802D3640(Unk802CF94C* pObj) {
    nw4r::math::VEC3 vec(2.0f * (f32)sSideSign[pObj->mUnk148],
                         lbl_8038FBC8[1], 0.0f);

    PSMTXMultVec(pObj->mpUnk0->mpE4->mMtx, (Vec*)&vec, (Vec*)&vec);

    pObj->mpUnk150->mOffset[1] = vec;

    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    f32 value;
    if (pObj->mStateB.mState == 1) {
        value = pOwner->m218;
    } else {
        value = pObj->mpUnk150->mLength;
    }

    f32 rate = pOwner->m238 * (lbl_804BDC2C * lbl_804BDC30);
    f32 length = pObj->mpUnk150->mLength;
    pObj->mpUnk150->mRestLength = BlendInline(length, value, rate);

    fn_802FCE9C(pObj->mpUnk150, pOwner, pOwner->m254, pOwner->m258,
                pOwner->m254, pOwner->m258, 1.0f, pOwner->m25C);
}

/**
 * @brief Runs the sub-object animation state machine
 */
extern "C" void fn_802D2CB8(Unk802CF94C* pObj) {
    f32 value = pObj->mState2B0.mTimer;

    if (value == 0.0f) {
        switch (static_cast<s32>(pObj->mPunch.mMode)) {
        case 0: {
            f32 v = pObj->mPunch.mUnk28 * pObj->mPunch.mUnkD0;
            fn_80305BE8(pObj->mpUnk0->mpD4, 2, v);
            break;
        }
        case 1:
            if (fn_80305BCC(pObj->mpUnk0->mpD4) != 0) {
                pObj->mUnk680 |= 0x2000;
                fn_802FD4C8(&pObj->mPunch);
            }
            fn_80305BE8(pObj->mpUnk0->mpD4, 5, pObj->mPunch.mUnk28 * pObj->mPunch.mUnkD0);
            break;
        case 6: {
            f32 v = pObj->mPunch.mUnk28 * pObj->mPunch.mUnkD0;
            fn_80305BE8(pObj->mpUnk0->mpD4, 3, v);
            pObj->mUnk680 |= 0x10000;
            break;
        }
        case 3:
        case 4: {
            f32 v = pObj->mPunch.mUnk28 * pObj->mPunch.mUnkD0;
            fn_80305BE8(pObj->mpUnk0->mpD4, 4, v);
            break;
        }
        case 2:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        }

        if (static_cast<s32>(pObj->mPunch.mMode) == 4 || static_cast<s32>(pObj->mPunch.mMode) == 3 || static_cast<s32>(pObj->mPunch.mMode) == 9 ||
            static_cast<s32>(pObj->mPunch.mMode) == 7) {
            fn_80306A8C(pObj->mpUnk0->mpDC, pObj->mUnk148 != 0);
        } else {
            fn_80306BD4(pObj->mpUnk0->mpDC);
        }
    }

    u16 limit = (u16)fn_802FD2F4(&pObj->mPunch);
    if (value >= (f32)limit && static_cast<s32>(pObj->mPunch.mMode) != 6) {
        pObj->mUnk680 |= 0xC000;
    }

    fn_802FD5A8(&pObj->mPunch, &pObj->mUnk158, &pObj->mUnk15C,
                &pObj->mUnk160, -1.0f);
}

/**
 * @brief Runs the main state machine of this object
 */
// TODO(fork): 97.41% registers: the peer array read comes out as a register add
// plus a displaced load where retail adds 0xE8 to the base and indexes with
// lwzx; in the tail retail reloads the owner through pObj and keeps the float
// registers in another order (doing the reload here scores lower)
extern "C" void fn_802D2E84(Unk802CF94C* pObj) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;

    fn_802FE090(&pObj->mPunch);

    s32 subState = pObj->mPunch.mState.mState;
    if (subState == 2 && pObj->mState2B0.mState == 0) {
        pObj->mState2B0.mNextState = ERPBoxState_1;
    } else if (subState == 3 && pObj->mState2B0.mState == 1) {
        pObj->mState2B0.mNextState = ERPBoxState_2;
    }

    if (pObj->mState2B0.mState == 2 || pObj->mState2B0.mState == 3) {
        Unk802CF94C* pPeer = pObj->mpUnk0->mpE8[!pObj->mUnk148];
        if (pPeer->mState2B0.mState == 1 && pPeer->mState2B0.GetTimer() == 0.0f) {
            fn_802FD4E4(&pObj->mPunch);
        }
    }

    f32 step = lbl_804BDC30;

    pObj->mState2B0.Calc(step);
    f32 t = pObj->mState2B0.mTimer;

    switch (pObj->mState2B0.mState) {
    case 0:
        if (t == 0.0f) {
            pObj->mUnk160 = 0.0f;
            pObj->mUnk15C = 0.0f;
            pObj->mUnk158 = 0.0f;
            pObj->mState4D4.mNextState = ERPBoxState_1;
            pObj->mUnk680 &= ~0x400000;
        }
        break;
    case 1: {
        fn_802FD5A8(&pObj->mPunch, &pObj->mUnk158, &pObj->mUnk15C,
                    &pObj->mUnk160, -1.0f);
        if (pObj->mUnk158 >= pObj->mPunch.mUnk100) {
            pObj->mUnk158 = pObj->mPunch.mUnk100;
            pObj->mPunch.mMode = 0;
            pObj->mPunch.mState.mNextState = ERPBoxState_3;
            pObj->mUnk680 |= 2;
        } else {
            Unk802CF94C* pPeer = pObj->mpUnk0->mpE8[!pObj->mUnk148];
            if (pPeer->vf14(1) != 0 ||
                ((GetMatchState()->mUnk4A & 2) == 0 &&
                 pObj->mpUnk0->m74 == 2) ||
                pObj->mpUnk0->m70 == 2) {
                pObj->mPunch.mMode = 0;
                pObj->mPunch.mState.mNextState = ERPBoxState_3;
                pObj->mUnk680 |= 0x400000;
            }
        }
        break;
    }
    case 2:
        if (t == 0.0f) {
            pObj->mUnk680 &= ~0x4000;
        }
        fn_802D2CB8(pObj);
        if (pObj->mPunch.mState.mState == 4) {
            pObj->mState2B0.mNextState = ERPBoxState_3;
        }
        break;
    case 3:
        if (static_cast<s32>(pObj->mPunch.mMode) != 6) {
            pObj->mUnk680 |= 0xC000;
        }
        if (pObj->mState2B0.mUnk18 == 0) {
            fn_802FD5A8(&pObj->mPunch, &pObj->mUnk158, &pObj->mUnk15C,
                        &pObj->mUnk160, -1.0f);
            if (pObj->mUnk158 <= 0.0f) {
                pObj->mState2B0.mUnk18 = 1;
            }
        }
        if (pObj->mState2B0.mUnk18 == 1) {
            Unk802CF94C* pPeer = pObj->mpUnk0->mpE8[!pObj->mUnk148];
            if (pObj->mUnk14C < pPeer->mUnk14C ||
                (pObj->mUnk14C > pPeer->mUnk14C &&
                 pPeer->mState4D4.mState == 1)) {
                pObj->mState2B0.mNextState = ERPBoxState_0;
                pObj->mUnk158 = 0.0f;
                fn_802FD5A4(&pObj->mPunch);
            }
        }
        break;
    case 4: {
        Unk802CF94COwner* pCur = pObj->mpUnk0;
        f32 k = lbl_804BDC2C * lbl_804BDC30;
        if (pObj->mState2B0.mState == 4) {
            pObj->mUnk158 += pCur->m310 * k;
        } else if (pObj->mState2B0.mState == 6) {
            pObj->mUnk158 -= pCur->m314 * k;
        }
        if (pObj->mUnk158 < 0.0f) {
            pObj->mUnk158 = 0.0f;
        } else if (pObj->mUnk158 > 1.0f) {
            pObj->mUnk158 = 1.0f;
        }
        f32 v = pObj->mUnk158;
        pObj->mUnk15C = v;
        pObj->mUnk160 = v * v;
        if (v >= 1.0f) {
            pObj->mUnk158 = 1.0f;
            pObj->mState2B0.mNextState = ERPBoxState_5;
        }
        break;
    }
    case 6: {
        Unk802CF94COwner* pCur = pObj->mpUnk0;
        f32 k = lbl_804BDC2C * lbl_804BDC30;
        if (pObj->mState2B0.mState == 4) {
            pObj->mUnk158 += pCur->m310 * k;
        } else if (pObj->mState2B0.mState == 6) {
            pObj->mUnk158 -= pCur->m314 * k;
        }
        if (pObj->mUnk158 < 0.0f) {
            pObj->mUnk158 = 0.0f;
        } else if (pObj->mUnk158 > 1.0f) {
            pObj->mUnk158 = 1.0f;
        }
        f32 v = pObj->mUnk158;
        pObj->mUnk15C = v;
        pObj->mUnk160 = v * v;
        if (v <= 0.0f) {
            pObj->mUnk158 = 0.0f;
            pObj->mState2B0.mNextState = ERPBoxState_0;
        }
        break;
    }
    case 7:
    case 8:
        if (t == 0.0f) {
            fn_80306BD4(pObj->mpUnk0->mpDC);
            pObj->mUnk680 |= 0x800000;
        } else if (t >= (f32)pOwner->m374) {
            pObj->mState2B0.mNextState = ERPBoxState_0;
        }
        break;
    case 9:
        if (pObj->mUnk5C >= 2) {
            pObj->mUnk5C = 2;
        }
        pObj->mStateB.mNextState = ERPBoxState_1;
        pObj->mUnk48 = 1.0f;
        break;
    case 10:
        if (pObj->mUnk5C == 2) {
            pObj->mStateB.mNextState = ERPBoxState_0;
            pObj->mUnk5C = 8;
            pObj->mUnk48 = 0.01f;
        }
        pObj->mState2B0.mNextState = ERPBoxState_0;
        break;
    case 13:
        if (t == 0.0f) {
            pObj->mState4D4.mNextState = ERPBoxState_9;
        } else if (t >= (f32)pOwner->m3AC) {
            pObj->mState2B0.mNextState = ERPBoxState_14;
        }
        break;
    case 5:
    case 11:
    case 12:
    case 14:
        break;
    }

    nw4r::math::VEC3 saved = pObj->mPose258.mPos;
    fn_802D2468((Mat4*)&pObj->mPose258.mPos, (Mat4*)((u8*)pObj + 0x1E0),
                (Mat4*)&pObj->mPose21C.mPos, pObj->mUnk15C, pObj->mUnk160);
    nw4r::math::VEC3Add(&pObj->mPose258.mPos, &pObj->mPunch.mUnkC0, &pObj->mPose258.mPos);
    pObj->mPose258.mMtx._03 = pObj->mPose258.mPos.x;
    pObj->mPose258.mMtx._13 = pObj->mPose258.mPos.y;
    pObj->mPose258.mMtx._23 = pObj->mPose258.mPos.z;

    if (pObj->mState2B0.mState == 1 || pObj->mState2B0.mState == 3) {
        nw4r::math::VEC3 delta;
        nw4r::math::VEC3Sub(&delta, &pObj->mPose258.mPos, &saved);
        f32 len = PSVECMag((Vec*)&delta);
        if (len > 0.0f) {
            f32 scale = pObj->mState2B0.mState != 3 ? 1.0f : -1.0f;
            nw4r::math::VEC3Scale(&delta, &delta, scale / len);
            pObj->mPunch.mAxis.x = delta.x;
            pObj->mPunch.mAxis.y = delta.y;
            pObj->mPunch.mAxis.z = delta.z;
        }
    }

    fn_802D8CE4(reinterpret_cast<RPBoxBodyPart*>(pObj));

    f32 scale = lbl_804BDC30;
    f32 c = BlendInline(lbl_804C4DF8[0], lbl_804C4DF0[1], scale);
    f32 d = BlendInline(lbl_804C4DF8[0], lbl_804C4DF0[0], scale);
    fn_802D8C94(reinterpret_cast<RPBoxBodyPart*>(pObj), pObj->mPose258.mMtx.m,
                c, d);
    fn_802D0C84(pObj, 0);

    nw4r::math::VEC3 v1;
    nw4r::math::VEC3 v0;
    MTX34GetColumnInline(&pObj->mMtx108, 0, &v0);
    MTX34GetColumnInline(&pObj->mMtx108, 2, &v1);

    f32 idx = (f32)sSideSign[pObj->mUnk148];
    f32 s7 = pOwner->m220 * idx;
    f32 s8 = pOwner->m228 * idx;
    RPBoxBallBody* p140 = pObj->mpUnk140;
    nw4r::math::VEC3 pos;
    pos.x = v0.x * s7 + p140->mPos.x;
    pos.y = v0.y * s7 + p140->mPos.y;
    pos.z = v0.z * s7 + p140->mPos.z;
    pos.x += v1.x * s8;
    pos.y += v1.y * s8;
    pos.z += v1.z * s8;
    Unk802D3758Sub* pSub = pObj->mpUnk154;
    pSub->m8 = pos.x;
    pSub->mC = pos.y;
    pSub->m10 = pos.z;
}

/**
 * @brief Blends the object's two position values by its state and weight
 *
 * @param pObj Object
 * @return Blended value
 */
extern "C" f32 fn_802D0DE8(Unk802CF94C* pObj) {
    if (pObj->mState2B0.mState == 3) {
        f32 a = pObj->mPunch.mUnkF4;
        return 2.0f + (1.0f - BlendInline(0.0f, a, pObj->mUnk158));
    }

    f32 c = pObj->mPunch.mUnk108;

    if (c > 0.0f) {
        f32 a = pObj->mPunch.mUnkF4;
        f32 d = pObj->mPunch.mUnk100;
        return a + BlendInline(d - a, 1.0f, c);
    }

    return pObj->mUnk158;
}

extern "C" u16 lbl_804BF978;
extern "C" void fn_802FD318(RPBoxBallPunch* pPunch,
                            RPBoxBallPunchTarget* pTarget, int type,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::VEC3* pOtherPos, f32 value);

/**
 * @brief Gets an owner's listener interface
 */
static inline Unk802CF94CListener*
GetListenerInline(Unk802CF94COwner* pOwner) {
    return reinterpret_cast<Unk802CF94CListenerOwner*>(pOwner);
}

/**
 * @brief Reacts to a glove's shape touching another shape
 */
// TODO(fork): 99.48% the flag block only: retail loads the shape's own data
// before the other's and swaps the registers of two flags
extern "C" void fn_802D0404(Unk802CF94CHit* pHit, RPBoxBallHitBase* pOther,
                           const RPBoxBallContact* pContact, f32 scale) {
    nw4r::math::VEC3 point;

    Unk802CF94C* pPuncher = pHit->mpBoxer;
    const RPBoxBallHitData* pData = pOther->mpData;
    bool isEnemy = true;
    bool isOpponent = false;
    nw4r::math::VEC3Add(&point, &pHit->mPos, pContact->mpOffset);
    if (pData->mKind == 0 && pData->mId != pHit->mpData->mId) {
        isOpponent = true;
    }
    if (!isOpponent && pData->mKind == 0) {
        isEnemy = false;
    }

    bool isActive = false;
    int isPunching = false;
    int canHit = false;
    if (pPuncher->vf14(2) && pHit->mpBoxer->mPunch.mMode == 0) {
        isPunching = true;
    }
    if (isPunching && isEnemy) {
        canHit = true;
    }
    if (canHit && pHit->mpBoxer->mPunch.mKind != 5) {
        isActive = true;
    }

    f32 power = 0.0f;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3Scale(&dir, &pContact->mForce, scale);
    f32 length = PSVECMag(dir);
    if (length > 0.0f) {
        nw4r::math::VEC3Scale(&dir, &dir, 1.0f / length);
    }

    if (isActive && pData->mUnk6 != 7) {
        const nw4r::math::MTX34& rMtx = pHit->mpBoxer->mpUnk0->mMtx11C;
        nw4r::math::VEC3 flat;
        nw4r::math::VEC3 axis;
        axis.x = rMtx.m[0][1];
        axis.y = rMtx.m[1][1];
        axis.z = rMtx.m[2][1];
        LimitOnAxisInline(&flat, &dir, &axis, 0.0f);

        f32 flatLength = PSVECMag(flat);
        if (flatLength > 0.0f) {
            f32 dot = nw4r::math::VEC3Dot(&pHit->mpBoxer->mPunch.mAxis,
                                          &flat) /
                      flatLength;
            power = 1.0f - RangeRatioInline(dot, -1.0f, -0.1f);
        }
        if (power <= 0.0f) {
            isActive = false;
        }
    }

    RPBoxBallPunchTarget* pTarget = NULL;
    int type = 0;

    switch (pData->mKind) {
    case 0: {
        Unk802CF94C* pGlove = NULL;
        bool isGlove = false;

        switch (pData->mUnk6) {
        case 0: {
            if (isActive) {
                Unk802CF94C* pOpponent =
                    static_cast<Unk802CF94C*>(pData->mpOwner);

                switch (pOpponent->mState4D4.mState) {
                case 1: {
                    if (pOpponent->mpUnk0->mpE8[!pOpponent->mUnk148]
                            ->mState4D4.mState == 1) {
                        type = 1;
                        pOpponent->mUnk678 = pHit->mpBoxer->mUnk148;
                        nw4r::math::VEC3 axis;
                        axis.x = pOpponent->mMtx108.m[0][0];
                        axis.y = pOpponent->mMtx108.m[1][0];
                        axis.z = pOpponent->mMtx108.m[2][0];
                        pOpponent->mUnk67C =
                            nw4r::math::VEC3Dot(&axis, &dir);
                    }
                    break;
                }
                case 2: {
                    if ((GetMatchState()->mUnk4A & 4) &&
                        pOpponent->mState2B0.mState == 1) {
                        type = 2;
                    }
                    break;
                }
                case 4: {
                    type = 5;
                    break;
                }
                case 8:
                case 9: {
                    if (pHit->mpBoxer->mPunch.mMode == 0) {
                        if (pOpponent->vf14(8)) {
                            type = 7;
                            pOpponent->mUnk680 |= 0x1000000;
                        } else {
                            type = 8;
                            pOpponent->mUnk680 |= 0x2000000;
                        }
                    }
                    break;
                }
                }

                if (type != 0) {
                    pGlove = pOpponent;
                    isGlove = true;
                }
            }
            break;
        }
        case 2: {
            if (isActive) {
                pGlove = static_cast<Unk802CF94C*>(pData->mpOwner);
                if (pData->mUnk8 == 2) {
                    isGlove = true;
                } else {
                    type = 3;
                }
            }
            break;
        }
        case 3: {
            if (isActive) {
                pGlove = static_cast<Unk802CF94C*>(pData->mpOwner);
                type = 4;
            }
            break;
        }
        case 4: {
            if (isActive) {
                pGlove = static_cast<Unk802CF94C*>(pData->mpOwner);
                isGlove = true;
            }
            break;
        }
        case 7: {
            if (isActive) {
                pTarget = GetListenerInline(pHit->mpBoxer->mpUnk0->mpFC);
                type = 6;
                isGlove = true;
            }
            break;
        }
        }

        if (pGlove != NULL) {
            Unk802CF94COwner* pOwner = pGlove->mpUnk0;
            if (isGlove) {
                if (pOwner->mp3E4 == NULL) {
                    pOwner->mp3E4 = pGlove;
                    pHit->mUnk64 = power;
                    if (!(pHit->mpBoxer->mPunch.mFlags & 0x80)) {
                        Unk802CF94C* pArm = pOwner->mpE8[pOwner->m3D4];
                        f32 damage =
                            pArm->mPunch.mUnk28 * pArm->mPunch.mUnkD0;
                        if (fn_802D98BC(pOwner, 0x26)) {
                            Unk802CF94C* pSelf = pHit->mpBoxer;
                            pSelf->mPunch.mFlags |= 8;
                            pSelf->mPunch.mUnkE0 = damage;
                        }
                    }
                    if (type == 7 || type == 8) {
                        pTarget = GetListenerInline(pOwner);
                    }
                }
            } else if (pOwner->mp3E4 != NULL && pOwner->mp3E4 == pGlove) {
                pTarget = GetListenerInline(pOwner);
                pGlove->mUnk44 |= 4;
            }
        }

        if (type == 0 && pData->mUnk6 <= 3) {
            Unk802CF94C* pBoxer = pHit->mpBoxer;
            nw4r::math::VEC3 force;
            nw4r::math::VEC3Scale(&force, &pContact->mForce,
                                  scale > 0.0f ? 1.0f : -1.0f);
            fn_801B9EC0(pBoxer->mpUnk140, force, point,
                        lbl_8038FBD4[0], lbl_8038FBD4[1], lbl_8038FBD4[2],
                        lbl_8038FBD4[3], lbl_8038FBD4[4]);
        }
        break;
    }
    case 1: {
        pPuncher = pHit->mpBoxer;
        nw4r::math::VEC3 force;
        nw4r::math::VEC3Scale(&force, &pContact->mForce,
                              scale > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pPuncher->mpUnk140, force, point, lbl_8038FBE8[0],
                    lbl_8038FBE8[1], lbl_8038FBE8[2], lbl_8038FBE8[3],
                    lbl_8038FBE8[4]);

        if (pPuncher->mpUnk0->m74 == 4) {
            if (pPuncher->vf15() == 1 && pPuncher->mpUnk0->mpC4->m170 == 2) {
                pPuncher->mUnk44 |= 0x40;
            }
            if (!(pPuncher->mUnk44 & 0x10)) {
                if (pPuncher->vf15() == 1 || pPuncher->vf15() == 0) {
                    Unk802CF94COwner* pOwner = pPuncher->mpUnk0;
                    if (!(pOwner->mpE0->m44 & 0x10) &&
                        !(pOwner->mpE4->m44 & 0x10)) {
                        pPuncher->mUnk44 |= 0x20;
                        pPuncher->mpUnk0->mpE0->m44 |= 0x10;
                        pPuncher->mpUnk0->mpE4->m44 |= 0x10;
                    }
                }
                pPuncher->mUnk44 |= 0x10;
            }
        }
        break;
    }
    case 2: {
        if (isActive) {
            Unk802CF94CBallTarget* pBall =
                static_cast<Unk802CF94CBallTarget*>(pData->mpOwner);
            lbl_804BF978 = pData->mUnk8;
            pHit->mUnk64 = power;
            if (pBall->IsLive()) {
                pTarget = pBall;
                type = 9;
            }
        }
        break;
    }
    }

    if (pTarget != NULL && type != 0) {
        fn_802FD318(&pHit->mpBoxer->mPunch, pTarget, type, &pHit->mPos,
                    &pOther->mPos, pHit->mUnk64);
        pHit->mpBoxer->mUnk680 |= 0x20;
        if (type != 6) {
            pHit->mpBoxer->mUnk680 |= 0x40;
            if (type == 2) {
                pHit->mpBoxer->mUnk680 |= 0x800;
            }
        }
    }
}

// Object that fn_802D0C0C is run on
struct Unk802D0C0CObj {
    u8 unk00[0x40];  // at 0x0
    void* mpUnk40;   // at 0x40
    u8 unk44[0x60 - 0x44]; // at 0x44
    void* mpUnk60;   // at 0x60
    f32 mUnk64;      // at 0x64
};

// Animation record created by fn_802D0C0C
struct Unk802D0C0C {
    u32 m0;       // at 0x0
    u16 m4;       // at 0x4
    u8 m6;        // at 0x6
    u8 pad7;      // at 0x7
    u16 m8;       // at 0x8
    u8 padA[0x2]; // at 0xA
    u32 mC;       // at 0xC
};

// Object at the mpUnk60 pointer, seen through its first word and field at 0x148
struct Unk802D0C0CHead {
    u8 unk00[0x18]; // at 0x0
    u8 mUnk18;      // at 0x18
};

struct Unk802D0C0CSrc {
    Unk802D0C0CHead* mpHead; // at 0x0
    u8 unk04[0x148 - 0x4];   // at 0x4
    u32 mUnk148;             // at 0x148
};

/**
 * @brief Creates the animation record of the object from its source at 0x60
 *
 * @param pObj Object
 */
extern "C" void fn_802D0C0C(Unk802D0C0CObj* pObj) {
    Unk802D0C0C* p = (Unk802D0C0C*)::operator new(0x10);
    f32 f = 0.0f;

    p->m0 = 0;
    Unk802D0C0CSrc* pSrc = (Unk802D0C0CSrc*)pObj->mpUnk60;
    p->m4 = pSrc->mpHead->mUnk18;
    p->m6 = 0;
    p->m8 = ((Unk802D0C0CSrc*)pObj->mpUnk60)->mUnk148;
    p->mC = (u32)pObj->mpUnk60;
    pObj->mpUnk40 = p;
    pObj->mUnk64 = f;
}

/**
 * @brief Resets every member of this object
 */
extern "C" void fn_802D485C(Unk802CF94C* pObj) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;

    fn_802FCA2C(&pObj->mWork60);
    PSMTXIdentity(pObj->mMtx108);

    pObj->mUnk4C = 0.0f;
    pObj->mStateA.Reset(ERPBoxState_0);
    pObj->mStateB.Reset(ERPBoxState_0);
    pObj->mUnk138 = 0;
    pObj->mUnk44 = 0;
    pObj->mUnk58 = 0.0f;
    pObj->mUnk50 = 0.0f;
    pObj->mUnk48 = 0.0f;
    pObj->mUnk54 = 1.0f;
    pObj->mUnkFC = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk5C = 8;

    pObj->mpUnk140->unk0C();
    pObj->mpUnk140->SetMass(pOwner->m244);
    fn_801BA6B0(pObj->mpUnk140, pOwner->m248, pOwner->m24C, pOwner->m250, 1.0f);

    pObj->mUnk42C = pObj->mUnk438 = pObj->mUnk450 = pObj->mUnk45C =
        RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk468 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk4B0 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk4BC = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk4C8 = RPUtlDohMath::VEC3_ZERO;

    PSMTXIdentity(pObj->mMtx108);

    pObj->mState4D4.Reset(ERPBoxState_1);
    pObj->mState4F4.Reset(ERPBoxState_0);
    pObj->mState514.Reset(ERPBoxState_0);
    pObj->mUnk534 = 0.0f;
    pObj->mUnk420 = 0.0f;
    pObj->mUnk414 = RPUtlDohMath::VEC3_ZERO;

    fn_802FE1F8(&pObj->mPunch);

    pObj->mUnk474 = RPUtlDohMath::AXIS_ZP;
    pObj->mUnk480 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk4A4 = RPUtlDohMath::VEC3_ZERO;

    RPBoxBallUnk64* pRope = pObj->mpUnk150;
    pRope->mOffset[0] = nw4r::math::VEC3(0.0f, 0.0f, -1.0f - pOwner->m334);
    fn_802FD1A4(pObj->mpUnk150);

    pObj->mUnk498 = RPUtlDohMath::AXIS_XP;
    pObj->mUnk48C = RPUtlDohMath::VEC3_ZERO;

    pObj->mpUnk538->vf02();
    if (pObj->mpUnk53C != NULL) {
        pObj->mpUnk53C->vf02();
    }

    pObj->mUnk680 = 0;
    pObj->mUnk428 = 1.0f;
    pObj->mUnk424 = 1.0f;
    fn_802FCA2C(&pObj->mWork540);
    fn_802FCA2C(&pObj->mWork5DC);
    pObj->mUnk678 = 0;
    pObj->mUnk67C = 0.0f;
    pObj->mpUnk684->vf01();
    pObj->mpUnk688->vf01();

    pObj->mUnk14C = -1;
    pObj->mUnk2AC = 1.5f;
    pObj->mUnk2A0 = pObj->mPose168.mPos = pObj->mPose1A4.mPos =
        pObj->mPose1E0.mPos = pObj->mPose21C.mPos = pObj->mPose258.mPos =
            RPUtlDohMath::VEC3_ZERO;

    PSMTXIdentity(pObj->mPose168.mMtx);
    PSMTXIdentity(pObj->mPose1A4.mMtx);
    PSMTXIdentity(pObj->mPose1E0.mMtx);
    PSMTXIdentity(pObj->mPose21C.mMtx);
    PSMTXIdentity(pObj->mPose258.mMtx);

    pObj->mUnk164 = 0.0f;
    pObj->mUnk158 = 0.0f;
    pObj->mUnk160 = 0.0f;
    pObj->mUnk15C = 0.0f;
    pObj->mState2B0.Reset(ERPBoxState_0);
}

/**
 * @brief Advances the phase state and rebuilds the pose of this object
 */
// TODO(fork): 97.4% registers: the state step loads the state twice in retail
extern "C" void fn_802D3824(Unk802CF94C* pObj) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    f32 blend = 0.0f;

    pObj->mUnk13C = 0;
    pObj->mUnk44 &= ~0xC;
    pObj->mUnk44 &= ~0x20;
    pObj->mState4D4.Calc(lbl_804BDC30);
    f32 timer = pObj->mState4D4.mTimer;

    switch (pObj->mState4D4.mState) {
    case 0:
        break;
    case 1:
        if (timer == 0.0f) {
            pObj->mpUnk0->mpE4->m418 = 0;
        }
        pObj->mUnk680 |= 0x4010;
        pObj->mUnk680 &= ~0x18000;
        if (pObj->mpUnk0->mpD4->m0 == 1) {
            pObj->mState4D4.mNextState = ERPBoxState_3;
        }
        break;
    case 2:
        if (timer == 0.0f) {
            pObj->mpUnk0->mpE4->m418 = 1;
            pObj->mUnk164 = 0.0f;
            pObj->mUnk14C = pObj->mpUnk0->m3C8;
            // the direct read keeps retail's registers, the inline does not
            const RPBoxScene* pScene = static_cast<RPBoxScene*>(lbl_804BF958);
            if (static_cast<RPBoxBallHitSource*>(pScene->mpB4)->mUnk29 &
                (1 << pObj->mpUnk0->m18)) {
                if (fn_802D98BC(pObj->mpUnk0->mpFC, 0x27) != 0) {
                    Unk802CF94C* pPeer =
                        pObj->mpUnk0->mpFC->mpE8[pObj->mpUnk0->mpFC->m3D4];
                    pObj->mPunch.mUnkE0 =
                        pPeer->mPunch.mUnk28 * pPeer->mPunch.mUnkD0;
                    pObj->mPunch.mFlags |= 0x88;
                }
            }
        }
        if (pObj->mState2B0.mState == 1) {
            if (pObj->mPunch.mFlags & 0x80) {
                pObj->mPose21C.mPos = pObj->mUnk4BC;
            }
            fn_802FDA94(&pObj->mPunch, &pObj->mPose21C.mMtx);
        }
        break;
    case 3:
        if (timer == 0.0f) {
            pObj->mState2B0.mNextState = ERPBoxState_9;
        }
        if (pObj->mpUnk0->mpD4->m0 == 0) {
            pObj->mState2B0.mNextState = ERPBoxState_10;
        }
        break;
    case 5:
        if (pObj->vf14(7) == 0) {
            pObj->mState4D4.mNextState = ERPBoxState_1;
        } else {
            Unk802CF94C* pPeer = pObj->mpUnk0->mpE8[!pObj->mUnk148];
            if (pPeer->mState4D4.mState == 5) {
                pObj->mState4D4.mNextState = ERPBoxState_4;
            }
        }
        if (pObj->mpUnk0->mpD4->m0 == 1) {
            pObj->mState4D4.mNextState = ERPBoxState_3;
        }
        break;
    case 4:
        if (timer == 0.0f) {
            pObj->mUnk158 = 0.0f;
            pObj->mState2B0.mNextState = ERPBoxState_4;
        }
        blend = pObj->mUnk158;
        break;
    case 6:
        if (timer == 0.0f) {
            pObj->mState2B0.mNextState = ERPBoxState_9;
        }
        break;
    case 7:
        if (timer == 0.0f) {
            pObj->mUnk158 = 1.0f;
            pObj->mState2B0.mNextState = ERPBoxState_9;
            pObj->mPose21C = pObj->mPose258;
        }
        break;
    case 8:
        if (timer == 0.0f) {
            pObj->mState2B0.mNextState = ERPBoxState_12;
        }
        break;
    case 9:
        break;
    }

    pObj->mPose1E0 = pObj->mPose168;
    pObj->mpUnk684->vf02(&pObj->mPose1E0);
    pObj->mpUnk688->vf02(
        reinterpret_cast<Unk802CF94CPose*>(&pObj->mUnk42C));
    fn_802FFFD0(pObj->mpUnk538, pObj);
    PSMTXConcat(pObj->mPose1E0.mMtx.mtx, pObj->mpUnk538->mMtx,
                pObj->mPose1E0.mMtx.mtx);
    if (pObj->mpUnk53C != NULL) {
        fn_802FFE04(pObj->mpUnk53C, pObj);
        PSMTXConcat(pObj->mPose1E0.mMtx.mtx, pObj->mpUnk53C->mMtx,
                    pObj->mPose1E0.mMtx.mtx);
    }
    pObj->mUnk680 &= ~0x8;
    pObj->mUnk680 &= ~0x2;
    pObj->mUnk680 &= ~0x1E0;
    pObj->mUnk680 &= ~0x800;
    pObj->mUnk680 &= ~0x20000;
    pObj->mUnk680 &= ~0x2000;
    pObj->mUnk680 &= ~0x3800000;
    pObj->mUnk2AC = BlendInline(1.0f, pOwner->m330, blend);
}

/**
 * @brief Moves an angle from one value towards another, keeping the wrap
 */
//! fabricated
static inline f32 MixAngle(f32 from, f32 to, f32 t) {
    return WrapUnit(t * WrapUnit(to - from) + from);
}

/**
 * @brief Builds the pose of the glove from the stick position
 */
// TODO(fork): 95.63% scheduling: the head loads pOwner and the stick in retail's
// other order, retail negates the stick components in place, and the height
// blend lands in other registers
extern "C" void fn_802D1444(Unk802CF94C* pObj, Unk802CF94CPose* pOut) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 stick = pObj->mUnk450;
    nw4r::math::VEC3 ang;

    if (stick.y >= 0.0f) {
        ang.x = MixAngle(pOwner->m424.x, pOwner->m418.x, stick.y);
    } else {
        ang.x = MixAngle(pOwner->m424.x, pOwner->m430.x, -stick.y);
    }

    f32 inner = pObj->mUnk148 == 0 ? pOwner->m418.z : pOwner->m430.z;
    f32 outer = pObj->mUnk148 == 0 ? pOwner->m430.z : pOwner->m418.z;

    if (stick.x >= 0.0f) {
        ang.z = MixAngle(pOwner->m424.z, inner, stick.x);
    } else {
        ang.z = MixAngle(pOwner->m424.z, outer, -stick.x);
    }

    if (stick.z >= 0.0f) {
        ang.y = MixAngle(pOwner->m424.y, pOwner->m418.y, stick.z);
    } else {
        ang.y = MixAngle(pOwner->m424.y, pOwner->m430.y, -stick.z);
    }

    if (pObj->mState2B0.mState == 8) {
        f32 s = pObj->mUnk67C * (f32)sSideSign[pObj->mUnk148];
        const nw4r::math::VEC3* pAdd =
            s < 0.0f ? &pOwner->m384 : &pOwner->m390;

        ang.x = WrapUnit(ang.x + pAdd->x);
        ang.y = WrapUnit(ang.y + pAdd->y);
        ang.z = WrapUnit(ang.z + pAdd->z);
    } else if (pObj->mpUnk0->mpE8[!pObj->mUnk148]->mState4D4.mState == 2) {
        ang = nw4r::math::VEC3(pOwner->m27C);
    }

    f32 roll = pObj->mpUnk0->mpCC->m4C;
    if ((roll < 0.0f && pObj->mUnk148 == 1) ||
        (roll > 0.0f && pObj->mUnk148 == 0)) {
        ang.z *= BlendInline(1.0f, pOwner->m23C, __fabsf(roll));
    }

    fn_802D1A30(pObj, &pOut->mMtx, &ang);

    f32 ratio = RangeRatioInline(pObj->mUnk42C.y, -1.0f, 1.0f);

    f32 blended = BlendInline(-1.0f,
                              BlendInline(pOwner->m214, 1.0f,
                                          pObj->mpUnk0->mpD4->m10),
                              ratio);
    nw4r::math::VEC3 v(pObj->mUnk42C.x, blended, pObj->mUnk42C.z);

    fn_802D1BD8(pObj, &pOut->mPos, &v);
}

extern "C" void fn_802FDBCC(RPBoxBallPunch* pPunch, int kind,
                            nw4r::math::VEC3* pStick, nw4r::math::VEC3* pHand,
                            nw4r::math::VEC3* pPos, nw4r::math::MTX34* pMtx,
                            int isMain, u16 value, f32 a, f32 b, f32 c);
extern "C" void fn_80304488(Unk802CF94COwnerCC* pObj, u8 index,
                            nw4r::math::VEC3* pPose, Vec* pDir, f32 value);

/**
 * @brief Updates the boxer's states, stance, punch and pose every frame
 */
// TODO(fork): 98.75% registers: the state machine timer, the style flags, the
// glove flags and the lean blend land in other registers than retail; retail
// also rounds the range ratio to single and reloads the glove flags for its
// read-modify-write
extern "C" void fn_802D3CF8(Unk802CF94C* pObj) {
    Unk802CF94COwnerCC* pCC;
    f32 step = GetFrameStep();
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    Unk802CF94CStyle style;
    style = pOwner->m20[pObj->mUnk148];

    pObj->mStateA.Calc(step);
    f32 timer = pObj->mStateA.mTimer;
    switch (pObj->mStateA.mState) {
    case 0:
        break;
    case 1: {
        f32 t = RangeRatioInline(timer, 0.0f, 10.0f);
        f32 cube = t * (t * t);
        pObj->mUnk58 = 1.0f - t * cube;
        if (pObj->mUnk58 <= 0.0f) {
            pObj->mUnk58 = 0.0f;
            pObj->mStateA.mNextState = ERPBoxState_2;
        }
        break;
    }
    case 2:
        pObj->mStateA.mNextState = ERPBoxState_0;
        break;
    }

    switch (pObj->mpUnk0->m70) {
    case 2:
        style.mFlags = 0;
        break;
    case 3:
        break;
    case 4:
        style.mFlags = 0;
        style.mDir.x = style.mDir.y = style.mDir.z = 0.0f;
        break;
    }

    pObj->mUnk680 &= ~0x3C0000;
    pCC = pObj->mpUnk0->mpCC;
    pObj->mpUnk688->vf06(8);
    pObj->mUnk680 |= 0x100000;

    if (pObj->mUnk438.y <= pOwner->m2E8 &&
        (f32)-sSideSign[pObj->mUnk148] * pObj->mUnk438.x >=
            pOwner->m2E4) {
        pObj->mUnk680 |= 0x280000;
        pObj->mUnk680 &= ~0x100000;
    }

    switch (pObj->mpUnk0->m74) {
    case 4:
        f32 wait = pObj->mpUnk0->m84;
        if (0.0f == wait) {
            pObj->mState2B0.Reset(ERPBoxState_0);
            fn_802FD5A4(&pObj->mPunch);
        }
        break;
    case 2:
        break;
    case 10:
        if (pObj->mState4D4.mState != 8 && pObj->mState4D4.mState != 9) {
            pObj->mState4D4.mNextState = ERPBoxState_9;
            pObj->mState2B0.mNextState = ERPBoxState_14;
        }
        break;
    }

    pObj->mState4F4.Calc(GetFrameStep());
    f32 frame = pObj->mState4F4.mTimer;
    switch (pObj->mState4F4.mState) {
    case 0:
        if (0.0f == frame) {
            pObj->mUnk420 = 0.0f;
            pObj->mUnk414 = RPUtlDohMath::VEC3_ZERO;
        }
        pObj->mUnk424 = pObj->mUnk428 = 1.0f;
        break;
    case 1:
        if (0.0f == frame) {
            pObj->mUnk420 = 1.0f;
            pObj->mUnk414.x = (f32)sSideSign[pObj->mUnk148];
            pObj->mUnk414.y = 0.0f;
            pObj->mUnk414.z = 0.0f;
        }
        break;
    case 2:
        if (0.0f == frame) {
            pObj->mUnk420 = 1.0f;
            pObj->mUnk414.x = (f32)sSideSign[pObj->mUnk148];
            pObj->mUnk414.y = 0.0f;
            pObj->mUnk414.z = 0.0f;
        }
        pObj->mUnk424 = pObj->mUnk428 = 1.0f;
        if (pObj->mpUnk0->m74 != 2) {
            pObj->mState4F4.mNextState = ERPBoxState_0;
        }
        break;
    }

    if (pObj->mState2B0.mState == 8) {
        pObj->mUnk428 = pOwner->m378;
        pObj->mUnk424 = pOwner->m37C;
    } else if (pObj->mState2B0.mState == 7) {
    } else if (pObj->mState2B0.mState == 13) {
        pObj->mUnk428 = pOwner->m3B0;
        pObj->mUnk424 = pOwner->m3B4;
    } else if (pObj->mState4D4.mState == 2) {
        pObj->mUnk424 = pOwner->m240;
    }

    fn_802D0E5C(pObj, &pObj->mUnk4B0);

    if (style.mFlags & 8) {
        if (pObj->vf14(4)) {
            Unk802CF94COwner* pCur = pObj->mpUnk0;
            bool isSpecial = true;
            if (pCur->m70 != 1 && pObj->mPunch.mState.mState == 1) {
                isSpecial = false;
            }

            int kind;
            if (isSpecial) {
                kind = 5;
            } else if (style.mFlags & 0x40) {
                kind = 4;
                if (pObj->mUnk680 & 0x80000) {
                    kind = 3;
                }
            } else if (style.mFlags & 0x80) {
                if (pObj->mUnk680 & 0x100000) {
                    kind = 4;
                } else {
                    kind = 3;
                }
            } else {
                kind = 1;
                if (pObj->mUnk680 & 0x200000) {
                    kind = 2;
                }
            }

            f32 power = 1.0f;
            u16 value = pCur->mpDC->m0;
            f32 rate = pCur->mpDC->mC;
            if (value != 0 && static_cast<s32>(pObj->mUnk148) == pCur->mpDC->m14) {
                value = 0;
                rate = 0.0f;
            }

            if (!isSpecial) {
                VEC3LerpInline(&pObj->mPose21C.mPos, &pObj->mUnk4B0,
                               &pObj->mUnk4BC, rate);
            } else {
                pObj->mPose21C.mPos = pObj->mUnk4C8;
            }

            pCur = pObj->mpUnk0;
            fn_802FDBCC(&pObj->mPunch, kind, &pObj->mUnk438, &pObj->mUnk444,
                        &pObj->mPose21C.mPos, &pCur->mMtx11C,
                        pObj->mUnk148 == (((pCur->m1E >> 6) & 1) ^ 1), value,
                        style.m14, power, pCur->m108);
            pObj->mState4D4.mNextState = ERPBoxState_2;
            fn_80305BE8(pObj->mpUnk0->mpD4, 0,
                        pObj->mPunch.mUnk28 * pObj->mPunch.mUnkD0);
        } else if (pObj->mState4D4.mState == 2) {
            fn_80305BE8(pObj->mpUnk0->mpD4, 1,
                        pObj->mPunch.mUnk28 * pObj->mPunch.mUnkD0);
        }
    }

    if ((style.mFlags & 0x10) && pObj->mState4D4.mState == 9) {
        pObj->mState4D4.mNextState = ERPBoxState_8;
    }
    if (pObj->vf14(7) && pObj->mState4D4.mState == 1) {
        pObj->mState4D4.mNextState = ERPBoxState_5;
    }

    nw4r::math::VEC3 lean(style.mDir.x, style.mDir.z, style.mDir.z);
    lean.x = BlendInline(lean.x, pObj->mUnk414.x, pObj->mUnk420);
    lean.y = BlendInline(lean.y, pObj->mUnk414.y, pObj->mUnk420);
    lean.z = BlendInline(lean.z, pObj->mUnk414.z, pObj->mUnk420);

    f32 amount = (style.mFlags & 0x100) ? 1.0f : 0.0f;
    if (0.0f != pObj->mpUnk0->m3CC) {
        amount = 0.0f;
    }
    fn_80304488(pObj->mpUnk0->mpCC, pObj->mUnk148, &lean, &style.mDir, amount);

    pObj->mUnk42C = lean;
    pObj->mUnk42C.y = BlendInline(
        -1.0f, 1.0f, RangeRatioInline(lean.y, -0.8f, 1.0f));
    pObj->mUnk450 = pObj->mUnk42C;

    if (pObj->mUnk42C.x < -1.0f) {
        pObj->mUnk42C.x = -1.0f;
    } else if (pObj->mUnk42C.x > 1.0f) {
        pObj->mUnk42C.x = 1.0f;
    }
    if (pObj->mUnk42C.z < -1.0f) {
        pObj->mUnk42C.z = -1.0f;
    } else if (pObj->mUnk42C.z > 1.0f) {
        pObj->mUnk42C.z = 1.0f;
    }
    if (pObj->mUnk450.x < -1.0f) {
        pObj->mUnk450.x = -1.0f;
    } else if (pObj->mUnk450.x > 1.0f) {
        pObj->mUnk450.x = 1.0f;
    }
    if (pObj->mUnk450.y < -1.0f) {
        pObj->mUnk450.y = -1.0f;
    } else if (pObj->mUnk450.y > 1.0f) {
        pObj->mUnk450.y = 1.0f;
    }
    if (pObj->mUnk450.z < -1.0f) {
        pObj->mUnk450.z = -1.0f;
    } else if (pObj->mUnk450.z > 1.0f) {
        pObj->mUnk450.z = 1.0f;
    }

    if (pObj->mUnk680 & 4) {
        pObj->mState4D4.mNextState = ERPBoxState_7;
        pObj->mUnk680 &= ~4;
    }
    pObj->mUnk680 &= ~0x10;

    pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 offset;
    VEC3SetInline(&offset, pOwner->m3E8.z, pOwner->m3E8.y,
                  pOwner->m3E8.x);
    pObj->mUnk468 = offset;
    pObj->mUnk468.x =
        (f32)sSideSign[pObj->mUnk148] * offset.x + pCC->m4C * pOwner->m26C;
    pObj->mUnk468.z = offset.z +
                      (pCC->m44 * pOwner->m264 + pCC->m48 * pOwner->m268);

    Unk802CF94COwnerC4* pC4 = pOwner->mpC4;
    nw4r::math::VEC3Add(&pObj->mUnk468, &pObj->mUnk468, &pC4->m20C);
    nw4r::math::VEC3Transform(&pObj->mUnk468, &pC4->mMtx34, &pObj->mUnk468);

    Unk802CF94CPose pose;
    fn_802D1444(pObj, &pose);
    fn_802D2468(reinterpret_cast<Mat4*>(&pObj->mPose1A4),
                reinterpret_cast<Mat4*>(&pObj->mPose1A4),
                reinterpret_cast<Mat4*>(&pose),
                pObj->mUnk424 * (GetFrameStep() * pOwner->m208),
                pObj->mUnk428 * (pOwner->m20C * GetFrameStep()));
    PSMTXConcat(pObj->mpUnk0->mpC4->mMtx34, pObj->mPose1A4.mMtx,
                pObj->mPose168.mMtx);
    nw4r::math::VEC3Add(&pObj->mPose168.mPos, &pObj->mUnk468,
                        &pObj->mPose1A4.mPos);

    VEC3LerpInline(&pObj->mUnk438, &pObj->mUnk438, &pObj->mUnk42C,
                   pOwner->m210);
    fn_802D1BD8(pObj, &pObj->mUnk444, &pObj->mUnk438);
    nw4r::math::VEC3Add(&pObj->mUnk444, &pObj->mUnk468, &pObj->mUnk444);
}

// ---- 0x802D4CB8 ----
/**
 * @brief Object whose position at 0x8 is added to the holder's vector
 *
 * fn_802D5268 is slot 0x1C of the vtable at lbl_803C8F30, which the constructor
 * at 0x802D6DEC stores at 0x5C of the objects it allocates (size 0x60), so the
 * vtable pointer sits after the members.
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct Unk802D5268Obj {
    char unk00[0x8];       // at 0x0
    nw4r::math::VEC3 mPos; // at 0x8
};

/**
 * @brief Object holding the vector position added at 0x1C
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
struct Unk802D5268Holder {
    char unk00[0x1C];        // at 0x0
    nw4r::math::VEC3* mpVec; // at 0x1C
};

// Extern Functions
extern "C" void* fn_801BB57C(void* pObj, u32 size);
extern "C" void fn_802FE3A0(void* pObj, s32 flag, s32 arg, void* a, void* b,
                            void* c, void* d);

// Extern Data
extern u32 lbl_803C8ED4[];
extern u32 lbl_803C8E38[];
extern u32 lbl_803C8EB0[];
extern u32 lbl_803C8EBC[];
extern u32 lbl_803C8EC8[];

/**
 * @brief Object constructed by fn_802D4E64
 */
struct Unk802D4E64 {
    u32 unk00;               // at 0x00
    s32 unk04;               // at 0x04
    s32 unk08;               // at 0x08
    s32 unk0C;               // at 0x0C
    s32 unk10;               // at 0x10
    f32 unk14;               // at 0x14
    f32 unk18;               // at 0x18
    s32 unk1C;               // at 0x1C
    u32 unk20;               // at 0x20
    s32 unk24;               // at 0x24
    s32 unk28;               // at 0x28
    s32 unk2C;               // at 0x2C
    s32 unk30;               // at 0x30
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
    s32 unk3C;               // at 0x3C
    u32 unk40;               // at 0x40
    u8 pad44[0xF8 - 0x44];    // at 0x44
    u32 unkF8;               // at 0xF8
    u8 padFC[0x140 - 0xFC];   // at 0xFC
    s32 unk140;              // at 0x140
    u32 unk144;              // at 0x144
    u32 unk148;              // at 0x148
    u8 pad14C[0x2B0 - 0x14C]; // at 0x14C
    s32 unk2B0;              // at 0x2B0
    s32 unk2B4;              // at 0x2B4
    s32 unk2B8;              // at 0x2B8
    s32 unk2BC;              // at 0x2BC
    f32 unk2C0;              // at 0x2C0
    f32 unk2C4;              // at 0x2C4
    s32 unk2C8;              // at 0x2C8
    u32 unk2CC;              // at 0x2CC
    u8 pad2D0[0x4D4 - 0x2D0]; // at 0x2D0
    s32 unk4D4;              // at 0x4D4
    s32 unk4D8;              // at 0x4D8
    s32 unk4DC;              // at 0x4DC
    s32 unk4E0;              // at 0x4E0
    f32 unk4E4;              // at 0x4E4
    f32 unk4E8;              // at 0x4E8
    s32 unk4EC;              // at 0x4EC
    u32 unk4F0;              // at 0x4F0
    s32 unk4F4;              // at 0x4F4
    s32 unk4F8;              // at 0x4F8
    s32 unk4FC;              // at 0x4FC
    s32 unk500;              // at 0x500
    f32 unk504;              // at 0x504
    f32 unk508;              // at 0x508
    s32 unk50C;              // at 0x50C
    u32 unk510;              // at 0x510
    s32 unk514;              // at 0x514
    s32 unk518;              // at 0x518
    s32 unk51C;              // at 0x51C
    s32 unk520;              // at 0x520
    f32 unk524;              // at 0x524
    f32 unk528;              // at 0x528
    s32 unk52C;              // at 0x52C
    u32 unk530;              // at 0x530
    u8 pad534[0x538 - 0x534]; // at 0x534
    s32 unk538;              // at 0x538
    s32 unk53C;              // at 0x53C
    u8 pad540[0x5D8 - 0x540]; // at 0x540
    u32 unk5D8;              // at 0x5D8
    u8 pad5DC[0x674 - 0x5DC]; // at 0x5DC
    u32 unk674;              // at 0x674
    u8 pad678[0x684 - 0x678]; // at 0x678
    void* unk684;            // at 0x684
    void* unk688;            // at 0x688
};

/**
 * @brief Adds two vectors into a local vector
 *
 * @param pObj Object holding the first vector at 0x8
 * @param pUnused Unused
 * @param pHolder Object holding a vector pointer at 0x1C
 */
extern "C" void fn_802D5268(Unk802D5268Obj* pObj, void*,
                            Unk802D5268Holder* pHolder) {
    nw4r::math::VEC3 v;

    nw4r::math::VEC3Add(&v, &pObj->mPos, pHolder->mpVec);
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5228(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D51E8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D51A8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5168(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5128(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D50E8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D50A8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5068(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5028(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" Unk802D4E64* fn_802D4E64(Unk802D4E64* pObj, u32 arg1, s32 arg2) {
    pObj->unk00 = arg1;
    pObj->unk20 = (u32)lbl_803C904C;
    pObj->unk08 = -1;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk04 = -1;
    pObj->unk18 = 0.0f;
    pObj->unk14 = 0.0f;
    pObj->unk1C = 0;
    pObj->unk40 = (u32)lbl_803C9040;
    pObj->unk28 = -1;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk24 = -1;
    pObj->unk38 = 0.0f;
    pObj->unk34 = 0.0f;
    pObj->unk3C = 0;
    pObj->unkF8 = (u32)lbl_803C90A0;
    pObj->unk140 = 0;
    pObj->unk144 = (u32)lbl_803C8E38;
    pObj->unk148 = arg2;
    pObj->unk2CC = (u32)lbl_803C8ED4;
    pObj->unk2B4 = -1;
    pObj->unk2BC = -1;
    pObj->unk2B8 = -1;
    pObj->unk2B0 = -1;
    pObj->unk2C4 = 0.0f;
    pObj->unk2C0 = 0.0f;
    pObj->unk2C8 = 0;
    fn_802FE3A0((u8*)pObj + 0x2D0, arg2 != 0, arg2, lbl_803C8ED4,
                lbl_803C8E38, lbl_803C9040, lbl_803C904C);
    pObj->unk4D8 = -1;
    pObj->unk4F0 = (u32)lbl_803C8EC8;
    pObj->unk4E0 = -1;
    pObj->unk4DC = -1;
    pObj->unk4D4 = -1;
    pObj->unk4E8 = 0.0f;
    pObj->unk4E4 = 0.0f;
    pObj->unk4EC = 0;
    pObj->unk510 = (u32)lbl_803C8EBC;
    pObj->unk4F8 = -1;
    pObj->unk500 = -1;
    pObj->unk4FC = -1;
    pObj->unk4F4 = -1;
    pObj->unk508 = 0.0f;
    pObj->unk504 = 0.0f;
    pObj->unk50C = 0;
    pObj->unk530 = (u32)lbl_803C8EB0;
    pObj->unk518 = -1;
    pObj->unk520 = -1;
    pObj->unk51C = -1;
    pObj->unk514 = -1;
    pObj->unk528 = 0.0f;
    pObj->unk524 = 0.0f;
    pObj->unk52C = 0;
    pObj->unk538 = 0;
    pObj->unk53C = 0;
    pObj->unk5D8 = (u32)lbl_803C90A0;
    pObj->unk674 = (u32)lbl_803C90A0;

    void* p = ::operator new(0x14);
    if (p != NULL) {
        p = fn_801BB57C(p, 0x14);
    }
    pObj->unk684 = p;

    p = ::operator new(0x14);
    if (p != NULL) {
        p = fn_801BB57C(p, 0x14);
    }
    pObj->unk688 = p;

    return pObj;
}

// Extern Functions

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D4E24(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

// Extern Functions
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB);
extern "C" void* fn_80300010(void* pObj);
extern "C" void* fn_802FFF90(void* pObj);

/**
 * @brief Element at 0x154 of Unk802CF94C, built on the collision-shape base
 *
 * TODO(fork): placeholder view; RPBox_802CF94C.h declares the same object as
 * Unk802D3758Sub without its base class.
 */
class Unk802D3758SubInit : public Unk803C9080 {
public:
    Unk802D3758SubInit(Unk802CF94C* pOwner) : mpOwner(pOwner) {}

    virtual void unk0C(); // at 0xC

    Unk802CF94C* mpOwner; // at 0x60
    f32 mUnk64;           // at 0x64
};

/**
 * @brief Creates the sub-objects of this object
 *
 * @param pObj Object
 */
extern "C" void fn_802D4CB8(Unk802CF94C* pObj) {
    pObj->mpUnk140 = new RPBoxBallBody;
    pObj->mpUnk140->unk0C();

    Unk802D3758SubInit* pSub = new Unk802D3758SubInit(pObj);
    pObj->mpUnk154 = (Unk802D3758Sub*)pSub;
    pSub->unk0C();

    void* p = ::operator new(0x3C);
    if (p != NULL) {
        p = fn_80300010(p);
    }
    pObj->mpUnk538 = (Unk802CF94CPosed*)p;
    pObj->mpUnk538->vf01();

    if (pObj->mpUnk0->mUnk14 == 2) {
        p = ::operator new(0x3C);
        if (p != NULL) {
            p = fn_802FFF90(p);
        }
        pObj->mpUnk53C = (Unk802CF94CPosed*)p;
        pObj->mpUnk53C->vf01();
    }

    p = ::operator new(0x64);
    if (p != NULL) {
        p = fn_802FD228((RPBoxBallUnk64*)p, pObj->mpUnk140,
                        pObj->mpUnk0->mpE4->mpBody);
    }
    pObj->mpUnk150 = (RPBoxBallUnk64*)p;
}

// ---- 0x802D5298 ----
// Extern Functions

// Extern Data

/**
 * @brief Owner of the byte read into the new object by fn_802D54EC
 */
struct Unk802D54EC_Data {
    u8 pad00[0x18]; // at 0x00
    u8 unk18;       // at 0x18
};

/**
 * @brief Object pointed to by field 0x64
 */
struct Unk802D54EC_Owner {
    Unk802D54EC_Data* unk0; // at 0x0
};

/**
 * @brief Object allocated by fn_802D54EC
 */
struct Unk802D54EC_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    void* unkC; // at 0xC
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk802D5298 {
    u8 pad00[0x20];          // at 0x00
    u32 unk20;               // at 0x20
    f32 unk24;               // at 0x24
    f32 unk28;               // at 0x28
    f32 unk2C;               // at 0x2C
    f32 unk30;               // at 0x30
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
    u8 pad3C[0x4];           // at 0x3C
    Unk802D54EC_Entry* unk40; // at 0x40
    u32 unk44;               // at 0x44
    u8 pad48[0x1C];          // at 0x48
    Unk802D54EC_Owner* unk64; // at 0x64
    u8 unk68;                // at 0x68
    u8 pad69[0xCF];          // at 0x69
    u32 unk138;              // at 0x138
    u32 unk13C;              // at 0x13C
};

// ---- retry: fn_802D5298 ----

/**
 * @brief Adds the specified bits to the two masks of the object
 *
 * @param pObj Object to update
 * @param bits Bits to add
 */
extern "C" void fn_802D5570(Unk802D5298* pObj, u32 bits) {
    pObj->unk138 |= bits;
    pObj->unk13C |= bits;
}

/**
 * @brief Tests whether the object is in the given mode
 *
 * @param pObj Object to test
 * @param flag Which flag to test
 */
extern "C" int fn_802D5550(Unk802D5298* pObj, int flag) {
    switch (flag) {
    case 0:
        return (pObj->unk44 >> 2) & 1;
    default:
        return 0;
    }
}

/**
 * @brief Creates the entry held by the specified object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_802D54EC(Unk802D5298* pObj) {
    Unk802D54EC_Entry* pEntry =
        static_cast<Unk802D54EC_Entry*>(::operator new(sizeof(Unk802D54EC_Entry)));

    pEntry->unk0 = 0;
    pEntry->unk4 = pObj->unk64->unk0->unk18;
    pEntry->unk6 = 3;
    pEntry->unk8 = pObj->unk68;
    pEntry->unkC = pObj->unk64;
    pObj->unk40 = pEntry;
}

/**
 * @brief Clears the counters of the specified object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_802D54C4(Unk802D5298* pObj) {
    f32 value = 0.0f;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Takes a hit on a point of the torso's rope
 *
 * @param pThis First argument
 * @param pOther Second argument
 * @param pContact Third argument
 * @param f Value compared against the threshold
 */
extern "C" void fn_802D5298(RPBoxRopeHit* pThis, Unk803C9080* pOther,
                            const RPBoxBallContact* pContact, f32 f) {
    const RPBoxBallHitData* pData =
        static_cast<RPBoxBallHitData*>(pOther->unk40);
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3Add(&pos, &pThis->mPos, pContact->mpOffset);

    switch (pData->mKind) {
    case 0: {
        if (pData->mUnk6 > 3) {
            break;
        }
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce *
            (f > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBD4[0],
                    lbl_8038FBD4[1], lbl_8038FBD4[2], lbl_8038FBD4[3],
                    lbl_8038FBD4[4]);
        break;
    }
    case 1: {
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce *
            (f > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBE8[0],
                    lbl_8038FBE8[1], lbl_8038FBE8[2], lbl_8038FBE8[3],
                    lbl_8038FBE8[4]);

        if (pTorso->mpBoxer->mState74.mState == 4) {
            if (pTorso->unk44() == 1 &&
                pTorso->mpBoxer->mpRoot->mUnk170 == 2) {
                pTorso->mUnk44 |= 0x40;
            }
            if (!(pTorso->mUnk44 & 0x10)) {
                if (pTorso->unk44() == 1 || pTorso->unk44() == 0) {
                    if (!(pTorso->mpBoxer->mpHead->mUnk44 & 0x10) &&
                        !(pTorso->mpBoxer->mpTorso->mUnk44 & 0x10)) {
                        pTorso->mUnk44 |= 0x20;
                        pTorso->mpBoxer->mpHead->mUnk44 |= 0x10;
                        pTorso->mpBoxer->mpTorso->mUnk44 |= 0x10;
                    }
                }
                pTorso->mUnk44 |= 0x10;
            }
        }
        break;
    }
    }
}

// ---- 0x802D558C ----
// Extern Functions
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802E4538(void* pObj, u16 value);


extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;

extern "C" void fn_802D558C(RPBoxTorso* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_802D5B3C(RPBoxTorso* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_802D8848(RPBoxBodyPart* pThis,
                            const Mtx pMtx) DECOMP_DONT_INLINE;
extern "C" f32 fn_802D976C();
extern "C" f32 fn_802D9790();
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_802FCA7C(nw4r::math::MTX34* pMtx,
                            const nw4r::math::MTX34* pParent, f32 maxTilt,
                            f32 maxTwist);
extern "C" void fn_801C116C(RPBoxRope* pRope, const nw4r::math::MTX34* pMtx);
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec,
                            f32 value);
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB);
extern "C" bool fn_802F8ED4(void* pObj, nw4r::math::VEC3* pPos);
extern "C" u8 lbl_803C1720[];
struct UnkBoxAttack;
extern "C" void fn_801BA41C(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rForce, f32 a, f32 b);
extern "C" f32 fn_802FD2B8(void* pObj);
extern "C" bool fn_803057C0(UnkBoxStrength* pStrength, f32 a, f32 b);
extern "C" BOOL fn_802CB9C4(void* pObj);
extern "C" void fn_80302AFC(UnkBoxRoot* pRoot, nw4r::math::VEC3* pPos,
                            nw4r::math::VEC3* pVec, f32 a, f32 b, f32 c);
static const s8 sLookSign[2] = {1, -1};
extern "C" BOOL fn_802E5AAC(void* pObj);
//! Curves of the unit (their constructor calls are outside this file so far)
struct Unk802D7184;
extern "C" void fn_802D7184(Unk802D7184* pObj,
                            void* pArg) DECOMP_DONT_INLINE;
extern "C" void* fn_801C1314(void* pObj, s32 num);
extern "C" RPBoxTorsoUnk370* fn_803000BC(RPBoxTorsoUnk370* pObj);

static inline f32 Remap(f32 value, f32 lo, f32 hi);

/**
 * @brief Stores one axis of a vector into one column of a matrix
 */
static inline void SetMtxAxis(nw4r::math::MTX34* pMtx,
                              const nw4r::math::VEC3* pVec, int axis) {
    if (pVec != NULL) {
        pMtx->m[0][axis] = pVec->x;
        pMtx->m[1][axis] = pVec->y;
        pMtx->m[2][axis] = pVec->z;
    }
}

//! Reads one local axis (or the translation) of a matrix
static inline void GetColumn(const nw4r::math::MTX34& rMtx, int column,
                             nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = rMtx.m[0][column];
        pOut->y = rMtx.m[1][column];
        pOut->z = rMtx.m[2][column];
    }
}

/**
 * @brief Moves a vector towards another one by a ratio
 */
inline void BlendVec(nw4r::math::VEC3* pOut, const nw4r::math::VEC3& rA,
                     const nw4r::math::VEC3& rB, f32 t) {
    if (0.0f == t) {
        *pOut = rA;
    } else if (1.0f == t) {
        *pOut = rB;
    } else {
        pOut->x = rA.x + t * (rB.x - rA.x);
        pOut->y = rA.y + t * (rB.y - rA.y);
        pOut->z = rA.z + t * (rB.z - rA.z);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D6190() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D72A8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D8FF8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D984C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802DA27C() {}

/**
 * @brief Forwards an object to fn_801BA284
 */
struct Unk802D8840 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
};
extern "C" void fn_802D8840(Unk802D8840* pObj, void* pIn, f32 a, f32 b, f32 c) {
    fn_801BA284(pObj->unk140, pIn, a, b, c);
}

/**
 * @brief Returns the float at 0x138
 */
struct Unk802D97B0 {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;     // at 0x138
};
extern "C" f32 fn_802D97B0(Unk802D97B0* pObj) {
    return pObj->unk138;
}

/**
 * @brief Forwards an object to fn_802E4538
 */
struct Unk802DA280 {
    u8 pad00[0xB8]; // at 0x00
    void* unkB8;    // at 0xB8
};
extern "C" void fn_802DA280(Unk802DA280* pObj, u16 value) {
    fn_802E4538(pObj->unkB8, value);
}

/**
 * @brief Clears the value at 0x138
 */
struct Unk802D8C18 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;     // at 0x138
};
extern "C" void fn_802D8C18(Unk802D8C18* pObj) {
    pObj->unk138 = 0;
}

/**
 * @brief Tests whether bit 8 of the flags at 0x1E is clear
 */
struct Unk802D97B8 {
    u8 pad00[0x1E]; // at 0x00
    u16 unk1E;      // at 0x1E
};
extern "C" bool fn_802D97B8(Unk802D97B8* pObj) {
    return !(pObj->unk1E & 0x100);
}

/**
 * @brief Tests whether the global's field at 0xFC is one
 */
extern "C" bool fn_802D9818() {
    return GetBoxScene()->mFC == 1;
}

/**
 * @brief Adds a scaled value to a field of a sub-object
 */
struct Unk802D61FCSub {
    f32 unk00;      // at 0x00
    u8 pad04[0x8C]; // at 0x04
    f32 unk90;      // at 0x90
};
struct Unk802D61FC {
    u8 pad00[0x4F4];        // at 0x00
    Unk802D61FCSub* unk4F4; // at 0x4F4
};
extern "C" void fn_802D61FC(Unk802D61FC* pObj, f32 value) {
    Unk802D61FCSub* pSub = pObj->unk4F4;
    pSub->unk90 += value * pSub->unk00;
}

/**
 * @brief Clears flags and a field
 */
struct Unk802D6214 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
    u8 pad48[0x13C - 0x48]; // at 0x48
    u32 unk13C;     // at 0x13C
};
extern "C" void fn_802D6214(Unk802D6214* pObj) {
    pObj->unk13C = 0;
    pObj->unk44 &= ~0xC;
    pObj->unk44 &= ~0x20;
}

/**
 * @brief Sets bits in a pair of fields
 */
struct Unk802D7684 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
};
extern "C" void fn_802D7684(Unk802D7684* pObj, u32 value) {
    pObj->unk138 |= value;
    pObj->unk13C |= value;
}

/**
 * @brief Clears a field and calls a virtual function
 */
struct Unk802D7A94Pad {
    u8 pad00[0x5C]; // at 0x00
};
struct Unk802D7A94Sub : Unk802D7A94Pad {
    virtual void V0();
    virtual void V1();
    virtual void V2();
};
struct Unk802D7A94 {
    u8 pad00[0x138];         // at 0x00
    u32 unk138;             // at 0x138
    u8 pad13C[0x270 - 0x13C]; // at 0x13C
    Unk802D7A94Sub* unk270;  // at 0x270
};
extern "C" void fn_802D7A94(Unk802D7A94* pObj) {
    pObj->unk138 = 0;
    pObj->unk270->V2();
}

/**
 * @brief Sets bits in a pair of fields
 */
struct Unk802D8BFC {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
};
extern "C" void fn_802D8BFC(Unk802D8BFC* pObj, u32 value) {
    pObj->unk138 |= value;
    pObj->unk13C |= value;
}

/**
 * @brief Clears flags and a field
 */
struct Unk802D8E0C {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
    u8 pad48[0x13C - 0x48]; // at 0x48
    u32 unk13C;     // at 0x13C
};
extern "C" void fn_802D8E0C(Unk802D8E0C* pObj) {
    pObj->unk13C = 0;
    pObj->unk44 &= ~0xC;
    pObj->unk44 &= ~0x20;
}

/**
 * @brief Tests a flag bit when the argument is zero
 */
struct Unk802D7594 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};
extern "C" bool fn_802D7594(Unk802D7594* pObj, s32 arg) {
    switch (arg) {
    case 0:
        return (pObj->unk44 & 0x4) != 0;
    default:
        return false;
    }
}

/**
 * @brief Tests a flag bit when the argument is zero
 */
struct Unk802D87D4 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};
extern "C" bool fn_802D87D4(Unk802D87D4* pObj, s32 arg) {
    switch (arg) {
    case 0:
        return (pObj->unk44 & 0x4) != 0;
    default:
        return false;
    }
}

/**
 * @brief Clamps a field and sets a value
 */
struct Unk802D8820 {
    u8 pad00[0x28]; // at 0x00
    u32 unk28;      // at 0x28
    u8 pad2C[0x48 - 0x2C]; // at 0x2C
    f32 unk48;      // at 0x48
    u8 pad4C[0x5C - 0x4C]; // at 0x4C
    s32 unk5C;      // at 0x5C
};
extern "C" void fn_802D8820(Unk802D8820* pObj, s32 value, f32 f) {
    if (value <= pObj->unk5C) {
        pObj->unk5C = value;
    }
    pObj->unk28 = 1;
    pObj->unk48 = f;
}

//! Interpolates between two values
static inline f32 Lerp(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

/**
 * @brief Interpolates between two constants
 */
extern "C" f32 fn_802D9790() {
    f32 a = lbl_804C4DF8[0];
    f32 x = lbl_804BDC30;
    return a * (1.0f - x) + lbl_804C4DF0[0] * x;
}

/**
 * @brief Forwards a set of values to fn_802FCE9C
 */
struct Unk802D7A70 {
    u8 pad00[0x18C]; // at 0x00
    f32 unk18C;      // at 0x18C
    f32 unk190;      // at 0x190
    f32 unk194;      // at 0x194
    u8 pad198[0x26C - 0x198]; // at 0x198
    void* unk26C;    // at 0x26C
};
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void fn_802D7A70(Unk802D7A70* pObj) {
    fn_802FCE9C(pObj->unk26C, pObj, pObj->unk18C, pObj->unk190, pObj->unk18C, pObj->unk190,
                1.0f, pObj->unk194);
}

/**
 * @brief Interpolates between two constants
 */
extern "C" f32 fn_802D976C() {
    f32 x = lbl_804BDC30;
    return Lerp(lbl_804C4DF8[0], lbl_804C4DF0[1], x);
}

/**
 * @brief Resets a state when the id changes or a flag is set
 */
struct Unk802D87F4 {
    u8 pad00[0x28]; // at 0x00
    s32 unk28;      // at 0x28
    u8 pad2C[0x48 - 0x2C]; // at 0x2C
    f32 unk48;      // at 0x48
    u8 pad4C[0x5C - 0x4C]; // at 0x4C
    s32 unk5C;      // at 0x5C
};
extern "C" void fn_802D87F4(Unk802D87F4* pObj, s32 id, s32 force, f32 value) {
    if (pObj->unk5C == id || force != 0) {
        pObj->unk28 = 0;
        pObj->unk5C = 8;
        pObj->unk48 = value;
    }
}

/**
 * @brief Frees the given object when a positive free flag is set
 */
extern "C" void* fn_802D72AC(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Releases the sub-objects
 */
struct Unk802DA288 {
    u8 pad00[0xB8]; // at 0x00
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};
extern "C" void fn_802E45E0(void* pObj);
extern "C" void fn_802DA288(Unk802DA288* pObj) {
    fn_802E45E0(pObj->unkB8);
    fn_802E467C(pObj->unkB8);
    fn_802E6A00(pObj->unkBC);
}

/**
 * @brief Tests a flag bit or a condition of the object
 */
struct Unk802D97CC {
    u8 pad00[0x1E]; // at 0x00
    u16 unk1E;      // at 0x1E
};
extern "C" bool fn_802D97CC(const Unk802D97CC* pObj) {
    return (pObj->unk1E & 0x10) != 0 || fn_802D98BC(pObj, 0x1D) != 0;
}

/**
 * @brief Copies a matrix and its third column into a vector
 */
struct Unk802D8338Sub {
    u8 pad00[0x11C]; // at 0x00
    Mtx unk11C;     // at 0x11C
};
struct Unk802D8338 {
    Unk802D8338Sub* unk00; // at 0x00
    u8 pad04[0x1AC - 0x04]; // at 0x04
    Vec unk1AC;     // at 0x1AC
    u8 pad1B8[0x23C - 0x1B8]; // at 0x1B8
    Mtx unk23C;     // at 0x23C
};
extern "C" void fn_802D8338(Unk802D8338* pObj) {
    PSMTXCopy(pObj->unk00->unk11C, pObj->unk23C);
    pObj->unk1AC.x = pObj->unk23C[0][2];
    pObj->unk1AC.y = pObj->unk23C[1][2];
    pObj->unk1AC.z = pObj->unk23C[2][2];
}

/**
 * @brief Calls a virtual function and forwards
 */
extern "C" void fn_802D8C94(RPBoxBodyPart* pThis, const Mtx pMtx, f32 a,
                            f32 b) {
    pThis->unk4C(a, b);
    fn_802D8848(pThis, pMtx);
}

/**
 * @brief Reads a vector and forwards it with constants
 */
struct Unk802D5EB0 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
    u8 pad144[0x4F4 - 0x144]; // at 0x144
    void* unk4F4;    // at 0x4F4
};
extern "C" s32 fn_801C0D90(void* pObj, void* pOut);
extern "C" void fn_802D5EB0(Unk802D5EB0* pObj) {
    f32 vec[2];
    if (fn_801C0D90(pObj->unk4F4, vec) != 0) {
        f32 b = lbl_804C4E00[1];
        fn_801BA284(pObj->unk140, vec, lbl_804C4E00[0], b, 1.0f);
    }
}

/**
 * @brief Resets and calls two sub-objects
 */
struct Unk802D6194 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;     // at 0x138
    u8 pad13C[0x4F4 - 0x13C]; // at 0x13C
    void* unk4F4;   // at 0x4F4
    Unk802D7A94Sub* unk4F8[2]; // at 0x4F8
};
extern "C" void fn_801C1084(void* pObj);
extern "C" void fn_802D6194(Unk802D6194* pObj) {
    pObj->unk138 = 0;
    fn_801C1084(pObj->unk4F4);
    for (int i = 0; i < 2; i++) {
        pObj->unk4F8[i]->V2();
    }
}

/**
 * @brief Runs scene logic for the current mode
 */
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
struct Unk802D9850 {
    u8 pad00[0x0C]; // at 0x00
    u16 unk0C;      // at 0x0C
    u8 pad0E[0xB8 - 0x0E]; // at 0x0E
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};
extern "C" void fn_802E43EC(void* pObj);
extern "C" void fn_802E5B24(void* pObj, u8 value);
extern "C" void fn_802D9850(const Unk802D9850* pObj) {
    if ((pObj->unk0C & 1) == 0) {
        return;
    }
    switch (lbl_804BDC0C) {
    case 1:
        fn_802E43EC(pObj->unkB8);
        fn_802E5B24(pObj->unkBC, lbl_804BF615);
        break;
    case 7:
    case 8:
    case 10:
        break;
    }
}

/**
 * @brief Transforms a vector and stores the result
 */
struct Unk802D8C24Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D8C24 {
    u8 pad00[0x108];         // at 0x00
    nw4r::math::MTX34 unk108; // at 0x108
    u32 unk138;             // at 0x138
    u32 unk13C;             // at 0x13C
    Unk802D8C24Sub* unk140; // at 0x140
};
extern "C" void fn_802D8C24(Unk802D8C24* pObj) {
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68;
    pObj->unk108._13 = vec.y + pObj->unk140->unk6C;
    pObj->unk108._23 = vec.z + pObj->unk140->unk70;
}

/**
 * @brief Creates a sub-object
 */
struct Unk802D7520New {
    u32 unk00;  // at 0x00
    u16 unk04;  // at 0x04
    u8 unk06;   // at 0x06
    u8 pad07;   // at 0x07
    u16 unk08;  // at 0x08
    u8 pad0A[2]; // at 0x0A
    void* unk0C; // at 0x0C
};
struct Unk802D7520 {
    u8 pad00[0x40]; // at 0x00
    Unk802D7520New* unk40; // at 0x40
    u8 pad44[0x60 - 0x44]; // at 0x44
    u32 unk60;      // at 0x60
    void* unk64;    // at 0x64
};
extern "C" void fn_802D7520(Unk802D7520* pObj) {
    pObj->unk60 = 0;
    Unk802D7520New* pNew = (Unk802D7520New*)::operator new(0x10);
    pNew->unk00 = 0;
    pNew->unk04 = *(u8*)(*(u32*)pObj->unk64 + 0x18);
    pNew->unk06 = 2;
    pNew->unk08 = pObj->unk60 & 0xFF;
    pNew->unk0C = pObj->unk64;
    pObj->unk40 = pNew;
}

/**
 * @brief Adds a scaled value to a sub-object
 */
struct Unk802D7AB0 {
    void* unk00;    // at 0x00
    u8 pad04[0x140 - 0x04]; // at 0x04
    Unk802D61FCSub* unk140; // at 0x140
    u8 pad144[0x198 - 0x144]; // at 0x144
    f32 unk198;     // at 0x198
};
extern "C" void fn_802D7AB0(Unk802D7AB0* pObj, f32 value) {
    f32 scale;
    if (fn_802D98BC(pObj->unk00, 8) != 0) {
        scale = 1.0f;
    } else {
        scale = pObj->unk198;
    }
    Unk802D61FCSub* pSub = pObj->unk140;
    pSub->unk90 += scale * (value * pSub->unk00);
}

/**
 * @brief Forwards an offset position
 */
struct Unk802D78A8Sub {
    u8 pad00[0x20]; // at 0x00
    s32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
    f32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
};
struct Unk802D78A8 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
    u8 pad144[0x270 - 0x144]; // at 0x144
    Unk802D78A8Sub* unk270; // at 0x270
};
extern "C" void fn_802D78A8(Unk802D78A8* pObj) {
    Unk802D78A8Sub* pSub = pObj->unk270;
    if (pSub->unk20 == 1) {
        Vec vec;
        vec.x = pSub->unk24 + pSub->unk30;
        vec.y = pSub->unk28 + pSub->unk34;
        vec.z = pSub->unk2C + pSub->unk38;
        f32 q = lbl_804C4E00[1];
        fn_801BA284(pObj->unk140, &vec, lbl_804C4E00[0], q, 1.0f);
    }
}

/**
 * @brief Constructs the object
 */
extern u8 lbl_803C8FF0[];
struct Unk802D8FFC {
    void* unk00;  // at 0x00
    s32 unk04;    // at 0x04
    s32 unk08;    // at 0x08
    s32 unk0C;    // at 0x0C
    s32 unk10;    // at 0x10
    f32 unk14;    // at 0x14
    f32 unk18;    // at 0x18
    s32 unk1C;    // at 0x1C
    void* unk20;  // at 0x20
    s32 unk24;    // at 0x24
    s32 unk28;    // at 0x28
    s32 unk2C;    // at 0x2C
    s32 unk30;    // at 0x30
    f32 unk34;    // at 0x34
    f32 unk38;    // at 0x38
    s32 unk3C;    // at 0x3C
    void* unk40;  // at 0x40
    u8 pad44[0xF8 - 0x44]; // at 0x44
    void* unkF8;  // at 0xF8
    u8 padFC[0x140 - 0xFC]; // at 0xFC
    void* unk140; // at 0x140
    void* unk144; // at 0x144
};
extern "C" void fn_802D8FFC(Unk802D8FFC* pObj, void* arg) {
    f32 c = 0.0f;
    pObj->unk144 = lbl_803C8FF0;
    pObj->unk00 = arg;
    pObj->unk20 = lbl_803C904C;
    pObj->unk08 = -1;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk04 = -1;
    pObj->unk18 = c;
    pObj->unk14 = c;
    pObj->unk1C = 0;
    pObj->unk40 = lbl_803C9040;
    pObj->unk28 = -1;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk24 = -1;
    pObj->unk38 = c;
    pObj->unk34 = c;
    pObj->unk3C = 0;
    pObj->unkF8 = lbl_803C90A0;
    pObj->unk140 = 0;
}

/**
 * @brief Scales sub-object values and calls a virtual function
 */
struct Unk802D8B74SubBase {
    u8 pad00[0x74];        // at 0x00
    f32 unk74;             // at 0x74
    f32 unk78;             // at 0x78
    f32 unk7C;             // at 0x7C
    f32 unk80;             // at 0x80
    f32 unk84;             // at 0x84
    f32 unk88;             // at 0x88
    u8 pad8C[0xE4 - 0x8C]; // at 0x8C
};
struct Unk802D8B74Sub : Unk802D8B74SubBase {
    virtual void vf00();          // at 0x8
    virtual void vf01();          // at 0xC
    virtual void vf02(f32 value); // at 0x10
};
struct Unk802D8B74 {
    u8 pad00[0x140];        // at 0x00
    Unk802D8B74Sub* unk140; // at 0x140
};
extern "C" void fn_802D8B74(Unk802D8B74* pObj, f32 f1, f32 f2) {
    f32 k = 1.0f;

    pObj->unk140->unk74 *= f1;
    pObj->unk140->unk78 *= f1;
    pObj->unk140->unk7C *= f1;
    pObj->unk140->unk80 *= f2;
    pObj->unk140->unk84 *= f2;
    pObj->unk140->unk88 *= f2;

    pObj->unk140->vf02(k * (lbl_804BDC2C * lbl_804BDC30));
}

/**
 * @brief Updates the scene transform and state
 */
struct Unk802D5DE0Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D5DE0 {
    u8 pad00[0x44];  // at 0x00
    u32 unk44;       // at 0x44
    u8 pad48[0x4C - 0x48]; // at 0x48
    f32 unk4C;       // at 0x4C
    u8 pad50[0xC4 - 0x50]; // at 0x50
    f32 unkC4;       // at 0xC4
    u8 padC8[0x108 - 0xC8]; // at 0xC8
    nw4r::math::MTX34 unk108; // at 0x108
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
    Unk802D5DE0Sub* unk140; // at 0x140
    u8 pad144[0x1A8 - 0x144]; // at 0x144
    nw4r::math::MTX34 unk1A8; // at 0x1A8
    u8 pad1D8[0x208 - 0x1D8]; // at 0x1D8
    u8 unk208[0x34]; // at 0x208
    nw4r::math::MTX34 unk23C; // at 0x23C
    f32 unk26C;      // at 0x26C
    u8 pad270[0x3D4 - 0x270]; // at 0x270
    nw4r::math::MTX34 unk3D4; // at 0x3D4
};
extern "C" void fn_802D5DE0(Unk802D5DE0* pObj) {
    nw4r::math::VEC3 vec;
    VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68;
    pObj->unk108._13 = vec.y + pObj->unk140->unk6C;
    pObj->unk108._23 = vec.z + pObj->unk140->unk70;
    if ((pObj->unk44 & 0x40) == 0) {
        PSMTXCopy(pObj->unk108, pObj->unk3D4);
    }
    PSMTXConcat(pObj->unk108, pObj->unk1A8, pObj->unk23C);
    f32 f = pObj->unk4C;
    pObj->unk26C = Lerp(pObj->unkC4, 0.0f, f);
    fn_802FC7F8(pObj->unk208);
    fn_802D5B3C(reinterpret_cast<RPBoxTorso*>(pObj));
    fn_802D558C(reinterpret_cast<RPBoxTorso*>(pObj));
}

/**
 * @brief Sets the radius of the head's collision shape by mode
 */
extern "C" void fn_802D75B4(RPBoxHead* pThis, s32 mode) {
    switch (mode) {
    case 0:
        pThis->mpHit->SetRadius(pThis->mUnk148);
        break;
    case 2:
        pThis->mpHit->SetRadius(pThis->mUnk14C);
        break;
    case 1:
        pThis->mpHit->SetRadius(0.6f * pThis->mUnk148);
        break;
    }
    RPBoxHeadHit* pHit = pThis->mpHit;
    pHit->mUnk60 = mode;
    static_cast<RPBoxBallHitData*>(pHit->unk40)->mUnk8 = static_cast<u8>(mode);
}

struct Unk802D9830 {
    u8 pad00[0x1A]; // at 0x00
    s8 unk1A;       // at 0x1A
};
extern "C" bool fn_802D9830(Unk802D9830* pObj) {
    return pObj->unk1A == lbl_804BF615;
}

// best 98.2838% registers
// TODO(fork): 98.4% regalloc: a few registers
extern "C" void fn_802D8CE4(RPBoxBodyPart* pThis) {
    pThis->mUnk44 = (pThis->mUnk44 & ~0x3) | 0x2;
    pThis->mMode.Calc(1.0f);

    switch (pThis->mMode.mState) {
    case 0: {
        f32 x = pThis->mUnk4C - pThis->mUnk48 * (lbl_804BDC2C * lbl_804BDC30);
        pThis->mUnk4C = x;
        if (x <= 0.0f) {
            pThis->mUnk4C = 0.0f;
        }
        pThis->mUnk50 = -(pThis->mUnk4C - 2.0f) * pThis->mUnk4C;
        break;
    }
    case 1: {
        f32 x = pThis->mUnk4C + pThis->mUnk48 * (lbl_804BDC2C * lbl_804BDC30);
        pThis->mUnk4C = x;
        if (x >= 1.0f) {
            pThis->mUnk4C = 1.0f;
        }
        pThis->mUnk50 = pThis->mUnk4C * pThis->mUnk4C;
        break;
    }
    }
}

/**
 * @brief Fading part of a boxer
 *
 * TODO(fork): placeholder name; only the fields these functions read are known.
 */
struct Unk802D822C {
    u8 pad00[0x04];                     // at 0x00
    RPUtlStateBase<ERPBoxState> mState; // at 0x04
    u8 pad20[0x58 - 0x20];              // at 0x20
    f32 unk58;                          // at 0x58
};

//! Position of a value between two bounds, clamped to 0..1
// fabricated; TODO(fork): the double return only reproduces the frsp
static inline f64 Normalize(f32 x, f32 min, f32 max) {
    return x <= min ? 0.0f : x >= max ? 1.0f : (x - min) / (max - min);
}

/**
 * @brief Steps the fade
 */
extern "C" void fn_802D822C(RPBoxBodyPart* pThis) {
    Unk802D822C* pObj = reinterpret_cast<Unk802D822C*>(pThis);
    pObj->mState.Calc(lbl_804BDC30);
    f32 x = pObj->mState.mTimer;
    switch (pObj->mState.mState) {
    case ERPBoxState_0:
        break;
    case ERPBoxState_1: {
        f32 t = Normalize(x, 0.0f, 10.0f);
        pObj->unk58 = 1.0f - t * t * t * t;
        if (pObj->unk58 <= 0.0f) {
            pObj->unk58 = 0.0f;
            pObj->mState.mNextState = ERPBoxState_2;
        }
        break;
    }
    case ERPBoxState_2:
        pObj->mState.mNextState = ERPBoxState_0;
        break;
    }
}

/**
 * @brief Steps the fade
 */
extern "C" void fn_802D8E28(RPBoxBodyPart* pThis) {
    Unk802D822C* pObj = reinterpret_cast<Unk802D822C*>(pThis);
    pObj->mState.Calc(lbl_804BDC30);
    f32 x = pObj->mState.mTimer;
    switch (pObj->mState.mState) {
    case ERPBoxState_0:
        break;
    case ERPBoxState_1: {
        f32 t = Normalize(x, 0.0f, 10.0f);
        pObj->unk58 = 1.0f - t * t * t * t;
        if (pObj->unk58 <= 0.0f) {
            pObj->unk58 = 0.0f;
            pObj->mState.mNextState = ERPBoxState_2;
        }
        break;
    }
    case ERPBoxState_2:
        pObj->mState.mNextState = ERPBoxState_0;
        break;
    }
}

// best 81.1225% scheduling
/**
 * @brief Puts a body part back into its initial state
 */
static inline void ResetBodyPart(RPBoxBodyPart* pPart) {
    fn_802FCA2C(&pPart->mUnk60);
    PSMTXIdentity(pPart->mMtx);
    pPart->mUnk4C = 0.0f;
    pPart->mAction.Reset(ERPBoxState_0);
    pPart->mMode.Reset(ERPBoxState_0);
    pPart->mUnk138 = 0;
    pPart->mUnk44 = 0;
    pPart->mUnk58 = 0.0f;
    pPart->mUnk50 = 0.0f;
    pPart->mUnk48 = 0.0f;
    pPart->mUnk54 = 1.0f;
    pPart->mUnkFC.x = RPUtlDohMath::VEC3_ZERO.x;
    pPart->mUnkFC.y = RPUtlDohMath::VEC3_ZERO.y;
    pPart->mUnkFC.z = RPUtlDohMath::VEC3_ZERO.z;
    pPart->mUnk5C = 8;
}

/**
 * @brief Resets a body part
 */
extern "C" void fn_802D8F34(RPBoxBodyPart* pThis) {
    ResetBodyPart(pThis);
}

struct Unk802D76A0Sub {
    u8 pad00[0x68];        // at 0x00
    nw4r::math::VEC3 unk68; // at 0x68
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D76A0 {
    u8 pad00[0x108];           // at 0x00
    nw4r::math::MTX34 unk108;  // at 0x108
    u8 pad138[0x140 - 0x138];  // at 0x138
    Unk802D76A0Sub* unk140;    // at 0x140
    u8 pad144[0x1E8 - 0x144];  // at 0x144
    nw4r::math::VEC3 unk1E8;   // at 0x1E8
    nw4r::math::VEC3 unk1F4;   // at 0x1F4
};
extern "C" void fn_802D76A0(Unk802D76A0* pObj) {
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 prev;
    nw4r::math::VEC3 vec;

    nw4r::math::VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68.x;
    pObj->unk108._13 = vec.y + pObj->unk140->unk68.y;
    pObj->unk108._23 = vec.z + pObj->unk140->unk68.z;

    nw4r::math::VEC3Sub(&diff, &pObj->unk140->unk68, &pObj->unk1F4);
    f32 magDiff = PSVECMag((Vec*)&diff);
    f32 magPrev = PSVECMag((Vec*)&pObj->unk1E8);
    if (magDiff > 0.0f) {
        nw4r::math::VEC3Scale(&diff, &diff, 1.0f / magDiff);
    }
    if (magPrev > 0.0f) {
        nw4r::math::VEC3Scale(&prev, &pObj->unk1E8, 1.0f / magPrev);
    }

    f32 dt = lbl_804BDC30;
    f32 t = 0.1f * dt;
    f32 blend = Lerp(magPrev, magDiff, t);
    if (0.0f == t) {
        pObj->unk1E8 = prev;
    } else if (1.0f == t) {
        pObj->unk1E8 = diff;
    } else {
        pObj->unk1E8.x = prev.x + t * (diff.x - prev.x);
        pObj->unk1E8.y = prev.y + t * (diff.y - prev.y);
        pObj->unk1E8.z = prev.z + t * (diff.z - prev.z);
    }

    f32 mag = PSVECMag((Vec*)&pObj->unk1E8);
    if (mag > 0.0f) {
        nw4r::math::VEC3Scale(&pObj->unk1E8, &pObj->unk1E8, blend / mag);
    }
    pObj->unk1F4.x = pObj->unk140->unk68.x;
    pObj->unk1F4.y = pObj->unk140->unk68.y;
    pObj->unk1F4.z = pObj->unk140->unk68.z;
}

struct Unk802D7184Vt {
    u8 pad00[0x0C];       // at 0x00
    void (*unk0C)(void*); // at 0x0C
};

struct Unk802D7184Elem {
    u8 unk00;              // at 0x00
    u8 unk01;              // at 0x01
    u8 pad02[0x04 - 0x02]; // at 0x02
    s32 unk04;             // at 0x04
    f32 unk08;             // at 0x08
    f32 unk0C;             // at 0x0C
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20]; // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
    f32 unk38;             // at 0x38
    u8 pad3C[0x40 - 0x3C]; // at 0x3C
    s32 unk40;             // at 0x40
    u8 pad44[0x5C - 0x44]; // at 0x44
    Unk802D7184Vt* unk5C;  // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

struct Unk802D7184Entry {
    Unk802D7184Elem* unk00; // at 0x00
    u8 pad04[0x3C - 0x04];  // at 0x04
};

struct Unk802D7184ElemPolyBase {
    u8 pad00[0x5C]; // at 0x00
};

struct Unk802D7184ElemPoly : Unk802D7184ElemPolyBase {
    virtual void V0();
    virtual void V1();
};

struct Unk802D7184 {
    u8 pad00[0xE8];             // at 0x00
    u8 unkE8;                   // at 0xE8
    u8 padE9[0xEC - 0xE9];      // at 0xE9
    Unk802D7184Entry* unkEC;    // at 0xEC
};

extern u8 lbl_803C8F50[];
extern "C" void fn_802D7184(Unk802D7184* pObj, void* pArg) {
    f32 value = 0.0f;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk802D7184Elem* pElem = (Unk802D7184Elem*)::operator new(0x6C);
        if (pElem != NULL) {
            pElem->unk00 = 0;
            pElem->unk01 = 1;
            pElem->unk04 = 0;
            pElem->unk08 = value;
            pElem->unk0C = value;
            pElem->unk10 = value;
            pElem->unk14 = value;
            pElem->unk18 = value;
            pElem->unk1C = value;
            pElem->unk38 = value;
            pElem->unk34 = value;
            pElem->unk30 = value;
            pElem->unk2C = value;
            pElem->unk28 = value;
            pElem->unk24 = value;
            pElem->unk40 = 0;
            pElem->unk60 = pObj;
            pElem->unk64 = pArg;
            pElem->unk68 = i;
            pElem->unk5C = (Unk802D7184Vt*)lbl_803C8F50;
        }
        pObj->unkEC[i].unk00 = pElem;
        pObj->unkEC[i].unk00->unk40 = i;
        ((Unk802D7184ElemPoly*)pObj->unkEC[i].unk00)->V1();

        nw4r::math::VEC3 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        fn_801C1220(pObj, i, &vec, value);
    }
}

/**
 * @brief Puts the head back into its initial state
 */
extern "C" void fn_802D8388(RPBoxHead* pThis) {
    ResetBodyPart(pThis);

    pThis->mpHolder->unk0C();
    pThis->mpHolder->SetMass(pThis->mPhys.mMass);
    fn_801BA6B0(pThis->mpHolder, pThis->mPhys.mUnk4.x, pThis->mPhys.mUnk4.y,
                pThis->mPhys.mUnk4.z, 1.0f);
    pThis->mpHolder->mUnkB4.y = -pThis->mUnk148;
    fn_802FD1A4(pThis->mpUnk26C);

    PSMTXIdentity(pThis->mUnk23C);
    PSMTXIdentity(pThis->mUnk20C);
    pThis->mUnk20C._13 = pThis->mUnk150;
    pThis->mUnk1B8.x = pThis->mUnk1B8.y = 0.0f;
    pThis->mUnk1B8.z = 1000.0f;
    PSVECNormalize((Vec*)&pThis->mUnk1B8, (Vec*)&pThis->mUnk1AC);

    pThis->mUnk19C = 1.0f;
    pThis->mUnk1A0 = 1.0f;
    pThis->mUnk1C4 = pThis->mUnk1D0 = pThis->mUnk1DC = RPUtlDohMath::VEC3_ZERO;
    pThis->mUnk1A4 = -1.0f;
    pThis->mUnk1A8 = 0;
    pThis->mUnk1F4 = pThis->mUnk1E8 = RPUtlDohMath::VEC3_ZERO;
    pThis->mUnk200 = RPUtlDohMath::VEC3_ZERO;
    pThis->mUnk1AC = RPUtlDohMath::AXIS_ZP;
}

/**
 * @brief Turns a vector by a quaternion
 */
static inline void RotateVec(nw4r::math::VEC3* pOut, const Quaternion& rQ,
                             const nw4r::math::VEC3& rV) {
    Quaternion t;
    t.x = rQ.w * rV.x + (rQ.y * rV.z - rQ.z * rV.y);
    t.y = rQ.w * rV.y + (-rQ.x * rV.z + rQ.z * rV.x);
    t.z = rQ.w * rV.z + (rQ.x * rV.y - rQ.y * rV.x);
    t.w = -rQ.x * rV.x - rQ.y * rV.y - rQ.z * rV.z;

    pOut->x = t.w * -rQ.x + (t.x * rQ.w + t.y * -rQ.z - t.z * -rQ.y);
    pOut->y = t.w * -rQ.y + (t.z * -rQ.x + (-t.x * -rQ.z + t.y * rQ.w));
    pOut->z = t.w * -rQ.z + (t.z * rQ.w + (t.x * -rQ.y - t.y * -rQ.x));
}

/**
 * @brief Carries the rigid body of a part along with its matrix
 */
// TODO(fork): 87.2% registers: RotateVec's product terms now accumulate in
// retail's order, which put fn_802D7B24 at 96% too. What is left is the float
// register map: retail keeps the quaternion's z in f27 and so saves five
// registers where we save four (its frame is 0x10 larger for that reason
// alone), and it reads the rotated vector's three translations of `pos` in the
// same order but assigns them f5, f3, f4; the velocity copy in the first branch
// reads mRotSpeed through the pointer it cached for mPos where we read it
// through the one it reloaded for the store
extern "C" void fn_802D8848(RPBoxBodyPart* pThis, const Mtx pMtx) {
    PSMTXCopy(pMtx, pThis->mUnk94);
    fn_802FC7F8(&pThis->mUnk60);

    nw4r::math::MTX34& rWorld = pThis->mUnkC8;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &rWorld,
                                    &pThis->mpHolder->mUnkB4);
    pos.x = rWorld._03 - vec.x;
    pos.y = rWorld._13 - vec.y;
    pos.z = rWorld._23 - vec.z;
    Quaternion rot;
    C_QUATMtx(&rot, rWorld);

    if (0.0f == pThis->mUnk50) {
        pThis->mpHolder->mPos = pos;
        pThis->mpHolder->mRotSpeed = RPUtlDohMath::VEC3_ZERO;
        pThis->mpHolder->mVelocity = pThis->mpHolder->mRotSpeed;
        pThis->mpHolder->mRot = rot;
        PSMTXCopy(rWorld, pThis->mMtx);
    } else {
        C_QUATSlerp(&rot, &pThis->mpHolder->mRot, &rot, pThis->mUnk50);
        PSMTXQuat(pThis->mMtx, &rot);
        BlendVec(&pos, pos, pThis->mpHolder->mPos, pThis->mUnk50);

        nw4r::math::VEC3 offset;
        RotateVec(&offset, rot, pThis->mpHolder->mUnkB4);
        pThis->mMtx._03 = pos.x + offset.x;
        pThis->mMtx._23 = pos.z + offset.z;
        pThis->mMtx._13 = pos.y + offset.y;

        pThis->mpHolder->mRot = rot;
        pThis->mpHolder->mPos = pos;
    }
}

/**
 * @brief Poses the head after the torso's end
 */
// TODO(fork): 99% regalloc: float registers around the inlined fn_802D9790 and
// fn_802D976C. SetHitPos is fabricated.
static inline void SetHitPos(RPBoxHeadHit* pHit,
                             const nw4r::math::VEC3& rPos) {
    pHit->mPos = rPos;
}
extern "C" void fn_802D7920(RPBoxHead* pThis) {
    fn_802D8CE4(pThis);

    Mtx mtx;
    PSMTXCopy(pThis->mUnk23C, mtx);
    nw4r::math::VEC3 pos(0.0f, pThis->mUnk150, 0.0f);
    PSMTXMultVec(pThis->mpBoxer->mpTorso->mUnk270, pos, pos);
    mtx[0][3] = pos.x;
    mtx[1][3] = pos.y;
    mtx[2][3] = pos.z;
    fn_802D8C94(pThis, mtx, fn_802D9790(), fn_802D976C());

    fn_802FCA7C(&pThis->mMtx, &pThis->mpBoxer->mpTorso->mUnk270, 0.8f, 0.4f);
    C_QUATMtx(&pThis->mpHolder->mRot, pThis->mMtx);

    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &pThis->mMtx,
                                    &pThis->mpHolder->mUnkB4);
    pThis->mpHolder->mPos.x = pThis->mMtx._03 - vec.x;
    pThis->mpHolder->mPos.y = pThis->mMtx._13 - vec.y;
    pThis->mpHolder->mPos.z = pThis->mMtx._23 - vec.z;
    SetHitPos(pThis->mpHit, pThis->mpHolder->mPos);
}

/**
 * @brief Moves the two hit bodies with the torso
 *
 * @param pThis Torso
 */
// fabricated
static inline void UpdateHits(RPBoxTorso* pThis) {
    for (int i = 0; i < 2; i++) {
        nw4r::math::VEC3 pos(0.0f, i == 0 ? pThis->mUnk4B8 : pThis->mUnk4BC,
                             0.0f);
        if (i == 0) {
            PSMTXMultVec(pThis->mUnk1A8, pos, pos);
        }
        PSMTXMultVec(pThis->mMtx, pos, pos);
        pThis->mpHits[i]->mPos = pos;
        pThis->mpHits[i]->SetRadius(pThis->mUnk4B4);
    }
}

/**
 * @brief Poses the torso from the root and places its collision shapes
 */
extern "C" void fn_802D5F08(RPBoxTorso* pThis) {
    fn_802D8CE4(pThis);

    Mtx mtx;
    PSMTXConcat(pThis->mpBoxer->mpRoot->mMtx, pThis->mUnk178, mtx);
    RPBoxBallBody* pBody = pThis->mpHolder;
    UnkBoxRoot* pRoot = pThis->mpBoxer->mpRoot;
    f32 ratio = pRoot->mUnk260;
    nw4r::math::VEC3 rootPos;
    rootPos.x = pRoot->mMtx._03;
    rootPos.y = pRoot->mMtx._13;
    rootPos.z = pRoot->mMtx._23;
    BlendVec(&pBody->mPos, pBody->mPos, rootPos, ratio);
    fn_802D8C94(pThis, mtx, fn_802D9790(), fn_802D976C());

    fn_802FCA7C(&pThis->mMtx, &pThis->mpBoxer->mpRoot->mMtx, 0.9f, -1.0f);
    C_QUATMtx(&pThis->mpHolder->mRot, pThis->mMtx);
    if (pThis->mUnk44 & 0x40) {
        nw4r::math::VEC3 pos;
        pos.x = pThis->mUnk3D4._03;
        pos.y = pThis->mUnk3D4._13;
        pos.z = pThis->mUnk3D4._23;
        pThis->mpHolder->mPos.x = pos.x;
        pThis->mpHolder->mPos.z = pos.z;
    }

    PSMTXConcat(pThis->mMtx, pThis->mUnk1A8, pThis->mUnk23C);
    pThis->mUnk26C = Lerp(pThis->mUnkC4, 0.0f, pThis->mUnk4C);
    fn_802FC7F8(&pThis->mUnk208);
    fn_802D5B3C(pThis);
    fn_802D558C(pThis);
    fn_801C116C(pThis->mpRope, &pThis->mMtx);

    UpdateHits(pThis);
}

/**
 * @brief Turns the torso's second joint to face along the legs
 */
// TODO(fork): 99.2% registers: the instruction stream matches retail; the two leg
// bodies and the legs/spine slot pointers take each other's callee-saved registers.
extern "C" void fn_802D5B3C(RPBoxTorso* pThis) {
    RPBoxBallBody* pLegA = pThis->mpBoxer->mpLegs[0]->mpHolder;
    RPBoxBallBody* pLegB = pThis->mpBoxer->mpLegs[1]->mpHolder;
    nw4r::math::VEC3 side;
    GetColumn(pThis->mMtx, 0, &side);
    nw4r::math::VEC3 up;
    GetColumn(pThis->mMtx, 1, &up);

    nw4r::math::VEC3 legs;
    nw4r::math::VEC3Sub(&legs, &pLegA->mPos, &pLegB->mPos);
    f32 mag = PSVECMag(legs);
    if (mag > 0.0f) {
        legs *= 1.0f / mag;

        nw4r::math::VEC3 spine;
        nw4r::math::VEC3 mid;
        nw4r::math::VEC3Add(&mid, &pLegA->mPos, &pLegB->mPos);
        nw4r::math::VEC3Scale(&mid, &mid, 0.5f);
        nw4r::math::VEC3Sub(&spine, &pThis->mpHolder->mPos, &mid);
        mag = PSVECMag(spine);
        if (mag > 0.0f) {
            spine *= 1.0f / mag;
            BlendVec(&side, side, legs, 0.5f);
            BlendVec(&up, up, spine, 0.5f);
            PSVECNormalize(side, side);
            PSVECNormalize(up, up);
            SetMtxAxis(&pThis->mUnk308, &side, 0);
            SetMtxAxis(&pThis->mUnk308, &up, 1);
            RPUtlDohMath::MTX34Normalize(&pThis->mUnk308, &pThis->mUnk308,
                                         RPUtlDohMath::AxisOrder_XY);
        }
    }

    fn_802FCA7C(&pThis->mUnk308, &pThis->mMtx, 0.5f, 0.8f);
    pThis->mUnk308._03 = pThis->mpHolder->mPos.x;
    pThis->mUnk308._13 = pThis->mpHolder->mPos.y;
    pThis->mUnk308._23 = pThis->mpHolder->mPos.z;
    pThis->mUnk338 = Lerp(pThis->mUnkC4, 0.0f, pThis->mUnk4C);
    fn_802FC7F8(&pThis->mUnk2D4);
}

/**
 * @brief Takes a hit on a point of the torso's rope
 */
extern "C" void fn_802D72EC(RPBoxRopeHit* pThis, Unk803C9080* pOther,
                            const RPBoxBallContact* pContact, f32 scale) {
    const RPBoxBallHitData* pData =
        static_cast<RPBoxBallHitData*>(pOther->unk40);
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3Add(&pos, &pThis->mPos, pContact->mpOffset);

    switch (pData->mKind) {
    case 0: {
        if (pData->mUnk6 > 3) {
            break;
        }
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce * (scale > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBD4[0],
                    lbl_8038FBD4[1], lbl_8038FBD4[2], lbl_8038FBD4[3],
                    lbl_8038FBD4[4]);
        break;
    }
    case 1: {
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce * (scale > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBE8[0],
                    lbl_8038FBE8[1], lbl_8038FBE8[2], lbl_8038FBE8[3],
                    lbl_8038FBE8[4]);

        if (pTorso->mpBoxer->mState74.mState == 4) {
            if (pTorso->unk44() == 1 &&
                pTorso->mpBoxer->mpRoot->mUnk170 == 2) {
                pTorso->mUnk44 |= 0x40;
            }
            if (!(pTorso->mUnk44 & 0x10)) {
                if (pTorso->unk44() == 1 || pTorso->unk44() == 0) {
                    if (!(pTorso->mpBoxer->mpHead->mUnk44 & 0x10) &&
                        !(pTorso->mpBoxer->mpTorso->mUnk44 & 0x10)) {
                        pTorso->mUnk44 |= 0x20;
                        pTorso->mpBoxer->mpHead->mUnk44 |= 0x10;
                        pTorso->mpBoxer->mpTorso->mUnk44 |= 0x10;
                    }
                }
                pTorso->mUnk44 |= 0x10;
            }
        }
        break;
    }
    // TODO(fork): these two empty cases only reproduce the compare tree
    case 2:
        return;
    case 3:
        break;
    }
}

/**
 * @brief Puts the torso back into its initial state
 */
// TODO(fork): 95.7% layout: retail's frame is 0x40 larger (dead constant
// spills in the tail) and the float registers differ
extern "C" void fn_802D6B18(RPBoxTorso* pThis) {
    ResetBodyPart(pThis);
    fn_802FCA2C(&pThis->mUnk2D4);
    fn_802FCA2C(&pThis->mUnk208);
    PSMTXIdentity(pThis->mUnk148);
    PSMTXIdentity(pThis->mUnk178);
    PSMTXIdentity(pThis->mUnk3A4);
    PSMTXIdentity(pThis->mUnk374);
    PSMTXIdentity(pThis->mUnk1A8);
    PSMTXIdentity(pThis->mUnk1D8);
    PSMTXIdentity(pThis->mUnk2A4);
    PSMTXIdentity(pThis->mUnk3D4);
    pThis->mUnk1D8._13 = 1.75f;
    pThis->mUnk434 = 1.0f;
    pThis->mState.Clear();
    pThis->mState.Reset(ERPBoxState_0);

    for (int i = 0; i < 4; i++) {
        nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        f32 value = 0.0f;
        switch (i) {
        case 0:
            pos.x = pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            value = pThis->mUnk494;
            break;
        case 1:
            pos.x = -pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            value = pThis->mUnk494;
            break;
        case 2:
            pos.x = pThis->mUnk4A4;
            pos.y = pThis->mUnk4AC;
            value = pThis->mUnk498;
            break;
        case 3:
            pos.x = -pThis->mUnk4A4;
            pos.y = pThis->mUnk4AC;
            value = pThis->mUnk498;
            break;
        }
        fn_801C1220(pThis->mpRope, i, &pos, value);
    }
    pThis->mpRope->unk0C();

    f32 mass = pThis->mPhys.mMass;
    RPBoxBallBody* pHolder = pThis->mpHolder;
    pHolder->mMass = mass;
    pHolder->mInvMass = 1.0f / mass;
    fn_801BA6B0(pThis->mpHolder, pThis->mPhys.mUnk4.x, pThis->mPhys.mUnk4.y,
                pThis->mPhys.mUnk4.z, 1.0f);
    pThis->mUnk438 = 0.0f;
    pThis->mUnk410 = 1.0f;
    pThis->mUnk404 = RPUtlDohMath::VEC3_ZERO;
    pThis->mpUnk370->unk10(RPUtlDohMath::VEC3_ZERO, 1.0f, 2.5f, 3.2f, 0.0f);
}

//! Punch as the boxer it lands on reads it
struct UnkBoxAttack {
    u8 unk00[0x28];             // at 0x0
    f32 mUnk28;                 // at 0x28
    nw4r::math::VEC3 mUnk2C;    // at 0x2C
    u8 unk38[0x78 - 0x38];      // at 0x38
    u16 mCount;                 // at 0x78
    u8 unk7A[0xD0 - 0x7A];      // at 0x7A
    f32 mUnkD0;                 // at 0xD0
    u8 unkD4[0xE0 - 0xD4];      // at 0xD4
    f32 mUnkE0;                 // at 0xE0
    u8 unkE4[0xF0 - 0xE4];      // at 0xE4
    f32 mUnkF0;                 // at 0xF0
    u8 unkF4[0x110 - 0xF4];     // at 0xF4
    s32 mKind;                  // at 0x110
    u8 unk114[0x118 - 0x114];   // at 0x114
    nw4r::math::VEC3 mPos;      // at 0x118
    nw4r::math::VEC3 mDir;      // at 0x124
};

/**
 * @brief Lands a punch on a boxer
 */
// TODO(fork): 97.6% registers: retail's compare tree and the whole case body
// match, including its stack slots; what is left is the prologue's interleaving
// of the punch count with the saved-register stores, and the register the near
// call keeps its rate in (ours f21, retail the freed scale slot f31)
bool UnkBoxer::OnAttack(UnkBoxAttack* pAttack, f32 a, f32 b) {
    UnkBoxer* pBoxer = this;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 pos;
    f32 scale;
    f32 power;
    bool knocked = false;
    f32 headRate = 1.0f;
    f32 bodyRate = 1.0f;
    f32 turnRate = 1.0f;
    f32 pushRate = 1.0f;

    f32 decay = 1.0f;
    for (int i = 0; i < pAttack->mCount; i++) {
        decay *= pBoxer->mUnk1D8;
    }

    switch (pBoxer->mState74.mState) {
    case 10:
        headRate *= pBoxer->mUnk1C8;
        bodyRate *= pBoxer->mUnk1CC;
        break;
    case 2:
        headRate *= pBoxer->mUnk1D0;
        bodyRate *= pBoxer->mUnk1D4;
        break;
    }

    f32 extra = 0.0f;
    switch (pAttack->mKind) {
    // retail's tree sends the third punch kind into the same body
    case 3:
    case 4:
    case 8: {
        if (pAttack->mKind == 4) {
            scale = 0.5f;
        } else {
            scale = 1.0f;
        }
        f32 damage = pAttack->mUnk28 * pAttack->mUnkF0;
        f32 impact = pAttack->mUnkD0 * damage + pAttack->mUnkE0;
        pBoxer->mUnk1B8 = damage;
        power = 1.0f;
        if (impact > 0.0f) {
            pBoxer->mState74.mNextState = ERPBoxState_2;
            pBoxer->mState94.mNextState = ERPBoxState_1;
            pBoxer->mUnk3E0 = pBoxer->mUnk1F8;
            if (fn_802D98BC(pBoxer, 33) &&
                (GetMatchState()->mFlags & 1)) {
                f32 first, second;
                f32 total = pAttack->mUnkD0 * (pAttack->mUnk28 *
                                               pAttack->mUnkF0) +
                            pAttack->mUnkE0;
                first = total * fn_802FD2B8(pAttack);
                second = total * fn_802FD2B8(pAttack);
                knocked = fn_803057C0(pBoxer->mpStrength, scale * second,
                                      first);
            }
        }
        if (knocked && !fn_802CB9C4(GetBoxScene()->mpAC)) {
            extra = pBoxer->mpStrength->mUnk14;
        }

        f32 head = 4.0f * extra + headRate;
        RPBoxBallBody* pBody = pBoxer->mpUnk3E4->mpHolder;
        f32 dirRate = b * (bodyRate + extra);
        nw4r::math::VEC3 offset(
            pAttack->mPos.x - pBody->mPos.x,
            pAttack->mPos.y - pBody->mPos.y,
            pAttack->mPos.z - pBody->mPos.z);
        f32 rate = a * head;
        fn_801BA41C(pBody, offset, pAttack->mDir, 0.0f, dirRate);

        f32 dirX = pAttack->mDir.x;
        f32 dirY = pAttack->mDir.y;
        f32 dirZ = pAttack->mDir.z;
        pBody = pBoxer->mpUnk3E4->mpHolder;
        pBody->mForce.x += rate * dirX;
        pBody = pBoxer->mpUnk3E4->mpHolder;
        pBody->mForce.y += rate * dirY;
        pBody = pBoxer->mpUnk3E4->mpHolder;
        pBody->mForce.z += rate * dirZ;
        break;
    }
    case 1:
        power = pBoxer->mUnk364;
        turnRate = pBoxer->mUnk368;
        pushRate = pBoxer->mUnk36C;
        break;
    case 2:
        power = pBoxer->mUnk3B8;
        turnRate = pBoxer->mUnk3BC;
        pushRate = pBoxer->mUnk3C0;
        break;
    case 7:
        power = pBoxer->mUnk3A0;
        turnRate = pBoxer->mUnk3A4;
        pushRate = pBoxer->mUnk3A8;
        break;
    default:
        power = 0.0f;
        break;
    }

    f32 strength =
        power * (pAttack->mUnkD0 * (pAttack->mUnk28 * pAttack->mUnkF0) +
                 pAttack->mUnkE0);
    if (strength > 0.0f) {
        nw4r::math::VEC3TransformNormal(&dir, &pBoxer->mUnk14C,
                                        &pAttack->mUnk2C);
        PSMTXMultVec(pBoxer->mUnk14C, pAttack->mPos, pos);
        fn_80302AFC(pBoxer->mpRoot, &pos, &dir, strength,
                    turnRate * (4.0f * extra + headRate),
                    pushRate * bodyRate);
    }
    return knocked;
}

/**
 * @brief Sideways lean of a boxer from how long it has been moving
 */
static inline f32 BoxerLean(const UnkBoxer* pBoxer) {
    if (pBoxer->mUnk70 == 0) {
        f32 ratio = Remap(pBoxer->mState74.mTimer, 0.0f, 30.0f);
        return 0.25f * ratio *
               sLookSign[((pBoxer->mLook.mFlags >> 6) & 1) ^ 1];
    }
    return 0.0f;
}

/**
 * @brief Leans the torso's hit matrices after the boxer
 */
// TODO(fork): 94.89% registers: the frame, the slots and the instruction count
// are retail's; what is left is the float register map of the two paired-single
// projection blocks and of the head-lift blend, where retail loads the right
// operand of each difference first
extern "C" void fn_802D558C(RPBoxTorso* pThis) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 inv;
    nw4r::math::MTX34 rot;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 side;
    GetColumn(pThis->mMtx, 0, &side);
    nw4r::math::VEC3 up;
    GetColumn(pThis->mMtx, 1, &up);
    nw4r::math::VEC3 front;
    GetColumn(pThis->mMtx, 2, &front);

    PSMTXInverse(pThis->mMtx, inv);

    UnkBoxer* pBoxer = pThis->mpBoxer;
    nw4r::math::VEC3 boxerSide;
    GetColumn(pBoxer->mMtx, 0, &boxerSide);
    nw4r::math::VEC3 boxerUp;
    GetColumn(pBoxer->mMtx, 1, &boxerUp);
    nw4r::math::VEC3 boxerFront;
    GetColumn(pBoxer->mMtx, 2, &boxerFront);

    f32 lean = BoxerLean(pThis->mpBoxer);

    PSMTXRotAxisRad(rot, boxerUp, pThis->mUnk44C * (3.1415927f * lean));
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3TransformNormal(&dir, &pThis->mpBoxer->mUnk14C, &up);
    pThis->mUnk404.x = up.x;
    pThis->mUnk404.z = up.z;

    f32 start = 0.0f;
    f32 along = nw4r::math::VEC3Dot(&boxerUp, &side) - start;
    side.x -= along * boxerUp.x;
    side.y -= along * boxerUp.y;
    side.z -= along * boxerUp.z;
    PSVECMag(side);
    PSVECNormalize(side, side);
    side.x += 0.5f * (boxerSide.x - side.x);
    side.y += 0.5f * (boxerSide.y - side.y);
    side.z += 0.5f * (boxerSide.z - side.z);

    f32 mag = PSVECMag(side);
    if (mag > 0.0f) {
        side *= 1.0f / mag;
        start = 0.0f;
        along = nw4r::math::VEC3Dot(&boxerUp, &front) - start;
        front.x -= along * boxerUp.x;
        front.y -= along * boxerUp.y;
        front.z -= along * boxerUp.z;
        mag = PSVECMag(front);
        if (mag > 0.0f) {
            front *= 1.0f / mag;
            SetMtxAxis(&mtx, &side, 0);
            SetMtxAxis(&mtx, &boxerUp, 1);
            SetMtxAxis(&mtx, &front, 2);

            nw4r::math::VEC3 lifted;
            lifted.x = pThis->mMtx._01;
            lifted.y = pThis->mMtx._11;
            lifted.z = pThis->mMtx._21;
            nw4r::math::VEC3 spine(pThis->mpBoxer->mpTorso->mMtx._01, pThis->mpBoxer->mpTorso->mMtx._11,
                                   pThis->mpBoxer->mpTorso->mMtx._21);
            nw4r::math::VEC3 bent(pThis->mpBoxer->mpTorso->mUnk33C._01, pThis->mpBoxer->mpTorso->mUnk33C._11,
                                  pThis->mpBoxer->mpTorso->mUnk33C._21);
            BlendVec(&lifted, spine, bent, 0.8f);
            PSVECNormalize(lifted, lifted);
            SetMtxAxis(&pThis->mUnk3A4, &side, 0);
            SetMtxAxis(&pThis->mUnk3A4, &lifted, 1);
            RPUtlDohMath::MTX34Normalize(&pThis->mUnk3A4, &pThis->mUnk3A4,
                                         RPUtlDohMath::AxisOrder_YX);
        }
    }

    PSMTXConcat(mtx, rot, mtx);

    f32 height = pThis->mUnk43C.y;
    pos.x = up.x * height + pThis->mpHolder->mPos.x;
    pos.y = up.y * height + pThis->mpHolder->mPos.y;
    pos.z = up.z * height + pThis->mpHolder->mPos.z;
    f32 sideOfs = pThis->mUnk43C.x * pThis->mpBoxer->mpArm->mUnk38;
    pos.x += boxerSide.x * sideOfs;
    pos.y += boxerSide.y * sideOfs;
    pos.z += boxerSide.z * sideOfs;
    f32 frontOfs = pThis->mUnk43C.z * pThis->mpBoxer->mpArm->mUnk40;
    pos.x += boxerFront.x * frontOfs;
    pos.y += boxerFront.y * frontOfs;
    pos.z += boxerFront.z * frontOfs;
    mtx._03 = pos.x;
    mtx._13 = pos.y;
    mtx._23 = pos.z;
    pThis->mUnk374 = mtx;
    pThis->mUnk404.y = 0.0f;

    pThis->mUnk3A4._03 = pThis->mpHolder->mPos.x;
    pThis->mUnk3A4._13 = pThis->mpHolder->mPos.y;
    pThis->mUnk3A4._23 = pThis->mpHolder->mPos.z;
}

/**
 * @brief Rotation that turns one direction part of the way to another
 */
static inline void MakeRotation(Quaternion* pOut,
                                const nw4r::math::VEC3& rFrom,
                                const nw4r::math::VEC3& rTo, f32 ratio) {
    nw4r::math::VEC3 axis;
    PSVECCrossProduct(rFrom, rTo, axis);
    f32 mag = PSVECMag(axis);
    if (mag <= RPUtlDohMath::FLOAT_EPSILON) {
        pOut->x = pOut->y = pOut->z = 0.0f;
        pOut->w = 1.0f;
    } else {
        f32 angle = nw4r::math::Atan2Rad(mag, nw4r::math::VEC3Dot(&rFrom, &rTo));
        f32 sin, cos;
        nw4r::math::SinCosRad(&sin, &cos, 0.5f * (ratio * angle));
        f32 scale = sin / mag;
        pOut->w = cos;
        pOut->x = axis.x * scale;
        pOut->y = axis.y * scale;
        pOut->z = axis.z * scale;
    }
}

/**
 * @brief Blends two values
 */
static inline f32 BlendValue(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

/**
 * @brief Nods the head and turns it towards what it watches
 */
// TODO(fork): 96.02% registers: the frame matches retail's 0x150 and every
// instruction is the right shape; retail keeps one more saved GPR live (r30,
// the address of `dir`) across the two rotation calls and the float map of the
// inlined MakeRotation/RotateVec block differs
extern "C" void fn_802D7B24(RPBoxHead* pThis) {
    pThis->mUnk13C = 0;
    pThis->mUnk44 &= ~0xC;
    pThis->mUnk44 &= ~0x20;
    PSMTXIdentity(pThis->mUnk23C);

    if (fn_802D98BC(pThis->mpBoxer, 14)) {
        pThis->mUnk1A4 = -1.0f;
    }

    if (pThis->mUnk1A4 >= 0.0f) {
        pThis->mUnk1A4 += GetFrameStep();
        if (pThis->mUnk1A4 >= pThis->mUnk1A8) {
            pThis->mUnk1A4 = -1.0f;
        } else {
            f32 ratio = sCurve6.Calc(pThis->mUnk1A4 / pThis->mUnk1A8);
            if (ratio < 0.0f) {
                ratio = 0.0f;
            } else if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            pThis->mUnk1C4.x =
                BlendValue(pThis->mUnk1D0.x, pThis->mUnk1DC.x, ratio);
        }
    } else {
        f32 rate = pThis->mUnk158 * GetFrameStep();
        pThis->mUnk1C4.x = BlendValue(pThis->mUnk1C4.x, 0.0f, rate);

        UnkGloveArm* pArm = pThis->mpBoxer->mpArm;
        f32 lean = __fabsf(pArm->mUnk88);
        f32 amount = 0.0f;
        if (lean > 0.0f && __fabsf(pArm->mUnk40) > pThis->mUnk178) {
            f32 limit =
                pArm->mUnk88 < 0.0f ? pThis->mUnk168.x : pThis->mUnk168.y;
            f32 value = pThis->mUnk15C.x * (1.0f - lean) + limit * lean;
            pThis->mUnk1DC.x = value * (pArm->mUnk88 > 0.0f ? 1.0f : -1.0f);
            amount = __fabsf(pArm->mUnk88);
        }
        if (amount > 0.0f) {
            pThis->mUnk1A4 = 0.0f;
            pThis->mUnk1D0 = pThis->mUnk1C4;
            pThis->mUnk1A8 =
                pThis->mUnk174 * (1.0f - amount) + pThis->mUnk176 * amount;
        }
    }

    nw4r::math::VEC3 lean;
    lean.x = pThis->mpBoxer->mpTorso->mMtx._01;
    lean.y = 1.0f;
    lean.x *= 0.8f;
    lean.z = 0.0f;
    PSVECNormalize(lean, lean);
    pThis->mUnk23C._01 = lean.x;
    pThis->mUnk23C._11 = lean.y;
    pThis->mUnk23C._21 = lean.z;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3Sub(&dir, &pThis->mUnk1B8, &pThis->mpHolder->mPos);
    f32 mag = PSVECMag(dir);
    if (mag > 0.0f) {
        f32 scale = 1.0f / mag;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;

        nw4r::math::VEC3 front;
        GetColumn(pThis->mpBoxer->mMtx, 2, &front);

        Quaternion rot;
        MakeRotation(&rot, front, dir, pThis->mUnk1A0);
        RotateVec(&dir, rot, front);

        Quaternion step;
        MakeRotation(&step, pThis->mUnk1AC, dir,
                     pThis->mUnk19C * (pThis->mUnk154 * GetFrameStep()));
        RotateVec(&pThis->mUnk1AC, step, pThis->mUnk1AC);
    }

    pThis->mUnk23C._02 = pThis->mUnk1AC.x;
    pThis->mUnk23C._12 = pThis->mUnk1AC.y;
    pThis->mUnk23C._22 = pThis->mUnk1AC.z;
    RPUtlDohMath::MTX34Normalize(&pThis->mUnk23C, &pThis->mUnk23C,
                                 RPUtlDohMath::AxisOrder_ZY);

    Mtx pitch;
    PSMTXRotRad(pitch, 'x', 3.1415927f * pThis->mUnk1C4.x);
    PSMTXConcat(pThis->mUnk23C, pitch, pThis->mUnk23C);
    Mtx identity;
    PSMTXIdentity(identity);
    PSMTXConcat(pThis->mUnk23C, identity, pThis->mUnk23C);

    nw4r::math::VEC3 offset(0.0f, pThis->mUnk150, 0.0f);
    PSMTXMultVec(pThis->mpBoxer->mpTorso->mUnk1A8, offset, offset);
    pThis->mpUnk26C->mOffset[1] = offset;
}

/**
 * @brief Maps a value from one range into [0, 1], clamped
 */
static inline f32 Remap(f32 value, f32 lo, f32 hi) {
    if (value <= lo) {
        return 0.0f;
    } else if (value >= hi) {
        return 1.0f;
    }
    return (value - lo) / hi;
}

//! Turns a matrix part of the way to another one and keeps its translation
static inline void TurnTowards(nw4r::math::MTX34& rMtx,
                               const nw4r::math::MTX34& rGoal, f32 rate) {
    nw4r::math::VEC3 trans(rMtx._03, rMtx._13, rMtx._23);
    Quaternion out;
    Quaternion from;
    Quaternion to;
    C_QUATMtx(&from, rMtx);
    C_QUATMtx(&to, rGoal);
    C_QUATSlerp(&from, &to, &out, rate);
    PSMTXQuat(rMtx, &out);
    rMtx._03 = trans.x;
    rMtx._13 = trans.y;
    rMtx._23 = trans.z;
}

/**
 * @brief Updates the torso's lean and carries its joints along
 */
// TODO(fork): 93.15%: stack slots match; what is left is the order of the float
// loads and registers in Remap and the three curve blocks, and the .bss offsets
// of the curves, which stand at the end of the pool of the whole retail unit
extern "C" void fn_802D6230(RPBoxTorso* pThis) {
    pThis->mAction.Calc(GetFrameStep());
    f32 time = pThis->mAction.GetTimer();
    switch (pThis->mAction.mState) {
    case 0:
        break;
    case 1: {
        f32 ratio = Remap(time, 0.0f, 10.0f);
        pThis->mUnk58 = 1.0f - ratio * (ratio * (ratio * ratio));
        if (pThis->mUnk58 <= 0.0f) {
            pThis->mUnk58 = 0.0f;
            pThis->mAction.mNextState = ERPBoxState_2;
        }
        break;
    }
    case 2:
        pThis->mAction.mNextState = ERPBoxState_0;
        break;
    }

    pThis->mState.Calc(GetFrameStep());
    switch (pThis->mState.mState) {
    case 0:
        if (pThis->mState.mTimer >= pThis->mUnk4C4) {
            pThis->mUnk410 += pThis->mUnk4C8 * GetFrameStep();
            if (pThis->mUnk410 >= 1.0f) {
                pThis->mUnk410 = 1.0f;
            }
        }
        break;
    case 1:
        pThis->mUnk410 -= pThis->mUnk4CC * GetFrameStep();
        if (pThis->mUnk410 <= pThis->mUnk4D0) {
            pThis->mUnk410 = pThis->mUnk4D0;
        }
        break;
    }

    UnkGloveArm* pArm = pThis->mpBoxer->mpArm;
    f32 sway = sCurve10.Calc(__fabsf(pArm->mUnk4C)) *
               (pArm->mUnk4C > 0.0f ? 1.0f : -1.0f);
    f32 twist = sCurve9.Calc(__fabsf(pArm->mUnk48)) *
                (pArm->mUnk48 > 0.0f ? 1.0f : -1.0f);
    nw4r::math::VEC3 bend(pArm->mUnk44, twist, sway);
    if (bend.x > 0.0f) {
        bend.x = sCurve7.Calc(bend.x);
    } else {
        bend.x = -sCurve8.Calc(-bend.x);
    }

    nw4r::math::VEC3 up(pThis->mUnk458 * bend.z, 1.0f,
                        -pThis->mUnk450 * bend.x);
    PSVECNormalize(up, up);
    nw4r::math::VEC3 front(pThis->mUnk454 * bend.y, 0.0f, 1.0f);
    PSVECNormalize(front, front);

    nw4r::math::MTX34 pose;
    pose._03 = pose._13 = pose._23 = 0.0f;
    SetMtxAxis(&pose, &RPUtlDohMath::AXIS_XP, 0);
    SetMtxAxis(&pose, &up, 1);
    SetMtxAxis(&pose, &front, 2);
    RPUtlDohMath::MTX34Normalize(&pose, &pose, RPUtlDohMath::AxisOrder_YZ);

    nw4r::math::MTX34 yaw;
    PSMTXRotRad(yaw, 'y', 3.1415927f * BoxerLean(pThis->mpBoxer));
    yaw._03 = 0.0f;
    yaw._13 = 0.0f;
    yaw._23 = 0.25f;

    TurnTowards(pThis->mUnk148, pose, pThis->mUnk474 * GetFrameStep());
    PSMTXConcat(pThis->mUnk148, yaw, pThis->mUnk178);

    nw4r::math::MTX34 inv;
    PSMTXInverse(pThis->mpBoxer->mpRoot->mUnk64, inv);
    nw4r::math::VEC3 axisX;
    GetColumn(inv, 0, &axisX);
    nw4r::math::VEC3 axisY;
    GetColumn(inv, 1, &axisY);
    nw4r::math::VEC3 axisZ;
    GetColumn(inv, 2, &axisZ);

    f32 zero = 0.0f;
    nw4r::math::VEC3 top(zero, 1.0f, zero);
    nw4r::math::VEC3 face(zero, zero, 1.0f);
    f32 scale = pThis->mUnk468.z * pArm->mUnk4C;
    top.x = axisX.x * scale + zero;
    top.y = axisX.y * scale + 1.0f;
    top.z = axisX.z * scale + zero;
    scale = pThis->mUnk468.x * pArm->mUnk44;
    top.x += axisZ.x * scale;
    top.y += axisZ.y * scale;
    top.z += axisZ.z * scale;
    scale = pThis->mUnk468.y * pArm->mUnk48;
    face.x = axisX.x * scale + zero;
    face.y = axisX.y * scale + zero;
    face.z = axisX.z * scale + 1.0f;
    PSVECNormalize(top, top);
    PSVECNormalize(face, face);

    nw4r::math::MTX34 spine;
    SetMtxAxis(&spine, &top, 1);
    SetMtxAxis(&spine, &face, 2);
    RPUtlDohMath::MTX34Normalize(&spine, &spine, RPUtlDohMath::AxisOrder_YZ);

    TurnTowards(pThis->mUnk1D8, spine, pThis->mUnk478 * GetFrameStep());
    PSMTXCopy(pThis->mUnk1D8, pThis->mUnk1A8);

    for (int i = 0; i <= 1; i++) {
        nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        switch (i) {
        case 0:
            pos.x = pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            break;
        case 1:
            pos.x = -pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            break;
        }
        PSMTXMultVec(pThis->mUnk1A8, pos, pos);
        pThis->mpRope->mpPoints[static_cast<u8>(i)].mPos = pos;
    }
}

//! Whether the boxer's cue can be shown, one condition on top of the next
static inline bool IsBoxerCued(const UnkBoxer* pBoxer) {
    bool stalled;
    bool arm;
    bool both;
    bool facing;
    bool playing;
    bool enabled;
    bool open;
    bool result;
    result = false;
    open = false;
    enabled = false;
    playing = false;
    facing = false;
    both = false;
    arm = false;
    stalled = false;
    if (pBoxer->mState74.mState == 1) {
        f32 time = static_cast<u32>(pBoxer->mState74.mTimer);
        if (time * GetFrameStep() > 80.0f) {
            stalled = true;
        }
    }
    if (stalled && (pBoxer->mpArms[0]->mUnk680 & 0x10)) {
        arm = true;
    }
    if (arm && (pBoxer->mpArms[1]->mUnk680 & 0x10)) {
        both = true;
    }
    if (both && pBoxer->mpPartner != NULL) {
        facing = true;
    }
    if (facing && GetMatchState()->mUnk4 == 0) {
        playing = true;
    }
    if (playing && (GetMatchState()->mFlags & 1)) {
        enabled = true;
    }
    if (enabled && GetMatchState()->mUnk39 == 0) {
        open = true;
    }
    if (open && (pBoxer->mLook.mFlags & 1)) {
        result = true;
    }
    return result;
}

//! Seconds the boxer has spent in its state
static inline f32 GetBoxerTime(const UnkBoxer* pBoxer) {
    return pBoxer->mState74.mTimer;
}

/**
 * @brief Answers one question about what a boxer is doing
 */
extern "C" s32 fn_802D98BC(const void* pObj, s32 query) {
    const UnkBoxer* pBoxer = static_cast<const UnkBoxer*>(pObj);

    switch (query) {
    case 0:
        return pBoxer->mState74.mState == 1 || pBoxer->mState74.mState == 6;
    case 1:
        return (pBoxer->mpArms[0]->mUnk4D4 == 2 && pBoxer->mpArms[0]->mUnk3E0 == 6) ||
               (pBoxer->mpArms[1]->mUnk4D4 == 2 && pBoxer->mpArms[1]->mUnk3E0 == 6);
    case 2: {
        const UnkBoxer* pPartner = pBoxer->mpPartner;
        return pPartner != NULL && fn_802D98BC(pPartner, 1);
    }
    case 3:
        return ((pBoxer->mpArms[0]->mUnk680 & 0x20) && pBoxer->mpArms[0]->mUnk3E0 == 6) ||
               ((pBoxer->mpArms[1]->mUnk680 & 0x20) && pBoxer->mpArms[1]->mUnk3E0 == 6);
    case 4: {
        const UnkBoxer* pPartner = pBoxer->mpPartner;
        return pPartner != NULL && fn_802D98BC(pPartner, 3);
    }
    case 5:
        return IsBoxerCued(pBoxer);
    case 6:
        return pBoxer->mUnk3E2;
    case 7:
        return fn_802D98BC(pBoxer, 8) && 0.0f == GetBoxerTime(pBoxer);
    case 8:
        return pBoxer->mState74.mState == 4;
    case 9:
        return pBoxer->mpRoot->mUnk170 == 2;
    case 10:
        return fn_802D98BC(pBoxer, 11) && 0.0f == GetBoxerTime(pBoxer);
    case 11:
        return pBoxer->mState74.mState == 5;
    case 12:
        return pBoxer->mpRoot->mUnk170 == 4 && fn_802E5AAC(pBoxer->mpUnkBC);
    case 13:
        return (pBoxer->mpHead->mUnk44 & 0x4) ||
               (pBoxer->mpTorso->mUnk44 & 0x4);
    case 14:
        return pBoxer->mpArms[0]->mUnk4D4 == 2 ||
               pBoxer->mpArms[1]->mUnk4D4 == 2;
    case 15:
        return pBoxer->mpArms[0]->unk40(2) ||
               pBoxer->mpArms[1]->unk40(2);
    case 16:
        return pBoxer->mpArms[0]->unk40(1) ||
               pBoxer->mpArms[1]->unk40(1);
    case 17:
        return (pBoxer->mpArms[0]->mUnk680 & 0x20) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x20);
    case 18:
        return (pBoxer->mpArms[0]->mUnk680 & 0x2) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x2);
    case 19:
        return fn_802D98BC(pBoxer, 29) &&
               (pBoxer->mpArms[0]->GetUnk4E4() == 0.0f ||
                pBoxer->mpArms[1]->GetUnk4E4() == 0.0f);
    case 20:
        return (pBoxer->mpArms[0]->mUnk680 & 0x80) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x80);
    case 21:
        return (pBoxer->mpArms[0]->mUnk680 & 0x100) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x100);
    case 25:
        return (pBoxer->mpArms[0]->mUnk680 & 0x400) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x400);
    case 22:
        return (pBoxer->mpArms[0]->mUnk680 & 0x200) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x200);
    case 23:
        return (((pBoxer->mpArms[0]->mUnk680 & 0x600) ||
                 (pBoxer->mpArms[0]->mUnk680 & 0x280)) != false ||
                (pBoxer->mpArms[1]->mUnk680 & 0x600)) != false ||
               (pBoxer->mpArms[1]->mUnk680 & 0x280);
    case 24:
        return (pBoxer->mpArms[0]->mUnk680 & 0x800) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x800);
    case 26:
        return (pBoxer->mpArms[0]->mUnk680 & 0x2000) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x2000);
    case 28:
        return pBoxer->mpArms[0]->mUnk4D4 == 1 &&
               pBoxer->mpArms[1]->mUnk4D4 == 1;
    case 29:
        return pBoxer->mpArms[0]->mUnk4D4 == 3 &&
               pBoxer->mpArms[1]->mUnk4D4 == 3;
    case 30:
        return pBoxer->mpArms[0]->mUnk4D4 == 3 ||
               pBoxer->mpArms[1]->mUnk4D4 == 3;
    case 32:
        return (pBoxer->mLook.mFlags & 0x4) && !fn_802D98BC(pBoxer, 2) &&
               GetMatchState()->mUnk4 != 5 &&
               (GetMatchState()->mFlags & 1);
    case 33:
        return (GetMatchState()->mFlags & 1) &&
               (pBoxer->mLook.mFlags & 0x2);
    case 31:
        return !(GetMatchState()->mFlags & 0x10) &&
               (pBoxer->mLook.mFlags & 0x8);
    case 34:
        return pBoxer->mUnk108 < pBoxer->mUnk380;
    case 35:
        return (pBoxer->mpHead->mUnk44 & 0x8) ||
               (pBoxer->mpTorso->mUnk44 & 0x8) ||
               (pBoxer->mpArms[0]->mUnk44 & 0x8) ||
               (pBoxer->mpArms[1]->mUnk44 & 0x8) ||
               (pBoxer->mpLegs[0]->mUnk44 & 0x8) ||
               (pBoxer->mpLegs[1]->mUnk44 & 0x8);
    case 27:
        return (pBoxer->mpArms[0]->mUnk680 & 0x800000) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x800000);
    case 36:
        return (pBoxer->mpHead->mUnk44 & 0x20) ||
               (pBoxer->mpTorso->mUnk44 & 0x20) ||
               (pBoxer->mpArms[0]->mUnk44 & 0x20) ||
               (pBoxer->mpArms[1]->mUnk44 & 0x20);
    case 37:
        return (pBoxer->mpArms[0]->mUnk680 & 0x2000000) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x2000000);
    case 38:
        return 0.5f <= pBoxer->mUnk3CC && pBoxer->mUnk3CC < 2.0f &&
               pBoxer->mState74.mState == 1;
    case 39:
        return fn_802D98BC(pBoxer, 1) && pBoxer->mState74.mState == 1;
    }
    return 0;
}

// ---- 0x802DA574 ----
// Extern Functions
extern "C" void fn_80300268(void* pObj, s32 enable);

// Extern Data
extern "C" f32 lbl_804BDC30;

/**
 * @brief Animation state of one of the objects driven by this unit
 */
struct Unk802DA574State {
    u8 pad00[0x28];        // at 0x00
    u32 unk28;             // at 0x28
    u8 pad2C[0x48 - 0x2C];  // at 0x2C
    f32 unk48;             // at 0x48
    f32 unk4C;             // at 0x4C
    u8 pad50[0x5C - 0x50];  // at 0x50
    s32 unk5C;             // at 0x5C
};

/**
 * @brief Input object read by the state machine
 */
struct Unk802DA574Input {
    u8 pad00[0x268];  // at 0x00
    u32 unk268;       // at 0x268
};

/**
 * @brief Interpolation parameter object
 */
struct Unk802DA574Param {
    u8 pad00[0x1C];  // at 0x00
    f32 unk1C;       // at 0x1C
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DA574 {
    u8 pad00[0x94];                     // at 0x00
    RPUtlStateBase<ERPBoxState> mState; // at 0x94
    u8 padB0[0xC4 - 0xB0];              // at 0xB0
    Unk802DA574Input* unkC4;  // at 0xC4
    u8 padC8[0xD8 - 0xC8];  // at 0xC8
    Unk802DA574Param* unkD8;  // at 0xD8
    u8 padDC[0xE0 - 0xDC];  // at 0xDC
    Unk802DA574State* unkE0;  // at 0xE0
    Unk802DA574State* unkE4;  // at 0xE4
    Unk802DA574State* unkE8;  // at 0xE8
    Unk802DA574State* unkEC;  // at 0xEC
    Unk802DA574State* unkF0;  // at 0xF0
    Unk802DA574State* unkF4;  // at 0xF4
    u8 padF8[0x1EC - 0xF8];  // at 0xF8
    f32 unk1EC;             // at 0x1EC
    f32 unk1F0;             // at 0x1F0
    f32 unk1F4;             // at 0x1F4
};

/**
 * @brief Clamps the state and arms it with a value
 */
static inline void SetState(Unk802DA574State* pState, s32 value) {
    if (pState->unk5C >= value) {
        pState->unk5C = value;
    }
    pState->unk28 = 1;
    pState->unk48 = 1.0f;
}

/**
 * @brief Resets the state when it holds the given id
 */
static inline void ResetState(Unk802DA574State* pState, s32 id, f32 value) {
    if (pState->unk5C == id) {
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = value;
    }
}

/**
 * @brief Runs the state machine of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DA574(Unk802DA574* pObj) {
    f32 step = lbl_804BDC30;

    pObj->mState.Calc(step);

    f32 cur = pObj->mState.GetTimer();

    switch (pObj->mState.mState) {
    case ERPBoxState_1:
        SetState(pObj->unkE0, 3);
        SetState(pObj->unkE4, 3);
        break;
    case ERPBoxState_2:
        if (pObj->unkC4->unk268 & 1) {
            fn_80300268(pObj->unkF0, 0);
            fn_80300268(pObj->unkF4, 0);
        }
        if (pObj->unkC4->unk268 & 2) {
            SetState(pObj->unkE4, 1);
        }
        if (pObj->unkC4->unk268 & 4) {
            SetState(pObj->unkE0, 1);
        }
        if (pObj->unkC4->unk268 & 8) {
            SetState(pObj->unkE8, 1);
            SetState(pObj->unkEC, 1);
        } else {
            ResetState(pObj->unkE8, 1, pObj->unk1F4);
            ResetState(pObj->unkEC, 1, pObj->unk1F4);
        }
        break;
    case ERPBoxState_4:
        if (cur != 0.0f) {
            break;
        }
        ResetState(pObj->unkE8, 1, pObj->unk1F4);
        ResetState(pObj->unkEC, 1, pObj->unk1F4);
        break;
    case ERPBoxState_3:
        if (!(pObj->unkC4->unk268 & 1)) {
            fn_80300268(pObj->unkF0, 1);
            fn_80300268(pObj->unkF4, 1);
        }
        if (!(pObj->unkC4->unk268 & 2)) {
            ResetState(pObj->unkE4, 1, pObj->unk1F4);
        }
        if (!(pObj->unkC4->unk268 & 4)) {
            ResetState(pObj->unkE0, 1, pObj->unk1F4);
        }
        if (!(pObj->unkC4->unk268 & 8)) {
            ResetState(pObj->unkE8, 1, pObj->unk1F4);
            ResetState(pObj->unkEC, 1, pObj->unk1F4);
        }
        break;
    case ERPBoxState_5: {
        f32 t = pObj->unkD8->unk1C;
        f32 f = Lerp(pObj->unk1EC, pObj->unk1F0, t);
        Unk802DA574State* pState;

        pState = pObj->unkE0;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkE4;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkE8;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkEC;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkF0;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkF4;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;

        fn_80300268(pObj->unkF0, 1);
        fn_80300268(pObj->unkF4, 1);
        pObj->mState.mNextState = ERPBoxState_0;
        break;
    }
    case ERPBoxState_6: {
        f32 t = pObj->unkD8->unk1C;
        f32 f = Lerp(pObj->unk1EC, pObj->unk1F0, t);
        Unk802DA574State* pState;

        pState = pObj->unkE8;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        pState = pObj->unkEC;
        pState->unk28 = 0;
        pState->unk5C = 8;
        pState->unk48 = f;
        break;
    }
    case ERPBoxState_7: {
        Unk802DA574State* pState;
        f32 zero = 0.0f;

        pState = pObj->unkE0;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkE4;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkE8;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkEC;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkF0;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pState = pObj->unkF4;
        pState->unk28 = 0;
        pState->unk4C = zero;
        pObj->mState.mNextState = ERPBoxState_0;
        break;
    }
    default:
        break;
    }
}

// ---- 0x802DAA84 ----
// Extern Functions
extern "C" void fn_80300268(void* pObj, s32 enable);
extern "C" void fn_802DFFE4(void* pObj, void* pArg);

// Extern Data
extern "C" f32 lbl_804BDC30;

/**
 * @brief Control block the scene keeps at 0xD0
 *
 * TODO(fork): placeholder name; only the words at 0x0, 0x4 and 0x20 are
 * reached, by fn_802DBC2C.
 */
struct Unk802DAA84Ctl {
    s32 mUnk0;            // at 0x0
    s32 mUnk4;            // at 0x4
    u8 unk8[0x20 - 0x8];  // at 0x8
    void* mpUnk20;        // at 0x20
};

/**
 * @brief Scene object handled by this unit
 */
struct Unk802DAA84 {
    u8 unk00[0x14];         // at 0x0
    s32 mUnk14;           // at 0x14
    u8 unk18[0x50 - 0x18];   // at 0x18
    s32 mUnk50;           // at 0x50
    s32 mUnk54;           // at 0x54
    s32 mUnk58;           // at 0x58
    s32 mUnk5C;           // at 0x5C
    f32 mUnk60;           // at 0x60
    f32 mUnk64;           // at 0x64
    s32 mUnk68;           // at 0x68
    u8 unk6C[0x70 - 0x6C];    // at 0x6C
    s32 mUnk70;           // at 0x70
    s32 mUnk74;           // at 0x74
    s32 mUnk78;           // at 0x78
    s32 mUnk7C;           // at 0x7C
    s32 mUnk80;           // at 0x80
    f32 mUnk84;           // at 0x84
    f32 mUnk88;           // at 0x88
    s32 mUnk8C;           // at 0x8C
    u8 unk90[0x94 - 0x90];    // at 0x90
    s32 mUnk94;           // at 0x94
    s32 mUnk98;           // at 0x98
    u8 unk9C[0xC4 - 0x9C];    // at 0x9C
    void* mpUnkC4;         // at 0xC4
    u8 unkC8[0xD0 - 0xC8];    // at 0xC8
    Unk802DAA84Ctl* mpUnkD0; // at 0xD0
    void* mpUnkD4;         // at 0xD4
    void* mpUnkD8;         // at 0xD8
    void* mpUnkDC;         // at 0xDC
    //! Per-player objects: one per player, then the two pairs they draw with
    Unk802DAA84Obj* mpUnkE0;      // at 0xE0
    Unk802DAA84Obj* mpUnkE4;      // at 0xE4
    Unk802DAA84Obj* mpUnkE8[2];   // at 0xE8
    Unk802DAA84Obj* mpUnkF0[2];   // at 0xF0
    void* mpUnkF8;        // at 0xF8
    f32 mUnkFC;          // at 0xFC
    void* mpUnk100;       // at 0x100
    void* mpUnk104;       // at 0x104
    u8 unk108[0x1FC - 0x108]; // at 0x108
    f32 mUnk1FC;         // at 0x1FC
    f32 mUnk200;         // at 0x200
    f32 mUnk204;         // at 0x204
    u8 unk208[0x3CC - 0x208]; // at 0x208
    f32 mUnk3CC;         // at 0x3CC
    u8 unk3D0[0x3D4 - 0x3D0]; // at 0x3D0
    s32 mUnk3D4;         // at 0x3D4
    u8 unk3D8[0x3E0 - 0x3D8]; // at 0x3D8
    u16 mUnk3E0;         // at 0x3E0
    u8 unk3E2[0x3E8 - 0x3E2]; // at 0x3E2
    f32 mUnk3E8;         // at 0x3E8
    f32 mUnk3EC;         // at 0x3EC
    f32 mUnk3F0;         // at 0x3F0
    f32 mUnk3F4;         // at 0x3F4
    f32 mUnk3F8;         // at 0x3F8
    f32 mUnk3FC;         // at 0x3FC
    f32 mUnk400;         // at 0x400
    f32 mUnk404;         // at 0x404
    f32 mUnk408;         // at 0x408
    f32 mUnk40C;         // at 0x40C
    f32 mUnk410;         // at 0x410
    f32 mUnk414;         // at 0x414
    f32 mUnk418;         // at 0x418
    f32 mUnk41C;         // at 0x41C
    f32 mUnk420;         // at 0x420
    f32 mUnk424;         // at 0x424
    f32 mUnk428;         // at 0x428
    f32 mUnk42C;         // at 0x42C
    f32 mUnk430;         // at 0x430
    f32 mUnk434;         // at 0x434
    f32 mUnk438;         // at 0x438
};

/**
 * @brief Animation object driven by the state machine
 */
struct Unk802DB098Anim {
    u8 pad00[0x04];        // at 0x00
    s32 unk04;             // at 0x04
    s32 unk08;             // at 0x08
    s32 unk0C;             // at 0x0C
    s32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    s32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20];  // at 0x20
    s32 unk24;             // at 0x24
    u8 pad28[0x44 - 0x28];  // at 0x28
    s32 unk44;             // at 0x44
};

/**
 * @brief Input object of the state machine
 */
struct Unk802DB098Input {
    s32 unk00;             // at 0x00
    u8 pad04[0x14 - 0x04];  // at 0x04
    f32 unk14;             // at 0x14
    u8 pad18[0x1C - 0x18];  // at 0x18
    f32 unk1C;             // at 0x1C
};

/**
 * @brief Object with the fields written by the state machine
 */
struct Unk802DB098Data {
    u8 pad00[0x174];       // at 0x00
    s32 unk174;            // at 0x174
    u8 pad178[0x25C - 0x178]; // at 0x178
    f32 unk25C;            // at 0x25C
    u8 pad260[0x264 - 0x260]; // at 0x260
    f32 unk264;            // at 0x264
    u8 pad268[0x26C - 0x268]; // at 0x268
    f32 unk26C;            // at 0x26C
};

/**
 * @brief Object with a float field read by the state machine
 */
struct Unk802DB098Float {
    u8 pad00[0x68];  // at 0x00
    f32 unk68;       // at 0x68
};

/**
 * @brief Object with a byte field read by the state machine
 */
struct Unk802DB098Byte {
    u8 pad00[0x340];  // at 0x00
    u8 unk340;        // at 0x340
};

extern "C" void fn_80306BD4(void* pObj);
extern "C" void fn_80305A50(void* pObj);
extern "C" void fn_80305900(void* pObj, f32 value);

/**
 * @brief Chain objects reached through lbl_804BF958
 */
struct Unk802DB700ChainA {
    u8 pad00[0x9C];  // at 0x00
    void* unk9C;     // at 0x9C
};
struct Unk802DB700ChainB {
    u8 pad00[0x434];  // at 0x00
    void* unk434;     // at 0x434
};
struct Unk802DB700ChainC {
    u8 pad00[0x1C8];  // at 0x00
    u32 unk1C8;       // at 0x1C8
};
struct Unk802DB700ChainD {
    u8 pad00[0xAC];  // at 0x00
    void* unkAC;     // at 0xAC
};
struct Unk802DB700ChainE {
    u8 pad00[0xD0];  // at 0x00
    f32 unkD0;       // at 0xD0
};

extern "C" void fn_801C0F28(void* pObjA, void* pObjB, f32 value);

/**
 * @brief Wraps an angle into the [-pi, pi] range
 *
 * @param value Angle in radians
 * @return Wrapped angle
 */
static inline f32 WrapAngle(f32 value) {
    while (value > 1.0f) {
        value -= 2.0f;
    }
    while (value < -1.0f) {
        value += 2.0f;
    }
    return value;
}

/**
 * @brief Interpolates between two angles along the shortest arc
 *
 * @param target Target angle
 * @param current Current angle
 * @param t Interpolation factor
 * @return Interpolated angle
 */
static inline f32 InterpAngle(f32 target, f32 current, f32 t) {
    return WrapAngle(t * WrapAngle(target - current) + current);
}

/**
 * @brief Interpolates a three-float vector
 *
 * @param pDst Destination vector
 * @param pSrc Source vector
 * @param t Interpolation factor
 */
static inline void InterpVec(f32* pDst, const f32* pSrc, f32 t) {
    if (t == 0.0f) {
        return;
    }
    if (t == 1.0f) {
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
    } else {
        pDst[0] += t * (pSrc[0] - pDst[0]);
        pDst[1] += t * (pSrc[1] - pDst[1]);
        pDst[2] += t * (pSrc[2] - pDst[2]);
    }
}

/**
 * @brief Resets an animation to the given id
 */
static inline void ResetAnim(Unk802DB098Anim* pAnim, s32 id) {
    pAnim->unk44 = pAnim->unk04;
    pAnim->unk10 = -1;
    pAnim->unk0C = -1;
    pAnim->unk18 = 0.0f;
    pAnim->unk14 = 0.0f;
    pAnim->unk1C = 0;
    pAnim->unk08 = id;
    pAnim->unk04 = id;
}

/**
 * @brief Calls the per-frame update of every object of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DC1C4(Unk802DAA84* pObj) {
    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnkE8[i]->vf11();
    }

    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnkF0[i]->vf11();
    }

    pObj->mpUnkE0->vf11();
    pObj->mpUnkE4->vf11();
}

/**
 * @brief Updates the effect pairs of the scene object
 *
 * @param pX Object holding the effect table
 * @param pY Scene object
 * @param flag Whether the paired effects are checked
 */
extern "C" void fn_802DBEE8(u8* pX, u8* pY, s32 flag) {
    s32 i;
    Unk802DAA84Obj* pE0 = *(Unk802DAA84Obj**)(pY + 0xE0);


    for (i = 0; i < 2; i++) {
        Unk802DAA84Obj* pObj = *(Unk802DAA84Obj**)(pX + i * 4 + 0xE8);

        if (pObj->vf13() != 0) {
            fn_802D0C84(reinterpret_cast<Unk802CF94C*>(pObj), 0);

            s32 kind = 2;
            // TODO(fork): fixed offset kept: mUnk148 is an f32 here, and
            // comparing it makes MWCC use fcmpr where retail tests the word
            if (*(s32*)((u8*)pObj + 0x148) == 0) {
                kind = 1;
            }

            u8* p154 = *(u8**)((u8*)pObj + 0x154);

            if (flag != 0) {
                for (s32 j = 0; j < 2; j++) {
                    Unk802DAA84Obj* pOther =
                        *(Unk802DAA84Obj**)(pY + j * 4 + 0xE8);

                    if (pOther->vf13() == 0) {
                        continue;
                    }

                    fn_802D0C84(reinterpret_cast<Unk802CF94C*>(pOther), 0);

                    if (fn_801C01C8(p154,
                                    *(void**)((u8*)pOther + 0x154),
                                    0.5f) != 1) {
                        continue;
                    }

                    pObj->vf18(pOther);
                    pOther->vf18(pObj);
                }
            }

            if (*(s32*)(*(u8**)(pY + 0xD0) + 0x0) == 3 &&
                *(s32*)((u8*)pObj + 0x3E0) == 0) {
                if (fn_801C01C8(
                        p154, *(void**)(*(u8**)(pY + 0xD0) + 0x20),
                        0.0f) == 1) {
                    (*(Unk802DAA84Obj**)(pX + i * 4 + 0xE8))->vf12(8);
                }
            }

            s32 e0 = *(s32*)((u8*)pObj + 0x3E0);
            Unk802DAA84Effect* pEffect = pE0->mpUnk270;

            if (e0 == 0) {
                f32 f = pE0->mUnk14C;

                pEffect->mUnk4 = 1;
                pEffect->mUnk44 = f;

                if ((pEffect->mUnk0 & 1) == 0) {
                    pEffect->mUnk1C = f;
                    pEffect->mUnk18 = f;
                    pEffect->mUnk14 = f;
                }

                Unk802DAA84Effect* pEffect2 = pE0->mpUnk270;

                pEffect2->mUnk60 = 2;
                pEffect2->mpUnk40->mUnk8 = 2;

                if (fn_801C01C8(p154, pEffect, 1.0f) == 1) {
                    (*(Unk802DAA84Obj**)(pX + i * 4 + 0xE8))->vf12(4);
                    pE0->vf12(kind);
                }
            }

            f32 f2 = pE0->mUnk148;
            Unk802DAA84Effect* pEffect3 = pE0->mpUnk270;

            pEffect3->mUnk4 = 1;
            pEffect3->mUnk44 = f2;

            if ((pEffect3->mUnk0 & 1) == 0) {
                pEffect3->mUnk1C = f2;
                pEffect3->mUnk18 = f2;
                pEffect3->mUnk14 = f2;
            }

            Unk802DAA84Effect* pEffect4 = pE0->mpUnk270;

            pEffect4->mUnk60 = 0;
            pEffect4->mpUnk40->mUnk8 = 0;

            fn_801C01C8(pEffect, p154, 0.0f);

            if (*(s32*)((u8*)pObj + 0x3E0) == 0) {
                for (s32 k = 0; k < 2; k++) {
                    void* pArg = *(void**)(*(u8**)(pY + 0xE4) + k * 4 + 0x4F8);

                    if (fn_801C01C8(p154, pArg, 1.0f) == 1) {
                        (*(Unk802DAA84Obj**)(pX + i * 4 + 0xE8))->vf12(0x10);
                        (*(Unk802DAA84Obj**)(pY + 0xE4))->vf12(kind);
                    }
                }
            }

            fn_801C0FF4(*(void**)(*(u8**)(pY + 0xE4) + 0x4F4), p154,
                        0.0f);
        }


    }
}

/**
 * @brief Prepares the scene object for the next view
 *
 * @param pObj Scene object
 * @param pArg Second preparation parameter
 */
extern "C" void fn_802DBE4C(Unk802DAA84* pObj, void* pArg) {
    fn_802D0C84(reinterpret_cast<Unk802CF94C*>(pObj->mpUnkE8[1]), 1);
    fn_802D0C84(reinterpret_cast<Unk802CF94C*>(pObj->mpUnkE8[0]), 1);

    Unk802DAA84Obj* pE0 = pObj->mpUnkE0;
    f32 scale = pE0->mUnk148;
    Unk802DAA84Effect* pEffect = pE0->mpUnk270;

    pEffect->mUnk4 = 1;
    pEffect->mUnk44 = scale;

    if ((pEffect->mUnk0 & 1) == 0) {
        pEffect->mUnk1C = scale;
        pEffect->mUnk18 = scale;
        pEffect->mUnk14 = scale;
    }

    Unk802DAA84Effect* pEffect2 = pE0->mpUnk270;

    pEffect2->mUnk60 = 0;
    pEffect2->mpUnk40->mUnk8 = 0;

    fn_802DFFE4(pArg, pObj);
}

/**
 * @brief Updates the effects and models of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DBC2C(Unk802DAA84* pObj) {
    Unk802DAA84Obj* pE0 = pObj->mpUnkE0;
    f32 scale = pE0->mUnk148;
    Unk802DAA84Effect* pEffect = pE0->mpUnk270;

    pEffect->mUnk4 = 1;
    pEffect->mUnk44 = scale;

    if ((pEffect->mUnk0 & 1) == 0) {
        pEffect->mUnk1C = scale;
        pEffect->mUnk18 = scale;
        pEffect->mUnk14 = scale;
    }

    Unk802DAA84Effect* pEffect2 = pE0->mpUnk270;

    pEffect2->mUnk60 = 0;
    pEffect2->mpUnk40->mUnk8 = 0;

    pE0 = pObj->mpUnkE0;
    Unk802DAA84Effect* pEffect3 = pE0->mpUnk270;

    fn_802D0C84(reinterpret_cast<Unk802CF94C*>(pObj->mpUnkE8[1]), 1);
    fn_802D0C84(reinterpret_cast<Unk802CF94C*>(pObj->mpUnkE8[0]), 1);

    if (pObj->mpUnkD0->mUnk0 == 4) {
        if (fn_801C01C8(pEffect3, pObj->mpUnkD0->mpUnk20,
                       0.0f) != 1) {
            pObj->mpUnkD0->mUnk4 = 3;
        }
    }

    if (0.0f == pObj->mUnk3CC) {
        fn_801C01C8(pObj->mpUnkE8[1]->mpUnk154, pObj->mpUnkE8[0]->mpUnk154,
                    0.5f);
    }

    fn_801C0F28(pObj->mpUnkF0[1]->mpUnk17C, pObj->mpUnkF0[0]->mpUnk17C,
                0.5f);

    for (s32 i = 0; i < 2; i++) {
        Unk802DAA84Obj* pE8 = pObj->mpUnkE8[i];
        void* pModel = pE8->mpUnk154;

        fn_801C0FF4(pObj->mpUnkE4->mpUnk4F4, pModel, 0.0f);
        fn_801C01C8(pEffect3, pModel, 0.0f);

        for (s32 j = 0; j < 2; j++) {
            fn_801C0FF4(pObj->mpUnkF0[j]->mpUnk17C, pModel, 0.0f);
        }
    }

    for (s32 i = 0; i < 2; i++) {
        fn_801C0F28(pObj->mpUnkE4->mpUnk4F4, pObj->mpUnkF0[i]->mpUnk17C,
                    0.0f);
        fn_801C0FF4(pObj->mpUnkF0[i]->mpUnk17C, pEffect3, 1.0f);
    }

    pE0 = pObj->mpUnkE0;
    f32 scale2 = 0.6f * pE0->mUnk148;
    Unk802DAA84Effect* pEffect4 = pE0->mpUnk270;

    pEffect4->mUnk4 = 1;
    pEffect4->mUnk44 = scale2;

    if ((pEffect4->mUnk0 & 1) == 0) {
        pEffect4->mUnk1C = scale2;
        pEffect4->mUnk18 = scale2;
        pEffect4->mUnk14 = scale2;
    }

    Unk802DAA84Effect* pEffect5 = pE0->mpUnk270;

    pEffect5->mUnk60 = 1;
    f32 value = 0.0f;
    pEffect5->mpUnk40->mUnk8 = 1;

    fn_801C0FF4(pObj->mpUnkE4->mpUnk4F4, pObj->mpUnkE0->mpUnk270, value);
}

/**
 * @brief Computes the scale of the object from both of its models
 *
 * @param pObj Scene object
 */
extern "C" f32 fn_802DBC14(Unk802DAA84* pObj) {
    f32 scaleF4 = pObj->mpUnkF0[1]->mUnk190;
    f32 scaleF0 = pObj->mpUnkF0[0]->mUnk190;

    return scaleF0 * scaleF4;
}

/**
 * @brief Runs the second animation state machine of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DB700(Unk802DAA84* pObj) {
    f32 step = lbl_804BDC30;
    s32 mode = pObj->mUnk54;

    pObj->mUnk64 = pObj->mUnk60;

    if (mode != -1) {
        if (mode != pObj->mUnk50) {
            pObj->mUnk58 = pObj->mUnk50;
            pObj->mUnk50 = mode;
        }
        pObj->mUnk54 = -1;
    }

    s32 state = pObj->mUnk50;
    if (state != pObj->mUnk58) {
        pObj->mUnk5C = pObj->mUnk58;
        pObj->mUnk64 = 0.0f;
        pObj->mUnk60 = 0.0f;
        pObj->mUnk68 = 0;
    } else {
        pObj->mUnk60 += step;
    }

    f32 timer = pObj->mUnk60;
    pObj->mUnk58 = pObj->mUnk50;

    Unk802DB098Anim* pAnim;

    switch (state) {
    case 1:
        if (timer == 0.0f) {
            pObj->mUnk80 = -1;
            pObj->mUnk7C = -1;
            pObj->mUnk88 = 0.0f;
            pObj->mUnk84 = 0.0f;
            pObj->mUnk8C = 0;
            pObj->mUnk78 = 0x0E;
            pObj->mUnk74 = 0x0E;
            return;
        }
        pAnim = (Unk802DB098Anim*)pObj->mpUnkF8;
        if (pAnim->unk24 == 2) {
            pObj->mUnk80 = -1;
            pObj->mUnk7C = -1;
            pObj->mUnk88 = 0.0f;
            pObj->mUnk84 = 0.0f;
            pObj->mUnk8C = 0;
            pObj->mUnk78 = 6;
            pObj->mUnk74 = 6;
            pObj->mUnk70 = 3;
        }
        return;
    case 2:
        if (timer == 0.0f) {
            pObj->mUnk80 = -1;
            pObj->mUnk7C = -1;
            pObj->mUnk88 = 0.0f;
            pObj->mUnk84 = 0.0f;
            pObj->mUnk8C = 0;
            pObj->mUnk78 = 6;
            pObj->mUnk74 = 6;
            pObj->mUnk70 = 2;
            fn_802DD00C(reinterpret_cast<UnkBoxer*>(pObj));
            return;
        }
        {
            Unk802DB700ChainA* pA = (Unk802DB700ChainA*)lbl_804BF958;
            Unk802DB700ChainB* pB = (Unk802DB700ChainB*)pA->unk9C;
            Unk802DB700ChainC* pC = (Unk802DB700ChainC*)pB->unk434;
            u32 flags = pC->unk1C8;
            if (flags & 4) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0A);
                return;
            }
            if (flags & 2) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
                return;
            }
            return;
        }
    case 3:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 1;
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
        pObj->mUnk78 = 1;
        return;
    case 4:
    case 5:
        if (timer == 0.0f) {
            if (state == 4) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
                pObj->mUnk78 = 1;
                pObj->mUnk70 = 0;
            } else {
                if (pObj->mUnk74 == 4) {
                    pObj->mUnk70 = 2;
                } else {
                    pObj->mUnk70 = 1;
                }
            }
        }
        {
            Unk802DB700ChainD* pD = (Unk802DB700ChainD*)lbl_804BF958;
            Unk802DB700ChainE* pE = (Unk802DB700ChainE*)pD->unkAC;
            fn_80305900(pObj->mpUnkD8, pE->unkD0);
            return;
        }
    case 6:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 1;
        return;
    case 7:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 2;
        pObj->mUnk80 = -1;
        pObj->mUnk7C = -1;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
        pObj->mUnk78 = 9;
        pObj->mUnk74 = 9;
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
        return;
    case 8:
    case 9:
        if (timer == 0.0f) {
            if (pObj->mUnk5C == 7) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0D);
            } else {
                pObj->mUnk80 = -1;
                pObj->mUnk7C = -1;
                pObj->mUnk88 = 0.0f;
                pObj->mUnk84 = 0.0f;
                pObj->mUnk8C = 0;
                pObj->mUnk78 = 0x0E;
                pObj->mUnk74 = 0x0E;
            }
            pObj->mUnk70 = 3;
            return;
        }
        pAnim = (Unk802DB098Anim*)pObj->mpUnkF8;
        if (pAnim->unk24 == 2) {
            pObj->mUnk78 = 6;
            ResetAnim(pAnim, 0x0D);
        }
        return;
    case 10:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 5;
        pObj->mUnk78 = 0x0A;
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
        return;
    case 11:
    case 12: {
        if (timer != 0.0f) {
            return;
        }
        s32 id = 0x0C;
        pObj->mUnk70 = 2;
        if (state == 0x0B) {
            id = 0x0B;
        }
        pObj->mUnk80 = -1;
        pObj->mUnk7C = -1;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
        pObj->mUnk78 = id;
        pObj->mUnk74 = id;
        return;
    }
    case 13:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 1;
        return;
    case 14:
        if (timer != 0.0f) {
            return;
        }
        pObj->mUnk70 = 2;
        pObj->mUnk80 = -1;
        pObj->mUnk7C = -1;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
        pObj->mUnk78 = 0x0D;
        pObj->mUnk74 = 0x0D;
        return;
    default:
        return;
    }
}

/**
 * @brief Runs the animation state machine of the scene object
 *
 * @param pObj Scene object
 */
// TODO(fork): 98.30% registers: the 0x74/0x7C loads, the blend's float
// registers and case 12's 0.0f register still differ; the blend's instruction
// order needs the two-statement `blend +=` form, which scores one lower.
extern "C" void fn_802DB098(Unk802DAA84* pObj) {
    f32 step = lbl_804BDC30;
    s32 flag = 1;
    s32 mode = pObj->mUnk78;

    pObj->mUnk88 = pObj->mUnk84;

    if (mode != -1) {
        if (mode != pObj->mUnk74) {
            pObj->mUnk7C = pObj->mUnk74;
            pObj->mUnk74 = mode;
        }
        pObj->mUnk78 = -1;
    }

    if (pObj->mUnk74 != pObj->mUnk7C) {
        pObj->mUnk80 = pObj->mUnk7C;
        pObj->mUnk88 = 0.0f;
        pObj->mUnk84 = 0.0f;
        pObj->mUnk8C = 0;
    } else {
        pObj->mUnk84 += step;
    }

    f32 timer = pObj->mUnk84;
    pObj->mUnk7C = pObj->mUnk74;

    if (timer == 0.0f) {
        pObj->mpUnkE0->mUnk44 &= ~0x10;
        pObj->mpUnkE4->mUnk44 &= ~0x10;
        pObj->mpUnkE8[0]->mUnk44 &= ~0x10;
        pObj->mpUnkE8[1]->mUnk44 &= ~0x10;
        pObj->mpUnkE0->mUnk44 &= ~0x40;
        pObj->mpUnkE4->mUnk44 &= ~0x40;
        pObj->mpUnkE8[0]->mUnk44 &= ~0x40;
        pObj->mpUnkE8[1]->mUnk44 &= ~0x40;
    }

    if (pObj->mUnk74 == 1 || pObj->mUnk74 == 6) {
        if (fn_802D98BC(pObj, 0x10)) {
            s32 idx = pObj->mUnk3D4;
            Unk802DAA84Obj* pSub = pObj->mpUnkE8[idx];

            if (pSub->mUnk2F4 != 5) {
                ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 8);
            }
        }
    }

    switch (pObj->mUnk74) {
    case 1:
    case 6:
        if (pObj->mUnk80 == 2 || pObj->mUnk80 == 4 || pObj->mUnk80 == 5) {
            flag = 0;
        }
        if (fn_802D98BC(pObj, 0x1C)) {
            fn_80305BE8(pObj->mpUnkD4, 7, -1.0f);
        } else if (fn_802D98BC(pObj, 0x1D)) {
            fn_80305BE8(pObj->mpUnkD4, 8, -1.0f);
        }
        break;
    case 2: {
        flag = 0;
        if (timer == 0.0f) {
            ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
            fn_80306BD4(pObj->mpUnkDC);
        }
        Unk802DB098Input* pInput = (Unk802DB098Input*)pObj->mpUnkD8;
        if (pInput->unk00 == 1) {
            pObj->mUnk78 = 4;
            break;
        }
        f32 blend = pObj->mUnk1FC * (1.0f - pInput->unk1C) + pObj->mUnk200 * pInput->unk1C;
        f32 limit = pObj->mUnk204 * blend;
        if (timer >= (f32)pObj->mUnk3E0 * blend) {
            if (pObj->mUnk94 == 1 || pObj->mUnk94 == 6) {
                pObj->mUnk98 = 5;
            }
        }
        if (timer >= (f32)pObj->mUnk3E0 * limit) {
            if (pObj->mUnk94 == 1) {
                pObj->mUnk98 = 6;
            }
        }
        if (timer >= (f32)pObj->mUnk3E0) {
            if (pObj->mUnk80 == 0xA) {
                pObj->mUnk78 = 0xA;
                break;
            }
            pObj->mUnk98 = 5;
            pObj->mUnk78 = 1;
            break;
        }
        break;
    }
    case 4: {
        if (timer == 0.0f) {
            ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0C);
            Unk802DB098Input* pInput = (Unk802DB098Input*)pObj->mpUnkD8;
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->mpUnkC4;
            pData->unk264 = pInput->unk14;
            pData->unk174 = 1;
            pObj->mUnk98 = 2;
            pObj->mUnk70 = 4;
        }
        if (((Unk802DB098Input*)pObj->mpUnkD8)->unk00 == 2) {
            pObj->mUnk78 = 5;
        }
        flag = 0;
        break;
    }
    case 5: {
        if (timer == 0.0f) {
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->mpUnkC4;
            pObj->mUnk98 = 3;
            pData->unk26C = 1.0f;
            pData->unk174 = 3;
        }
        if (fn_802D98BC(pObj, 0x0C)) {
            pObj->mUnk98 = 5;
            fn_80300268(pObj->mpUnkF0[0], 1);
            fn_80300268(pObj->mpUnkF0[1], 1);
            pObj->mUnk78 = 1;
            fn_80305A50(pObj->mpUnkD8);
            Unk802DB098Data* pData = (Unk802DB098Data*)pObj->mpUnkC4;
            pData->unk25C = 1.0f;
            pData->unk174 = 0;
        }
        flag = 0;
        break;
    }
    case 9:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 5);
        break;
    case 10:
        break;
    case 11:
        if (timer != 0.0f && ((Unk802DB098Byte*)pObj->mpUnk104)->unk340 == 0) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 6);
        break;
    case 12: {
        if (timer != 0.0f) {
            bool isZero = ((Unk802DB098Float*)pObj->mpUnk100)->unk68 == 0.0f;
            if (!isZero) {
                break;
            }
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 7);
        break;
    }
    case 13:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 9);
        break;
    case 14:
        if (timer != 0.0f) {
            break;
        }
        ResetAnim((Unk802DB098Anim*)pObj->mpUnkF8, 0x0B);
        break;
    default:
        break;
    }

    if (timer == 0.0f && flag) {
        pObj->mUnk98 = 7;
    }
}

/**
 * @brief Interpolates the pose of the scene object
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DAA84(Unk802DAA84* pObj) {
    const UnkBoxPoseData* pPose = &sPose0;
    if (pObj->mUnk50 == 0xA && pObj->mUnk14 == 2) {
        pPose = &sPose1;
    }

    f32 t = 0.1f;

    InterpVec(&pObj->mUnk3E8, &pPose->mVec[0].x, t);

    InterpVec(&pObj->mUnk3F4, &pPose->mVec[1].x, t);

    InterpVec(&pObj->mUnk400, &pPose->mVec[2].x, t);

    InterpVec(&pObj->mUnk40C, &pPose->mVec[3].x, t);

    pObj->mUnk418 = InterpAngle(pPose->mAngle[0], pObj->mUnk418, t);
    pObj->mUnk41C = InterpAngle(pPose->mAngle[1], pObj->mUnk41C, t);
    pObj->mUnk420 = InterpAngle(pPose->mAngle[2], pObj->mUnk420, t);
    pObj->mUnk424 = InterpAngle(pPose->mAngle[3], pObj->mUnk424, t);
    pObj->mUnk428 = InterpAngle(pPose->mAngle[4], pObj->mUnk428, t);
    pObj->mUnk42C = InterpAngle(pPose->mAngle[5], pObj->mUnk42C, t);
    pObj->mUnk430 = InterpAngle(pPose->mAngle[6], pObj->mUnk430, t);
    pObj->mUnk434 = InterpAngle(pPose->mAngle[7], pObj->mUnk434, t);
    pObj->mUnk438 = InterpAngle(pPose->mAngle[8], pObj->mUnk438, t);
}

// ---- 0x802DC27C ----
// Extern Functions
extern "C" void fn_802E5ABC(void* pObj);

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DC27C {
    u8 pad00[0xBC];   // at 0x00
    void* unkBC;      // at 0xBC
};

/**
 * @brief Object with a vtable after a data prefix
 */
struct Unk802DC458Base {
    u8 pad_00[0x144];  // at 0x0
};

/**
 * @brief Object of the boxing scene with a virtual method at 0x28
 */
class Unk802DC458Child : public Unk802DC458Base {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(f32 value); // at 0x24
    virtual void v28(); // at 0x28
    virtual void v2C(); // at 0x2C
    virtual void v30(); // at 0x30
};

/**
 * @brief Holder of the boxing scene objects
 */
struct Unk802DC458Obj {
    u8 pad_00[0xE0];               // at 0x0
    Unk802DC458Child* field_E0;    // at 0xE0
    Unk802DC458Child* field_E4;    // at 0xE4
    Unk802DC458Child* field_E8[2]; // at 0xE8
    Unk802DC458Child* field_F0[2]; // at 0xF0
};

// Extern Functions
extern "C" void fn_80302C38(void* pObj);
extern "C" void fn_803053C8(void* p1, void* p2, void* p3, void* p4, int p5);

// Extern Data

/**
 * @brief Object referenced by the scene object at 0xD0
 */
struct Unk802DC27CD0 {
    s32 field_00;   // at 0x00
    u8 pad04[0xC];  // at 0x04
    f32 field_10;   // at 0x10
    u8 pad14[0x38]; // at 0x14
    u8 field_4C;    // at 0x4C

    // fabricated
    f32 GetField10() const {
        return field_10;
    }
};

/**
 * @brief Scene object driven by this unit
 */
struct Unk802DC27CObj {
    u8 pad00[0xC4];                 // at 0x00
    void* field_C4;                 // at 0xC4
    u8 padC8[0x8];                  // at 0xC8
    Unk802DC27CD0* field_D0;        // at 0xD0
    u8 padD4[0xC];                  // at 0xD4
    Unk802DC458Child* field_E0;     // at 0xE0
    Unk802DC458Child* field_E4;     // at 0xE4
    Unk802DC458Child* field_E8[2];  // at 0xE8
    Unk802DC458Child* field_F0[2];  // at 0xF0
    u8 padF8[0x4];                  // at 0xF8
    void* field_FC;                 // at 0xFC
    u8 pad100[0x2E2];               // at 0x100
    u8 field_3E2;                   // at 0x3E2
};

// Extern Functions
extern "C" void fn_802E4BDC(void* pObj);
extern "C" void fn_80306B30(void* pObj, int index, int value);

// Extern Data
extern const f32 lbl_804BE8D0;

/**
 * @brief Inner object of lbl_804BF958
 */
struct Unk802DC864MgrInner {
    u8 pad00[0x1C];  // at 0x00
    s32 field_1C;    // at 0x1C
};

/**
 * @brief Object pointed at by lbl_804BF958
 */
struct Unk802DC864Mgr {
    u8 pad00[0xB0];                    // at 0x00
    Unk802DC864MgrInner* field_B0;    // at 0xB0
    Unk802F4F40Local* field_B4;       // at 0xB4
};

/**
 * @brief Object with a vtable after a data prefix, with extra fields
 */
class Unk802DC864Child : public Unk802DC458Child {
public:
    u8 pad_148[0x390];  // at 0x148
    s32 field_4D8;      // at 0x4D8
};

/**
 * @brief Resets the scene objects of this unit
 *
 * @param pObj Scene object
 */
void UnkBoxer::unk1C() {
    if (((Unk802DC864Mgr*)lbl_804BF958)->field_B0->field_1C == 1) {
        return;
    }

    fn_802CF94C(reinterpret_cast<Unk802CF94CAnim*>(mpAction));
    fn_802E4BDC(mpGlove);

    reinterpret_cast<Unk802DC864Child*>(mpTorso)->v1C();
    for (int i = 0; i < 2; i++) {
        if (reinterpret_cast<Unk802DC864Child*>(mpArms[i])->field_4D8 == 2) {
            fn_80306B30(mpGuard, i, mUnk3C8++);
        }
        reinterpret_cast<Unk802DC864Child*>(mpArms[i])->v1C();
    }
    reinterpret_cast<Unk802DC864Child*>(mpHead)->v1C();
    for (int i = 0; i < 2; i++) {
        reinterpret_cast<Unk802DC864Child*>(mpLegs[i])->v1C();
    }

    f32 f = -lbl_804BE8D0;
    for (int i = 0; i < 2; i++) {
        reinterpret_cast<Unk802DC864Child*>(mpArms[i])->v24(f);
    }
    for (int i = 0; i < 2; i++) {
        reinterpret_cast<Unk802DC864Child*>(mpLegs[i])->v24(f);
    }
    reinterpret_cast<Unk802DC864Child*>(mpTorso)->v24(f);
    reinterpret_cast<Unk802DC864Child*>(mpHead)->v24(f);

    mUnk3E2 = 0;
}

// Extern Functions
extern "C" void fn_803030DC(void* pObj);
extern "C" void fn_80305CC4(void* pObj, BOOL isMoving, BOOL isReset);
extern "C" void fn_802F65E8(Unk80311040Owner* pObj);
extern "C" void fn_802DA2C8(UnkBoxer* pObj);

/**
 * @brief Updates the boxer's pose and the camera against its partner
 *
 * @param pObj Boxer
 */
void UnkBoxer::unk20() {
    UnkBoxer* pObj = this;
    if (((Unk802DC864Mgr*)lbl_804BF958)->field_B0->field_1C == 1) {
        return;
    }

    fn_803030DC(pObj->mpRoot);

    pObj->mpTorso->unk20();
    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk20();
    }
    pObj->mpHead->unk20();
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk20();
    }

    nw4r::math::VEC3 vDir;
    nw4r::math::VEC3Sub(&vDir, &pObj->mpArms[0]->mpHolder->mPos,
                        &pObj->mpArms[1]->mpHolder->mPos);

    nw4r::math::VEC3 vCol2;
    nw4r::math::VEC3 vCol1;
    MTX34GetColumnInline(&pObj->mMtx, 1, &vCol1);
    MTX34GetColumnInline(&pObj->mMtx, 2, &vCol2);

    LimitOnAxisInline(&vDir, &vDir, &vCol2, 0.0f);

    f32 min;
    f32 max;
    max = pObj->mUnk1E0;
    min = pObj->mUnk1DC;
    f32 ratio = PSVECMag((const Vec*)&vDir);
    if (ratio <= min) {
        ratio = 0.0f;
    } else if (ratio >= max) {
        ratio = 1.0f;
    } else {
        ratio = (ratio - min) / (max - min);
    }

    f32 ratio2;
    f32 limit = pObj->mUnk1DC;
    pObj->mUnk108 = 1.0f - ratio;

    f32 dot = __fabsf(nw4r::math::VEC3Dot(&vCol1, &vDir));
    if (dot <= 0.5f) {
        ratio2 = 0.0f;
    } else if (dot >= limit) {
        ratio2 = 1.0f;
    } else {
        ratio2 = (dot - 0.5f) / (limit - 0.5f);
    }
    pObj->mUnk10C = pObj->mUnk108 * (1.0f - ratio2);

    int r4 = fn_802D98BC(pObj, 0x20);
    fn_80305CC4(
        pObj->mpCondition, r4,
        !((((Unk802DC864Mgr*)lbl_804BF958)->field_B4->mUnk44) & 1));

    pObj->mpUnkC0->mUnk400 = pObj->mpTorso->mUnk410;
    pObj->mpUnkC0->Update();

    fn_802E467C(pObj->mpGlove);
    fn_802E6A00(pObj->mpUnkBC);
    fn_802F65E8(pObj->mpUnkB4);

    if (pObj->mpUnk104 != NULL && pObj->mUnk14 == 2) {
        for (int i = 0; i < 2; i++) {
            PSMTXCopy(pObj->mpArms[i]->mMtx,
                      pObj->mpUnk104->mMtx[(u8)i]);
        }
        pObj->mpUnk104->mUnk330 = pObj->mpPartner->mpArm->mUnk38;
    }

    fn_802DA2C8(pObj);
}

/**
 * @brief Forwards the object held at offset 0xBC to fn_802E5ABC
 *
 * @param pObj Object to forward
 */
void UnkBoxer::unk24() {
    Unk802DC27C* pObj = reinterpret_cast<Unk802DC27C*>(this);
    fn_802E5ABC(pObj->unkBC);
}

/**
 * @brief Resets the boxing scene objects
 *
 * @param pObj Holder of the objects
 */
extern "C" void fn_802DC458(Unk802DC458Obj* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v28();
    }
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v28();
    }

    pObj->field_E4->v28();
    pObj->field_E0->v28();
}

/**
 * @brief Updates the scene object of this unit
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DC27C(Unk802DC27CObj* pObj) {
    u8 b = fn_802D98BC(pObj, 5);
    pObj->field_D0->field_4C = b;

    if (pObj->field_FC != 0) {
        f32 vec[3];
        PSMTXMultVec((const f32 (*)[4])((u8*)pObj->field_E0 + 0x108),
                     (const Vec*)lbl_8038FBFC, (Vec*)vec);
        fn_803053C8(pObj->field_D0, vec, (u8*)pObj + 0x11C,
                    (u8*)pObj + 0x14C, fn_802D98BC(pObj->field_FC, 0xE));

        int r4 = 0;
        if (pObj->field_D0->field_00 == 3 &&
            pObj->field_D0->GetField10() == 0.0f) {
            r4 = 1;
        }
        pObj->field_3E2 = (pObj->field_3E2 | r4) != 0;
    }

    fn_802DA574(reinterpret_cast<Unk802DA574*>(pObj));
    fn_80302C38(pObj->field_C4);

    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v30();
    }
    pObj->field_E4->v30();
    pObj->field_E0->v30();
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v30();
    }

    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v2C();
    }
    pObj->field_E4->v2C();
    pObj->field_E0->v2C();
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v2C();
    }
}

// ---- 0x802DCA18 ----
// Extern Functions
extern "C" void fn_802F69F0(Unk80311040Owner* pObj);
extern "C" void fn_802E51F8(IRPGrpModelCallback* pObj);

/**
 * @brief Destroys the objects this unit owns
 *
 * @param pObj Boxing stage
 */
extern "C" void fn_802DD1B8(RPBoxStage* pObj) {
    fn_802F69F0(pObj->mpB4);
    fn_802E51F8(pObj->mpB8);
}

// Extern Functions
extern "C" void fn_802F6928(void* pObj);
extern "C" void fn_80305A64(void* pObj);
extern "C" void fn_80305DE4(void* pObj);
extern "C" void fn_803044D0(void* pObj);
extern "C" void fn_803048C0(void* pObj);
extern "C" void fn_803055D8(void* pObj);
extern "C" void fn_80306BFC(void* pObj);

// Extern Data
extern f32 VEC3_ZERO__12RPUtlDohMath[3];

/**
 * @brief Resets one pair of a boxer's limb parts
 */
// fabricated
template <typename T>
static inline void ResetParts(T** ppParts) {
    for (int i = 0; i < 2; i++) {
        ppParts[i]->unk28();
    }
}

/**
 * @brief Resets the scene objects of this unit
 *
 * @param pObj Boxer
 */
extern "C" void fn_802DD00C(UnkBoxer* pObj) {
    fn_802F6928(pObj->mpUnkB4);
    fn_80305A64(pObj->mpStrength);
    fn_80305DE4(pObj->mpCondition);
    fn_803044D0(pObj->mpArm);
    fn_803048C0(pObj->mpUnkC8);

    UnkBoxAction* pAction = pObj->mpAction;
    pAction->mUnk08 = -1;
    pAction->mUnk10 = -1;
    pAction->mUnk0C = -1;
    pAction->mUnk18 = 0.0f;
    pAction->mUnk14 = 0.0f;
    pAction->mUnk1C = 0;
    pAction->mUnk08 = 0;
    pAction->mKind = 0;
    pAction->mUnk30 = -1;
    pAction->mUnk2C = -1;
    pAction->mUnk38 = 0.0f;
    pAction->mTimer = 0.0f;
    pAction->mUnk3C = 0;
    pAction->mUnk28 = 0;
    pAction->mStep = 0;
    pAction->mUnk4A = 0;
    pAction->mUnk48 = 0;
    pAction->mNumFrames = -1;
    pAction->mUnk54 = 0.0f;
    pAction->mUnk58 = 1.0f;

    fn_803055D8(pObj->mpPunch);
    fn_80306BFC(pObj->mpGuard);

    ResetParts(pObj->mpArms);
    ResetParts(pObj->mpLegs);
    pObj->mpTorso->unk28();
    pObj->mpHead->unk28();

    pObj->mUnk3E0 = 0;
    pObj->mUnk118 = 0.0f;
    pObj->mUnk1AC.x = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->mUnk1AC.y = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->mUnk1AC.z = VEC3_ZERO__12RPUtlDohMath[2];
    pObj->mUnk1B8 = 0.0f;
    pObj->mpUnk3E4 = NULL;
    pObj->mUnk10C = 0.0f;
    pObj->mUnk108 = 0.0f;
    pObj->mUnk3CC = 0.0f;
    pObj->mUnk3D0 = 0.0f;
    pObj->mUnk3D4 = 0;
    pObj->mUnk3DC = 0.0f;
    PSMTXIdentity(pObj->mUnk17C);
}

// Extern Functions
extern "C" s32 fn_802F5AB0(Unk80311040Owner* pObj);
extern "C" s32 fn_802CB9CC(void* pObj, s32 index);
extern "C" void fn_802F678C(Unk80311040Owner* pObj);
extern "C" void fn_803037E4(UnkBoxRoot* pRoot);
extern "C" void fn_80303828(UnkBoxRoot* pRoot);
extern "C" void fn_803048BC(void* pObj, UnkBoxer* pOwner);
extern "C" void fn_80306B64(UnkBoxGuard* pObj);
extern "C" void fn_80303DB4(UnkGloveArm* pArm, s32 index, f32 step);
extern "C" void fn_80303214(UnkBoxRoot* pRoot);
extern "C" void fn_802E5BB8(UnkBoxTrail* pTrail);

// Extern Data

/**
 * @brief One of the training mitts (fabricated view)
 */
struct RPBoxMittView {
    nw4r::math::MTX34 mMtx; // at 0x0
    u8 unk30[0x48 - 0x30];  // at 0x30
};

/**
 * @brief Training mitts held by the boxing scene (fabricated view)
 */
struct RPBoxMittsView {
    RPBoxMittView mMitts[2]; // at 0x0
    u8 unk90[0x1C8 - 0x90];  // at 0x90
    u32 mFlags;              // at 0x1C8
};

/**
 * @brief Mixes two values by a ratio
 */
// fabricated
static inline f32 LerpBy(f32 t, f32 from, f32 to) {
    return from * (1.0f - t) + to * t;
}

/**
 * @brief Moves the arms
 */
static inline void CalcArms(UnkBoxer* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk14();
    }
}

/**
 * @brief Moves the legs
 */
static inline void CalcLegs(UnkBoxer* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk14();
    }
}

/**
 * @brief Takes over the mitts' matrix
 */
static inline void CalcMtx(UnkBoxer* pObj) {
    RPBoxMittsView* pMitts = static_cast<RPBoxMittsView*>(
        static_cast<RPBoxScene*>(lbl_804BF958)->mp9C->unk434);
    RPBoxMittView* pMitt = &pMitts->mMitts[pObj->mNo];
    fn_803037E4(pObj->mpRoot);
    PSMTXConcat(pMitt->mMtx, pObj->mpRoot->mMtx4, pObj->mMtx);
    PSMTXInverse(pObj->mMtx, pObj->mUnk14C);
}

/**
 * @brief Raises the lean of the root to that of a leg
 */
static inline void Grow(UnkBoxRoot* pRoot, f32 value) {
    pRoot->mUnk1D0 = value > pRoot->mUnk1D0 ? value : pRoot->mUnk1D0;
}

/**
 * @brief Updates one boxer of the boxing scene
 *
 * @param pObj Boxer
 */
// TODO(fork): 99.7%: the step is loaded after 0.01f in retail, and case 1 of the
// switch keeps an empty branch.
void UnkBoxer::unk18() {
    UnkBoxer* pObj = this;
    if (static_cast<RPBoxScene*>(lbl_804BF958)->mpB0->mState.mState == EUnk802F6CD8State_Shake) {
        return;
    }

    if (pObj->unk3E3 == 1) {
        s8 controller = fn_802F5AB0(pObj->mpUnkB4);
        if (controller != -1) {
            EGG::CoreController* pCtrl =
                EGG::CoreControllerMgr::instance()->getNthController(controller);
            if (pCtrl->getReadLength() > 0) {
                EGG::CoreStatus* pStatus = pCtrl->getCoreStatus(0);
                if (pStatus->down(EGG::cCORE_BUTTON_1)) {
                    if (fn_802CB9CC(
                            static_cast<RPBoxScene*>(lbl_804BF958)->mpAC,
                            (u8)controller)) {
                        pObj->mLook.mFlags |= 0x400;
                    }
                }
            }
        }
    }

    if (pObj->unk3E3 != 0) {
        pObj->unk3E3--;
    }

    {
        RPBoxMittsView* pMitts = static_cast<RPBoxMittsView*>(
            static_cast<RPBoxScene*>(lbl_804BF958)->mp9C->unk434);

        if (pMitts->mFlags & 8) {
            CalcMtx(pObj);
            fn_80303828(pObj->mpRoot);

            pObj->mpTorso->unk14();
            CalcArms(pObj);
            pObj->mpHead->unk14();
            CalcLegs(pObj);
        }
    }

    fn_802F678C(pObj->mpUnkB4);
    fn_802DB700(reinterpret_cast<Unk802DAA84*>(pObj));
    fn_802DB098(reinterpret_cast<Unk802DAA84*>(pObj));
    fn_802DAA84(reinterpret_cast<Unk802DAA84*>(pObj));

    if (pObj->mpArms[0]->mUnk14C > pObj->mpArms[1]->mUnk14C) {
        pObj->mUnk3D4 = 0;
    } else {
        pObj->mUnk3D4 = 1;
    }

    f32 value;
    if (pObj->mpArms[pObj->mUnk3D4]->mState.mState == 3) {
        value = 2.0f + (1.0f -
                        LerpBy(pObj->mpArms[pObj->mUnk3D4]->mUnk158, 0.0f,
                             pObj->mpArms[pObj->mUnk3D4]->mUnk3C4));
    } else if (pObj->mpArms[pObj->mUnk3D4]->mUnk3D8 > 0.0f) {
        f32 t = pObj->mpArms[pObj->mUnk3D4]->mUnk3D8;
        f32 base = pObj->mpArms[pObj->mUnk3D4]->mUnk3C4;
        f32 top = pObj->mpArms[pObj->mUnk3D4]->mUnk3D0;
        value = base + LerpBy(t, top - base, 1.0f);
    } else {
        value = pObj->mpArms[pObj->mUnk3D4]->mUnk158;
    }

    pObj->mUnk3CC = value;
    pObj->mUnk3D0 = pObj->mpArms[pObj->mUnk3D4]->mUnk3D8;
    if (pObj->mUnk3CC == 0.0f) {
        pObj->mUnk3DC = GetFrameStep() + pObj->mUnk3DC;
    } else {
        pObj->mUnk3DC = 0.0f;
    }

    if (pObj->mUnk3CC > 0.0f) {
        if (pObj->mpArms[pObj->mUnk3D4]->mUnk2F4 != 5) {
            pObj->mUnk118 = 0.0f;
        }
    } else {
        pObj->mUnk118 = LerpBy(0.05f * GetFrameStep(), pObj->mUnk118, 1.0f);
    }

    if (fn_802D98BC(pObj, 0x11)) {
        s32 mode = pObj->mpArms[pObj->mUnk3D4]->mUnk3E0;
        if (!(mode != 3 && mode != 4)) {
            pObj->mUnk3C4 += 0.3f;
        }
    } else if (fn_802D98BC(pObj, 0x12)) {
        pObj->mUnk3C4 -= 0.6f;
    } else if (fn_802D98BC(pObj, 0x1B)) {
        pObj->mUnk3C4 -= 0.2f;
    } else {
        pObj->mUnk3C4 = LerpBy(0.01f * GetFrameStep(), pObj->mUnk3C4, 0.0f);
    }

    if (pObj->mUnk3C4 < -1.0f) {
        pObj->mUnk3C4 = -1.0f;
    } else if (pObj->mUnk3C4 > 1.0f) {
        pObj->mUnk3C4 = 1.0f;
    }

    fn_803048BC(pObj->mpUnkC8, pObj);

    CalcMtx(pObj);
    fn_80306B64(pObj->mpGuard);

    if (pObj->mpTorso->unk40(0)) {
        pObj->mUnk1AC.x = pObj->mpTorso->mUnkFC.x;
        pObj->mUnk1AC.y = pObj->mpTorso->mUnkFC.y;
        pObj->mUnk1AC.z = pObj->mpTorso->mUnkFC.z;
    } else if (pObj->mpHead->unk40(0)) {
        pObj->mUnk1AC.x = pObj->mpHead->mUnkFC.x;
        pObj->mUnk1AC.y = pObj->mpHead->mUnkFC.y;
        pObj->mUnk1AC.z = pObj->mpHead->mUnkFC.z;
    }

    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk18();
    }

    s32 index = 0;
    switch (pObj->mState74.mState) {
    case 1:
        break;
    case 10:
        index = 3;
        break;
    case 4:
        index = 2;
        break;
    case 6:
    case 7:
    case 8:
        index = 4;
        break;
    }

    fn_80303DB4(pObj->mpArm, index, pObj->mUnk118);

    for (int i = 0; i < 2; i++) {
        Grow(pObj->mpRoot, pObj->mpLegs[i]->mUnk198);
    }

    fn_80303214(pObj->mpRoot);

    pObj->mpTorso->unk18();
    pObj->mpHead->unk18();
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk18();
    }

    pObj->mpUnk3E4 = NULL;
    fn_802E5BB8(pObj->mpUnkBC);
}

// ---- 0x802DD1F0 ----
// Extern Functions
extern "C" void fn_802E5728(IRPGrpModelCallback* pObj);
extern "C" void fn_802E77B4(Unk802E5B24Obj* pObj);
extern "C" void fn_80305AA8(UnkBoxStrength* pObj);
extern "C" void fn_802F69F0(Unk80311040Owner* pObj);
extern "C" void fn_80303964(UnkBoxRoot* pRoot);
extern "C" void fn_803037E4(UnkBoxRoot* pRoot);
extern "C" void fn_80303828(UnkBoxRoot* pRoot);
extern "C" void fn_802E7550(UnkBoxTrail* pTrail);

// Extern Data

/**
 * @brief Creates the models and effects of the stage's two glove objects
 *
 * @param pObj Boxing stage
 */
void UnkBoxer::unk10() {
    RPBoxStage* pObj = reinterpret_cast<RPBoxStage*>(this);
    fn_802E5728(pObj->mpB8);
    fn_802E77B4(pObj->mpBC);
}

/**
 * @brief Resets the state of a boxer
 *
 * @param pObj Boxer
 */
// TODO(fork): 99.02% scheduling: the mpTorso load for the unk10 call lands one
// slot after the first state store instead of before it. Six read shapes (direct
// member read, locals at the call site and before the stores, a const alias, a
// const inline getter) all schedule it the same way; the limb loops match as
// CalcArms/CalcLegs calls and the pose record copies straight from sPose0.
void UnkBoxer::unk14() {
    UnkBoxer* pObj = this;
    pObj->mLook.mUnk1B = (s8)-1;
    pObj->mLook.mUnk1A = (s8)-1;
    pObj->mLook.mUnk1C = 0;
    pObj->mpPartner = NULL;
    pObj->mpUnk104 = NULL;
    pObj->mpUnk100 = NULL;
    pObj->mUnk2C = 0;
    pObj->mUnk20 = 0.0f;
    pObj->mUnk24 = -1.0f;
    pObj->mUnk28 = 0.0f;
    pObj->mUnk44 = 0;
    pObj->mUnk38 = 0.0f;
    pObj->mUnk3C = -1.0f;
    pObj->mUnk40 = 0.0f;

    fn_80305AA8(pObj->mpStrength);
    fn_802F69F0(pObj->mpUnkB4);
    fn_80303964(pObj->mpRoot);
    pObj->mpUnkC0->Reset();

    PSMTXIdentity(pObj->mMtx);
    PSMTXIdentity(pObj->mUnk14C);

    pObj->mState74.mPrevState = ERPBoxState_None;
    pObj->mState74.mLastState = ERPBoxState_None;
    pObj->mState74.mLastTimer = 0.0f;
    pObj->mState74.mTimer = 0.0f;
    pObj->mState74.mUnk18 = 0;
    pObj->mState74.mNextState = ERPBoxState_1;
    pObj->mState74.mState = ERPBoxState_1;
    pObj->mState50.mPrevState = ERPBoxState_None;
    pObj->mState50.mLastState = ERPBoxState_None;
    pObj->mState50.mLastTimer = 0.0f;
    pObj->mState50.mTimer = 0.0f;
    pObj->mState50.mUnk18 = 0;
    pObj->mState50.mNextState = ERPBoxState_0;
    pObj->mState50.mState = ERPBoxState_0;
    pObj->mState94.mPrevState = ERPBoxState_None;
    pObj->mState94.mLastState = ERPBoxState_None;
    pObj->mState94.mLastTimer = 0.0f;
    pObj->mState94.mTimer = 0.0f;
    pObj->mState94.mUnk18 = 0;
    pObj->mState94.mNextState = ERPBoxState_0;
    pObj->mState94.mState = ERPBoxState_0;
    pObj->mUnk70 = 1;

    pObj->mpTorso->unk10();
    for (int i = 0; i < 2; i++) {
        pObj->mpArms[i]->unk10();
    }
    pObj->mpHead->unk10();
    for (int i = 0; i < 2; i++) {
        pObj->mpLegs[i]->unk10();
    }

    fn_803037E4(pObj->mpRoot);
    PSMTXConcat(RPUtlDohMath::MTX34_IDENT, pObj->mpRoot->mMtx4, pObj->mMtx);
    PSMTXInverse(pObj->mMtx, pObj->mUnk14C);
    fn_80303828(pObj->mpRoot);

    pObj->mpTorso->unk14();
    CalcArms(pObj);
    pObj->mpHead->unk14();
    CalcLegs(pObj);

    pObj->mUnk3D8 = 0;
    pObj->mUnk110 = 0.0f;
    pObj->mUnk114 = 0.0f;

    fn_802E7550(pObj->mpUnkBC);
    fn_802DD00C(pObj);

    pObj->mUnk3C8 = 0;
    pObj->mPose = *reinterpret_cast<const UnkBoxPose*>(&sPose0);
    pObj->mUnk3E2 = 0;
    pObj->unk3E3 = 0x0A;
    pObj->mUnk3C4 = 0.0f;
}

// ---- 0x802DD558 ----
// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor, u32 elemSize, u32 count);
extern "C" void fn_802DF174(Unk802E0C58Obj* pObj);
extern "C" f32 fn_802CACB8(void* pObj);
extern "C" void fn_801C2A20(void* p);
extern "C" void fn_802ECAC8(void* p);

// Extern Data
extern u8 lbl_803C9100[];
extern u8 lbl_803C9168[];

extern u8 lbl_803C8DD0[];
extern u8 lbl_803C9058[];
extern u8 lbl_803C9064[];
extern u8 lbl_803C9070[];


/**
 * @brief The boxer as its setup function sees it
 *
 * TODO(fork): a second view of UnkBoxer
 */
struct Unk802DDF2C {
    void* vtable0; // at 0x0
    u8 pad04[0xC]; // at 0x4
    void* vtable10; // at 0x10
    s32 unk14; // at 0x14
    bool unk18; // at 0x18
    u8 pad19[0x37]; // at 0x19
    s32 unk50; // at 0x50
    s32 unk54; // at 0x54
    s32 unk58; // at 0x58
    s32 unk5C; // at 0x5C
    f32 unk60; // at 0x60
    f32 unk64; // at 0x64
    s32 unk68; // at 0x68
    void* unk6C; // at 0x6C
    u8 pad70[4]; // at 0x70
    s32 unk74; // at 0x74
    s32 unk78; // at 0x78
    s32 unk7C; // at 0x7C
    s32 unk80; // at 0x80
    f32 unk84; // at 0x84
    f32 unk88; // at 0x88
    s32 unk8C; // at 0x8C
    void* unk90; // at 0x90
    s32 unk94; // at 0x94
    s32 unk98; // at 0x98
    s32 unk9C; // at 0x9C
    s32 unkA0; // at 0xA0
    f32 unkA4; // at 0xA4
    f32 unkA8; // at 0xA8
    s32 unkAC; // at 0xAC
    void* unkB0; // at 0xB0
    void* unkB4; // at 0xB4
    void* unkB8; // at 0xB8
    void* unkBC; // at 0xBC
    void* unkC0; // at 0xC0
    void* unkC4; // at 0xC4
    void* unkC8; // at 0xC8
    void* unkCC; // at 0xCC
    void* unkD0; // at 0xD0
    void* unkD4; // at 0xD4
    void* unkD8; // at 0xD8
    void* unkDC; // at 0xDC
    void* unkE0; // at 0xE0
    void* unkE4; // at 0xE4
    void* unkE8[2]; // at 0xE8
    void* unkF0[2]; // at 0xF0
    void* unkF8; // at 0xF8
    u8 padFC[0xC0]; // at 0xFC
    u16 unk1BC; // at 0x1BC
    u16 unk1BE; // at 0x1BE
    f32 unk1C0; // at 0x1C0
    f32 unk1C4; // at 0x1C4
    f32 unk1C8; // at 0x1C8
    f32 unk1CC; // at 0x1CC
    f32 unk1D0; // at 0x1D0
    f32 unk1D4; // at 0x1D4
    f32 unk1D8; // at 0x1D8
    f32 unk1DC; // at 0x1DC
    f32 unk1E0; // at 0x1E0
    u8 pad1E4[0x8]; // at 0x1E4
    f32 unk1EC; // at 0x1EC
    f32 unk1F0; // at 0x1F0
    f32 unk1F4; // at 0x1F4
    u16 unk1F8; // at 0x1F8
    u8 pad1FA[0x2]; // at 0x1FA
    f32 unk1FC; // at 0x1FC
    f32 unk200; // at 0x200
    f32 unk204; // at 0x204
    f32 unk208; // at 0x208
    f32 unk20C; // at 0x20C
    f32 unk210; // at 0x210
    f32 unk214; // at 0x214
    f32 unk218; // at 0x218
    u8 pad21C[0x4]; // at 0x21C
    f32 unk220; // at 0x220
    f32 unk224; // at 0x224
    f32 unk228; // at 0x228
    u8 pad22C[0x8]; // at 0x22C
    f32 unk234; // at 0x234
    f32 unk238; // at 0x238
    f32 unk23C; // at 0x23C
    f32 unk240; // at 0x240
    f32 unk244; // at 0x244
    u32 unk248; // at 0x248
    u32 unk24C; // at 0x24C
    u32 unk250; // at 0x250
    f32 unk254; // at 0x254
    f32 unk258; // at 0x258
    f32 unk25C; // at 0x25C
    f32 unk260; // at 0x260
    f32 unk264; // at 0x264
    f32 unk268; // at 0x268
    f32 unk26C; // at 0x26C
    f32 unk270; // at 0x270
    f32 unk274; // at 0x274
    u8 pad278[0x4]; // at 0x278
    f32 unk27C; // at 0x27C
    f32 unk280; // at 0x280
    f32 unk284; // at 0x284
    f32 unk288; // at 0x288
    f32 unk28C; // at 0x28C
    f32 unk290; // at 0x290
    f32 unk294; // at 0x294
    f32 unk298; // at 0x298
    f32 unk29C; // at 0x29C
    f32 unk2A0; // at 0x2A0
    f32 unk2A4; // at 0x2A4
    f32 unk2A8; // at 0x2A8
    f32 unk2AC; // at 0x2AC
    f32 unk2B0; // at 0x2B0
    f32 unk2B4; // at 0x2B4
    f32 unk2B8; // at 0x2B8
    f32 unk2BC; // at 0x2BC
    f32 unk2C0; // at 0x2C0
    f32 unk2C4; // at 0x2C4
    f32 unk2C8; // at 0x2C8
    f32 unk2CC; // at 0x2CC
    f32 unk2D0; // at 0x2D0
    f32 unk2D4; // at 0x2D4
    f32 unk2D8; // at 0x2D8
    f32 unk2DC; // at 0x2DC
    f32 unk2E0; // at 0x2E0
    f32 unk2E4; // at 0x2E4
    f32 unk2E8; // at 0x2E8
    f32 unk2EC; // at 0x2EC
    f32 unk2F0; // at 0x2F0
    f32 unk2F4; // at 0x2F4
    f32 unk2F8; // at 0x2F8
    f32 unk2FC; // at 0x2FC
    f32 unk300; // at 0x300
    f32 unk304; // at 0x304
    f32 unk308; // at 0x308
    f32 unk30C; // at 0x30C
    f32 unk310; // at 0x310
    f32 unk314; // at 0x314
    f32 unk318; // at 0x318
    f32 unk31C; // at 0x31C
    f32 unk320; // at 0x320
    f32 unk324; // at 0x324
    f32 unk328; // at 0x328
    f32 unk32C; // at 0x32C
    f32 unk330; // at 0x330
    f32 unk334; // at 0x334
    f32 unk338; // at 0x338
    f32 unk33C; // at 0x33C
    f32 unk340; // at 0x340
    f32 unk344; // at 0x344
    f32 unk348; // at 0x348
    f32 unk34C; // at 0x34C
    f32 unk350; // at 0x350
    f32 unk354; // at 0x354
    f32 unk358; // at 0x358
    f32 unk35C; // at 0x35C
    f32 unk360; // at 0x360
    f32 unk364; // at 0x364
    f32 unk368; // at 0x368
    f32 unk36C; // at 0x36C
    f32 unk370; // at 0x370
    u16 unk374; // at 0x374
    u8 pad376[0x2]; // at 0x376
    f32 unk378; // at 0x378
    f32 unk37C; // at 0x37C
    f32 unk380; // at 0x380
    f32 unk384; // at 0x384
    f32 unk388; // at 0x388
    f32 unk38C; // at 0x38C
    f32 unk390; // at 0x390
    f32 unk394; // at 0x394
    f32 unk398; // at 0x398
    f32 unk39C; // at 0x39C
    f32 unk3A0; // at 0x3A0
    f32 unk3A4; // at 0x3A4
    f32 unk3A8; // at 0x3A8
    u16 unk3AC; // at 0x3AC
    u8 pad3AE[0x2]; // at 0x3AE
    f32 unk3B0; // at 0x3B0
    f32 unk3B4; // at 0x3B4
    f32 unk3B8; // at 0x3B8
    f32 unk3BC; // at 0x3BC
    f32 unk3C0; // at 0x3C0
};

struct Unk802DD558Alloc {
    void* unk0; // at 0x0
    s32 unk4; // at 0x4
    s32 unk8; // at 0x8
    s32 unkC; // at 0xC
    s32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    s32 unk1C; // at 0x1C
    void* unk20; // at 0x20
    s32 unk24; // at 0x24
    s32 unk28; // at 0x28
    s32 unk2C; // at 0x2C
    s32 unk30; // at 0x30
    f32 unk34; // at 0x34
    f32 unk38; // at 0x38
    s32 unk3C; // at 0x3C
    void* unk40; // at 0x40
    u8 pad44[0x20]; // at 0x44
    void* unk64; // at 0x64
    u8 pad68[0x90]; // at 0x68
    void* unkF8; // at 0xF8
    u8 padFC[0x44]; // at 0xFC
    void* unk140; // at 0x140
    void* unk144; // at 0x144
    u8 pad148[0x158]; // at 0x148
    void* unk2A0; // at 0x2A0
    u8 pad2A4[0xc8]; // at 0x2A4
    void* unk36C; // at 0x36C
    u8 pad370[0xa4]; // at 0x370
    s32 unk414; // at 0x414
    s32 unk418; // at 0x418
    s32 unk41C; // at 0x41C
    s32 unk420; // at 0x420
    f32 unk424; // at 0x424
    f32 unk428; // at 0x428
    s32 unk42C; // at 0x42C
    void* unk430; // at 0x430
};

//! A three-float tuning record of lbl_8038FBC8
struct RPBoxTuningVec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

//! The mixed tuning record lbl_8038FBC8 holds at 0x148
struct RPBoxTuningHead {
    f32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
};

extern u8 lbl_803C8E14[];
extern u8 lbl_803C8E20[];
extern u8 lbl_803C8E2C[];
extern u8 lbl_803C8EE0[];
extern u8 lbl_803C8F70[];
extern u8 lbl_803C8F80[];
extern u8 lbl_803C8FF0[];

extern "C" void* fn_802F6C20(void*, void*);
extern "C" void* fn_80303B9C(void*, void*);
extern "C" void* fn_80304604(void*);
extern "C" void* fn_803048C4(void*);
extern "C" void* fn_803021B4(void*, void*, s32);
extern "C" void fn_802E58DC();
extern "C" void fn_80301F0C(void*);

/**
 * @brief Builds one boxer
 *
 * @param no Number of the boxer
 */
UnkBoxer::UnkBoxer(s32 no) : mUnk14(no), mNo(false) {
    mpGlove = NULL;
    mpUnkC0 = NULL;
    mpRoot = NULL;
    mpUnkC8 = NULL;
    mpArm = NULL;
    mpCondition = NULL;
    mpStrength = NULL;
    mpHead = NULL;
    mpTorso = NULL;

    if (no == 0) {
        mNo = false;
    } else {
        mNo = true;
    }
}

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DD558 {
    u8 pad00[0x18];  // at 0x00
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    union {
        u32 unk20; // at 0x20
        f32 flt20; // at 0x20
    };
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u8 unk64;        // at 0x64
    u8 pad65[0x23];  // at 0x65
    u32 unk88;       // at 0x88
    void* unk8C;     // at 0x8C
    void* arr90[5];  // at 0x90
    u8 padA4[0x4];   // at 0xA4
    u8 unkA8;        // at 0xA8
};

/**
 * @brief Object built by fn_802E0C58
 */
struct Unk802E0C58 {
    void* vtable;    // at 0x0
    u8 pad04[0x14];  // at 0x4
    u32 unk18;       // at 0x18
    u32 unk1C;       // at 0x1c
    u32 unk20;       // at 0x20
    u32 unk24;       // at 0x24
    u32 unk28;       // at 0x28
    u32 unk2C;       // at 0x2c
    u32 unk30;       // at 0x30
    u32 unk34;       // at 0x34
    u8 pad38[0x70];  // at 0x38
    u8 unkA8;        // at 0xa8
    u32 unkAC;       // at 0xac
    u32 unkB0;       // at 0xb0
    u32 unkB4;       // at 0xb4
    u32 unkB8;       // at 0xb8
    f32 unkBC;       // at 0xbc
    f32 unkC0;       // at 0xc0
    u32 unkC4;       // at 0xc4
    void* unkC8;     // at 0xc8
};

/**
 * @brief Chain of globals read by fn_802E0364
 */
struct Unk802E0364_Src {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;      // at 0x138
};

struct Unk802E0364_State {
    s32 unk0;               // at 0x0
    char unk4[0x1C - 0x4];  // at 0x4
    s32 unk1C;              // at 0x1C
};

struct Unk802E0364_Mid {
    u8 pad00[0x414];              // at 0x00
    Unk802E0364_Src* unkSlots[2]; // at 0x414
};

struct Unk802E0364_Glb {
    u8 pad00[0x9C];           // at 0x00
    Unk802E0364_Mid* unk9C;   // at 0x9C
    char unkA0[0xAC - 0xA0];  // at 0xA0
    Unk802E0364_State* unkAC; // at 0xAC
    Unk802E0364_State* unkB0; // at 0xB0
    char unkB4[0xDC - 0xB4];  // at 0xB4
    RPGrpScreen* mpScreen;    // at 0xDC
    char unkE0[0xFC - 0xE0];  // at 0xE0
    s32 unkFC;                // at 0xFC
};

/**
 * @brief Entry allocated by fn_802DF11C
 */
struct Unk802DF11C_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    u32 unkC;   // at 0xC
};

/**
 * @brief Empty function
 */
extern "C" void fn_802DE104() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE108() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE10C() {}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE110(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE150(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE190() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE198(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE1D8() {}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE1DC() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE1E4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE224(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE264() {
    return 1;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE26C() {
    return 1;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE274(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2B4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns two
 */
extern "C" int fn_802DE2F4() {
    return 2;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2FC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

UnkBoxer::~UnkBoxer() {}

/**
 * @brief Initializes the geometry and the sub-objects of the boxing stage
 */
// The tuning reads are braced-init locals so MWCC pools them in .rodata at
// lbl_8038FBC8+0x148 (head) and +0x168..+0x228 (sixteen vecs) with retail's
// load form (word 0 flat off the pool base, the rest through a materialized
// record pointer); fn_802D8598 and fn_802D6DEC sit after this function so
// their pools keep retail's offsets (+0x228, +0x260). The head record's word
// 1-3 fields are integers holding 2.0f bit patterns. The 2.0f tuning value is
// one named local: repeated literal uses emit extra loads before the vec
// copies, which moves MWCC's scheduling-block split into the first vec copy
// and renumbers its registers.
void UnkBoxer::unk0C() {
    Unk802DDF2C* pObj = reinterpret_cast<Unk802DDF2C*>(this);
    pObj->unk1BC = 0xA;
    pObj->unk1BE = 0xA;
    f32 two = 2.0f;
    pObj->unk1C0 = two;
    pObj->unk1C4 = two;
    pObj->unk1C8 = 0.5f;
    pObj->unk1CC = 0.1f;
    pObj->unk1D0 = 0.2f;
    pObj->unk1D4 = 0.2f;
    pObj->unk1D8 = 0.7f;
    pObj->unk1DC = 5.0f;
    pObj->unk1E0 = 10.0f;
    pObj->unk1EC = 0.01f;
    pObj->unk1F0 = 0.02f;
    pObj->unk1F4 = 0.005f;
    pObj->unk1F8 = 0x1E;
    pObj->unk1FC = 0.5f;
    pObj->unk200 = 0.1f;
    pObj->unk204 = 5.0f;
    pObj->unk208 = 0.12f;
    pObj->unk20C = 0.15f;
    pObj->unk210 = 0.15f;
    pObj->unk214 = 0.0f;
    pObj->unk218 = two;
    RPBoxTuningHead head = {2.0f, 0x40000000u, 0x40000000u, 0x40000000u,
                            4.0f, 6.0f, 0.1f, 0.3f};
    pObj->unk244 = head.unk00;
    pObj->unk248 = head.unk04;
    pObj->unk24C = head.unk08;
    pObj->unk250 = head.unk0C;
    pObj->unk254 = head.unk10;
    pObj->unk258 = head.unk14;
    pObj->unk25C = head.unk18;
    pObj->unk260 = head.unk1C;

    RPBoxTuningVec vec168 = {0.0f, 0.0f, 1.0f};
    pObj->unk264 = vec168.x;
    pObj->unk268 = vec168.y;
    pObj->unk26C = vec168.z;

    RPBoxTuningVec vec174 = {0.3f, 0.0f, 1.5f};
    pObj->unk220 = vec174.x;
    pObj->unk224 = vec174.y;
    pObj->unk228 = vec174.z;

    pObj->unk234 = 6.0f;
    pObj->unk238 = 1.0f;
    pObj->unk23C = -0.7f;
    pObj->unk240 = 0.1f;
    pObj->unk270 = 0.7f;
    pObj->unk274 = 0.8f;

    RPBoxTuningVec vec180 = {-0.6f, -0.27f, 0.2f};
    pObj->unk27C = vec180.x;
    pObj->unk280 = vec180.y;
    pObj->unk284 = vec180.z;

    RPBoxTuningVec vec18C = {0.0f, 1.0f, 0.0f};
    pObj->unk288 = vec18C.x;
    pObj->unk28C = vec18C.y;
    pObj->unk290 = vec18C.z;

    RPBoxTuningVec vec198 = {0.0f, -1.0f, 0.0f};
    pObj->unk294 = vec198.x;
    pObj->unk298 = vec198.y;
    pObj->unk29C = vec198.z;

    RPBoxTuningVec vec1A4 = {0.88f, -1.0f, 3.79f};
    pObj->unk2A0 = vec1A4.x;
    pObj->unk2A4 = vec1A4.y;
    pObj->unk2A8 = vec1A4.z;

    RPBoxTuningVec vec1B0 = {1.43f, -1.0f, 3.25f};
    pObj->unk2AC = vec1B0.x;
    pObj->unk2B0 = vec1B0.y;
    pObj->unk2B4 = vec1B0.z;

    RPBoxTuningVec vec1BC = {3.0f, 1.8f, 100.0f};
    pObj->unk2B8 = vec1BC.x;
    pObj->unk2BC = vec1BC.y;
    pObj->unk2C0 = vec1BC.z;

    RPBoxTuningVec vec2C4 = {0.0f, 0.0f, 0.0f};
    pObj->unk2C4 = vec2C4.x;
    pObj->unk2C8 = vec2C4.y;
    pObj->unk2CC = vec2C4.z;

    pObj->unk2D0 = 0.3f;
    pObj->unk2D4 = -0.1f;

    RPBoxTuningVec vec1C8 = {0.0f, -0.5f, 0.0f};
    pObj->unk2D8 = vec1C8.x;
    pObj->unk2DC = vec1C8.y;
    pObj->unk2E0 = vec1C8.z;

    RPBoxTuningVec vec1D4 = {-0.8f, -0.8f, 0.0f};
    pObj->unk2E4 = vec1D4.x;
    pObj->unk2E8 = vec1D4.y;
    pObj->unk2EC = vec1D4.z;

    RPBoxTuningVec vec1E0 = {1.0f, 0.0f, 0.0f};
    pObj->unk2F0 = vec1E0.x;
    pObj->unk2F4 = vec1E0.y;
    pObj->unk2F8 = vec1E0.z;

    pObj->unk2FC = 0.05f;
    pObj->unk300 = 0.05f;
    pObj->unk304 = 0.05f;
    pObj->unk308 = 0.05f;
    pObj->unk30C = 0.0f;
    pObj->unk310 = 0.2f;
    pObj->unk314 = 0.2f;

    RPBoxTuningVec vec1EC = {-0.325f, 0.288f, 0.13f};
    pObj->unk318 = vec1EC.x;
    pObj->unk31C = vec1EC.y;
    pObj->unk320 = vec1EC.z;

    RPBoxTuningVec vec1F8 = {-0.2646f, -0.1f, 0.1914f};
    pObj->unk324 = vec1F8.x;
    pObj->unk328 = vec1F8.y;
    pObj->unk32C = vec1F8.z;
    pObj->unk330 = 2.0f;
    pObj->unk334 = 1.0f;
    pObj->unk338 = 0.5f;

    RPBoxTuningVec vec204 = {-2.0f, -6.0f, -2.0f};
    pObj->unk33C = vec204.x;
    pObj->unk340 = vec204.y;
    pObj->unk344 = vec204.z;

    pObj->unk348 = 0.015f;
    pObj->unk34C = 0.1f;
    pObj->unk350 = 0.1f;
    pObj->unk354 = 0.01f;
    pObj->unk358 = 0.8f;
    pObj->unk35C = 2.5f;
    pObj->unk360 = 3.0f;

    RPBoxTuningVec vec210 = {-1.4f, 0.6f, -0.6f};
    pObj->unk384 = vec210.x;
    pObj->unk388 = vec210.y;
    pObj->unk38C = vec210.z;

    RPBoxTuningVec vec21C = {0.08f, 0.21f, -0.4f};
    pObj->unk390 = vec21C.x;
    pObj->unk394 = vec21C.y;
    pObj->unk398 = vec21C.z;

    pObj->unk374 = 0x50;
    pObj->unk378 = 1.5f;
    pObj->unk37C = 1.5f;
    pObj->unk39C = 3.0f;
    pObj->unk380 = 1.0f;
    pObj->unk370 = 0.01f;
    pObj->unk364 = 0.5f;
    pObj->unk368 = 1.0f;
    pObj->unk36C = 0.6f;
    pObj->unk3B8 = 0.5f;
    pObj->unk3BC = 2.0f;
    pObj->unk3C0 = 0.1f;
    pObj->unk3A0 = 0.5f;
    pObj->unk3A4 = 1.0f;
    pObj->unk3A8 = 0.6f;
    pObj->unk3AC = 4;
    pObj->unk3B0 = 2.0f;
    pObj->unk3B4 = 8.0f;

    Unk802DD558Alloc* p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0xBC));
    if (p != NULL) {
        p = static_cast<Unk802DD558Alloc*>(fn_802F6C20(p, pObj));
    }
    pObj->unkB4 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x278));
    if (p != NULL) {
        p = static_cast<Unk802DD558Alloc*>(fn_80303B9C(p, pObj));
    }
    pObj->unkC4 = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x160));
    if (p != NULL) {
        p = static_cast<Unk802DD558Alloc*>(fn_80304604(p));
    }
    pObj->unkCC = p;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x34));
    if (p != NULL) {
        p = static_cast<Unk802DD558Alloc*>(fn_803048C4(p));
    }
    pObj->unkC8 = p;

    pObj->unkD0 = new Unk803C9CD8();

    pObj->unkD4 = new Unk803C9D1C();

    pObj->unkD8 = new Unk803C9CE8();

    pObj->unkDC = new Unk803C9D38;

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x500));
    if (p != NULL) {
        p->unk144 = (void*)lbl_803C8FF0;
        p->unk0 = pObj;
        p->unk20 = (void*)lbl_803C904C;
        p->unk8 = -1;
        p->unk10 = -1;
        p->unkC = -1;
        p->unk4 = -1;
        p->unk18 = 0.0f;
        p->unk14 = 0.0f;
        p->unk1C = 0;
        p->unk40 = (void*)lbl_803C9040;
        p->unk28 = -1;
        p->unk30 = -1;
        p->unk2C = -1;
        p->unk24 = -1;
        p->unk38 = 0.0f;
        p->unk34 = 0.0f;
        p->unk3C = 0;
        p->unkF8 = (void*)lbl_803C90A0;
        p->unk140 = 0;
        p->unk144 = (void*)lbl_803C8EE0;
        p->unk2A0 = (void*)lbl_803C90A0;
        p->unk36C = (void*)lbl_803C90A0;
        p->unk430 = (void*)lbl_803C8F70;
        p->unk418 = -1;
        p->unk420 = -1;
        p->unk41C = -1;
        p->unk414 = -1;
        p->unk428 = 0.0f;
        p->unk424 = 0.0f;
        p->unk42C = 0;
    }
    pObj->unkE4 = p;
    reinterpret_cast<RPBoxTorso*>(p)->unk0C();

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x274));
    if (p != NULL) {
        p->unk144 = (void*)lbl_803C8FF0;
        p->unk0 = pObj;
        p->unk20 = (void*)lbl_803C904C;
        p->unk8 = -1;
        p->unk10 = -1;
        p->unkC = -1;
        p->unk4 = -1;
        p->unk18 = 0.0f;
        p->unk14 = 0.0f;
        p->unk1C = 0;
        p->unk40 = (void*)lbl_803C9040;
        p->unk28 = -1;
        p->unk30 = -1;
        p->unk2C = -1;
        p->unk24 = -1;
        p->unk38 = 0.0f;
        p->unk34 = 0.0f;
        p->unk3C = 0;
        p->unkF8 = (void*)lbl_803C90A0;
        p->unk140 = 0;
        p->unk144 = (void*)lbl_803C8F80;
    }
    pObj->unkE0 = p;
    reinterpret_cast<RPBoxHead*>(p)->unk0C();

    for (int i = 0; i < 2; i++) {
        p = static_cast<Unk802DD558Alloc*>(::operator new(0x68C));
        if (p != NULL) {
            p = reinterpret_cast<Unk802DD558Alloc*>(fn_802D4E64(reinterpret_cast<Unk802D4E64*>(p),
                          (u32)pObj, i));
        }
        pObj->unkE8[i] = p;
        reinterpret_cast<Unk802CF94C*>(p)->vf01();
    }

    for (int i = 0; i < 2; i++) {
        p = static_cast<Unk802DD558Alloc*>(::operator new(0x398));
        if (p != NULL) {
            p = static_cast<Unk802DD558Alloc*>(fn_803021B4(p, pObj, i));
        }
        pObj->unkF0[i] = p;
        reinterpret_cast<RPBoxArm*>(p)->unk0C();
    }

    pObj->unkB8 = new RPBoxGlove(reinterpret_cast<UnkBoxer*>(pObj));
    fn_802E58DC();

    p = static_cast<Unk802DD558Alloc*>(::operator new(0x68));
    if (p != NULL) {
        p->unk64 = (void*)lbl_803C8E14;
        p->unk0 = pObj;
        p->unk20 = (void*)lbl_803C8E2C;
        p->unk8 = -1;
        p->unk10 = -1;
        p->unkC = -1;
        p->unk4 = -1;
        p->unk18 = 0.0f;
        p->unk14 = 0.0f;
        p->unk1C = 0;
        p->unk40 = (void*)lbl_803C8E20;
        p->unk28 = -1;
        p->unk30 = -1;
        p->unk2C = -1;
        p->unk24 = -1;
        p->unk38 = 0.0f;
        p->unk34 = 0.0f;
        p->unk3C = 0;
    }
    pObj->unkF8 = p;

    pObj->unkBC = new UnkBoxTrail(reinterpret_cast<UnkBoxer*>(pObj));

    pObj->unkC0 = new Unk802EB22CCam(pObj);
}

/**
 * @brief Creates the head's body, joint and collision shape
 */
// Sits after UnkBoxer::unk0C so its initializer pools keep retail's offsets
// (lbl_8038FBC8+0x228); MWCC pools braced-init constants in source order.
extern "C" void fn_802D8598(RPBoxHead* pThis) {
    RPBoxBallBody* pBody =
        static_cast<RPBoxBallBody*>(::operator new(sizeof(RPBoxBallBody)));
    if (pBody != NULL) {
        *reinterpret_cast<void**>(&pBody->unkC0[0xE4 - 0xC0]) = lbl_803C1720;
    }
    pThis->mpHolder = pBody;
    pThis->mpHolder->unk0C();

    RPBoxBallUnk64* pJoint =
        static_cast<RPBoxBallUnk64*>(::operator new(0x64));
    if (pJoint != NULL) {
        pJoint = fn_802FD228(pJoint, pThis->mpHolder,
                             pThis->mpBoxer->mpTorso->mpHolder);
    }
    pThis->mpUnk26C = pJoint;

    pThis->mpHit = new RPBoxHeadHit(pThis);
    pThis->mpHit->unk0C();

    UnkBoxPhys phys = {3.0f, {3.0f, 1.5f, 1.0f}, 10.0f, 10.0f, 0.06f, 0.1f};
    pThis->mPhys = phys;
    pThis->mUnk148 = 2.55f;
    pThis->mUnk14C = 1.6f;
    pThis->mUnk150 = 2.5f;
    pThis->mUnk154 = 0.1f;
    pThis->mUnk178 = 0.15f;
    pThis->mUnk158 = 0.05f;
    Vec vec248 = {0.1f, 0.0f, 0.2f};
    pThis->mUnk15C = vec248;
    Vec vec254 = {0.4f, 0.8f, 0.8f};
    pThis->mUnk168 = vec254;
    pThis->mUnk174 = 15;
    pThis->mUnk176 = 25;
}

/**
 * @brief Turns the head towards whatever the boxer is watching
 */
extern "C" void fn_802DA2C8(UnkBoxer* pBoxer) {
    if (pBoxer->mState50.mState == 1 || pBoxer->mState50.mState == 8 || pBoxer->mState50.mState == 9) {
        pBoxer->mpHead->mUnk1A0 = 0.0f;
        return;
    }

    UnkBoxer* pPartner = pBoxer->mpPartner;
    if (pPartner != NULL) {
        f32 ratio = pBoxer->mpArm->mUnk8C;
        nw4r::math::VEC3 pos;
        if (0.0f != ratio) {
            if (ratio > 0.0f) {
                UnkBoxArm* pArm = pBoxer->mpArms[0];
                BlendVec(&pos, pArm->mUnk4B0, pArm->mUnk4BC,
                         pBoxer->mpGuard->mUnkC);
            } else {
                UnkBoxArm* pArm = pBoxer->mpArms[1];
                BlendVec(&pos, pArm->mUnk4B0, pArm->mUnk4BC,
                         pBoxer->mpGuard->mUnkC);
            }
        } else if (pBoxer->mUnk3CC > 0.0f &&
                   pBoxer->mpArms[pBoxer->mUnk3D4]->mUnk2F4 != 5) {
            pos = pBoxer->mpArms[pBoxer->mUnk3D4]->mUnk21C;
        } else {
            pos = pPartner->mpHead->mpHolder->mPos;
        }
        pBoxer->mpHead->SetLookTarget(&pos);
    } else if (pBoxer->mpUnk100 != NULL) {
        nw4r::math::VEC3 pos;
        if (fn_802F8ED4(pBoxer->mpUnk100, &pos)) {
            pBoxer->mpHead->SetLookTarget(&pos);
        } else {
            pBoxer->mpHead->mUnk1A0 = 0.0f;
        }
    }
}

/**
 * @brief Finds the offset of the nearest body part from a line
 */
void UnkBoxer::CalcHitVec(nw4r::math::VEC3* pOut,
                          const nw4r::math::VEC3& rPos,
                          const nw4r::math::VEC3& rDir) {
    UnkBoxer* pBoxer = this;
    nw4r::math::VEC3 points[3];
    points[0] = pBoxer->mpHead->mpHit->mPos;
    points[1] = pBoxer->mpTorso->mpHits[0]->mPos;
    points[2] = pBoxer->mpTorso->mpHits[1]->mPos;

    f32 start;
    f32 best;
    best = 0.0f;
    start = 0.0f;
    nw4r::math::VEC3 result;
    for (int i = 0; i < 3; i++) {
        nw4r::math::VEC3 diff;
        nw4r::math::VEC3Sub(&diff, &points[i], &rPos);
        f32 along = nw4r::math::VEC3Dot(&rDir, &diff) - start;
        nw4r::math::VEC3 off;
        off.x = diff.x - along * rDir.x;
        off.y = diff.y - along * rDir.y;
        off.z = diff.z - along * rDir.z;
        f32 dist = PSVECMag(off);
        if (i == 0 || dist < best) {
            best = dist;
            result = diff;
        }
    }

    switch (pBoxer->mUnk14) {
    case 0:
    case 1:
        break;
    case 2:
        best = 100000.0f;
        start = 0.0f;
        for (int i = 0; i < 2; i++) {
            if (pBoxer->mpArms[i]->unk40(8)) {
                nw4r::math::VEC3 diff;
                nw4r::math::VEC3Sub(&diff, &pBoxer->mpArms[i]->mpHolder->mPos,
                                    &rPos);
                f32 along = nw4r::math::VEC3Dot(&rDir, &diff) - start;
                nw4r::math::VEC3 off;
                off.x = diff.x - along * rDir.x;
                off.y = diff.y - along * rDir.y;
                off.z = diff.z - along * rDir.z;
                f32 dist = PSVECMag(off);
                if (i == 0 || dist < best) {
                    best = dist;
                    result = diff;
                }
            }
        }
        break;
    }
    *pOut = result;
}

/**
 * @brief Builds the collision data of one point of the torso
 *
 * fabricated; TODO(fork): the null check retail emits around the whole body of
 * `new RPBoxTorsoHit` says the data is built in the constructor, and the stores
 * of its fields sit inside it, but nothing names this constructor. The
 * declaration is in RPBoxBody.h.
 */
RPBoxTorsoHit::RPBoxTorsoHit(RPBoxTorso* pOwner, u8 index) {
    RPBoxBallHitData* pData = new RPBoxBallHitData;
    pData->mKind = 0;
    pData->mId = pOwner->mpBoxer->mNo;
    pData->mUnk6 = 4;
    pData->mUnk8 = index;
    pData->mpOwner = pOwner;
    unk40 = pData;
}

/**
 * @brief Creates the torso's rope body and collision shapes
 */
// Sits after fn_802D8598 so its initializer pools keep retail's offsets
// (lbl_8038FBC8+0x260); MWCC pools braced-init constants in source order.
extern "C" void fn_802D6DEC(RPBoxTorso* pThis) {
    Vec vec260 = {0.5f, 2.0f, 0.5f};
    pThis->mUnk43C = vec260;
    pThis->mUnk448 = 1.0f;
    pThis->mUnk44C = -0.3f;
    pThis->mUnk474 = 0.1f;
    pThis->mUnk450 = 0.5f;
    pThis->mUnk454 = 2.0f;
    pThis->mUnk458 = 0.6f;
    Vec vec26C = {-0.8f, 0.0f, 0.6f};
    pThis->mUnk468 = vec26C;
    pThis->mUnk478 = 0.15f;
    pThis->mUnk47C = 1.0f;
    pThis->mUnk480 = 0.2f;
    pThis->mUnk484 = 0.005f;
    pThis->mUnk488 = 0.9f;
    pThis->mUnk48C = 0.93f;
    pThis->mUnk490 = 0.01f;
    pThis->mUnk494 = 1.6f;
    pThis->mUnk498 = 1.6f;
    pThis->mUnk49C = 1.2f;
    pThis->mUnk4A0 = 0.2f;
    pThis->mUnk4A4 = 0.5f;
    pThis->mUnk4A8 = 0.69f;
    pThis->mUnk4AC = 0.0f;
    pThis->mUnk4B0 = -0.5f;
    pThis->mUnk4B4 = 1.3f;
    pThis->mUnk4B8 = 0.88f;
    pThis->mUnk4BC = 0.64f;
    pThis->mUnk4C0 = 0.7f;
    pThis->mUnk4C4 = 10;
    pThis->mUnk4C8 = 0.08f;
    pThis->mUnk4CC = 0.12f;
    pThis->mUnk4D0 = 0.1f;
    UnkBoxPhys phys = {2.0f, {2.0f, 3.0f, 1.5f}, 4.0f, 8.0f, 0.1f, 0.1f};
    pThis->mPhys = phys;

    RPBoxRope* pRope = static_cast<RPBoxRope*>(::operator new(0x10C));
    if (pRope != NULL) {
        pRope = static_cast<RPBoxRope*>(fn_801C1314(pRope, 4));
    }
    pThis->mpRope = pRope;
    pThis->mpHolder = pRope;
    fn_802D7184(reinterpret_cast<Unk802D7184*>(pRope), pThis);

    for (int i = 0; i < 2; i++) {
        RPBoxTorsoHit* pHit = new RPBoxTorsoHit(pThis, static_cast<u8>(i));
        pThis->mpHits[i] = pHit;
        pHit->unk0C();
    }

    RPBoxTorsoUnk370* pUnk =
        static_cast<RPBoxTorsoUnk370*>(::operator new(0xB4));
    if (pUnk != NULL) {
        pUnk = fn_803000BC(pUnk);
    }
    pThis->mpUnk370 = pUnk;
    pUnk->unk0C();
}

// u16 table read by fn_802CF94C's case 8; lbl_8038FE6C in retail, the unit's
// last .rodata object. mwcc places file-scope constants in declaration order,
// so it is declared after every function whose literals pool before it.
const u16 lbl_8038FE6C[14] = {9, 19, 19, 19, 19, 9, 11, 21, 21, 21, 20, 11, 0, 0};
