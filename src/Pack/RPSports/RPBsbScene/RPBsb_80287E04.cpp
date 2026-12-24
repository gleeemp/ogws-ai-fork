#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Functions
extern "C" void fn_801BF1CC(void* pOut, void* pA, void* pB);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" s32 fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80258820(void* pObj);
extern "C" void fn_8025892C(void* pObj, void* pArg);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_8026038C(void* pObj, s32 arg);
extern "C" void fn_80260ED8(void* pObj, const RPUtlVec3* pStr, f32 arg, s32 flag);
extern "C" void fn_802622F8(void* pObj);
extern "C" void fn_8026230C(void* pObj);
extern "C" void fn_80262334(void* pObj);
extern "C" void fn_80262344(void* pObj, void* pArg, f32 arg);
extern "C" void fn_8026256C(void* pObj, s32 arg);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" s32 fn_802629CC(void* pObj);
extern "C" void fn_80262320(void* pObj);
extern "C" void fn_801BF32C(void* pOut, void* pIn, f32 scale);
extern "C" void fn_801BF308(void* pOut, void* pA, void* pB);
extern "C" void fn_801BF3E8(void* pOut, void* pA, void* pB);
extern "C" void fn_80262364(void* pObj, void* pVec, f32 arg);
extern "C" void fn_80260334(void* pObj);
extern "C" void fn_80263158(void* pObj);
extern "C" void fn_802631C8(void* pObj, f32 arg1, f32 arg2);
extern "C" void fn_802859B8(void* pObj, void* pArg, s32 arg);
extern "C" void fn_80261CF0(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_80261DA0(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_80262010(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_802621B4(RPBsbBattingSubObj* pObj, s32 arg);
extern "C" void fn_80264EB4(void* pOut, void* pObj);
extern "C" void fn_80264E98(void* pOut, void* pObj);
extern "C" s32 fn_80264ED0(void* pObj);
extern "C" void fn_80264EE0(void* pOut, void* pObj);
extern "C" s32 fn_80265074(void* pObj, s32* pOut);
extern "C" void fn_802858F0(void* pOut, RPBsbBattingObj* pObj);
extern "C" void fn_80285A94(RPBsbBattingObj* pObj, f32 arg);

// Extern Data
// Vectors of the unit; RPBsbBatting.cpp uses some of them
RPUtlVec3 lbl_804A87DC(0.0f, 1.0f, 0.0f);
RPUtlVec3 lbl_804A87F4(0.0f, 0.0f, 0.0f);
RPUtlVec3 lbl_804A880C(3.0f, 0.0f, 2.0f);
RPUtlVec3 lbl_804A8824(3.0f, 0.0f, 0.0f);
RPUtlVec3 lbl_804A883C(-1.0f, 0.2f, 1.0f);
RPUtlVec3 lbl_804A8854(0.8f, -1.0f, 0.7f);
RPUtlVec3 lbl_804A886C(0.5f, 1.0f, 0.1f);
RPUtlVec3 lbl_804A8884(0.3f, 1.0f, 0.1f);
RPUtlVec3 lbl_804A889C(-0.6f, 1.0f, 0.1f);
RPUtlVec3 lbl_804A88B4(0.1f, -0.1f, 1.0f);
RPUtlVec3 lbl_804A88CC(0.0f, -3.0f, 0.0f);
extern void* lbl_804BF818;
extern f32 lbl_804BE668[2];
extern f32 lbl_804BE670[2];
extern f32 lbl_804BE678[2];
extern f32 lbl_804BE690;
f32 lbl_804BE680 = 5.0f;
f32 lbl_804BE684 = 3.0f;
f32 lbl_804BE694 = 0.1f;
f32 lbl_804BE724 = 0.2f;
f32 lbl_804BE728 = 24.0f;
f32 lbl_804BE72C = 40.0f;
f32 lbl_804BE730 = 10.0f;
f32 lbl_804BE734 = 30.0f;

struct RPBsbVec {
    f32 x;
    f32 y;
    f32 z;
};

//! @brief Calls the member function pointer at offset 0x8
struct RPBsbPmfInner {
    virtual void v0();
};

struct RPBsbPmfOuter8 {
    u8 mPad[4];
    RPBsbPmfInner* mpObj;             // at 0x4
    void (RPBsbPmfInner::*mpPmf)();   // at 0x8
};

struct RPBsbPmfOuter14 {
    u8 mPad[4];
    RPBsbPmfInner* mpObj;              // at 0x4
    u8 mPad2[0xC];
    void (RPBsbPmfInner::*mpPmf2)();   // at 0x14
};

extern "C" void fn_802898C0(RPBsbPmfOuter14* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

extern "C" void fn_80289890(RPBsbPmfOuter8* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80289850(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80288E50(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_80288E48(RPBsbBattingObj* pObj, u32 arg) {
    pObj->mpUnk24C = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80288E44(RPBsbBattingObj* pObj) {
    fn_801C4914(pObj);
}

//! @brief Tests whether any batting pane is attached
extern "C" s32 fn_80288DD8(RPBsbBattingObj* pObj) {
    if (fn_801C4900(pObj, &pObj->mUnk2C) != 0 || fn_801C4900(pObj, &pObj->mUnk4C) != 0 ||
        fn_801C4900(pObj, &pObj->mUnk20C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

//! @brief Releases the current batting pane
extern "C" void fn_80288D88(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    if (pInner->mUnk114 == 2) {
        fn_801C48F4(pObj, &pObj->mUnk20C);
    } else {
        fn_801C48F4(pObj, &pObj->mUnk4C);
    }
    fn_80258820(pInner);
}

//! @brief Resets the batting object
extern "C" void fn_80288D1C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_8025892C(pInner, &pInner->mUnk1B8);
    fn_80263158(pInner);
    fn_802631C8(pInner, 1.0f, 1.0f);
    fn_80262334(pInner);
    fn_801C48F4(pObj, &pObj->mUnk2C);
}

//! @brief Releases the batting object
extern "C" void fn_80288C2C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    if (fn_801C4900(pObj, &pObj->mUnk2C) != 0 || fn_801C4900(pObj, &pObj->mUnk4C) != 0) {
        fn_801C48F4(pObj, &pObj->mUnk2C);
        goto end;
    }
    if (fn_801C4900(pObj, &pObj->mUnk20C) != 0) {
        goto end;
    }
    if (fn_801C4900(pObj, &pObj->mUnk22C) != 0) {
        goto end;
    }
    if (fn_802629CC(pInner) != 0) {
        fn_802631C8(pInner, 1.0f, 1.0f);
    } else {
        fn_802631C8(pInner, 1.5f, 1.0f);
    }
    fn_802859B8(pObj, &pInner->mUnk1B8, 1);
end:
    pInner->mUnk124 = 0;
    fn_80262344(pInner, &lbl_804A87DC, lbl_804BE694);
}

extern "C" void fn_80288C24(RPBsbBattingObj* pObj) {
    fn_801C48F4(pObj, &pObj->mUnk1AC);
}

//! @brief Tests whether either batting pane is attached
extern "C" s32 fn_80288BCC(RPBsbBattingObj* pObj) {
    if (fn_801C4900(pObj, &pObj->mUnk16C) != 0 || fn_801C4900(pObj, &pObj->mUnk18C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

extern "C" void fn_80288BC4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk8C);
}

extern "C" void fn_80288BBC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnkAC);
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288B4C(RPBsbBattingObj* pObj) {
    if ((fn_801C4900(pObj, &pObj->mUnk12C) != 0 && pObj->mUnk250 == 3) ||
        (fn_801C4900(pObj, &pObj->mUnk14C) != 0 && pObj->mUnk250 == 2)) {
        return 1;
    }
    return 0;
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288ADC(RPBsbBattingObj* pObj) {
    if ((fn_801C4900(pObj, &pObj->mUnk12C) != 0 && pObj->mUnk250 == 3) ||
        (fn_801C4900(pObj, &pObj->mUnk14C) != 0 && pObj->mUnk250 == 2)) {
        return 1;
    }
    return 0;
}

extern "C" void fn_80288AD4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk22C);
}

extern "C" void fn_80288ACC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1AC);
}

extern "C" void fn_80288AC4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1CC);
}

extern "C" void fn_80288ABC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1EC);
}

extern "C" void fn_80288AB4(RPBsbBattingObj* pObj) {
    fn_801C48F4(pObj, &pObj->mUnk2C);
}

//! @brief Sets up the batting swing object
extern "C" void fn_8028898C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;

    fn_802631C8(pInner, 1.0f, 1.0f);
    fn_80262320(pInner);
    fn_80260334(pInner);
    if (pInner->mUnk114 == 2) {
        fn_80260ED8(pInner, &lbl_804A883C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, &lbl_804A8854, lbl_804BE684, 0);
    }
    fn_80262344(pInner, &lbl_804A87DC, 1.0f);
    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnkDC, &a);
    bool shortSwing = b.LenSq() <= 1.1920929e-07f;
    if (!shortSwing) {
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        fn_80262364(pInner, &b, 1.0f);
    }
    f32 value = 0.0f;
    pInner->mUnk164.x = pInner->mUnk164.y = pInner->mUnk164.z = value;
    pInner->mUnk3E1 = 0;
    pInner->mUnk3D8 = lbl_804BE680;
}

extern "C" void fn_80288988() {}

//! @brief Sets up the batting cursor
extern "C" void fn_8028890C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_8026038C(pInner, 0);
    fn_802622F8(pInner);
    if (pInner->mUnk114 == 2) {
        fn_80260ED8(pInner, &lbl_804A883C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, &lbl_804A8854, lbl_804BE684, 0);
    }
}

//! @brief Updates the batting aim from the swing vector
extern "C" void fn_8028879C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    RPBsbVec a;
    RPBsbVec b;
    RPBsbVec out;
    f32 speed = pInner->mUnk118;

    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnk188, &a);
    f32 zero = 0.0f;
    b.y = zero;
    bool shortSwing = b.x * b.x + b.y * b.y + b.z * b.z <= 1.1920929e-07f;
    if (shortSwing) {
        out.x = out.y = out.z = zero;
        fn_80260334(pInner);
        fn_801C48F4(pObj, &pObj->mUnk10C);
    } else {
        f32 mag = PSVECMag((Vec*)&b);
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        f32 limit = pInner->mUnk224 * speed;
        if (mag > limit) {
            RPBsbVec v;
            fn_801BF32C(&v, &b, limit);
            out.x = v.x;
            out.y = v.y;
            out.z = v.z;
        } else {
            RPBsbVec v;
            fn_801BF32C(&v, &b, mag);
            out.x = v.x;
            out.y = v.y;
            out.z = v.z;
            fn_80260334(pInner);
            fn_801C48F4(pObj, &pObj->mUnk10C);
        }
    }
    pInner->mUnk164.x = out.x;
    pInner->mUnk164.y = out.y;
    pInner->mUnk164.z = out.z;
}

//! @brief Updates the batting object's aim vector
extern "C" void fn_80288738(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    RPBsbVec a;
    RPBsbVec b;

    pObj->mUnk254 = 0.0f;
    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnk188, &a);
    pInner->mUnk164.x = b.x;
    pInner->mUnk164.y = b.y;
    pInner->mUnk164.z = b.z;
}

//! @brief Advances the batting swing and normalizes its direction
extern "C" void fn_8028865C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    RPBsbVec a;
    RPBsbVec b;
    f32 speed = pInner->mUnk118;

    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnkDC, &a);
    bool shortSwing = b.x * b.x + b.y * b.y + b.z * b.z <= 1.1920929e-07f;
    if (!shortSwing) {
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        fn_80262364(pInner, &b, lbl_804BE724);
    }
    if ((pObj->mUnk254 += speed) > 30.0f) {
        fn_80260334(pInner);
        fn_801C48F4(pObj, &pObj->mUnk2C);
    }
}

//! @brief Stops the batting object and resets its speed
extern "C" void fn_80288600(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_802631C8(pInner, 1.0f, 1.0f);
    fn_80262334(pInner);
    pInner->mUnk124 = 0;
    pObj->mUnk254 = 0.0f;
}

//! @brief Updates the batting swing state
extern "C" void fn_80288470(RPBsbBattingObj* pObj) {
    RPBsbVec v;
    RPBsbBattingLeafObj* p8;
    RPBsbBattingSubObj* p = pObj->mpUnk24C;
    RPBsbBattingSub54Obj* pInner = p->mpUnk54;
    f32 speed = p->mUnk118;
    p8 = pInner->mpUnk8;

    fn_80254AD0(&v, p8);
    v.y = 0.0f;
    PSVECMag((Vec*)&v);

    s32 ret = fn_802629CC(p);

    s32 flag = 0;
    if (p8->mUnkAD != 0) {
        p->mUnk124 = 1;
        p->mUnk3F0 = 0;
        pObj->mUnk254 += speed;

        f32 limit;
        switch (p->mUnk114) {
        case 1:
            limit = lbl_804BE730;
            break;
        case 2:
            limit = lbl_804BE734;
            break;
        default:
            limit = (ret != 0) ? lbl_804BE728 : lbl_804BE72C;
            break;
        }

        if (pObj->mUnk254 > limit) {
            s32 a = p->mUnk400;
            s32 b = p->mUnk404;

            if (ret != 0) {
                switch (p->mUnk114) {
                case 1:
                    if (a >= 0 && a < 2) {
                        flag = 1;
                    }
                    break;
                case 2:
                    if (a == 0) {
                        flag = 1;
                    }
                    break;
                default:
                    if (b >= 0 && b < 2) {
                        flag = 1;
                    }
                    break;
                }
            } else if (b >= 0 && b <= 1) {
                flag = 1;
            }
        }
    }

    if (flag != 0 && p8->mUnkA9 == 0) {
        fn_801C48F4(pObj, &pObj->mUnk6C);
    }
}

//! @brief Resets the batting state object
extern "C" void fn_802883F4(RPBsbBattingObj* pObj) {
    f32 value = 0.0f;

    pObj->mUnk254 = value;
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    pInner->mUnk3FD = 0;
    pInner->mUnk3E4 = value;
    fn_8026230C(pInner);
    fn_8026038C(pInner, 0);
    pInner->mUnk408 = 0;
    pInner->mUnk409 = 0;
    pInner->mUnk3DC = lbl_804BE680;
    pInner->mUnk3D8 = lbl_804BE680;
    fn_8026256C(pInner, 0);
}

//! @brief Updates the batting swing
extern "C" void fn_80287E04(RPBsbBattingObj* pObj) {
    nw4r::math::VEC3 vC0, vB4, vA8, v9C, v90, v84, v78, v6C, v60, v54, v48, v3C;
    nw4r::math::VEC3 v30, v24, v18, vC;
    s32 state;

    RPBsbBattingLeafObj* p8;
    RPBsbBattingSubObj* pSub;
    u8 bAB;
    RPBsbBattingSub54Obj* p54;
    RPBsbFielders* p234;

    pSub = pObj->mpUnk24C;
    f32 speed = pSub->mUnk118;

    fn_80261CF0(pSub);
    s32 ret = fn_802629CC(pSub);

    p54 = pSub->mpUnk54;
    p234 = pSub->mpUnk234;
    p8 = p54->mpUnk8;
    s32 r25 = fn_80264ED0(p234);
    bAB = p8->mUnkAB;

    fn_80264EB4(&vC0, p234);
    fn_80264E98(&vB4, p234);
    fn_802858F0(&v30, pObj);

    vA8.x = v30.x;
    vA8.z = v30.z;
    vA8.y = 0.0f;

    fn_80254AD0(&v9C, p8);
    v9C.y = 0.0f;
    f32 mag = PSVECMag((Vec*)&v9C);

    static RPUtlVec3 sUp(0.0f, 1.0f, 0.0f);

    fn_80264EE0(&v84, p234);
    v84.y = 0.0f;

    fn_801BF1CC(&v78, &v84, &pSub->mUnkDC);
    fn_801BF1CC(&v6C, &v84, &vA8);
    fn_801BF1CC(&v60, &v9C, &vA8);
    fn_801BF3E8(&v54, &v60, &v78);
    fn_801BF308(&v24, &vA8, &v60);
    fn_801BF1CC(&v48, &v24, &v54);

    f32 f29 = nw4r::math::VEC3Dot(&v6C, &v78);
    f32 f28 = nw4r::math::VEC3Dot(&v60, &v78);

    fn_801BF1CC(&v3C, &v60, &v54);
    f32 mag2 = PSVECMag((Vec*)&v3C);

    s32 flag = 0;
    if (pSub->mUnk114 == 2) {
        v90 = v9C;
    } else if (ret != 0) {
        if (pSub->mUnk3FD != 0) {
            pObj->mUnk254 += speed;
            if (pSub->mUnk114 == 1) {
                if (mag > 180.0f) {
                    flag = 1;
                }
            } else if (mag > 380.0f) {
                flag = 1;
            }
            v90 = v9C;
        } else if (f29 < 0.0f) {
            if (bAB != 0) {
                if (mag2 < 4.0f) {
                    v90 = v9C;
                } else {
                    fn_801BF308(&v18, &v84, &v9C);
                    fn_801BF32C(&vC, &v18, 0.5f);
                    v90 = vC;
                }
            } else {
                v90 = vC0;
            }
        } else if (f28 < 0.0f) {
            v90 = v48;
        } else {
            v90 = v9C;
        }
    } else {
        if (pSub->mUnk3FD != 0 || p54->mUnkE != 0) {
            v90 = v9C;
        } else if (bAB == 0 && r25 == 0) {
            v90 = vC0;
        } else if (bAB != 0) {
            if (mag2 < 4.0f) {
                v90 = v9C;
            } else {
                v90 = v48;
            }
        } else {
            v90 = vC0;
        }
    }

    pSub->mUnk188.x = v90.x;
    pSub->mUnk188.y = v90.y;
    pSub->mUnk188.z = v90.z;

    u32 r22 = pSub->mUnk404;
    if ((s32)r22 < 0 || (s32)r22 >= 2) {
        r22 = 1;
    }

    f32 value = pSub->mpUnk50->VF_0x48();
    if (ret != 0) {
        if (pSub->mUnk114 == 1) {
            value = value * lbl_804BE668[r22];
            fn_802631C8(pSub, value, 1.0f);
        } else {
            value = value * lbl_804BE670[r22];
            fn_802631C8(pSub, value, 1.8f);
        }
    } else {
        value = value * lbl_804BE678[r22];
        fn_802631C8(pSub, value, 1.0f);
    }

    s32 status = fn_80265074(p234, &state);

    pSub->mUnk3EC = fn_80261DA0(pSub);

    if (flag != 0) {
        fn_801C48F4(pObj, &pObj->mUnkEC);
    } else if (fn_80262010(pSub) != 0) {
        fn_801C48F4(pObj, &pObj->mUnk8C);
    } else if (pSub->mUnk3EC > 0 && p8->mUnkA9 == 0 && pSub->mUnk3FD == 0) {
        fn_801C48F4(pObj, &pObj->mUnkAC);
    } else if (fn_802621B4(pSub, 1) != 0) {
        fn_801C48F4(pObj, &pObj->mUnk12C);
    } else if (status != 0 && pSub->mUnk114 != state) {
        fn_802631C8(pSub, 1.8f, 1.0f);
        fn_80260ED8(pSub, &lbl_804A8854, 3.0f, 0);
        fn_802859B8(pObj, &pSub->mUnk1B8, 1);
    }

    fn_80285A94(pObj, pSub->mUnk118);
}

//! @brief Constructs the batting object and its seventeen sequence states
RPBsbBattingObj::RPBsbBattingObj() {
    mUnk250 = 0;
    mUnk254 = 0.0f;

    mUnk2C.set(this, &RPBsbBattingObj::VF_0x20, &RPBsbBattingObj::VF_0x24);
    mUnk4C.set(this, &RPBsbBattingObj::VF_0x38, &RPBsbBattingObj::VF_0x3C);
    mUnk6C.set(this, &RPBsbBattingObj::VF_0x40, &RPBsbBattingObj::VF_0x44);
    mUnk8C.set(this, &RPBsbBattingObj::VF_0x48, &RPBsbBattingObj::VF_0x4C);
    mUnkAC.set(this, &RPBsbBattingObj::VF_0x50, &RPBsbBattingObj::VF_0x54);
    mUnkCC.set(this, &RPBsbBattingObj::VF_0x28, &RPBsbBattingObj::VF_0x2C);
    mUnkEC.set(this, &RPBsbBattingObj::VF_0x58, &RPBsbBattingObj::VF_0x5C);
    mUnk10C.set(this, &RPBsbBattingObj::VF_0x30, &RPBsbBattingObj::VF_0x34);
    mUnk12C.set(this, &RPBsbBattingObj::VF_0x60, &RPBsbBattingObj::VF_0x64);
    mUnk14C.set(this, &RPBsbBattingObj::VF_0x68, &RPBsbBattingObj::VF_0x6C);
    mUnk16C.set(this, &RPBsbBattingObj::VF_0x70, &RPBsbBattingObj::VF_0x74);
    mUnk18C.set(this, &RPBsbBattingObj::VF_0x78, &RPBsbBattingObj::VF_0x7C);
    mUnk1AC.set(this, &RPBsbBattingObj::VF_0x80, &RPBsbBattingObj::VF_0x84);
    mUnk1CC.set(this, &RPBsbBattingObj::VF_0x88, &RPBsbBattingObj::VF_0x8C);
    mUnk1EC.set(this, &RPBsbBattingObj::VF_0x90, &RPBsbBattingObj::VF_0x94);
    mUnk20C.set(this, &RPBsbBattingObj::VF_0x98, &RPBsbBattingObj::VF_0x9C);
    mUnk22C.set(this, &RPBsbBattingObj::VF_0xA0, &RPBsbBattingObj::VF_0xA4);
}
