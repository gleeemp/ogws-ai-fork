#include <types.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80264194.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>
#include <Pack/RPUtility/RPUtlLerp.h>
#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Data
extern f32 lbl_804BE688;
extern f32 lbl_804BE6FC;
extern f32 lbl_804BE700;
extern f32 lbl_804BE704;
extern f32 lbl_804BE794;
extern f32 lbl_804BE6F4;
extern f32 lbl_804BE74C;
extern const f32 lbl_804BE750;
extern f32 lbl_804BE738;
extern f32 lbl_804BE73C;
extern f32 lbl_804BE740;
extern f32 lbl_804BE744;
extern const f32 lbl_804BE748;
extern f32 lbl_804BE754;
extern f32 lbl_804BE710;
extern f32 lbl_804BE714;
extern f32 lbl_804BE718;
extern f32 lbl_804BE71C;
extern f32 lbl_804BE720;
extern f32 lbl_804BE6A0;
extern f32 lbl_804BE6F8;
extern f32 lbl_804BE708;
extern f32 lbl_804BE70C;
extern const f32 lbl_804BE784;
extern f32 lbl_804BE788;
extern const f32 lbl_804BE78C;
extern f32 lbl_804BE790;
extern f32 lbl_804BE68C;
extern f32 lbl_804BE698;
extern f32 lbl_804BE69C;
extern f32 lbl_804BE6A4;
extern f32 lbl_804BE6A8;
extern f32 lbl_804BE6AC;
extern f32 lbl_804BE6B0;
extern f32 lbl_804BE6B4;
extern f32 lbl_804BE6B8;
extern f32 lbl_804BE6BC;
extern f32 lbl_804BE6C0;
extern f32 lbl_804BE6C4;
extern f32 lbl_804BE6C8;
extern f32 lbl_804BE6CC;
extern f32 lbl_804BE6D0;
extern f32 lbl_804BE6D4;
extern f32 lbl_804BE6D8;
extern f32 lbl_804BE6DC;
extern f32 lbl_804BE6E0;
extern f32 lbl_804BE6E4;
extern f32 lbl_804BE6E8;
extern f32 lbl_804BE6EC;
extern f32 lbl_804BE6F0;
extern f32 lbl_804BE780;
extern const f32 lbl_804BE758;
extern f32 lbl_804BE75C;
extern const f32 lbl_804BE760;
extern f32 lbl_804BE764;
extern f32 lbl_804BE768;
extern f32 lbl_804BE76C;
extern const f32 lbl_804BE770;
extern f32 lbl_804BE774;
extern f32 lbl_804BE778;
extern f32 lbl_804BE77C;

// Declarations of functions defined in other units
extern "C" void fn_80260334(RPBsbBattingSubObj* pSub, void* pUnk);

extern "C" void fn_80260ED8(RPBsbBattingSubObj* pSub, nw4r::math::VEC3* pVec, f32 f, s32 unk);
extern "C" void fn_802622BC(RPBsbBattingSubObj* pSub);
extern "C" f32 fn_802622A0(RPBsbBattingSubObj* pSub);
extern "C" void fn_802622E4(RPBsbBattingSubObj* pSub);
extern "C" void fn_80262320(RPBsbBattingSubObj* pSub);
extern "C" s32 fn_8026278C(RPBsbBattingSubObj* pSub);
extern "C" void fn_80253400(RPBsbBattingSub54Obj* p54);
extern "C" void fn_802531C8(RPBsbBattingSub54Obj* p54, s32 unk);
extern "C" s32 fn_80261A90(RPBsbBattingSubObj* pSub, f32 f);
extern "C" void fn_80260314(RPBsbBattingSubObj* pSub);
extern "C" void fn_80262344(RPBsbBattingSubObj* pSub, const void* pData, f32 f);
extern "C" void fn_80261658(RPBsbBattingSubObj* pSub);
extern "C" void fn_80253060(nw4r::math::VEC3* pOut, RPBsbBattingLeafObj* pInner);
extern "C" void fn_80253470(RPBsbBattingSub54Obj* p54);
extern "C" void fn_80253DBC(RPBsbBattingSub54Obj* p54, s32 unk);
extern "C" void fn_80261CF0(RPBsbBattingSubObj* pSub);
extern "C" bool fn_802621B4(RPBsbBattingSubObj* pSub, s32 idx);
extern "C" void fn_80258820(RPBsbBattingSubObj* pSub);
extern "C" void fn_8026038C(RPBsbBattingSubObj* pSub, s32 unk);
// Functions this unit defines below, declared ahead of their uses
extern "C" void fn_80285870(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj);
extern "C" void fn_802859B8(RPBsbBattingObj* pObj, const nw4r::math::VEC3* pVec, bool flag);
extern "C" void fn_80285A94(RPBsbBattingObj* pObj, f32 f);
extern "C" void fn_802858F0(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj);
extern "C" void fn_802631C8(RPBsbBattingSubObj* pSub, f32 f1, f32 f2);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_802602F8(void* pOut, void* pObj, s32 idx);

extern "C" void fn_8025C0AC(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                           nw4r::math::VEC3* pB, f32 t);

extern "C" void fn_801C48F4(void* pObj, void* pUnk);

extern "C" void fn_801BEC50(nw4r::math::VEC3* pOut, const void* pMtx,
                           const nw4r::math::VEC3* pVec);

extern "C" void fn_801BEB18(void* pMtx);

extern "C" void fn_801BEAF4(nw4r::math::MTX34* pMtx,
                           const nw4r::math::VEC3* pAxis, f32 rad);

extern "C" void fn_80257470(nw4r::math::VEC3* pOut, void* pBox, s32 index);
extern "C" void fn_80254AEC(void* pObj, nw4r::math::VEC3* pVec);
extern "C" s32 fn_802629CC(void* pObj);
extern "C" void fn_8026044C(RPBsbBattingSubObj* pSub);
extern "C" void fn_80260300(RPBsbBattingSubObj* pSub);

extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut, const void* pMtx,
                           s32 idx);

extern "C" void fn_8026256C(RPBsbBattingSubObj* pSub, s32 unk);
extern "C" void fn_8025892C(RPBsbBattingSubObj* pSub, nw4r::math::VEC3* pVec);
extern "C" void fn_802622D0(RPBsbBattingSubObj* pSub);

extern "C" void fn_801BF1CC(void* pOut, const void* pA, const void* pB);

extern "C" s32 fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_802622F8(void* pObj);
extern "C" void fn_8026230C(void* pObj);
extern "C" void fn_80262334(void* pObj);
extern "C" s32 fn_80265074(RPBsbFielders* pObj, s32* pOut);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" void fn_801BF32C(void* pOut, const void* pIn, f32 scale);
extern "C" void fn_801BF308(void* pOut, const void* pA, const void* pB);
extern "C" void fn_801BF3E8(void* pOut, const void* pA, const void* pB);
extern "C" void fn_80262364(void* pObj, void* pVec, f32 arg);
extern "C" void fn_80263158(void* pObj);
extern "C" s32 fn_80261DA0(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_80262010(RPBsbBattingSubObj* pObj);
extern "C" void fn_80264EB4(void* pOut, void* pObj);
extern "C" void fn_80264E98(void* pOut, void* pObj);
extern "C" s32 fn_80264ED0(void* pObj);
extern "C" void fn_80264EE0(void* pOut, void* pObj);

// Data of the unit: the vector statics and the .sdata floats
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
    ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pInner);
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
        ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pInner);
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
            ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pInner);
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
        ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pInner);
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
        fn_802631C8(pSub, 1.5f, 1.0f);
        fn_80260ED8(pSub, &lbl_804A8854, 3.0f, 0);
        fn_802859B8(pObj, &pSub->mUnk1B8, 1);
    }

    fn_80285A94(pObj, pSub->mUnk118);
}

/**
 * @brief Clears the swing state and the bat placement
 *
 * @param pObj Object
 */
extern "C" void fn_80287D90(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = 0.0f;
    pObj->mUnk250 = 0;

    f32 f = fn_802622A0(pSub);
    pSub->mUnk164.x = 0.0f;
    pSub->mUnk164.y = f;
    pSub->mUnk164.z = 0.0f;

    fn_80262320(pSub);
    pSub->mpSound5C->unk60(0x16, 0);
}

/**
 * @brief Handles the bat state machine and the bat matrix
 *
 * @param pObj Object
 */
extern "C" void fn_80287CC8(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_80261CF0(pSub);

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk3FD) {
            fn_80260ED8(pSub, &lbl_804A886C, lbl_804BE684, 0);
            pObj->mUnk250++;
        }
        break;
    case 1:
        break;
    }

    if (fn_802621B4(pSub, 1)) {
        fn_801C48F4(pObj, &pObj->mUnk12C);
    } else if (0.0f == pSub->mUnk164.y) {
        fn_801C48F4(pObj, &pObj->mUnk6C);
    }
}

/**
 * @brief Rebuilds the bat matrix from the sub-object direction
 *
 * @param pObj Object
 */
extern "C" void fn_80287B1C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = 0.0f;
    pObj->mUnk250 = 0;
    fn_80262320(pSub);

    nw4r::math::VEC3 v50;
    fn_801BEC2C(&v50, &pSub->mUnk7C, 0);
    if (0.0f != v50.x || 0.0f != v50.y ||
        0.0f != v50.z) {
        PSVECNormalize(v50, v50);
    }

    f32 scale = pSub->mUnk3EC == 1 ? 1.0f : -1.0f;
    v50.x *= scale;
    v50.y *= scale;
    v50.z *= scale;

    nw4r::math::VEC3 v44;
    v44.x = v50.x;
    v44.z = v50.z;
    v44.y = lbl_804BE738;
    if (0.0f != v44.x || 0.0f != v44.y ||
        0.0f != v44.z) {
        PSVECNormalize(v44, v44);
    }

    fn_80262344(pSub, &v44, lbl_804BE694);

    nw4r::math::VEC3 v38;
    nw4r::math::VEC3 v2c;
    fn_801BF32C(&v2c, &v50, lbl_804BE73C);
    pSub->mUnk164.x = v2c.x;
    pSub->mUnk164.y = v2c.y;
    pSub->mUnk164.z = v2c.z;

    fn_801BEC2C(&v38, &pSub->mUnk7C, 2);

    nw4r::math::VEC3 v20;
    fn_801BF32C(&v20, &v50, lbl_804BE740);

    nw4r::math::VEC3 v14;
    fn_801BF32C(&v14, &v38, lbl_804BE744);

    nw4r::math::VEC3 v8;
    fn_801BF308(&v8, &v20, &v14);

    pSub->mUnk1D0.x = v8.x;
    pSub->mUnk1D0.y = v8.y;
    pSub->mUnk1D0.z = v8.z;
    pSub->mUnk1D0.y = lbl_804BE748;

    pSub->mpSound5C->unk60(0x17, 0);
}

/**
 * @brief Updates the bat charge from the sub-object animation
 *
 * @param pObj Object
 */
extern "C" void fn_80287930(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 f31 = 180.0f - 100.0f * pSub->mpUnk50->VF_0x48();
    f32 f30 = pSub->mUnk118;
    fn_80261CF0(pSub);

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk3FD) {
            nw4r::math::VEC3 vec;
            fn_80285870(&vec, pObj);
            fn_80260ED8(pSub, &vec, lbl_804BE680, 0);
            pObj->mUnk250++;
        }
        break;
    case 1:
        break;
    }

    pObj->mUnk254 += f30;
    pSub->mUnk164.x *= lbl_804BE69C;
    pSub->mUnk164.z *= lbl_804BE69C;

    s32 local8;
    s32 hit = fn_80265074(pSub->mpUnk234, &local8);
    if (fn_802621B4(pSub, 1)) {
        fn_801C48F4(pObj, &pObj->mUnk14C);
    } else if (hit != 0 && pSub->mUnk114 != local8) {
        fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
        pSub->mUnk164.z = 0.0f;
        pSub->mUnk164.y = 0.0f;
        pSub->mUnk164.x = 0.0f;
        pSub->mUnk1D0.z = 0.0f;
        pSub->mUnk1D0.y = 0.0f;
        pSub->mUnk1D0.x = 0.0f;
        fn_802631C8(pSub, 1.5f, 1.0f);
        fn_80260ED8(pSub, &lbl_804A8854, lbl_804BE684, 0);
        fn_802859B8(pObj, &pSub->mUnk1B8, true);
    } else if (pObj->mUnk254 > f31) {
        fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
        fn_801C48F4(pObj, &pObj->mUnk6C);
    }
}

/**
 * @brief Resets the object's field and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_8028791C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = 0.0f;
    fn_80260334(pSub, pObj);
}

/**
 * @brief Advances the swing charge and applies the swing once it is charged
 *
 * @param pObj Object
 */
extern "C" void fn_80287848(RPBsbBattingObj* pObj) {
    f32 charged = lbl_804BE750;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 f31 = pSub->mUnk118;
    f32 f = pObj->mUnk254;
    f += f31;
    pObj->mUnk254 = f;

    if (f > charged) {
        fn_802631C8(pSub, 1.5f, 1.0f);
        fn_80260ED8(pSub, &lbl_804A8854, lbl_804BE684, 0);
        fn_802859B8(pObj, &pSub->mUnk1B8, true);
    } else if (f > lbl_804BE74C) {
        f32 charge = pSub->mUnk224 - lbl_804BE754 * f31;
        pSub->mUnk224 = charge;
        if (charge < 0.0f) {
            pSub->mUnk224 = 0.0f;
        }
    }

    fn_80285A94(pObj, f31);
}

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_802877FC(RPBsbBattingObj* pObj) {
    pObj->mUnk250 = 0;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = 0.0f;
    pSub->mUnk3E8 = 0.0f;
    fn_80262320(pSub);
    pSub->mUnk3D8 = lbl_804BE688;
}

/**
 * @brief Handles the batting state machine and the bat matrix
 *
 * @param pObj Object
 */
// TODO(fork): 97.54% registers: the magnitude clamp is RPUtlClamp now and every body shape matches; retail keeps the
// four pointers in r31 pSub, r30 pObj, r29 pInner, r28 p54 where ours puts pObj, pInner, pSub in those three, and
// loads the lower clamp bound above the first compare where ours loads it in the else branch. Four declaration
// orders (including the sibling fn_802869E0's declare-then-assign) and an inline helper around the whole top block
// all leave the saved-register map as it is.
extern "C" void fn_80287380(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;
    RPBsbBattingLeafObj* pInner = p54->mpUnk8;
    f32 f31 = pSub->mUnk118;

    nw4r::math::VEC3 vec;
    fn_80253060(&vec, pInner);
    f32 mag = PSVECMag(vec);
    f32 f3 = mag * lbl_804BE6A0;
    f3 = RPUtlClamp(f3, lbl_804BE6A8, lbl_804BE6AC);

    switch (pObj->mUnk250) {
    case 0: {
        f32 f = pSub->mUnk3E8 + f3 * f31;
        pSub->mUnk3E8 = f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        pSub->mUnk3E8 = f;

        if ((f32)(f64)f >= 1.0f && !pInner->mUnkA8) {
            pSub->mUnk3E0 = 0;
            fn_80253400(p54);
            fn_802531C8(p54, 0);
            if (fn_80261A90(pSub, 1.0f)) {
                pSub->mUnk3E1 = 1;
                pSub->mUnk164.z = 0.0f;
                pSub->mUnk164.y = 0.0f;
                pSub->mUnk164.x = 0.0f;
                ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
                fn_80260314(pSub);
                p54->mUnkE = 1;
                pObj->mUnk250 = 3;
                pObj->mUnk254 = 0.0f;
            } else {
                s32 v = pSub->mUnk10C;
                pInner->mUnkA8 = 1;
                pInner->mUnkC0 = v;

                nw4r::math::VEC3 vec2;
                fn_80253060(&vec2, pInner);
                f32 f4 = lbl_804BE760;
                pSub->mUnk3CC = vec2;
                pSub->mUnk3CC.x *= f4;
                pSub->mUnk3CC.y *= f4;
                pSub->mUnk3CC.z *= f4;
                if (pSub->mUnk3CC.y < 0.0f) {
                    pSub->mUnk3CC.y = 0.0f;
                }

                nw4r::math::VEC3 vec3;
                fn_801BF32C(&vec3, &pSub->mUnk3CC, f31);
                pSub->mUnk3C0 = vec3.x;
                pSub->mUnk3C4 = vec3.y;
                pSub->mUnk3C8 = vec3.z;
                pObj->mUnk250++;
                pObj->mUnk254 = 0.0f;
            }
        }
        break;
    }
    case 1: {
        pSub->mUnk3DC += (lbl_804BE68C * f31) *
                             (lbl_804BE680 - pSub->mUnk3DC);
        f32 f4 = lbl_804BE760;
        pSub->mUnk3CC.x *= f4;
        pSub->mUnk3CC.y *= f4;
        pSub->mUnk3CC.z *= f4;

        nw4r::math::VEC3 v;
        fn_801BF32C(&v, &pSub->mUnk3CC, f31);
        pSub->mUnk3C0 += v.x;
        pSub->mUnk3C4 += v.y;
        pSub->mUnk3C8 += v.z;

        if (pObj->mUnk254 >= lbl_804BE758) {
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 2: {
        nw4r::math::VEC3 v;
        fn_8025C0AC(&v, &pSub->mUnk70, &lbl_804A87F4, 0.2f);
        pSub->mUnk70.x = v.x;
        pSub->mUnk70.y = v.y;
        pSub->mUnk70.z = v.z;

        if (fn_8026278C(pSub)) {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->mUnk3DC);
        } else {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE680 - pSub->mUnk3DC);
        }

        if (pObj->mUnk254 >= lbl_804BE75C) {
            ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
            fn_801C48F4(pObj, &pObj->mUnk16C);
        }
        break;
    }
    case 3:
        pSub->mUnk3E1 = 1;
        if (fn_8026278C(pSub)) {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->mUnk3DC);
        }
        if (pObj->mUnk254 >= lbl_804BE764) {
            fn_802531C8(p54, 1);
            pInner->mUnkA9 = 0;
            fn_80261658(pSub);
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    case 4:
        if (fn_8026278C(pSub)) {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->mUnk3DC);
        }
        if (pObj->mUnk254 >= lbl_804BE698) {
            fn_801C48F4(pObj, &pObj->mUnk6C);
        }
        break;
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE6B0;
    pSub->mUnk164.z *= lbl_804BE6B0;
}

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_80287334(RPBsbBattingObj* pObj) {
    pObj->mUnk250 = 0;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = 0.0f;
    pSub->mUnk3E8 = 0.0f;
    fn_80262320(pSub);
    pSub->mUnk3D8 = lbl_804BE688;
}

/**
 * @brief Handles the batting state machine and the bat animation
 *
 * @param pObj Object
 */
extern "C" void fn_80287094(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;
    RPBsbBattingLeafObj* pInner = p54->mpUnk8;
    f32 f31 = pSub->mUnk118;

    switch (pObj->mUnk250) {
    case 0: {
        f32 f = pSub->mUnk3E8 + lbl_804BE6A4 * f31;
        pSub->mUnk3E8 = f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        pSub->mUnk3E8 = f;

        if (pObj->mUnk254 >= 1.0f && !pInner->mUnkA8) {
            nw4r::math::VEC3 vec;
            pSub->mUnk3E0 = 0;
            fn_80285870(&vec, pObj);
            fn_80260ED8(pSub, &vec, lbl_804BE680, 0);
            fn_80253400(p54);
            fn_802531C8(p54, 0);
            if (fn_80261A90(pSub, 3.0f)) {
                pSub->mUnk3E1 = 1;
                ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
                fn_80260314(pSub);
                p54->mUnkE = 1;
                pObj->mUnk250 = 2;
                pObj->mUnk254 = 0.0f;
            } else {
                s32 v = pSub->mUnk10C;
                pInner->mUnkA8 = 1;
                pInner->mUnkC0 = v;
                pObj->mUnk250++;
                pObj->mUnk254 = 0.0f;
            }
        }
        break;
    }
    case 1:
        if (pObj->mUnk254 >= lbl_804BE768) {
            ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
        }
        if (pObj->mUnk254 >= lbl_804BE76C) {
            fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
            pSub->mUnk1D0.z = 0.0f;
            pSub->mUnk1D0.y = 0.0f;
            pSub->mUnk1D0.x = 0.0f;
            fn_801C48F4(pObj, &pObj->mUnk16C);
        }
        break;
    case 2:
        pSub->mUnk3E1 = 1;
        if (pObj->mUnk254 >= lbl_804BE770) {
            fn_802531C8(p54, 1);
            pInner->mUnkA9 = 0;
            fn_80261658(pSub);
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    case 3:
        if (pObj->mUnk254 >= lbl_804BE698) {
            fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
            fn_801C48F4(pObj, &pObj->mUnk6C);
        }
        break;
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE69C;
    pSub->mUnk164.z *= lbl_804BE69C;
}

/**
 * @brief Resets the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_80287080(RPBsbBattingObj* pObj) {
    f32 f = 0.0f;
    pObj->mUnk250 = 0;
    pObj->mUnk254 = f;
}

/**
 * @brief Updates the batting swing and the bat matrix
 *
 * @param pObj Object
 */
extern "C" void fn_80286E6C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 f31 = pSub->mUnk118;

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk408 && pSub->mUnk114 != 3) {
            pSub->mUnk3F0 = 0x28;
            fn_80260ED8(pSub, &lbl_804A88B4, lbl_804BE684, 0);
            fn_801C48F4(pObj, &pObj->mUnk18C);
        } else {
            if (fn_8026278C(pSub)) {
                pSub->mUnk3DC = (lbl_804BE68C * f31) *
                                        (lbl_804BE684 - pSub->mUnk3DC) +
                                    pSub->mUnk3DC;
            } else {
                pSub->mUnk3DC = (lbl_804BE68C * f31) *
                                        (lbl_804BE680 - pSub->mUnk3DC) +
                                    pSub->mUnk3DC;
            }
            if (pObj->mUnk254 > lbl_804BE774) {
                pSub->mUnk3F0 = pSub->mUnk3F4;
                fn_80260ED8(pSub, &lbl_804A886C, lbl_804BE684, 0);
                pObj->mUnk250++;
            }
        }
        break;
    case 1: {
        f32 d = lbl_804BE684;
        f32 m = pSub->mUnk3DC;
        d -= m;
        f32 t = lbl_804BE68C * f31;
        f32 f4 = lbl_804BE778 * f31;
        pSub->mUnk3DC = t * d + m;
        pSub->mUnk3C0 *= f4;
        pSub->mUnk3C4 *= f4;
        pSub->mUnk3C8 *= f4;

        nw4r::math::VEC3 pos;
        fn_80258978(&pos, pSub);

        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &pSub->mUnkDC, &pos);

        bool shortSwing = diff.LenSq() <= 1.1920929e-07f;
        if (!shortSwing) {
            PSVECNormalize(diff, diff);
            fn_80262364(pSub, &diff.x, lbl_804BE77C);
        }
        break;
    }
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE6B0;
    pSub->mUnk164.z *= lbl_804BE6B0;
}

/**
 * @brief Resets the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_80286E58(RPBsbBattingObj* pObj) {
    f32 f = 0.0f;
    pObj->mUnk250 = 0;
    pObj->mUnk254 = f;
}

/**
 * @brief Advances the bat swing motion and its effects
 *
 * @param pObj Object
 */
extern "C" void fn_802869E0(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingLeafObj* pInner;
    RPBsbFielders* p234;
    RPBsbBattingSub54Obj* p54;
    p54 = pSub->mpUnk54;
    p234 = pSub->mpUnk234;
    pInner = p54->mpUnk8;

    nw4r::math::VEC3 v80;
    nw4r::math::VEC3 v74;
    nw4r::math::VEC3 v68;
    nw4r::math::VEC3 v5C;
    nw4r::math::VEC3 v50;
    nw4r::math::VEC3 v44;
    nw4r::math::VEC3 v38;
    nw4r::math::VEC3 v2C;
    nw4r::math::VEC3 v20;
    nw4r::math::VEC3 v14;
    nw4r::math::VEC3 v08;

    fn_80258978(&v80, pSub);

    v74.x = 0.0f;
    v74.y = 1.0f;
    v74.z = 0.0f;

    fn_80257470(&v50, p234->mp44, 1);

    fn_80254AD0(&v44, pInner);

    f32 f31 = pSub->mUnk118;

    fn_801BF1CC(&v38, &v50, &v80);

    v68 = v38;
    v68.y = 0.0f;
    bool shortSwing = v68.LenSq() <= 1.1920929e-7f;

    if (shortSwing) {
        v68.x = -1.0f;
        v68.y = 0.0f;
        v68.z = 1.0f;
    } else {
        PSVECNormalize(v68, v68);
    }

    f32 scale = lbl_804BE780 * f31;
    pSub->mUnk3C0 *= scale;
    pSub->mUnk3C4 *= scale;
    pSub->mUnk3C8 *= scale;
    pSub->mUnk3DC =
        (lbl_804BE68C * f31) * (lbl_804BE684 - pSub->mUnk3DC) + pSub->mUnk3DC;

    switch (pObj->mUnk250) {
    case 0: {
        nw4r::math::MTX34 m90;
        fn_801BEB18(&m90);
        fn_801BEAF4(&m90, &v74,
                    pSub->mUnkF5 ? lbl_804BE6B8 : lbl_804BE6B4);
        fn_801BEC50(&v2C, &m90, &v68);
        v68 = v2C;
        fn_80262364(pSub, &v68.x,
                    pSub->mUnkF5 ? lbl_804BE6C0 : lbl_804BE6BC);
        pObj->mUnk254 = 0.0f;
        pObj->mUnk250++;
        break;
    }
    case 1:
        if (pObj->mUnk254 > (pSub->mUnkF5 ? lbl_804BE6CC : lbl_804BE6C8)) {
            pSub->mUnk409 = 1;
            fn_8026044C(pSub);
            fn_80260300(pSub);
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    case 2: {
        fn_8025C0AC(&v20, &v44, &pSub->mUnk20C, lbl_804BE6E4);
        v44 = v20;
        fn_80254AEC(pInner, &v44);
        if (pObj->mUnk254 > lbl_804BE6D0) {
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 3: {
        fn_8026044C(pSub);
        fn_8025C0AC(&v14, &v44, &pSub->mUnk20C, lbl_804BE6E4);
        v44 = v14;
        fn_80254AEC(pInner, &v44);
        fn_80262364(pSub, &v68.x, lbl_804BE6C4);
        if (pObj->mUnk254 > lbl_804BE6D4) {
            v5C.x = v68.x;
            v5C.z = v68.z;
            v5C.y = lbl_804BE6F0;
            f32 f = fn_802629CC(pSub) ? lbl_804BE6E8 : lbl_804BE6EC;
            fn_801BF32C(&v08, &v5C, f);
            pInner->mUnk6C.x = v08.x;
            pInner->mUnk6C.y = v08.y;
            pInner->mUnk6C.z = v08.z;
            pInner->mUnkA8 = 0;
            pInner->mUnkC0 = -1;
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 4: {
        fn_80262364(pSub, &v68.x, lbl_804BE6C4);
        f32 limit = fn_802629CC(pSub) ? lbl_804BE6D8 : lbl_804BE6DC;
        if (pObj->mUnk254 > limit) {
            fn_80253DBC(p54, 0);
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 5:
        fn_80262364(pSub, &v68.x, lbl_804BE6C4);
        if (pObj->mUnk254 > lbl_804BE6E0) {
            if (pSub->mUnkE8.x > pSub->mUnkE8.z) {
                if (pSub->mUnk114 == 1 || pSub->mUnk114 == 2) {
                    break;
                }
            }
            pSub->mUnk3F0 = 0x14;
        }
        break;
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE6B0;
    pSub->mUnk164.z *= lbl_804BE6B0;
}

/**
 * @brief Initializes the swing state and updates the swing vector
 *
 * @param pObj Object
 */
extern "C" void fn_802868DC(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_8026038C(pSub, 1);
    fn_802631C8(pSub, lbl_804BE6F4, lbl_804BE6FC);
    fn_802622E4(pSub);

    pObj->mUnk254 = 0.0f;
    pObj->mUnk250 = 0;

    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pSub);

    nw4r::math::VEC3 v;
    nw4r::math::VEC3 tmp;
    fn_802602F8(&tmp, pSub, pSub->mUnk40C + 1);

    pSub->mUnk188.x = tmp.x;
    pSub->mUnk188.y = tmp.y;
    pSub->mUnk188.z = tmp.z;

    fn_801BF1CC(&v, &pSub->mUnk188, &pos);

    bool shortSwing = v.LenSq() <= 1.1920929e-7f;
    if (!shortSwing) {
        PSVECNormalize(v, v);
    }

    fn_80262364(pSub, &v.x, lbl_804BE700);

    fn_80258820(pSub);
}

/**
 * @brief Updates the swing vector, the effects and the swing phase
 *
 * @param pObj Object
 */
extern "C" void fn_80286570(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;

    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 tmp;
    nw4r::math::VEC3 tmp2;
    fn_80258978(&pos, pSub);
    f32 mag = PSVECMag(pos);
    f32 f31 = pSub->mUnk118;

    pSub->mUnk3FF = 0;

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk40C == 3 && pObj->mUnk254 > lbl_804BE708) {
            fn_802631C8(pSub, lbl_804BE6F8, lbl_804BE6FC);
            fn_802622D0(pSub);
            pObj->mUnk250++;
        }
        break;
    case 1:
        if (pObj->mUnk254 > lbl_804BE70C) {
            pSub->mUnk3FF = 1;
            pObj->mUnk250++;
        }
        break;
    case 3:
        break;
    case 2: {
        if (mag < 2.0f) {
            nw4r::math::VEC3 vec;
            fn_80258978(&vec, pObj->mpUnk24C);
            {
                RPSysEffect effect("Bsb_base_smoke01", 0, 0);
                effect.create();
                effect.setPos(vec);
                effect.update();
            }
            pObj->mUnk250++;
        }
    } break;
    }

    fn_801BF1CC(&dir, &pSub->mUnk188, &pos);
    dir.y = 0.0f;
    bool flag = false;
    int shortSwing = dir.LenSq() <= 1.1920929e-7f;

    if (shortSwing) {
        v.z = 0.0f;
        v.y = 0.0f;
        v.x = 0.0f;
        flag = true;
    } else {
        f32 mag2 = PSVECMag(dir);
        PSVECNormalize(dir, dir);
        if (mag2 > pSub->mUnk224 * f31) {
            fn_801BF32C(&tmp, &dir, pSub->mUnk224 * f31);
            v = tmp;
        } else {
            fn_801BF32C(&tmp2, &dir, mag2);
            flag = true;
            v = tmp2;
        }
    }

    pSub->mUnk164.x = v.x;
    pSub->mUnk164.y = v.y;
    pSub->mUnk164.z = v.z;

    pObj->mUnk254 += f31;

    if (flag) {
        pSub->mUnk410--;
        if (++pSub->mUnk40C >= 4) {
            pSub->mUnk40C = 0;
            fn_801C48F4(pObj, &pObj->mUnk2C);
        } else if (pSub->mUnk410 <= 0) {
            nw4r::math::VEC3 vec;
            fn_80258978(&vec, pObj->mpUnk24C);
            {
                RPSysEffect effect("Bsb_base_smoke01", 0, 0);
                effect.create();
                effect.setPos(vec);
                effect.update();
            }
            fn_801C48F4(pObj, &pObj->mUnk1CC);
        } else {
            nw4r::math::VEC3 vec;
            fn_80258978(&vec, pObj->mpUnk24C);
            {
                RPSysEffect effect("Bsb_base_smoke01", 0, 0);
                effect.create();
                effect.setPos(vec);
                effect.update();
            }
            fn_801C48F4(pObj, &pObj->mUnk1AC);
        }
    }
}

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_8028651C(RPBsbBattingObj* pObj) {
    f32 f = 0.0f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pSub->mUnk164.z = f;
    pSub->mUnk164.y = f;
    pSub->mUnk164.x = f;
    fn_80260334(pSub, pSub);
    pObj->mUnk250 = 0;
    pObj->mUnk254 = 0.0f;
}

/**
 * @brief Updates the bat swing state
 *
 * @param pObj Object
 */
extern "C" void fn_802863B0(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pSub);

    f32 f31 = pSub->mUnk118;
    switch (pObj->mUnk250) {
    case 0: {
        nw4r::math::VEC3 tmp;
        fn_802602F8(&tmp, pSub, pSub->mUnk40C + 1);

        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &tmp, &pos);

        dir.x = diff.x;
        dir.y = diff.y;
        dir.z = diff.z;

        if (pObj->mUnk254 > 0.5f * lbl_804BE704) {
            pObj->mUnk250++;
        }
        break;
    }
    case 1: {
        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &pSub->mUnkDC, &pos);

        dir.x = diff.x;
        dir.y = diff.y;
        dir.z = diff.z;
        break;
    }
    }

    bool shortSwing = dir.LenSq() <= 1.1920929e-07f;
    if (!shortSwing) {
        PSVECNormalize(dir, dir);
        fn_80262364(pSub, &dir.x, lbl_804BE700);
    }

    pObj->mUnk254 += f31;
    if (pObj->mUnk254 > lbl_804BE704) {
        fn_801C48F4(pObj, &pObj->mUnk1EC);
    }
}

/**
 * @brief Resets the object and its sub-object
 *
 * @param pObj Object
 */
extern "C" void fn_80286350(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_802631C8(pSub, 0.1f, lbl_804BE6FC);

    f32 f = 0.0f;
    pSub->mUnk164.z = f;
    pSub->mUnk164.y = f;
    pSub->mUnk164.x = f;
    pObj->mUnk254 = f;
    pObj->mUnk250 = 0;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_8028634C(void) {}

/**
 * @brief Resets the sub-object and clears the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_802862C8(RPBsbBattingObj* pObj) {
    f32 f = 1.0f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_802631C8(pSub, f, f);
    fn_802622BC(pSub);

    pSub->mUnk124 = 0;
    pSub->mUnk3F0 = 0;
    pObj->mUnk254 = 0.0f;
    pObj->mUnk250 = 0;
    pObj->mUnk258 = 0;
    pSub->mUnk3FE = 0;

    fn_80260ED8(pSub, &lbl_804A883C, lbl_804BE684, 1);
}

/**
 * @brief Moves the bat position along the swing and starts the swing effects
 *
 * @param pObj Object
 */
extern "C" void fn_80285FD8(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingLeafObj* pInner = pSub->mpUnk54->GetUnk8();

    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 tmp;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 normal;
    nw4r::math::VEC3 v50;
    nw4r::math::VEC3 v44;
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3 v2c;
    nw4r::math::VEC3 v20;
    nw4r::math::VEC3 v14;
    nw4r::math::VEC3 v8;

    fn_80258978(&pos, pSub);
    fn_80254AD0(&tmp, pInner);

    dir.x = tmp.x;
    dir.z = tmp.z;
    dir.y = 0.0f;

    normal.x = 1.0f;
    normal.y = 0.0f;
    normal.z = -1.0f;

    f32 f30 = pSub->mUnk118;

    v44.x = 0.0f;
    v44.y = 0.0f;
    v44.z = 0.0f;

    bool shortSwing = dir.LenSq() <= 1.1920929e-7f;

    if (!shortSwing) {
        fn_801BF3E8(&cross, &dir, &normal);
        v44.x = cross.x;
        v44.y = cross.y;
        v44.z = cross.z;
    }

    f32 mag = PSVECMag(v44);
    f32 dist = PSVECMag(tmp);

    switch (pObj->mUnk250) {
    case 0:
        fn_8025C0AC(&v2c, &pos, &pSub->mUnk1B8, lbl_804BE710);
        pos.x = v2c.x;
        pos.y = v2c.y;
        pos.z = v2c.z;
        if (pSub->mUnk3FE) {
            pSub->mUnk124 = 1;
            pObj->mUnk250++;
        }
        break;
    case 1:
        if (pInner->mUnkAD) {
            f32 t = pObj->mUnk254;
            t += f30;
            pObj->mUnk254 = t;
            if (t > 30.0f && pSub->mUnk400 == 0 && pInner->mUnkA9 == 0) {
                fn_801C48F4(pObj, &pObj->mUnk6C);
            }
        } else if (dist < lbl_804BE71C) {
            if (mag > lbl_804BE718) {
                f32 scale = lbl_804BE720;
                v44.x *= scale;
                v44.y *= scale;
                v44.z *= scale;
                fn_801BF308(&v20, &pSub->mUnk1B8, &v44);
                v50.x = v20.x;
                v50.y = v20.y;
                v50.z = v20.z;
                fn_8025C0AC(&v14, &pos, &v50, lbl_804BE714);
                pos.x = v14.x;
                pos.y = v14.y;
                pos.z = v14.z;
            } else {
                fn_8025C0AC(&v8, &pos, &pSub->mUnk1B8, lbl_804BE710);
                pos.x = v8.x;
                pos.y = v8.y;
                pos.z = v8.z;
            }
            if (!pObj->mUnk258) {
                pSub->mUnk3DC = lbl_804BE680;
                pSub->mUnk3D8 = lbl_804BE680;
                fn_8026256C(pSub, 1);
                pObj->mUnk258 = 1;
            }
        }
        if (fn_802621B4(pSub, 0)) {
            fn_801C48F4(pObj, &pObj->mUnk22C);
        }
        break;
    }

    fn_8025892C(pSub, &pos);
}

/**
 * @brief Resets the object and its sub-object
 *
 * @param pObj Object
 */
extern "C" void fn_80285FB4(RPBsbBattingObj* pObj) {
    f32 f = 0.0f;
    pObj->mUnk250 = 0;
    pObj->mUnk254 = f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pSub->mUnk3E8 = f;
    pSub->mUnk3D8 = lbl_804BE688;
}

/**
 * @brief Advances the bat swing animation
 *
 * @param pObj Object
 */
// TODO(fork): 97.89%: the vector copy and the in-place scale are what retail's block does, but our
// compiler drops the two raw mUnk3CC stores retail keeps ahead of the scaled ones, and the float
// registers shift with them. The swing block follows retail's narrowing with a (f32)(f64) cast.
extern "C" void fn_80285D00(RPBsbBattingObj* pObj) {
    RPBsbBattingLeafObj* pInner;
    RPBsbBattingSubObj* pSub;
    RPBsbBattingSub54Obj* p54;
    pSub = pObj->mpUnk24C;
    p54 = pSub->mpUnk54;
    f32 f31 = pSub->mUnk118;
    pInner = p54->mpUnk8;

    nw4r::math::VEC3 dir;
    fn_80253060(&dir, pInner);

    f32 f = PSVECMag(dir);
    f *= lbl_804BE6A0;
    if (f > 0.5f) {
        f = 0.5f;
    } else if (f < 0.25f) {
        f = 0.25f;
    }

    switch (pObj->mUnk250) {
    case 0: {
        f32 swing = f * f31 + pSub->mUnk3E8;
        pSub->mUnk3E8 = swing;
        if (swing > 1.0f) {
            swing = 1.0f;
        } else if (swing < 0.0f) {
            swing = 0.0f;
        }
        pSub->mUnk3E8 = swing;

        if ((f32)(f64)swing >= 1.0f) {
            pSub->mUnk3E0 = 0;
            fn_80253470(p54);
            s32 v = pSub->mUnk10C;
            pInner->mUnkA8 = 1;
            pInner->mUnkC0 = v;

            nw4r::math::VEC3 v2;
            fn_80253060(&v2, pInner);
            f32 scale = lbl_804BE788;
            pSub->mUnk3CC = v2;
            pSub->mUnk3CC.x *= scale;
            pSub->mUnk3CC.y *= scale;
            pSub->mUnk3CC.z *= scale;
            if (pSub->mUnk3CC.y < 0.0f) {
                pSub->mUnk3CC.y = 0.0f;
            }

            nw4r::math::VEC3 v3;
            fn_801BF32C(&v3, &pSub->mUnk3CC, f31);
            pSub->mUnk3C0 = v3.x;
            pSub->mUnk3C4 = v3.y;
            pSub->mUnk3C8 = v3.z;
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 1: {
        f32 scale = lbl_804BE788;
        pSub->mUnk3CC.x *= scale;
        pSub->mUnk3CC.y *= scale;
        pSub->mUnk3CC.z *= scale;

        nw4r::math::VEC3 v2;
        fn_801BF32C(&v2, &pSub->mUnk3CC, f31);
        pSub->mUnk3C0 += v2.x;
        pSub->mUnk3C4 += v2.y;
        pSub->mUnk3C8 += v2.z;

        if (pObj->mUnk254 >= lbl_804BE784) {
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 2: {
        f32 scale = lbl_804BE790 * f31;
        pSub->mUnk3C0 *= scale;
        pSub->mUnk3C4 *= scale;
        pSub->mUnk3C8 *= scale;

        if (pObj->mUnk254 >= lbl_804BE78C) {
            fn_80253DBC(p54, 0);
            fn_801C48F4(pObj, &pObj->mUnk20C);
        }
        break;
    }
    }

    pObj->mUnk254 += f31;
}

extern "C" void fn_80285A94(RPBsbBattingObj* pObj, f32 f) {
    f32 f30 = f;
    RPBsbBattingLeafObj* pLeaf;
    RPBsbBattingSubObj* pSub;
    RPBsbBattingSub54Obj* p54;
    pSub = pObj->mpUnk24C;
    p54 = pSub->mpUnk54;
    pLeaf = p54->mpUnk8;

    nw4r::math::VEC3 dirCopy;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 zero;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 d;
    {
        nw4r::math::VEC3 dir;
        fn_802858F0(&dir, pObj);
        dirCopy = dir;
    }
    fn_801BF1CC(&diff, &pSub->mUnk188, &dirCopy);

    bool shortDir = diff.LenSq() <= 1.1920929e-07f;
    if (shortDir) {
        v.x = v.y = v.z = 0.0f;
    } else {
        f32 mag = PSVECMag(diff);
        PSVECNormalize(diff, diff);
        f32 max = pSub->mUnk224 * f30;
        if (mag > max) {
            nw4r::math::VEC3 tmp;
            fn_801BF32C(&tmp, &diff, max);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        } else {
            nw4r::math::VEC3 tmp;
            fn_801BF32C(&tmp, &diff, mag);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        }
    }

    f32 blend = 0.1f;
    RPBsbFielders* p234 = pSub->mpUnk234;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    s32 index = p234->mIndex;

    if (pLeaf->mUnkAB == 0 && index >= 0 &&
        index != pSub->mUnk10C && p54->mUnkE == 0) {
        nw4r::math::VEC3 m;
        fn_8025C0AC(&m, &pSub->mUnk164, &zero, blend);
        pSub->mUnk164 = m;
    } else {
        pSub->mUnk164 = v;
    }

    if ((pSub->mUnk3FD && pLeaf->mUnkAB) || p54->mUnkE) {
        fn_80258978(&pos, pSub);
        fn_801BF1CC(&d, &pSub->mUnk188, &pos);
        bool shortDir2 = d.LenSq() <= 1.1920929e-07f;
        if (!shortDir2) {
            PSVECNormalize(d, d);
            fn_80262364(pSub, &d.x, lbl_804BE794);
        }
    }
}

/**
 * @brief Caches the bat direction and updates the swing vector
 *
 * @param pObj Object
 * @param pVec Direction vector
 * @param flag Whether to update the swing
 */
extern "C" void fn_802859B8(RPBsbBattingObj* pObj, const nw4r::math::VEC3* pVec,
                           bool flag) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_801C48F4(pObj, &pObj->mUnkCC);

    pSub->mUnk188.x = pVec->x;
    pSub->mUnk188.y = pVec->y;
    pSub->mUnk188.z = pVec->z;

    if (flag) {
        nw4r::math::VEC3 mtx;
        fn_80258978(&mtx, pSub);

        nw4r::math::VEC3 v;
        nw4r::math::VEC3 tmp;
        fn_801BF1CC(&tmp, pVec, &mtx);

        v.x = tmp.x;
        v.y = tmp.y;
        v.z = tmp.z;

        bool shortSwing = v.LenSq() <= 1.1920929e-07f;
        if (!shortSwing) {
            PSVECNormalize(v, v);
            fn_80262364(pSub, &v.x, 1.0f);
        }
    }
}

/**
 * @brief Transforms the bat direction into the output vector
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_802858F0(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    nw4r::math::VEC3 vec;
    if (pSub->mpUnk54->mpUnk8->mUnkAB) {
        vec.x = lbl_804A880C.x;
        vec.y = lbl_804A880C.y;
        vec.z = lbl_804A880C.z;
    } else {
        vec.x = lbl_804A8824.x;
        vec.y = lbl_804A8824.y;
        vec.z = lbl_804A8824.z;
    }

    if (pSub->mUnkF5) {
        vec.x *= -1.0f;
    }

    nw4r::math::VEC3 out;
    fn_801BEC50(&out, pSub->mUnk7C, &vec);

    pOut->x = out.x;
    pOut->y = out.y;
    pOut->z = out.z;
}

/**
 * @brief Copies a direction vector chosen by the object's state
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_80285870(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    if (pSub->mUnkF5) {
        nw4r::math::VEC3* pVec = &lbl_804A8884;
        if (pSub->mUnk3EC == 1) {
            pVec = &lbl_804A889C;
        }
        pOut->x = pVec->x;
        pOut->y = pVec->y;
        pOut->z = pVec->z;
    } else {
        nw4r::math::VEC3* pVec = &lbl_804A889C;
        if (pSub->mUnk3EC == 1) {
            pVec = &lbl_804A8884;
        }
        pOut->x = pVec->x;
        pOut->y = pVec->y;
        pOut->z = pVec->z;
    }
}
