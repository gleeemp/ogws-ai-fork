#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlKokeshi.h>
#include <Pack/types_pack.h>
#include <revolution/MTX.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_8025892C(void* pObj, void* pArg);
extern "C" void fn_8026EA24(void* pObj, int mode, f32 f1, f32 f2);
extern "C" void fn_8026E8EC(void* pObj, int mode, f32 f1, f32 f2);
extern "C" void fn_802631E4(void* pObj);
extern "C" void fn_801C4914(void* pObj);
extern "C" void* fn_80263C94(void* pObj);
extern "C" Unk80260314UtlObj* fn_8026029C(Unk80260314UtlObj* pObj,
                                         RPSysEffect* pEffect);
extern "C" void fn_802734E0(void* pObj, int mode, f32 f1, u32 arg);
extern "C" f32 fn_80254A5C(void* pObj);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_80254AEC(void* pObj, void* pVec);
extern "C" void fn_802597F4(void* pObj);
extern "C" void fn_802592A4(void* pObj, RPSysKokeshiGenInfo* pGenInfo);
extern "C" void fn_80258838(void* pObj);
extern "C" void fn_8025967C(void* pObj);
extern "C" void fn_80258CF8(void* pObj, f32 arg);
extern "C" void fn_80259164(void* pObj, void* pVec, void* pArg);
extern "C" void fn_802590E0(void* pObj, f32 arg);
extern "C" void fn_80262EDC(void* pObj);
extern "C" void fn_802587FC(void* pSelf, u16* pOut);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(RPSysKokeshi* pObj);
extern "C" void fn_80263548(void* pObj);
extern "C" u32 fn_8026EC18(void* pObj, const void* pName);
extern "C" u16 fn_802597B0(void* pObj);
extern "C" void fn_80259784(void* pObj, u32 arg0, void* pArg1, u16 arg2);
extern "C" void fn_80258A74(void* pObj);
extern "C" void fn_80262714(void* pObj);
extern "C" void fn_802587B8(void* pObj);
extern "C" void fn_80258768(void* pObj);

// Extern Data
f32 lbl_804BE210 = 4.3f;
f32 lbl_804BE214 = 5.0f;
f32 lbl_804BE218 = 79.0f;
f32 lbl_804BE21C = 83.0f;
extern f32 lbl_804BE224;
extern f32 lbl_804BE228;
extern f32 lbl_804BE22C;
extern f32 lbl_804BE230;
extern f32 lbl_804BE234;
extern f32 lbl_804BE238;
extern const f32 lbl_804C36F8;
extern const f32 lbl_804C36FC;
extern const f32 lbl_804C3700;
extern const f32 lbl_804C3704;
extern const f32 lbl_804C3708;
extern const f32 lbl_804C370C;

//! Storage and registration node of the global push direction

//! Storage and registration node of the global scale vector

//! Names and handles the object loads by offset from here
extern const char lbl_8038CD60[];
extern void* lbl_803C5D58[];

/**
 * @brief Creates the object's models, animation objects and effects
 *
 * @param pObj Object
 */
extern "C" void fn_80269C80(Unk80260314Obj* pObj) {
    fn_802597F4(pObj);

    RPSysKokeshiGenInfo genInfo;
    fn_802592A4(pObj, &genInfo);
    genInfo.SetBodyType(3);
    genInfo.SetHandType(1);
    genInfo.SetResolution((RFLResolution)0xE0);
    genInfo.SetExpressionFlag(0x21);

    pObj->mpKokeshi = new Unk803C1848(&genInfo);
    fn_80258838(pObj);

    // TODO(fork): the constructors of the two objects below (fn_80263C94 and
    // fn_8026029C) are still free functions in their units.
    Unk80263878Obj* pMtx = (Unk80263878Obj*)::operator new(0x38);
    if (pMtx != NULL) {
        pMtx = (Unk80263878Obj*)fn_80263C94(pMtx);
    }
    pObj->mpMtx258 = pMtx;
    pObj->mpUnk240 = new RPSysEffect(lbl_8038CD60 + 0x3E, 0, 0);
    Unk80260314UtlObj* pUtl =
        (Unk80260314UtlObj*)::operator new(sizeof(Unk80260314UtlObj));
    if (pUtl != NULL) {
        pUtl = fn_8026029C(pUtl, pObj->mpUnk240);
    }
    pObj->mpUnk250 = pUtl;
    pObj->mpUnk490 = new RPSysEffect(lbl_8038CD60 + 0x4E, 0, 0);
}

/**
 * @brief Sets up the body model and its animation buffers
 *
 * @param pObj Object
 */
extern "C" void fn_80269B6C(Unk80260314Obj* pObj) {
    RPSysKokeshiOverloadInfo info;
    fn_802587FC(pObj, (u16*)&info);
    fn_801C14EC(pObj->mpKokeshi, &info);
    fn_801C144C(pObj->mpKokeshi);
    fn_80263548(pObj);
    pObj->mUnk100 = fn_8026EC18(pObj->mpUnk48, lbl_8038CD60 + 0x28);
    pObj->mUnkF8 = fn_8026EC18(pObj->mpUnk48, lbl_8038CD60 + 0x2E);
    pObj->mUnkFC = fn_8026EC18(pObj->mpUnk48, lbl_8038CD60 + 0x36);

    pObj->mpKokeshi->GetBodyModel()->GetModelAnm()->CreateBuffer(
        RPGrpModelAnm::Anm_Chr, 3);

    u16 num = fn_802597B0(pObj);
    fn_80259784(pObj, 0, lbl_803C5D58[0], num);
    fn_80259784(pObj, 1, lbl_803C5D58[1], num);
    fn_80259784(pObj, 2, lbl_803C5D58[2], num);
}

/**
 * @brief Reinitializes the object state
 *
 * @param pObj Object
 */
extern "C" void fn_80269B04(Unk80260314Obj* pObj) {
    fn_802631E4(pObj);
    fn_801C4914(pObj);

    f32 val494;
    f32 val120;
    f32 val478;

    val478 = lbl_804BE210;
    val120 = lbl_804C36F8;
    val494 = lbl_804C370C;

    pObj->mUnk478 = val478;
    pObj->mUnk120 = val120;
    pObj->mUnk494 = val494;
    pObj->mUnk3FC = 0;
    pObj->mUnk484 = 0;
    pObj->mUnk485 = 0;
    pObj->mUnk474 = 1;
    pObj->mUnk475 = 0;
}

/**
 * @brief Tails fn_801C48F4 with the object and its first hand
 *
 * @param pObj Object
 */
extern "C" void fn_80269AFC(Unk80260314Obj* pObj) {
    fn_801C48F4(pObj, pObj->unk414);
}

/**
 * @brief Resets the overload info and the state flag
 *
 * @param pObj Object
 */
extern "C" void fn_80269AC4(Unk80260314Obj* pObj) {
    fn_8025892C(pObj, &pObj->mUnk1B8);
    pObj->mUnk3FC = 0;
}

/**
 * @brief Updates the effect state
 *
 * @param pObj Object
 */
extern "C" void fn_80269AA0(Unk80260314Obj* pObj) {
    if (pObj->mUnkF6 != 0) {
        pObj->mpUnk490->forceKill();
    }
}

/**
 * @brief Starts the pane's swing with a direction taken from the object
 *
 * @param pObj Object
 * @param mode Swing mode
 */
extern "C" void fn_802699BC(Unk80260314Obj* pObj, u8 mode) {
    pObj->mUnk475 = mode;
    u32 value = pObj->mUnk10C;
    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    pData->mUnkA8 = 1;
    pData->mUnkC0 = value;

    Vec dir;
    fn_80258978(&dir, pObj);
    static RPUtlVec3 sVec7484(lbl_804C3700, lbl_804C3704, lbl_804C3708);

    Vec out;
    fn_801BF308(&out, &dir, sVec7484);
    fn_80254AEC(pData, &out);
    pObj->mpUnk54->mUnk0C = 0;
    fn_801C48F4(pObj, pObj->unk434);
    pObj->mUnk478 = lbl_804BE210;
}

/**
 * @brief Runs the swing motion for this frame
 *
 * @param pObj Object
 * @param arg Frame delta or speed
 */
extern "C" void fn_802698A8(Unk80260314Obj* pObj, f32 arg) {
    if (pObj->mUnk474 != 0) {
        pObj->mUnk118 = arg;
        fn_8025967C(pObj);
        pObj->mUnk484 = 0;
        pObj->mUnk485 = 0;
        pObj->VF_0xC();
        fn_80258CF8(pObj, arg);
        static RPUtlVec3 sVec749C(lbl_804C36FC, lbl_804C36FC, lbl_804C36FC);
        fn_80259164(pObj, sVec749C, &pObj->mMtx7C);
        fn_802590E0(pObj, arg);
        pObj->VF_0x64(arg);
        pObj->VF_0x68(lbl_804C36FC);
    } else {
        fn_80262EDC(pObj);
    }
}

/**
 * @brief Updates the state of the object for this frame
 *
 * @param pObj Object
 */
extern "C" void fn_802696E0(Unk80260314Obj* pObj) {
    nw4r::math::VEC3 out;

    fn_80258A74(pObj);
    pObj->VF_0x3C();
    pObj->VF_0x40();
    fn_80262714(pObj);

    if (pObj->mUnkF4 != 0) {
        pObj->mpMtx258->unk1C();
        fn_802587B8(pObj);
        fn_80258768(pObj);
    }

    pObj->mpUnk240->setMtx(pObj->mMtx1DC);
    pObj->mpUnk240->update();

    if (pObj->mUnkF6 != 0) {
        if (pObj->mUnkF4 != 0) {
            pObj->mpUnk490->setDisableDraw(false);
        } else {
            pObj->mpUnk490->setDisableDraw(true);
        }

        f32 f = pObj->mpUnk50->VF_0x4C();
        f = lbl_804BE230 + f * (lbl_804BE234 - lbl_804BE230);
        nw4r::math::VEC2 v;
        v.x = lbl_804BE224;
        v.y = lbl_804BE224;
        pObj->mpUnk490->setParticleScale(v);
        pObj->mpUnk490->setEmitRatio(f);
        pObj->mpUnk490->setMtx(pObj->mMtx1DC);
        pObj->mpUnk490->update();
    }

    fn_80258978(&out, pObj);
    pObj->mpSound5C->unk48(&out);
}

extern "C" void fn_802696DC() {}

extern "C" u32 fn_802696D4() {
    return 0;
}

extern "C" u32 fn_802696CC() {
    return 0;
}

extern "C" u32 fn_802696C4() {
    return 0;
}

extern "C" u32 fn_802696BC() {
    return 0;
}

extern "C" u32 fn_802696B4() {
    return 0;
}

/**
 * @brief Tails fn_801C4900 with the object and its first hand
 *
 * @param pObj Object
 */
extern "C" void fn_802696AC(Unk80260314Obj* pObj) {
    fn_801C4900(pObj, pObj->unk414);
}

/**
 * @brief Tails fn_801C48F4 with the object and its first hand
 *
 * @param pObj Object
 */
extern "C" void fn_802696A4(Unk80260314Obj* pObj) {
    fn_801C48F4(pObj, pObj->unk414);
}

/**
 * @brief Resets the effect and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_80269614(Unk80260314Obj* pObj) {
    pObj->mUnk124 = 0;
    pObj->mpUnk48->mUnk0C = lbl_804C36FC;
    fn_8026E8EC(pObj->mpUnk48, 2, lbl_804BE238, lbl_804C36F8);

    if (pObj->mUnkF6 != 0) {
        if (pObj->mpUnk50->VF_0x4C() > lbl_804C36F8) {
            pObj->mpUnk490->create();
        }
    }
}

/**
 * @brief Starts or stops the effect depending on a flag
 *
 * @param pObj Object
 */
// TODO(fork): 94.74% registers: the 18 code instructions match; retail also keeps an
// unreachable trailing `blr` epilogue that this compiler prunes for an if/else whose
// branches both tail-call.
extern "C" void fn_802695C8(Unk80260314Obj* pObj) {
    pObj->mUnk484 = 1;
    pObj->mUnk11C = 0;

    if (pObj->mUnk475 != 0) {
        fn_8026EA24(pObj->mpUnk48, 1, lbl_804BE214, pObj->mUnk488);
    } else {
        fn_8026EA24(pObj->mpUnk48, 0, lbl_804BE214, pObj->mUnk488);
    }
}

/**
 * @brief Advances the pane's animation state
 *
 * @param pObj Object
 */
extern "C" void fn_80269498(Unk80260314Obj* pObj) {
    f32 value = pObj->mpUnk48->mUnk10;
    f32 limit;

    if (pObj->mUnk475 != 0) {
        limit = lbl_804BE21C;
    } else {
        limit = lbl_804BE218;
    }

    switch (pObj->mUnk11C) {
    case 0:
        if (value >= lbl_804BE22C) {
            pObj->mpUnk54->mUnk0C = 1;
        }
        if (value >= lbl_804BE228) {
            f32 scale = lbl_804C36FC;
            fn_802734E0(pObj->mpSound5C, 2, scale, pObj->mUnk108);
            fn_802734E0(pObj->mpSound5C, 3, scale, pObj->mUnk108);
            pObj->mUnk11C++;
        }
        break;
    case 1:
        if (value >= limit) {
            pObj->mUnk485 = 1;
            f32 scale = fn_80254A5C(pObj->mpUnk54->mpUnk08);
            fn_802734E0(pObj->mpSound5C, 8, scale, pObj->mUnk108);
            fn_802734E0(pObj->mpSound5C, 9, scale, pObj->mUnk108);
            fn_801C48F4(pObj, pObj->unk454);
        }
        break;
    }
}

/**
 * @brief Resets some state and updates the effect
 *
 * @param pObj Object
 */
extern "C" void fn_80269464(Unk80260314Obj* pObj) {
    pObj->mUnk124 = 1;
    pObj->mUnk120 = lbl_804C36F8;

    if (pObj->mUnkF6 != 0) {
        pObj->mpUnk490->fade();
    }
}
