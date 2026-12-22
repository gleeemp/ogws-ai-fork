#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Extern Data
f32 lbl_804BE118 = 1.0f;
f32 lbl_804BE11C = -0.05f;
extern const f32 lbl_804C3660;

extern "C" char lbl_8038CC08[];
extern "C" u32 lbl_803C5AC0[];

// Extern Functions
extern "C" void fn_802587FC(void* pSelf, u16* pOut);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(RPSysKokeshi* pObj);
extern "C" void fn_80263548(Unk80260314Obj* pObj) __attribute__((never_inline));
extern "C" u32 fn_8026EC18(Unk8026E8ECObj* pObj, const void* pName);
extern "C" u16 fn_802597B0(void* pObj);
extern "C" void fn_80259784(void* pObj, u32 arg0, u32 arg1, u16 arg2);

// Extern Functions
extern "C" void fn_80259688(void* pObj);
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_8026EC4C(Unk8026E8ECObj* pObj, RPGrpModel* pModel);
extern "C" void fn_802597F4(void* pObj, void* pArg);
extern "C" RPSysKokeshi* fn_801C1588(RPSysKokeshi* pObj,
                                     const RPSysKokeshiGenInfo* pGenInfo);
extern "C" void fn_80258838(void* pObj);
extern "C" void fn_801C1908(void* pObj);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void* fn_80288E90(void* pObj);

// Extern Data
extern u32 lbl_804BE0E8;
extern u32 lbl_804BE0EC;
extern u32 lbl_804BE0F0;
extern u32 lbl_804BE0F4;
extern u32 lbl_804BE0F8[2];
extern u32 lbl_804BE100;
extern u32 lbl_804BE108[2];
extern u32 lbl_804BE110;
extern u32 lbl_804BE114;
extern u32 lbl_803C5BE8[];
extern u32 lbl_803C5C10[];

/**
 * @brief Matrix object whose vtable pointer sits at offset 0, three virtual functions
 */
class UnkVirt258 {
public:
    virtual void V0();
    virtual void V1(u32 arg0, u32 arg1, const char* pName);
    virtual void V2(u32 arg0, u32 arg1, const char* pName, u32 arg3);
};

// Extern Data

/**
 * @brief Object with four virtual functions (slot 0x14)
 */
class UnkVirt14 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
};

/**
 * @brief Object with five virtual functions (slot 0x18)
 */
class UnkVirt18 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
};

/**
 * @brief Non-polymorphic base of the object at 0x230
 */
struct UnkVirt28Base {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Object whose vptr sits at 0x28 (slot 0x1C)
 */
class UnkVirt28 : public UnkVirt28Base {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4(void* pObj);
    virtual void V5();
};

/**
 * @brief Creates the object's animation objects and effects
 *
 * @param pObj Object
 * @param pGenInfo Mii generation parameters to fill and use
 */
extern "C" void fn_80263680(Unk80260314Obj* pObj,
                            RPSysKokeshiGenInfo* pGenInfo) {
    fn_802597F4(pObj, pGenInfo);

    pGenInfo->SetGenType(RPSysKokeshiManager::GenType_Direct);
    pGenInfo->SetBodyType(1);
    pGenInfo->SetResolution((RFLResolution)0xE0);
    pGenInfo->SetExpressionFlag(0x21);

    // TODO(fork): the constructor is an out-of-line wrapper (fn_801C1588), so it
    // is called on the storage instead of written as `new RPSysKokeshi(...)`.
    RPSysKokeshi* pKokeshi = (RPSysKokeshi*)::operator new(0xB4);
    if (pKokeshi != NULL) {
        pKokeshi = fn_801C1588(pKokeshi, pGenInfo);
    }
    pObj->mpKokeshi = pKokeshi;

    fn_80258838(pObj);

    // TODO(fork): the class at 0x258 has no symbol; its base constructor is
    // fn_801C1908 and this stores the derived vtable, lbl_803C5C10.
    Unk80263878Obj* pMtx = (Unk80263878Obj*)::operator new(0x38);
    if (pMtx != NULL) {
        fn_801C1908(pMtx);
        *(u32*)pMtx = (u32)lbl_803C5C10;
    }

    s32 state = pObj->mUnk114;
    pObj->mpMtx258 = pMtx;

    if (state == 2) {
        pMtx = (Unk80263878Obj*)::operator new(0x38);
        if (pMtx != NULL) {
            fn_801C1908(pMtx);
            *(u32*)pMtx = (u32)lbl_803C5C10;
        }
        pObj->mpMtx28C = pMtx;

        pMtx = (Unk80263878Obj*)::operator new(0x38);
        if (pMtx != NULL) {
            fn_801C1908(pMtx);
            *(u32*)pMtx = (u32)lbl_803C5C10;
        }
        pObj->mpMtx290 = pMtx;
    }

    pObj->mpUnk238 = new RPSysEffect(lbl_8038CC08 + 0x127, 0, 0);
    pObj->mpUnk23C = new RPSysEffect(lbl_8038CC08 + 0x137, 0, 0);
    pObj->mpUnk240 = new RPSysEffect(lbl_8038CC08 + 0x147, 0, 0);

    // TODO(fork): the class at 0x250 has no symbol; fn_801BFE4C is its base
    // constructor and lbl_803C5BE8 the vtable these units store.
    Unk80260314UtlObj* pUtl = (Unk80260314UtlObj*)::operator new(0x20);
    if (pUtl != NULL) {
        RPSysEffect* pEffect = pObj->mpUnk240;
        fn_801BFE4C(pUtl);
        *(u32*)pUtl = (u32)lbl_803C5BE8;
        pUtl->mUnk14 = 0;
        pUtl->mUnk18 = lbl_804C3660;
        pUtl->mpUnk1C = pEffect;
    }
    pObj->mpUnk250 = pUtl;

    Unk80288E90* pUnk230 = (Unk80288E90*)::operator new(0x25C);
    if (pUnk230 != NULL) {
        pUnk230 = (Unk80288E90*)fn_80288E90(pUnk230);
    }
    pObj->mpUnk230 = pUnk230;

    pObj->mpUnk230->unk18(pObj);
}

/**
 * @brief Updates the animation objects from the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_80263548(Unk80260314Obj* pObj) {
    if (pObj->mUnk114 == 2) {
        pObj->mpMtx258->unk0C(lbl_804BE110, lbl_804BE114, lbl_8038CC08 + 0xF7);
        pObj->mpMtx290->unk10(lbl_804BE100, lbl_804BE108[pObj->mUnk104],
                              lbl_8038CC08 + 0x10A, pObj->mUnk110);
        pObj->mpMtx28C->unk10(lbl_804BE0F4, lbl_804BE0F8[pObj->mUnk104],
                              lbl_8038CC08 + 0x117, pObj->mUnk110);
    } else if (pObj->mUnkF5 != 0) {
        pObj->mpMtx258->unk0C(lbl_804BE0E8, lbl_804BE0F0, lbl_8038CC08 + 0x11E);
    } else {
        pObj->mpMtx258->unk0C(lbl_804BE0E8, lbl_804BE0EC, lbl_8038CC08 + 0x11E);
    }

    fn_8026EC4C(pObj->mpUnk48, pObj->mpKokeshi->GetBodyModel());
}

/**
 * @brief Sets up the body model and its animation buffers
 *
 * @param pObj Object
 */
extern "C" void fn_8026340C(Unk80260314Obj* pObj) {
    RPSysKokeshiOverloadInfo info;
    fn_802587FC(pObj, (u16*)&info);
    fn_801C14EC(pObj->mpKokeshi, &info);
    fn_801C144C(pObj->mpKokeshi);
    fn_80263548(pObj);
    pObj->mUnk100 = fn_8026EC18(pObj->mpUnk48, lbl_8038CC08 + 0xEE);

    pObj->mpKokeshi->GetBodyModel()->GetModelAnm()->CreateBuffer(
        RPGrpModelAnm::Anm_Chr, 6);

    u16 num = fn_802597B0(pObj);
    fn_80259784(pObj, 0, lbl_803C5AC0[0], num);
    fn_80259784(pObj, 1, lbl_803C5AC0[1], num);
    fn_80259784(pObj, 2, lbl_803C5AC0[2], num);
    fn_80259784(pObj, 3, lbl_803C5AC0[3], num);
    if (pObj->mUnk114 == 2) {
        fn_80259784(pObj, 4, lbl_803C5AC0[4], num);
        fn_80259784(pObj, 5, lbl_803C5AC0[5], num);
    }
}

/**
 * @brief Resets the object's state and destroys its sub-objects
 *
 * @param pObj Object
 */
// TODO(fork): 97.70% (stores in retail order); the tail still uses the
// UnkVirt18/UnkVirt28 stand-in casts for slots 0x238, 0x23C and 0x230.
extern "C" void fn_802631E4(Unk80260314Obj* pObj) {
    fn_80259688(pObj);

    pObj->mUnk164.z = 0.0f;
    pObj->mUnk164.y = 0.0f;
    pObj->mUnk164.x = 0.0f;
    pObj->mUnk170.z = 0.0f;
    pObj->mUnk170.y = 0.0f;
    pObj->mUnk170.x = 0.0f;
    pObj->mUnk17C.z = 0.0f;
    pObj->mUnk17C.y = 0.0f;
    pObj->mUnk17C.x = 0.0f;
    pObj->mUnk190 = 0.0f;
    pObj->mUnk18C = 0.0f;
    pObj->mUnk188 = 0.0f;
    pObj->mUnk194.x = -1.0f;
    pObj->mUnk194.y = 0.0f;
    pObj->mUnk194.z = -1.0f;
    pObj->mUnk1A0.x = 0.0f;
    pObj->mUnk1A0.y = 1.0f;
    pObj->mUnk1A0.z = 0.0f;
    pObj->mUnk1AC = 0.0f;
    pObj->mUnk1B0 = 1.0f;
    pObj->mUnk1B4 = 0.0f;
    pObj->mUnk1C4.z = 0.0f;
    pObj->mUnk1C4.y = 0.0f;
    pObj->mUnk1C4.x = 0.0f;
    pObj->mUnk1D0.z = 0.0f;
    pObj->mUnk1D0.y = 0.0f;
    pObj->mUnk1D0.x = 0.0f;
    fn_801BEB18(&pObj->mMtx1DC);
    pObj->mUnk3FD = 0;
    pObj->mUnk224 = 0.0f;
    pObj->mUnk228 = 0.0f;
    pObj->mUnk22C = 0.0f;
    pObj->mUnk3FE = 0;
    pObj->mUnk3FF = 0;
    pObj->mUnk400 = -1;
    pObj->mUnk404 = -1;
    pObj->mUnk248 = 0;
    pObj->mUnk24C = -1;
    fn_801BEB18(&pObj->mMtx25C);
    fn_801BEB18(&pObj->mMtx294[0]);
    fn_801BEB18(&pObj->mMtx294[1]);
    fn_801BEB18(&pObj->mMtx294[2]);
    fn_801BEB18(&pObj->mMtx324[0]);
    fn_801BEB18(&pObj->mMtx324[1]);
    fn_801BEB18(&pObj->mMtx324[2]);
    pObj->mUnk3E0 = 0;
    pObj->mUnk3C8 = 0.0f;
    pObj->mUnk3C4 = 0.0f;
    pObj->mUnk3C0 = 0.0f;
    pObj->mUnk3CC.z = 0.0f;
    pObj->mUnk3CC.y = 0.0f;
    pObj->mUnk3CC.x = 0.0f;
    pObj->mUnk3BC = 0.0f;
    pObj->mUnk3B8 = 0.0f;
    pObj->mUnk3B4 = 0.0f;
    pObj->mUnk220 = 0.0f;
    pObj->mUnk21C = 0.0f;
    pObj->mUnk218 = 0.0f;
    pObj->mUnk3E1 = 0;
    pObj->mUnk408 = 0;
    pObj->mUnk409 = 0;
    pObj->mUnk3E4 = 0.0f;
    pObj->mUnk3E8 = 0.0f;
    pObj->mUnk3F8 = 0.0f;
    pObj->mUnk3F0 = 0;
    pObj->mUnk3F4 = 0;
    pObj->mUnk40C = 0;
    pObj->mUnk410 = 0;

    if (pObj->mpMtx258 != NULL) {
        pObj->mpMtx258->unk14();
    }
    if (pObj->mpMtx28C != NULL) {
        pObj->mpMtx28C->unk14();
    }
    if (pObj->mpMtx290 != NULL) {
        pObj->mpMtx290->unk14();
    }
    if (*(void**)(pObj + 0x238) != NULL) {
        ((UnkVirt18*)*(void**)(pObj + 0x238))->V4();
    }
    if (*(void**)(pObj + 0x23C) != NULL) {
        ((UnkVirt18*)*(void**)(pObj + 0x23C))->V4();
    }
    if (*(void**)(pObj + 0x230) != NULL) {
        ((UnkVirt28*)*(void**)(pObj + 0x230))->V5();
    }
}

/**
 * @brief Sets the scale of the specified model
 *
 * @param pObj Object to update
 * @param scale Scale to apply
 * @param factor Factor to apply to the scale
 */
extern "C" void fn_802631C8(Unk80260314Obj* pObj, f32 scale, f32 factor) {
    pObj->mUnk224 = scale;
    pObj->mpUnk48->mUnk0C = lbl_804BE118 * (scale * factor);
}

/**
 * @brief Resets the scale of the specified model
 */
extern "C" void fn_802631B0(Unk80260314Obj* pObj) {
    pObj->mUnk170.y = lbl_804BE11C;
    pObj->mUnk170.x = lbl_804C3660;
    pObj->mUnk170.z = lbl_804C3660;
}
