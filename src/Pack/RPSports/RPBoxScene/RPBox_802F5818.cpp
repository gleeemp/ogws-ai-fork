#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802C7924.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802F5A68.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBallUtl.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <egg/core.h>

#include <MSL/internal/float.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

// Extern Functions
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(int index);
extern "C" void* getCoreStatus__Q23EGG14CoreControllerFi(void* pCtrl, int index);
extern "C" void startPatternRumble__Q23EGG14CoreControllerFPCcib(void* pCtrl, const char* pPattern, int arg2, bool arg3);
extern "C" int fn_802D98BC(void* pObj, int arg1);
extern "C" int fn_80304990(void* pObj, u8 arg1);
extern "C" void fn_80310078(void* pObj);
extern "C" void fn_80310350(void* pObj);
extern "C" void fn_80310E40(void* pObj);
extern "C" void fn_80310FA8(void* pObj);
extern "C" void* fn_802C9A24(void* pObj, int arg1, int arg2, u8 arg3);
extern "C" int fn_801F93FC(void* pObj);
extern "C" int fn_801F93C4(void* pObj, int arg1);
extern "C" void fn_801BAF60(Unk802C9A24Obj* pAnalyzer, f32 x, f32 y, f32 z);
extern "C" void fn_802F59A0(f32 value) __attribute__((never_inline));
extern "C" void fn_802F5A30(s32 count);
extern "C" void fn_802F5B1C(Unk80311040Owner* pObj) __attribute__((never_inline));

// Extern Data
extern "C" Unk804BF958_Mgr* lbl_804BF958;
extern "C" u8* lbl_804BF740;
extern "C" u8* sInstance__Q23EGG17CoreControllerMgr;
extern "C" u32 lbl_804C5390[2];
extern "C" f32 VEC3_ZERO__12RPUtlDohMath[];
extern "C" f32 lbl_80390D48[3];
extern "C" f32 lbl_80390D54[3];
extern "C" u8* lbl_80390D60[];
extern "C" u8 lbl_803C9878[];

extern "C" u32 lbl_804BDC28;
extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804BDC34;

/**
 * @brief Updates the gauge animation state
 *
 * @param pObj Object
 */
extern "C" void fn_802F5818(Unk802F5A68Msg* pObj) {
    Unk804BF958_Mgr* pMgr = lbl_804BF958;

    if (pMgr->unkB0->unk1C == 1) {
        return;
    }

    f32 value = 1.0f;
    switch ((s32)pObj->mUnk0C) {
    case 0:
        pObj->mUnk08 = value;
        pObj->mUnk04 = value;
        break;
    case 1: {
        s16 max = (s16)pObj->mUnk14;
        if (max < 0) {
            break;
        }
        pObj->mUnk10++;
        if (pObj->mUnk10 < max) {
            break;
        }
        pObj->mUnk10 = 0;
        pObj->mUnk0C = 3;
        break;
    }
    case 2: {
        u16 max = pObj->mUnk12;
        if (max == 0 || ++pObj->mUnk10 >= max) {
            pObj->mUnk10 = 0;
            pObj->mUnk0C = 1;
        } else {
            value = (f32)pObj->mUnk10 / (f32)max;
        }
        break;
    }
    case 3: {
        u16 max = pObj->mUnk16;
        if (max == 0 || ++pObj->mUnk10 >= max) {
            pObj->mUnk10 = 0;
            pObj->mUnk0C = 0;
            value = 0.0f;
        } else {
            value = 1.0f - (f32)pObj->mUnk10 / (f32)max;
        }
        break;
    }
    }

    pObj->mUnk00 = Lerp(pObj->mUnk04, pObj->mUnk08, value);
    fn_802F59A0(pObj->mUnk00);
}

/**
 * @brief Stores a scale value
 *
 * @param value Scale value
 */
extern "C" void fn_802F59A0(f32 value) {
    f32 recip;
    lbl_804BDC30 = value;
    if (value > 0.0000000000000000000001f) {
        f32 d = (f32)(f64)value;
        f32 one = 1.0f;
        recip = one / d;
    } else {
        recip = 10000000000000000000000.0f;
    }
    lbl_804BDC34 = recip;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void fn_802F59CC(Unk802F5A68Msg* pObj) {
    f32 one = 1.0f;
    pObj->mUnk00 = one;
    void (*pfn)(s32) = fn_802F5A30;
    pfn(8);
    f32 value = pObj->mUnk00;
    one = 1.0f;
    pObj->mUnk0C = 2;
    pObj->mUnk10 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk08 = one;
    pObj->mUnk12 = 0;
    pObj->mUnk14 = 0;
    pObj->mUnk16 = 0;
}

/**
 * @brief Sets the frame count and its reciprocal
 *
 * @param count Frame count
 */
extern "C" void fn_802F5A30(s32 count) {
    lbl_804BDC28 = count;
    lbl_804BDC2C = 1.0f / (f32)count;
}

/**
 * @brief Unused
 */
extern "C" void fn_802F5A68() {}

/**
 * @brief Forwards to the layout extension of the owned object
 *
 * @param pObj Object
 */
extern "C" void fn_802F5A6C(Unk80311040Owner* pObj) {
    fn_80310058(pObj->mpLytEx);
}

/**
 * @brief Forwards to the layout extension of the owned object
 *
 * @param pObj Object
 */
extern "C" void fn_802F5A74(Unk80311040Owner* pObj) {
    fn_80310068(pObj->mpLytEx);
}

/**
 * @brief Gets the current controller index
 *
 * @param pObj Object
 */
extern "C" s32 fn_802F5A7C(Unk80311040Owner* pObj) {
    if (pObj->unk14 == 0) {
        Unk80311040State* pState = pObj->mpState;
        if (!(pState->unk1E & 0x20)) {
            return pState->unk18;
        }
        return fn_801F93FC(lbl_804BF740);
    }
    return -1;
}

/**
 * @brief Gets the current controller index
 *
 * @param pObj Object
 */
extern "C" s32 fn_802F5AB0(Unk80311040Owner* pObj) {
    s32 index;

    if (pObj->unk14 == 0) {
        index = fn_802F5A7C(pObj);
        return (s8)fn_801F93C4(lbl_804BF740, index);
    }

    return -1;
}

/**
 * @brief Updates the strike zone display
 *
 * @param pObj Object
 */
// TODO(fork): 96.66% registers: the clamp helper is inlined three times; the
// FPRs of the averaged vector and of the x-axis clamp still differ from retail.
// fabricated
static inline void ClampAxis(f32* pDest, const f32& rValue, s32 axis) {
    f32 absValue = nw4r::math::FAbs(rValue);

    if (absValue >= lbl_80390D48[axis]) {
        f32 max = lbl_80390D54[axis];
        f32 ratio;
        if (absValue <= lbl_80390D48[axis]) {
            ratio = 0.0f;
        } else if (absValue >= max) {
            ratio = 1.0f;
        } else {
            ratio = (absValue - lbl_80390D48[axis]) /
                    (max - lbl_80390D48[axis]);
        }
        f32 sign = rValue > 0.0f ? 1.0f : -1.0f;
        *pDest = sign * ratio;
    }
}

extern "C" void fn_802F5B1C(Unk80311040Owner* pObj) {
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 avg;

    pObj->unkA4[0] = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->unkA4[1] = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->unkA4[2] = VEC3_ZERO__12RPUtlDohMath[2];

    nw4r::math::VEC3Sub(&vec, (nw4r::math::VEC3*)pObj->unk84[0],
                        (nw4r::math::VEC3*)pObj->unk84[1]);
    nw4r::math::VEC3Len(&vec);

    if (nw4r::math::FAbs(pObj->unk9C[0] - pObj->unk9C[1]) <= 0.7f) {
        f32 stateVal = pObj->mpState->unk3CC;
        if (0.0f == stateVal) {
            pObj->unk20 = 2;
        }

        nw4r::math::VEC3Add(&avg, (nw4r::math::VEC3*)pObj->unk84[0],
                            (nw4r::math::VEC3*)pObj->unk84[1]);
        nw4r::math::VEC3Scale(&avg, &avg, 0.5f);

        ClampAxis(&pObj->unkA4[0], avg.x, 0);
        ClampAxis(&pObj->unkA4[1], avg.y, 1);
        ClampAxis(&pObj->unkA4[2], avg.z, 2);
    }
}

/**
 * @brief Updates the boxing scene
 *
 * @param pObj Object
 */
// fabricated
static inline void UpdateAccelAxis(f32* pOut, f32 value) {
    if (value != *(f32*)__float_nan &&
        0.0f <= nw4r::math::FAbs(value) &&
        nw4r::math::FAbs(value) < 100.0f) {
        *pOut = value;
    }
}

// fabricated
static inline void GetColumn(const nw4r::math::MTX34& rMtx, int column,
                             nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = rMtx.m[0][column];
        pOut->y = rMtx.m[1][column];
        pOut->z = rMtx.m[2][column];
    }
}

// fabricated
static inline void SetColumn(nw4r::math::MTX34& rMtx, int column,
                             const nw4r::math::VEC3* pVec) {
    if (pVec != NULL) {
        rMtx.m[0][column] = pVec->x;
        rMtx.m[1][column] = pVec->y;
        rMtx.m[2][column] = pVec->z;
    }
}

// fabricated
static inline void ApplyHandState(Unk80311040Owner* pObj, int i) {
    if (pObj->unk18[i]->unk88 != 0) {
        (&pObj->unk24)[i].unk14 = pObj->unk18[i]->unk8C;
        (&pObj->unk24)[i].unk10 = pObj->unk18[i]->unk88;
        (&pObj->unk24)[i].unkC |= 8;
        if (pObj->unk18[i]->unk88 == 1) {
            (&pObj->unk24)[i].unkC |= 0x20;
        } else if (pObj->unk18[i]->unk88 == 2) {
            (&pObj->unk24)[i].unkC |= 0x40;
        } else if (pObj->unk18[i]->unk88 == 3) {
            (&pObj->unk24)[i].unkC |= 0x80;
        }
    }
}

// TODO(fork): 99.75% registers: three register-only regions left. The ternary result of
// FSqrt lands in f0 instead of f1, and the clamp's value/limit pair swaps f0 with f2;
// declaration order, const locals, literals, a member form and a reference helper all
// leave the assignment unchanged, and flagsweep finds no compiler or flag set better.
extern "C" void fn_802F5D84(Unk80311040Owner* pObj) __attribute__((never_inline));
extern "C" void fn_802F5D84(Unk80311040Owner* pObj) {
    s32 index = fn_802F5AB0(pObj);

    if (index == -1) {
        return;
    }

    bool useDefault = false;
    EGG::CoreController* pCtrl =
        EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(index);

    nw4r::math::VEC3 handPos[2];
    f32 handLen[2];

    for (s32 i = 0; i < 2; i++) {
        s32 sample = pCtrl->getReadLength();

        if (sample > 0) {
            EGG::CoreStatus* pStatus = pCtrl->getCoreStatus(0);
            nw4r::math::VEC3 accel(0.0f, -1.0f, 0.0f);

            switch (i) {
            case 0:
                if (pStatus->dev_type == 1) {
                    while (--sample >= 0) {
                        EGG::CoreStatus* pSample =
                            pCtrl->getCoreStatus(sample);

                        UpdateAccelAxis(&accel.x, pSample->ex_status.fs.acc.x);
                        UpdateAccelAxis(&accel.y, pSample->ex_status.fs.acc.y);
                        UpdateAccelAxis(&accel.z, pSample->ex_status.fs.acc.z);
                        fn_801BAF60(pObj->unk18[i], accel.x, accel.y, accel.z);
                    }
                } else {
                    useDefault = true;
                }
                break;
            case 1:
                while (--sample >= 0) {
                    EGG::CoreStatus* pSample = pCtrl->getCoreStatus(sample);

                    UpdateAccelAxis(&accel.x, pSample->acc.x);
                    UpdateAccelAxis(&accel.y, pSample->acc.y);
                    UpdateAccelAxis(&accel.z, pSample->acc.z);
                    fn_801BAF60(pObj->unk18[i], accel.x, accel.y, accel.z);
                }
                break;
            }

            if (pStatus->hold & lbl_804C5390[i]) {
                (&pObj->unk24)[i].unkC |= 1;
            }
            if (pStatus->trig & lbl_804C5390[i]) {
                (&pObj->unk24)[i].unkC |= 2;
            }
            if (pStatus->release & lbl_804C5390[i]) {
                (&pObj->unk24)[i].unkC |= 4;
            }
        } else {
            useDefault = true;
        }

        if (useDefault) {
            fn_801BAF60(pObj->unk18[i], 0.0f, 0.0f, -1.0f);
        }

        ((Unk802C9A24ObjVt*)pObj->unk18[i])->update();

        Unk802C9A24Obj* pHand = pObj->unk18[i];
        handPos[i].x = pHand->mPos.x;
        handPos[i].y = pHand->mPos.y;
        handPos[i].z = pHand->mPos.z;
        handLen[i] = nw4r::math::FSqrt(handPos[i].x * handPos[i].x +
                                       handPos[i].y * handPos[i].y +
                                       handPos[i].z * handPos[i].z);
        f32 len = handLen[i];
        f32 diff = nw4r::math::FAbs(len - 1.0f);

        if (len > 0.0f && diff <= 2.0f) {
            f32 inv = 1.0f / handLen[i];
            nw4r::math::VEC3 vec;
            vec.x = handPos[i].x * inv;
            vec.y = handPos[i].z * inv;
            vec.z = handPos[i].y * inv;

            f32 lean;
            if (i == 0) {
                lean = -0.14f;
            } else {
                lean = -0.1f;
            }
            nw4r::math::MTX34 rot;
            PSMTXRotRad(rot, 'x', 3.1415927f * lean);
            PSMTXMultVec(rot, vec, vec);

            nw4r::math::VEC3 axis;
            axis.x = RPUtlDohMath::AXIS_ZN.x;
            axis.y = RPUtlDohMath::AXIS_ZN.y;
            axis.z = RPUtlDohMath::AXIS_ZN.z;
            f32 dot = nw4r::math::VEC3Dot(&vec, &axis);
            if (dot > 0.5f) {
                axis.x = RPUtlDohMath::AXIS_YN.x;
                axis.y = RPUtlDohMath::AXIS_YN.y;
                axis.z = RPUtlDohMath::AXIS_YN.z;
            } else if (dot < -0.5f) {
                axis.x = RPUtlDohMath::AXIS_YP.x;
                axis.y = RPUtlDohMath::AXIS_YP.y;
                axis.z = RPUtlDohMath::AXIS_YP.z;
            }

            nw4r::math::MTX34 mtx;
            PSMTXIdentity(mtx);
            SetColumn(mtx, 1, &vec);
            SetColumn(mtx, 2, &axis);
            RPUtlDohMath::MTX34Normalize(&mtx, &mtx,
                                         RPUtlDohMath::AxisOrder_YZ);
            GetColumn(mtx, 1, &vec);
            GetColumn(mtx, 2, &axis);

            (&pObj->unk24)[i].unk0 = vec.x;
            (&pObj->unk24)[i].unk4 = vec.y;
            (&pObj->unk24)[i].unk8 = vec.z;
        } else {
            (&pObj->unk24)[i].unk0 = (&pObj->unk54)[i].unk0;
            (&pObj->unk24)[i].unk4 = (&pObj->unk54)[i].unk4;
            (&pObj->unk24)[i].unk8 = (&pObj->unk54)[i].unk8;
            (&pObj->unk24)[i].unkC |= 0x100;
        }

        pObj->unk84[i][0] = handPos[i].x;
        pObj->unk84[i][1] = handPos[i].y;
        pObj->unk84[i][2] = handPos[i].z;
        f32 mag = PSVECMag((const Vec*)pObj->unk84[i]);
        f32 next = mag * 0.9f;
        pObj->unk9C[i] = next + pObj->unk9C[i] * (1.0f - 0.9f);
    }

    fn_802F5B1C(pObj);

    if (pObj->unk20 != 0) {
        pObj->unk20--;
    }

    if (pObj->unk20 == 0) {
        for (int i = 0; i < 2; i++) {
            ApplyHandState(pObj, i);
        }
    }

    f32 minValue = 0.0f;
    f32 maxValue = 1.0f;
    f32 value = pObj->unk24.unk14;
    if (value < minValue) {
        pObj->unk24.unk14 = minValue;
    } else if (value > maxValue) {
        pObj->unk24.unk14 = maxValue;
    }
    value = pObj->unk3C.unk14;
    if (value < minValue) {
        pObj->unk3C.unk14 = minValue;
    } else if (value > maxValue) {
        pObj->unk3C.unk14 = maxValue;
    }

    if (pObj->mpState->unk1E & 0x40) {
        Unk80311040Block tmp;
        tmp = pObj->unk3C;
        pObj->unk3C = pObj->unk24;
        pObj->unk24 = tmp;
    }
}

/**
 * @brief Starts controller rumble patterns
 *
 * @param pObj Object
 */
// TODO(fork): 99.62% registers: pStatus sits in r11 where retail uses r10; the rest matches
extern "C" void fn_802F65E8(Unk80311040Owner* pObj) {
    switch (pObj->GetUnk14()) {
    case 1:
    case 2:
    case 3:
        break;
    case 0: {
        int index = fn_802F5AB0(pObj);

        if (index == -1) {
            return;
        }

        EGG::CoreController* pCtrl =
            EGG_GET_INSTANCE(EGG::CoreControllerMgr)->getNthController(index);
        for (int i = 0; i < 2; i++) {
            Unk80311040Sub* pStatus = pObj->mpState->unkE8[i];
            if (pStatus->unk680 & 0x40) {
                if (pStatus->unk3E0 == 1 || pStatus->unk3E0 == 8) {
                    pCtrl->startPatternRumble("******", 0);
                } else if (pStatus->unk3E0 == 7) {
                    pCtrl->startPatternRumble("******--**-**", 0);
                } else {
                    const char* sRumblePatterns[5] = {
                        "**",
                        "*****--***--**",
                        "*******--***--****",
                        "*********--****--*****",
                        "*********-******-***-**-*****",
                    };
                    pCtrl->startPatternRumble(sRumblePatterns[pStatus->unk3E4], 0);
                }
            }
        }

        if (fn_802D98BC(pObj->mpState, 0x23)) {
            pCtrl->startPatternRumble("*******", 0);
        }
        break;
    }
    }
}

/**
 * @brief Updates the scene and copies its state to the layout
 *
 * @param pObj Object
 */
extern "C" void fn_802F678C(Unk80311040Owner* pObj) {
    if (pObj->mpState->unk14 == 2) {
        if (pObj->mpState->unk50 == 0xA) {
            pObj->unk14 = 2;
        } else {
            pObj->unk14 = 3;
        }
    }

    for (int i = 0; i < 2; i++) {
        (&pObj->unk54)[i] = (&pObj->unk24)[i];
        (&pObj->unk24)[i].unk0 = 0.0f;
        (&pObj->unk24)[i].unk4 = 1.0f;
        (&pObj->unk24)[i].unk8 = 0.0f;
        (&pObj->unk24)[i].unkC = 0;
        (&pObj->unk24)[i].unk14 = 0.0f;
        (&pObj->unk24)[i].unk10 = 0;
    }

    switch (pObj->unk14) {
    case 0:
        fn_802F5D84(pObj);
        break;
    case 1:
        fn_80310350(pObj->mpLytEx);
        break;
    case 2:
        fn_80310078(pObj->mpLytEx);
        break;
    case 3:
        break;
    default:
        break;
    }

    Unk80311040State* pState = pObj->mpState;
    pState->unk20 = pObj->unk24;
    pState->unk38 = pObj->unk3C;
}

/**
 * @brief Updates the boxing scene state
 *
 * @param pObj Object
 */
extern "C" void fn_802F6928(Unk80311040Owner* pObj) {
    s16 id = (s16)fn_80304990(
        (Unk80304A5C*)lbl_804BF958->unk9C->unk438,
        pObj->mpState->unkB8->unk28);

    if (id != -1) {
        pObj->mpLytEx->unk88 = id;
        pObj->mpLytEx->unk8C =
            ((Unk80304A5C*)lbl_804BF958->unk9C->unk438)->mUnk80;
    } else {
        pObj->mpLytEx->unk88 = 0xC;
        pObj->mpLytEx->unk8C =
            ((Unk80304A5C*)lbl_804BF958->unk9C->unk438)->mUnk80;
    }

    pObj->unk20 = 0;
    pObj->unkA4[0] = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->unkA4[1] = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->unkA4[2] = VEC3_ZERO__12RPUtlDohMath[2];
    fn_80310E40(pObj->mpLytEx);
}

/**
 * @brief Initializes the boxing scene
 *
 * @param pObj Object
 */
extern "C" void fn_802F69F0(Unk80311040Owner* pObj) {
    int i;

    for (i = 0; i < 2; i++) {
        ((Unk802C9A24ObjVt*)pObj->unk18[i])->unk0C();
        ((Unk802C9A24ObjVt*)pObj->unk18[i])->unk14();
        pObj->unkB4[i] = 0;
        (&pObj->unk24)[i].unk0 = 0.0f;
        (&pObj->unk24)[i].unk4 = -1.0f;
        (&pObj->unk24)[i].unk8 = 0.0f;
        (&pObj->unk24)[i].unkC = 0;
        (&pObj->unk24)[i].unk14 = 0.0f;
        (&pObj->unk24)[i].unk10 = 0;
        (&pObj->unk54)[i] = (&pObj->unk24)[i];
        pObj->unk84[i][0] = 0.0f;
        pObj->unk84[i][1] = -1.0f;
        pObj->unk84[i][2] = 0.0f;
        pObj->unk9C[i] = 1.0f;
    }

    pObj->unk14 = 0;
    if (pObj->mpState->unk1C == 0) {
        if (pObj->mpState->unk14 == 2) {
            pObj->unk14 = 3;
        } else {
            pObj->unk14 = 1;
        }
    }

    fn_80310FA8(pObj->mpLytEx);
    s16 id = (s16)fn_80304990(*(u8**)(*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438),
                             *(u8*)(*(u8**)((u8*)pObj->mpState + 0xB8) + 0x28));
    if (id != -1) {
        pObj->mpLytEx->unk88 = id;
        pObj->mpLytEx->unk8C = *(f32*)(*(u8**)(*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438) + 0x80);
    } else {
        pObj->mpLytEx->unk88 = 0xC;
        pObj->mpLytEx->unk8C = *(f32*)(*(u8**)(*(u8**)((u8*)lbl_804BF958 + 0x9C) + 0x438) + 0x80);
    }

    pObj->unk20 = 0;
    pObj->unkA4[0] = VEC3_ZERO__12RPUtlDohMath[0];
    pObj->unkA4[1] = VEC3_ZERO__12RPUtlDohMath[1];
    pObj->unkA4[2] = VEC3_ZERO__12RPUtlDohMath[2];
    fn_80310E40(pObj->mpLytEx);
}

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" u8* fn_802F6BE0(u8* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @param pState State object of the owner
 */
extern "C" Unk80311040Owner* fn_802F6C20(Unk80311040Owner* pObj,
                                         Unk80311040State* pState) {
    pObj->mpState = pState;
    // TODO(fork): the class is polymorphic in the binary (vtable lbl_803C9878 at
    // 0xC); its virtuals are free functions here until they become methods.
    pObj->mpVtbl = lbl_803C9878;
    pObj->unk14 = 0;

    u8* pBase = (u8*)pObj;
    for (int i = 0; i < 2; i++) {
        u8* pItem = (u8*)::operator new(0xA4);
        if (pItem != NULL) {
            pItem = (u8*)fn_802C9A24(pItem, 7, 0x190, i);
        }
        // TODO(fork): byte offset kept: the typed `pObj->unk18[i]` store folds
        // the offset into the base register and drops this function to 91.68%.
        *(u8**)(pBase + 0x18 + i * 4) = pItem;
    }

    Unk80311040* pLytEx = new Unk80311040;
    if (pLytEx != NULL) {
        pLytEx = fn_80311040(pLytEx, pObj);
    }
    pObj->mpLytEx = pLytEx;

    return pObj;
}

/**
 * @brief Always returns true
 */
extern "C" u32 fn_802F6CD0() {
    return 1;
}
