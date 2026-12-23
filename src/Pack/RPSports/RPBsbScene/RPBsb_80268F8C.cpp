#include <Pack/RPUtility/RPUtlVec3.h>
#include <egg/math.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>
#include <types.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPUtility/RPUtlKokeshi.h>
#include <Pack/types_pack.h>
#include <revolution/MTX.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>
#include <egg/math/eggVector.h>

// Declarations of functions and data defined in other units
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" void fn_802588A0(void* pObj, void* pUnk, int value);
extern "C" s32 fn_80254B08(void* pObj, s32 arg);
extern "C" void fn_801BEB18(Mtx m);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx);
extern "C" void fn_80258AC4(void* pObj, nw4r::math::MTX34* pMtxIn,
                           nw4r::math::MTX34* pOut);
extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi* pObj);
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
extern const char lbl_8038CD60[];
extern void* lbl_803C5D58[];
extern "C" f32 lbl_804BF7E8;
extern "C" u8 lbl_803C5DAC[];
extern "C" u8 lbl_803C5E30[];
extern "C" void fn_80263878(void* pObj, int arg);
extern "C" void fn_802638D0(void* pObj);
extern "C" void* fn_80269D9C(void* pObj, int freeFlag);

/**
 * @brief Object whose member function is called by the functions below
 */
class Unk8026A028Obj {
public:
    void vfn_0x0();
};

//! Member function pointer of the object above (12 bytes)
typedef void (Unk8026A028Obj::*Unk8026A028Pmf)();

/**
 * @brief Callback block the object holds at 0x414, 0x434 and 0x454 (0x20 bytes)
 */
struct Unk8026A028Callback {
    void* mpVTable;            // at 0x0
    Unk8026A028Obj* mpObj;     // at 0x4
    Unk8026A028Pmf mpCallback; // at 0x8
    Unk8026A028Pmf mpUpdate;   // at 0x14
};

/**
 * @brief The two member function pointers one callback block gets
 */
struct Unk8026A028Pair {
    Unk8026A028Pmf mpUpdate;
    Unk8026A028Pmf mpCallback;
};

extern "C" Unk8026A028Pmf __ptmf_null;

/**
 * @brief Object whose member function stored at offset 0x8 is called
 */
struct Unk8026A068 {
    u32 unk0;                         // at 0x0
    Unk8026A028Obj* mpObj;            // at 0x4
    void (Unk8026A028Obj::*mpFunc)(); // at 0x8
};

/**
 * @brief Object whose member function stored at offset 0x14 is called
 */
struct Unk8026A098 {
    u32 unk0;                         // at 0x0
    Unk8026A028Obj* mpObj;            // at 0x4
    u32 unk8[3];                      // at 0x8
    void (Unk8026A028Obj::*mpFunc)(); // at 0x14
};

// Tuning values of the pitcher
f32 lbl_804BE210 = 4.3f;
f32 lbl_804BE214 = 5.0f;
f32 lbl_804BE218 = 79.0f;
f32 lbl_804BE21C = 83.0f;
f32 lbl_804BE220 = 80.0f;
f32 lbl_804BE224 = 2.0f;
f32 lbl_804BE228 = 68.0f;
f32 lbl_804BE22C = 43.0f;
f32 lbl_804BE230 = 0.06f;
f32 lbl_804BE234 = 0.35f;
f32 lbl_804BE238 = 20.0f;

// Static vectors of the unit
static RPUtlVec3 sVec7424(1.0f, 0.0f, 1.0f);

static RPUtlVec3 sVec743C(3.5f, 3.5f, 3.5f);

static RPUtlVec3 sVec7454(0.0f, 11.0f, 0.0f);

static RPUtlVec3 sVec746C(0.875f, 0.0f, 0.25f);

/**
 * @brief Unused stub
 */
extern "C" void fn_8026A198() {}

extern "C" void fn_8026A190(void* pObj, int freeFlag) {
    void* (*fn)(void*, int) = fn_80269D9C;
    fn((u8*)pObj - 0x2c, freeFlag);
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8026A098(Unk8026A098* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Calls the member function stored in the specified object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8026A068(Unk8026A068* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

/**
 * @brief Optionally frees the specified object
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_8026A028(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Initializes the sub-objects and the state of the object
 */
// TODO(fork): 74.35% registers: the callback blocks and their stores agree; retail keeps
// the table base and six pmf words per pair in callee-saved registers (savegpr_25,
// frame 0x70), where ours needs fewer.
extern "C" void fn_80269DF4(u8* pObj) {
    fn_802638D0(pObj);

    *(u8**)(pObj + 0x28) = lbl_803C5DAC;
    *(u8**)(pObj + 0x2C) = lbl_803C5DAC + 0x18;

    Unk8026A028Callback* pCallback0 = (Unk8026A028Callback*)(pObj + 0x414);
    Unk8026A028Callback* pCallback1 = (Unk8026A028Callback*)(pObj + 0x434);
    Unk8026A028Callback* pCallback2 = (Unk8026A028Callback*)(pObj + 0x454);
    Unk8026A028Pmf* pTable = (Unk8026A028Pmf*)lbl_803C5D58;

    pCallback0->mpVTable = lbl_803C5E30;
    pCallback0->mpObj = NULL;
    pCallback0->mpCallback = __ptmf_null;
    pCallback0->mpUpdate = __ptmf_null;

    pCallback1->mpVTable = lbl_803C5E30;
    pCallback1->mpObj = NULL;
    pCallback1->mpCallback = __ptmf_null;
    pCallback1->mpUpdate = __ptmf_null;

    pCallback2->mpVTable = lbl_803C5E30;
    pCallback2->mpObj = NULL;
    pCallback2->mpCallback = __ptmf_null;
    pCallback2->mpUpdate = __ptmf_null;

    *(u8*)(pObj + 0x474) = 1;
    *(f32*)(pObj + 0x478) = 0.0f;
    *(u8*)(pObj + 0x484) = 0;
    *(u8*)(pObj + 0x485) = 0;
    *(f32*)(pObj + 0x488) = lbl_804BF7E8;
    *(f32*)(pObj + 0x48C) = lbl_804BE220;
    *(u32*)(pObj + 0x490) = 0;

    {
        Unk8026A028Pair pair;
        pair.mpCallback = pTable[2];
        pair.mpUpdate = pTable[1];
        pCallback0->mpObj = (Unk8026A028Obj*)pObj;
        pCallback0->mpCallback = pair.mpCallback;
        pCallback0->mpUpdate = pair.mpUpdate;
    }
    {
        Unk8026A028Pair pair;
        pair.mpCallback = pTable[4];
        pair.mpUpdate = pTable[3];
        pCallback1->mpObj = (Unk8026A028Obj*)pObj;
        pCallback1->mpCallback = pair.mpCallback;
        pCallback1->mpUpdate = pair.mpUpdate;
    }
    {
        Unk8026A028Pair pair;
        pair.mpCallback = pTable[6];
        pair.mpUpdate = pTable[5];
        pCallback2->mpObj = (Unk8026A028Obj*)pObj;
        pCallback2->mpCallback = pair.mpCallback;
        pCallback2->mpUpdate = pair.mpUpdate;
    }
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_80269D9C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_80263878(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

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
    val120 = 0.0f;
    val494 = -1.0f;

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
    static RPUtlVec3 sVec7484(6.7f, 9.2f, 4.1f);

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
        static RPUtlVec3 sVec749C(1.0f, 1.0f, 1.0f);
        fn_80259164(pObj, sVec749C, &pObj->mMtx7C);
        fn_802590E0(pObj, arg);
        pObj->VF_0x64(arg);
        pObj->VF_0x68(1.0f);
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
    pObj->mpUnk48->mUnk0C = 1.0f;
    fn_8026E8EC(pObj->mpUnk48, 2, 20.0f, 0.0f);

    if (pObj->mUnkF6 != 0) {
        if (pObj->mpUnk50->VF_0x4C() > 0.0f) {
            pObj->mpUnk490->create();
        }
    }
}

/**
 * @brief No-op virtual slot between the effect start and the frame update
 */
extern "C" void fn_80269610() {}

/**
 * @brief Starts or stops the effect depending on a flag
 *
 * @param pObj Object
 */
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
            f32 scale = 1.0f;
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
    pObj->mUnk120 = 0.0f;

    if (pObj->mUnkF6 != 0) {
        pObj->mpUnk490->fade();
    }
}

/**
 * @brief Advances the animation value and notifies the owner once it is over
 *        its limit
 */
extern "C" void fn_8026943C(Unk80260314Obj* pObj) {
    f32 value = pObj->mUnk120 + pObj->mUnk118;

    pObj->mUnk120 = value;

    if (value > pObj->mUnk48C) {
        fn_801C48F4(pObj, pObj->unk414);
    }
}

/**
 * @brief Updates the model matrix from the transform of this object
 */
extern "C" void fn_802692D0(Unk80260314Obj* pObj) {
    Unk80260314Model* pModel = pObj->mpUnk54;
    Unk80260314ModelData* pData;
    RPGrpModel* pBodyModel;
    EGG::Matrix34f out;
    EGG::Matrix34f mtx;
    Vec v;
    u16 idx;

    if (pModel == NULL) {
        return;
    }
    pData = pModel->mpUnk08;
    if (pData == NULL) {
        return;
    }
    if (!fn_80254B08(pData, pObj->mUnk10C)) {
        return;
    }

    v.x = sVec746C.x;
    v.y = sVec746C.y;
    v.z = sVec746C.z;
    pBodyModel = pObj->mpKokeshi->GetBodyModel();
    idx = (u16)pObj->mUnkFC;
    pBodyModel->GetWorldMtx(idx, &out);
    fn_801BEB18(mtx.mtx);
    mtx._03 = v.x;
    mtx._13 = v.y;
    mtx._23 = v.z;
    PSMTXConcat(out, mtx, mtx);
    fn_802588A0(pObj, &mtx, 2);
    PSMTXConcat(mtx, pData->mMtx30, mtx);
    pData->mMtx = mtx;
    if (pObj->mUnk485 != 0) {
        pData->mUnkA8 = 0;
        pData->mUnkC0 = -1;
    }
}

/**
 * @brief Copies the position of the model of this object
 */
extern "C" void fn_80269268(Unk80260314Obj* pObj) {
    if (pObj->mpUnk54 != NULL) {
        Vec vec;

        fn_80254AD0(&vec, pObj->mpUnk54->mpUnk08);

        if (pObj->mpUnk54->mUnk0D != 0) {
            pObj->mUnk148 = vec.x;
            pObj->mUnk14C = vec.y;
            pObj->mUnk150 = vec.z;
        }
    }
}

/**
 * @brief Updates the joint matrices of the avatar and its model
 */
extern "C" void fn_80268FE8(Unk80260314Obj* pObj) {
    EGG::Matrix34f jointMtx;
    EGG::Matrix34f handMtx;
    EGG::Matrix34f basis;
    EGG::Matrix34f handMtx2;
    EGG::Vector3f tmp;
    EGG::Vector3f v8;
    RPGrpModel* pModel;
    pObj->mpKokeshi->GetHeadJointMtx(&jointMtx);
    pObj->mpKokeshi->GetBodyModel()->GetWorldMtx(1, &handMtx);

    static RPUtlVec3 sAxes[4];

    for (s32 i = 0; i < 3; i++) {
        fn_801BEC2C(&tmp, &handMtx, i);
        *(EGG::Vector3f*)&sAxes[i] = tmp;
    }

    fn_801BEC2C(&v8, &jointMtx, 3);

    sAxes[3].x = v8.x;
    sAxes[3].y = v8.y;
    sAxes[3].z = v8.z;
    basis.m[0][0] = sAxes[1].x;
    basis.m[1][0] = sAxes[1].y;
    basis.m[2][0] = sAxes[1].z;
    basis.m[0][1] = sAxes[2].x;
    basis.m[1][1] = sAxes[2].y;
    basis.m[2][1] = sAxes[2].z;
    basis.m[0][2] = sAxes[0].x;
    basis.m[1][2] = sAxes[0].y;
    basis.m[2][2] = sAxes[0].z;
    basis.m[0][3] = v8.x;
    basis.m[1][3] = v8.y;
    basis.m[2][3] = v8.z;

    fn_80258AC4(pObj, &basis, &jointMtx);

    pModel = pObj->mpKokeshi->GetNigaoeModel();
    if (pModel->GetScnObj() != NULL) {
        pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &jointMtx);
    }
    pModel->Calc();

    pObj->mMtx1DC = jointMtx;

    pObj->mpKokeshi->GetRightHandJointMtx(&handMtx2);
    fn_802588A0(pObj, &handMtx2, 0);

    pModel = fn_801C143C(pObj->mpKokeshi);
    if (pModel->GetScnObj() != NULL) {
        pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &handMtx2);
    }
    pModel->Calc();
}

/**
 * @brief Registers the state of this object with its owner
 */
extern "C" void fn_80268F8C(Unk80260314Obj* pObj) {
    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)pObj->mUnkF8, &pObj->mMtx25C);

    fn_802588A0(pObj, &pObj->mMtx25C, 2);
}
