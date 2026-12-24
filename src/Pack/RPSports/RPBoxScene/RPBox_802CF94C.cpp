#include <types.h>

#include <Pack/RPUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>
#include <Pack/RPUtility/RPUtlFrameStep.h>

// Declarations of data defined in this unit
extern "C" const s8 lbl_804C4E08;
extern "C" f32 lbl_804BDC2C;

// Declarations of functions defined in other units
extern "C" int fn_802D98BC(void* pObj, int value);
extern "C" void fn_802FD504(void* pObj);
extern "C" void fn_802FC7F8(RPBoxBallMtxView* pView);
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d,
                           f32 e, f32 f);
extern "C" void fn_80305BE8(void* pObj, s32 idx, f32 value);
extern "C" s32 fn_80305BCC(void* pObj);
extern "C" u32 fn_802FD2F4(void* pObj);
extern "C" void fn_802FD4C8(void* pObj);
extern "C" void fn_802FD5A8(void* pObj, f32* p1, f32* p2, f32* p3, f32 value);
extern "C" void fn_80306A8C(void* pObj, u32 arg);
extern "C" void fn_80306BD4(void* pObj);
extern "C" void fn_802FE090(void* pObj);
extern "C" void fn_802FD4E4(void* pObj);
extern "C" void fn_802FD5A4(void* pObj);
extern "C" void fn_802D8CE4(void* pObj);
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_802FDA94(RPBoxBallPunch* pObj, nw4r::math::MTX34* pMtx);
extern "C" void fn_802FFFD0(Unk802CF94CPosed* pObj, Unk802CF94C* pOwner);
extern "C" void fn_802FFE04(Unk802CF94CPosed* pObj, Unk802CF94C* pOwner);
extern "C" void fn_802FE1F8(RPBoxBallPunch* pObj);
extern "C" void fn_802FD1A4(RPBoxBallUnk64* pObj);
extern "C" void fn_801BA6B0(void* pObj, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_802D8C94(void* pObj, void* pArg, f32 a, f32 b);
extern "C" const f32 lbl_804C4E00[2];
const f32 lbl_8038FBC8[3] = {0.0f, 2.75f, 0.0f};
extern "C" const f32 lbl_804C4DF0[2];
extern "C" const f32 lbl_804C4DF8[2];

struct Unk804BF958Sub {
    u8 pad_0[0x29];
    u8 m29;    // at 0x29
    u8 pad_2A[0x4A - 0x2A];
    u16 m4A;   // at 0x4A
};

struct Unk804BF958 {
    u8 pad_0[0xB4];
    Unk804BF958Sub* mpB4;   // at 0xB4
};

extern "C" Unk804BF958* lbl_804BF958;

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
// TODO(fork): 99.35% registers: the frame count lands in r7 where retail has r8,
// and the case-8 owner pointer in r6 where retail has r5, which also turns
// retail's addi+lwzx over mpE8 into an add+lwz here. The state-B switch dispatch
// is one instruction short: retail compares 1 then 3, this body 2 then 1.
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
 * @brief Static curve with the destructor record that follows it
 *
 * TODO(fork): placeholder name.
 */
struct Unk802CF94CCurveSlot {
    RPBoxBallCurve mCurve;   // at 0x0
    char unk1C[0x28 - 0x1C]; // at 0x1C
};

extern "C" RPBoxBallCurve lbl_804A95FC;
extern "C" Unk802CF94CCurveSlot lbl_804A9624[5];
extern "C" const f32 lbl_8038FD04[];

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
// TODO(fork): 85.27% layout/stack: the frame is 0x10 short (0xd0 against
// retail's 0xe0); retail keeps one more vector local around the reach loop --
// it builds the limited point at 0x38 and copies it word-wise to 0x14 -- plus a
// second int-to-float conversion of the mUnk148 table byte. The three
// column buffers and the listener cast are shaped differently, and the curves
// are addressed one by one where retail shares a base
extern "C" void fn_802D0E5C(Unk802CF94C* pObj, nw4r::math::VEC3* pOut) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 base(pObj->mUnk468.x, pObj->mUnk444.y, pObj->mUnk444.z);
    nw4r::math::VEC3 axisX;
    nw4r::math::VEC3 axisY;
    nw4r::math::VEC3 axisZ;
    MTX34GetColumnInline(&pOwner->mMtx11C, 0, &axisX);
    MTX34GetColumnInline(&pOwner->mMtx11C, 1, &axisY);
    MTX34GetColumnInline(&pOwner->mMtx11C, 2, &axisZ);

    nw4r::math::VEC2 stick(pObj->mUnk438.y, pObj->mUnk438.z);

    nw4r::math::VEC3 coef;
    coef.x = (&lbl_804C4E08)[pObj->mUnk148] *
                 BlendInline(-1.0f, 1.0f,
                             lbl_804A9624[3].mCurve.Calc(
                                 1.0f - pObj->mpUnk0->m108));

    f32 tilt = pObj->mpUnk0->mpCC->m38;
    int side = tilt >= 0.0f;
    f32 twist = lbl_804A9624[4].mCurve.Calc(__fabsf(tilt));
    twist *= tilt > 0.0f ? 1.0f : -1.0f;

    f32 depth = stick.y * pOwner->m2C0 + 100.0f;
    f32 rise = stick.x > 0.0f ? lbl_804A9624[1].mCurve.Calc(stick.x)
                              : -lbl_804A9624[2].mCurve.Calc(-pObj->mUnk42C.y);
    rise = pOwner->m2BC * rise + pOwner->m2D0;

    f32 gain;
    if (pObj->mUnk148 == side) {
        gain = lbl_8038FD04[0];
    } else {
        gain = lbl_8038FD04[1];
    }
    twist *= gain;

    coef.x = coef.x * pOwner->m2B8 + twist;
    coef.y = rise;
    coef.z = depth;

    nw4r::math::VEC3 offset;
    offset.x = axisZ.x * coef.z + (axisX.x * coef.x + axisY.x * coef.y);
    offset.y = axisZ.y * coef.z + (axisX.y * coef.x + axisY.y * coef.y);
    offset.z = axisZ.z * coef.z + (axisX.z * coef.x + axisY.z * coef.y);
    nw4r::math::VEC3 pos = offset;

    if (pObj->mpUnk0->m70 != 3) {
        Unk802CF94CListener* pListener =
            reinterpret_cast<Unk802CF94CListenerOwner*>(pObj->mpUnk0->mpFC);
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
        stick.y = lbl_804A95FC.Calc(stick.y);
    } else {
        stick.y = -lbl_804A9624[0].mCurve.Calc(-stick.y);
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
    stick.x += (&lbl_804C4E08)[pObj->mUnk148] * (-lean * pOwner->m274);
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
    f32 sign = (&lbl_804C4E08)[pObj->mUnk148];
    f32 xScale = sign * stick.x > 0.0f ? pOwner->m40C : pOwner->m400;

    f32 extra = 0.0f;
    nw4r::math::VEC3 scale(xScale, yScale, 0.0f);
    if ((&lbl_804C4E08)[pObj->mUnk148] * roll >= 0.0f) {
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
    f32 scale = (f32)(&lbl_804C4E08)[pObj->mUnk148];
    f32 zero = 0.0f;
    v1.z = zero;
    nw4r::math::SinCosFIdx(
        &v1.y, &v1.x, 40.743664f * (3.1415927f * (pVec->z * scale)));

    nw4r::math::VEC3Normalize(&v1, &v1);

    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_X, &v1);
    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Y, &v0);
    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Z, &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize(pOut, pOut, RPUtlDohMath::AxisOrder_YX);

    f32 angle = 3.1415927f * ((f32)(&lbl_804C4E08)[pObj->mUnk148] * pVec->y);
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
    nw4r::math::VEC3 vec(2.0f * (f32)(&lbl_804C4E08)[pObj->mUnk148],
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
// TODO(fork): 97.08% registers: the peer array read comes out as a register add
// plus a displaced load where retail adds 0xE8 to the base and indexes with
// lwzx, and the tail's owner products and float registers still differ.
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
        if (pPeer->mState2B0.mState == 1 && pPeer->mState2B0.mTimer == 0.0f) {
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
                ((lbl_804BF958->mpB4->m4A & 2) == 0 &&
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
            scale = scale / len;
            nw4r::math::VEC3Scale(&delta, &delta, scale);
            pObj->mPunch.mAxis.x = delta.x;
            pObj->mPunch.mAxis.y = delta.y;
            pObj->mPunch.mAxis.z = delta.z;
        }
    }

    fn_802D8CE4(pObj);

    f32 scale = lbl_804BDC30;
    f32 c = lbl_804C4DF8[0] * (1.0f - scale) +
            lbl_804C4DF0[1] * scale;
    f32 d = lbl_804C4DF8[0] * (1.0f - scale) +
            lbl_804C4DF0[0] * scale;
    fn_802D8C94(pObj, &pObj->mPose258.mMtx, c, d);
    fn_802D0C84(pObj, 0);

    nw4r::math::VEC3 v1;
    nw4r::math::VEC3 v0;
    MTX34GetColumnInline(&pObj->mMtx108, 0, &v0);
    MTX34GetColumnInline(&pObj->mMtx108, 2, &v1);

    f32 idx = (f32)(&lbl_804C4E08)[pObj->mUnk148];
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

extern "C" const f32 lbl_8038FBD4[5];
extern "C" const f32 lbl_8038FBE8[5];
extern "C" u16 lbl_804BF978;
extern "C" void fn_801B9EC0(void* pBody, const nw4r::math::VEC3* pForce,
                            const nw4r::math::VEC3* pPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);
extern "C" void fn_802FD318(RPBoxBallPunch* pPunch,
                            RPBoxBallPunchTarget* pTarget, int type,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::VEC3* pOtherPos, f32 value);
int fn_802D98BC(void* pArg, int id);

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
// TODO(fork): 97.8% registers: retail hoists the boxer load, keeps its flag
// block in other registers, and subtracts a zero before the flat projection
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

    int canHit = false;
    int isPunching = false;
    bool isActive = false;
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
        f32 dist = nw4r::math::VEC3Dot(&axis, &dir) - 0.0f;
        flat.x = dir.x - dist * axis.x;
        flat.y = dir.y - dist * axis.y;
        flat.z = dir.z - dist * axis.z;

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
                        nw4r::math::VEC3 axis(pOpponent->mMtx108.m[0][0],
                                              pOpponent->mMtx108.m[1][0],
                                              pOpponent->mMtx108.m[2][0]);
                        pOpponent->mUnk67C =
                            nw4r::math::VEC3Dot(&axis, &dir);
                    }
                    break;
                }
                case 2: {
                    if ((lbl_804BF958->mpB4->m4A & 4) &&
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
                            pHit->mpBoxer->mPunch.mFlags |= 8;
                            pHit->mpBoxer->mPunch.mUnkE0 = damage;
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
            nw4r::math::VEC3 force;
            nw4r::math::VEC3Scale(&force, &pContact->mForce,
                                  scale > 0.0f ? 1.0f : -1.0f);
            fn_801B9EC0(pHit->mpBoxer->mpUnk140, &force, &point,
                        lbl_8038FBD4[0], lbl_8038FBD4[1], lbl_8038FBD4[2],
                        lbl_8038FBD4[3], lbl_8038FBD4[4]);
        }
        break;
    }
    case 1: {
        Unk802CF94C* pBoxer = pHit->mpBoxer;
        nw4r::math::VEC3 force;
        nw4r::math::VEC3Scale(&force, &pContact->mForce,
                              scale > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pBoxer->mpUnk140, &force, &point, lbl_8038FBE8[0],
                    lbl_8038FBE8[1], lbl_8038FBE8[2], lbl_8038FBE8[3],
                    lbl_8038FBE8[4]);

        if (pBoxer->mpUnk0->m74 == 4) {
            if (pBoxer->vf15() == 1 && pBoxer->mpUnk0->mpC4->m170 == 2) {
                pBoxer->mUnk44 |= 0x40;
            }
            if (!(pBoxer->mUnk44 & 0x10)) {
                if (pBoxer->vf15() == 1 || pBoxer->vf15() == 0) {
                    Unk802CF94COwner* pOwner = pBoxer->mpUnk0;
                    if (!(pOwner->mpE0->m44 & 0x10) &&
                        !(pOwner->mpE4->m44 & 0x10)) {
                        pBoxer->mUnk44 |= 0x20;
                        pBoxer->mpUnk0->mpE0->m44 |= 0x10;
                        pBoxer->mpUnk0->mpE4->m44 |= 0x10;
                    }
                }
                pBoxer->mUnk44 |= 0x10;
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
            if (lbl_804BF958->mpB4->m29 & (1 << pObj->mpUnk0->m18)) {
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
// TODO(fork): 95.4% scheduling: the arithmetic is all right; three regions keep
// their statements in retail's other order -- the head spills and the stick
// copy loads, the m27C copy (retail loads x, y, z, this body z, y, x because
// the constructor arguments are evaluated right to left) and the height blend,
// whose last term retail computes before it stores x and z
extern "C" void fn_802D1444(Unk802CF94C* pObj, Unk802CF94CPose* pOut) {
    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    nw4r::math::VEC3 stick = pObj->mUnk450;
    nw4r::math::VEC3 ang;

    f32 stickY = stick.y;
    if (stickY >= 0.0f) {
        ang.x = MixAngle(pOwner->m424.x, pOwner->m418.x, stickY);
    } else {
        stickY = -stickY;
        ang.x = MixAngle(pOwner->m424.x, pOwner->m430.x, stickY);
    }

    f32 inner = pObj->mUnk148 == 0 ? pOwner->m418.z : pOwner->m430.z;
    f32 outer = pObj->mUnk148 == 0 ? pOwner->m430.z : pOwner->m418.z;

    f32 stickX = stick.x;
    if (stickX >= 0.0f) {
        ang.z = MixAngle(pOwner->m424.z, inner, stickX);
    } else {
        stickX = -stickX;
        ang.z = MixAngle(pOwner->m424.z, outer, stickX);
    }

    f32 stickZ = stick.z;
    if (stickZ >= 0.0f) {
        ang.y = MixAngle(pOwner->m424.y, pOwner->m418.y, stickZ);
    } else {
        stickZ = -stickZ;
        ang.y = MixAngle(pOwner->m424.y, pOwner->m430.y, stickZ);
    }

    if (pObj->mState2B0.mState == 8) {
        f32 s = pObj->mUnk67C * (f32)(&lbl_804C4E08)[pObj->mUnk148];
        const nw4r::math::VEC3* pAdd =
            s < 0.0f ? &pOwner->m384 : &pOwner->m390;

        ang.x = WrapUnit(ang.x + pAdd->x);
        ang.y = WrapUnit(ang.y + pAdd->y);
        ang.z = WrapUnit(ang.z + pAdd->z);
    } else if (pObj->mpUnk0->mpE8[!pObj->mUnk148]->mState4D4.mState == 2) {
        ang = nw4r::math::VEC3(pOwner->m27C.x, pOwner->m27C.y,
                               pOwner->m27C.z);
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
    nw4r::math::VEC3 v;
    v.x = pObj->mUnk42C.x;
    v.z = pObj->mUnk42C.z;
    v.y = blended;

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
// TODO(fork): 98.6% registers: the state machine timer, the style flags, the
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
        (f32)-(&lbl_804C4E08)[pObj->mUnk148] * pObj->mUnk438.x >=
            pOwner->m2E4) {
        pObj->mUnk680 |= 0x280000;
        pObj->mUnk680 &= ~0x100000;
    }

    switch (pObj->mpUnk0->m74) {
    case 4:
        if (0.0f == pObj->mpUnk0->m84) {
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
            pObj->mUnk414.x = (f32)(&lbl_804C4E08)[pObj->mUnk148];
            pObj->mUnk414.y = 0.0f;
            pObj->mUnk414.z = 0.0f;
        }
        break;
    case 2:
        if (0.0f == frame) {
            pObj->mUnk420 = 1.0f;
            pObj->mUnk414.x = (f32)(&lbl_804C4E08)[pObj->mUnk148];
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
        (f32)(&lbl_804C4E08)[pObj->mUnk148] * offset.x + pCC->m4C * pOwner->m26C;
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
