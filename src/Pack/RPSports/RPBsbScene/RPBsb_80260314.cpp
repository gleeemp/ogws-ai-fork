#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>
#include <nw4r/math/math_types.h>
#include <nw4r/math.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>
#include <egg/gfxe/eggDrawGX.h>
#include <revolution/GX.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <types.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <egg/math/eggMatrix.h>

// Declarations of functions and data defined in other units
extern "C" void fn_8026EAC8(void* pObj, int arg, f32 value);
extern "C" void fn_8026EA24(void* pObj, int arg, f32 value, f32 value2);
extern "C" void fn_8026E8EC(void* pObj, int arg, f32 value, f32 value2);
extern "C" void fn_801BFD48(void* pObj, u32 arg, u32 arg2);
extern "C" void fn_80253060(void* pOut, void* pSrc);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" f32 fn_802619E0(Unk80260314Obj* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801BEC2C(Vec* pOut, const void* pMtx, s32 idx);
extern "C" void fn_801BF308(const void* pOut, const void* pA, const void* pB);
extern "C" void fn_80258978(void* pOut, const void* pObj);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" void fn_801BF1CC(const void* pOut, const void* pA, const void* pB);
extern "C" void fn_8025C0AC(Vec* pOut, Vec* pA, Vec* pB, f32 f);
extern "C" int fn_80254B08(void* pModel, u32 arg);
extern "C" void fn_801BEC50(Vec* pOut, const void* pMtx, const Vec* pVec);
extern "C" void fn_801BF32C(const void* pOut, const void* pA, f32 scale);
extern "C" void fn_801BF3E8(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_802548BC(void* pObj, Vec* pVec);
extern "C" void fn_80258BE4(void* pObj, nw4r::math::MTX34* pOut);
extern "C" void fn_801BEABC(void* pOut, const void* pMtx);
extern "C" void fn_801BEB18(void* pMtx);
extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut,
                            const nw4r::math::MTX34* pA, const nw4r::math::MTX34* pB, f32 value);
extern "C" void fn_802588A0(void* pObj, void* pMtx, int value);
extern "C" void fn_8025882C(void* pObj);
extern "C" void fn_802602F8(Vec* pDst, Unk80260314Obj* pObj, int index);
extern "C" int fn_80288ABC(void* pObj);
extern "C" int fn_80288AC4(void* pObj);
extern "C" int fn_80288ACC(void* pObj);
extern "C" void fn_80288AD4(void* pObj);
extern "C" void fn_80288ADC(void* pObj);
extern "C" void fn_80288B4C(void* pObj);
extern "C" void fn_80288BBC(void* pObj);
extern "C" void fn_80288BC4(void* pObj);
extern "C" void fn_80288BCC(void* pObj);
extern "C" void fn_80288DD8(void* pObj);
extern "C" void fn_8025892C(Unk80260314Obj* pObj, void* pArg);
extern "C" void fn_80288C24(Unk80288E90* pObj);
extern "C" void fn_80288C2C(Unk80288E90* pObj);
extern "C" void fn_80288D1C(Unk80288E90* pObj);
extern "C" void fn_80288D88(Unk80288E90* pObj);
extern "C" void fn_802859B8(Unk80288E90* pObj);
extern "C" void fn_80258A74(Unk80260314Obj* pObj);
extern "C" void fn_802587B8(Unk80260314Obj* pObj);
extern "C" void fn_802613E0(Unk80260314Obj* pObj, f32 value);
extern "C" void fn_80259164(Unk80260314Obj* pObj, void* pSrc, void* pDst);
extern "C" void fn_802590E0(Unk80260314Obj* pObj, f32 value);
extern "C" void fn_8025967C(Unk80260314Obj* pObj);
extern "C" void fn_80258CF8(Unk80260314Obj* pObj, f32 value);
extern "C" char lbl_8038CC08[];
extern "C" u32 lbl_803C5AC0[];
extern "C" void fn_802587FC(void* pSelf, u16* pOut);
extern "C" void fn_801C14EC(RPSysKokeshi* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_801C144C(RPSysKokeshi* pObj);
extern "C" void fn_80263548(Unk80260314Obj* pObj) __attribute__((never_inline));
extern "C" u32 fn_8026EC18(Unk8026E8ECObj* pObj, const void* pName);
extern "C" u16 fn_802597B0(void* pObj);
extern "C" void fn_80259784(void* pObj, u32 arg0, u32 arg1, u16 arg2);
extern "C" void fn_80259688(void* pObj);
extern "C" void fn_8026EC4C(Unk8026E8ECObj* pObj, RPGrpModel* pModel);
extern "C" void fn_802597F4(void* pObj, void* pArg);
extern "C" RPSysKokeshi* fn_801C1588(RPSysKokeshi* pObj,
                                     const RPSysKokeshiGenInfo* pGenInfo);
extern "C" void fn_80258838(void* pObj);
extern "C" void fn_801C1908(void* pObj);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void* fn_80288E90(void* pObj);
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
extern "C" void fn_80259A50(void* pObj, int arg);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" s32 fn_801C1838(void* pObj, int a, int b, int c, int d, int e);
extern "C" void fn_801C17F8(void* pObj);
extern "C" void fn_801C18B0(void* pObj, int arg);
extern "C" void fn_801C1794(void* pObj, void* pMtx, void* pOut);
extern "C" void fn_801C1784(void* pObj);
extern u32 lbl_803C5B7C[];
extern "C" u8* fn_80259AAC(void* pObj, int arg);
extern "C" void fn_801BEB00(void* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_80260A0C(f32* pDst, u8* pSrc) DECOMP_DONT_INLINE;
extern "C" void fn_802607C4(void* pObj, const Vec* pVec, f32* pOut);
extern "C" void fn_80260604(Unk80260314Obj* pObj, const nw4r::math::MTX34* pMtx,
                            const Vec* pPos);

// Tuning values
f32 lbl_804BE118 = 1.0f;
f32 lbl_804BE11C = -0.05f;
f32 lbl_804BE120 = 50.0f;
f32 lbl_804BE124 = 38.0f;
f32 lbl_804BE128 = 12.0f;
f32 lbl_804BE12C = 1.4f;
f32 lbl_804BE130 = 1.0f;
f32 lbl_804BE134 = -0.1f;
f32 lbl_804BE138 = 0.2f;
f32 lbl_804BE13C = 2.5f;
f32 lbl_804BE140 = 20.0f;
f32 lbl_804BE144 = 21.0f;
f32 lbl_804BE148 = 5.0f;
f32 lbl_804BE14C = 11.0f;
f32 lbl_804BE150 = 1.5f;
f32 lbl_804BE154 = 8.0f;
u32 lbl_804BE158 = 2;
f32 lbl_804BE15C = 0.005f;
f32 lbl_804BE160 = 0.1f;
f32 lbl_804BE164 = 0.15f;
f32 lbl_804BE168 = 0.05f;
f32 lbl_804BE16C = 10.0f;
f32 lbl_804BE170 = 30.0f;
f32 lbl_804BE174 = 15.0f;
GXColor lbl_804BE178 = {255, 255, 255, 255};
f32 lbl_804BE17C = 5.0f;
f32 lbl_804BE180 = 3.0f;
u32 lbl_804BE184 = 2;
f32 lbl_804BE188 = 0.5f;
f32 lbl_804BE18C = 0.8f;
f32 lbl_804BE190 = 0.5f;
f32 lbl_804BE194 = 1.0f;
f32 lbl_804BE198 = 0.1f;
f32 lbl_804BE19C = 0.8f;
f32 lbl_804BE1A0 = 0.3f;
f32 lbl_804BE1A4 = -0.2f;
f32 lbl_804BE1A8 = 1.0f;
f32 lbl_804BE1AC = 4.0f;
f32 lbl_804BE1B0 = 2.7f;
f32 lbl_804BE1B4 = 2.0f;

u32 lbl_804BF7C8;

struct UnkMtxObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();

    u32 mPad04;              // at 0x4
    nw4r::math::MTX34 mMtx;   // at 0x8
};

struct UnkCharacterModel {
    u8 pad_00[0x40];               // at 0x0
    RPSysKokeshi* mpKokeshi;       // at 0x40
    u8 pad_44[0xBC];           // at 0x44
    u32 mUnk100;               // at 0x100
    u8 pad_104[0xD8];          // at 0x104
    nw4r::math::MTX34 mMtx;     // at 0x1DC
    u8 pad_20C[0x80];          // at 0x20C
    UnkMtxObj* mpUnk28C;       // at 0x28C
    UnkMtxObj* mpUnk290;       // at 0x290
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

// File-scope vector constants
static RPUtlVec3 sVec70D4(2.6f, 0.0f, 0.0f);

static RPUtlVec3 sVec70E0(0.0f, 10.0f, 0.0f);
static RPUtlVec3 sVec70EC(3.5f, 3.5f, 3.5f);
RPUtlVec3 lbl_804A711C(-12.0f, -1.0f, 0.0f);
RPUtlVec3 lbl_804A7134(-4.0f, -1.0f, 0.0f);
RPUtlVec3 lbl_804A714C(2.0f, 2.0f, 0.0f);
static RPUtlVec3 sVec7104(-0.5f, -0.5f, 1.0f);
RPUtlVec3 lbl_804A717C(2.6f, 0.03f, 0.7f);
static RPUtlVec3 sVec711C(3.0f, 0.0f, 2.0f);
static RPUtlVec3 sVec7128(2.0f, 0.0f, 0.0f);
EGG::Matrix34f lbl_804A71B8;
RPUtlVec3 lbl_804A71F4(0.0f, -0.1f, 0.0f);

// TODO(fork): untyped bytes at 0x138 between the registered statics
u8 lbl_804A7200[0x60];

static RPUtlVec3 sVec7238;
static RPUtlVec3 sVec7244;
static RPUtlVec3 sVec7250;

// TODO(fork): untyped bytes at 0x1E0 between the registered statics
u8 lbl_804A72A8[0x60];

static RPUtlVec3 sVec72E8;
s8 lbl_804BF7CC;
s8 lbl_804BF7CD;

/**
 * @brief Object of the functions of this unit
 */
struct Unk80263878 {
    u8 pad00[0x4];       // at 0x00
    RPGrpModel* mpModel; // at 0x04
};

/**
 * @brief The animation object's vtable, as far as its registration slot
 * @details The object is an RPGrpModelAnm, whose vtable pointer sits after its
 * 0x68 bytes of data. Configure and Regist are declared only to reach slot
 * 0x10, the registration call this unit makes.
 */
class Unk80263AE0Anm {
public:
    u8 unk00[0x68]; // at 0x0

    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC

    // TODO(fork): R13 kept, retail passes a fifth (zero) word to this slot,
    // whose function - RegistFromResFile(...UsUsPCc) at vtable +0x10 - takes
    // four: widening the declaration needs its definitions in
    // RPGrpModelAnmImplement.cpp, outside this unit's files.
    virtual void VF_0x10(s32 anm, s32 idx, u16 handle, s32 pName,
                         s32 flag); // at 0x10
};

/**
 * @brief Object constructed by fn_802638D0
 */
struct Unk802638D0 {
    u8 pad0[0x28];            // at 0x0
    u32 mVtbl28;              // at 0x28
    u32 mVtbl2C;              // at 0x2C
    u8 pad30[0x230 - 0x30];   // at 0x30
    s32 m230;                 // at 0x230
    s32 m234;                 // at 0x234
    s32 m238;                 // at 0x238
    s32 m23C;                 // at 0x23C
    s32 m240;                 // at 0x240
    s32 m244;                 // at 0x244
    u8 m248;                  // at 0x248
    u8 pad249[0x24C - 0x249]; // at 0x249
    s32 m24C;                 // at 0x24C
    s32 m250;                 // at 0x250
    s32 m254;                 // at 0x254
    s32 m258;                 // at 0x258
    u8 pad25C[0x28C - 0x25C]; // at 0x25C
    s32 m28C;                 // at 0x28C
    s32 m290;                 // at 0x290
    u8 pad294[0x3E0 - 0x294]; // at 0x294
    u8 m3E0;                  // at 0x3E0
    u8 pad3E1[0x3E4 - 0x3E1]; // at 0x3E1
    f32 m3E4;                 // at 0x3E4
    f32 m3E8;                 // at 0x3E8
    u8 pad3EC[0x3F8 - 0x3EC]; // at 0x3EC
    f32 m3F8;                 // at 0x3F8
    u8 m3FC;                  // at 0x3FC
    u8 pad3FD[0x3FE - 0x3FD]; // at 0x3FD
    u8 m3FE;                  // at 0x3FE
    u8 m3FF;                  // at 0x3FF
    s32 m400;                 // at 0x400
    s32 m404;                 // at 0x404
    u8 m408;                  // at 0x408
    u8 m409;                  // at 0x409
};

/**
 * @brief Empty virtual function
 */
extern "C" void fn_80263CD0() {}

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" void* fn_80263C94(void* pObj) {
    fn_801C1908(pObj);
    *(u32*)pObj = (u32)lbl_803C5C10;
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80263C3C(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801C18B0(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Sets up the object with the given arguments
 *
 * @param pObj Object to set up
 * @param a First argument
 * @param b Second argument
 */
extern "C" void fn_80263BFC(void* pObj, int a, int b) {
    fn_801C1838(pObj, a, b, 0, 0, 0);
    fn_801C17F8(pObj);
}

/**
 * @brief Sets up the animation of the object with the given arguments
 *
 * @param pObj Object to set up
 * @param a1 First argument
 * @param a2 Second argument
 * @param a3 Unused fourth argument
 * @param a4 Frame of the animation
 */
extern "C" void fn_80263AE0(Unk80263878* pObj, s32 a1, s32 a2, s32, s32 a4) {
    RPGrpModelAnm* pAnm;
    s32 idx;

    idx = fn_801C1838(pObj, a1, a2, 0, 0, 0);
    fn_801C17F8(pObj);
    pAnm = pObj->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexPat, 1);
    ((Unk80263AE0Anm*)pAnm)->VF_0x10(2, 0, (u16)idx, a2, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_TexPat, 0, 0.0f);
    pAnm->SetFrame(RPGrpModelAnm::Anm_TexPat, 0, (f32)a4);
}

/**
 * @brief Sets two of the bytes the model draws with
 *
 * @param pObj Object whose model to update
 */
extern "C" void fn_80263AC8(Unk80263878* pObj) {
    pObj->mpModel->unk3 = 12;
    pObj->mpModel->unk4 = 12;
}

/**
 * @brief Sets the transform of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80263A44(void* pObj) {
    static RPUtlVec3 sVec(1.0f, 1.0f, 1.0f);

    fn_801C1794(pObj, &sVec, (char*)pObj + 8);
    fn_801C1784(pObj);
}

/**
 * @brief Initializes the two bases of the object
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_80263A10(void* pObj) {
    fn_801C178C(pObj);
    fn_801C177C(pObj);
}

/**
 * @brief Constructs the object and sets up its transform
 *
 * @param pObj Object to construct
 * @return Constructed object
 */
extern "C" void* fn_802638D0(Unk802638D0* pObj) {
    EGG::Matrix34f mtx;

    fn_80259AAC(pObj, 7);
    pObj->mVtbl28 = (u32)lbl_803C5B7C;
    pObj->mVtbl2C = (u32)lbl_803C5B7C + 0x18;
    pObj->m230 = 0;
    pObj->m234 = 0;
    pObj->m238 = 0;
    pObj->m23C = 0;
    pObj->m240 = 0;
    pObj->m244 = 0;
    pObj->m248 = 0;
    pObj->m24C = -1;
    pObj->m250 = 0;
    pObj->m254 = 0;
    pObj->m258 = 0;
    pObj->m28C = 0;
    pObj->m290 = 0;

    f32 fzero = 0.0f;

    pObj->m3E0 = 0;
    pObj->m3E4 = fzero;
    pObj->m3E8 = fzero;
    pObj->m3F8 = fzero;
    pObj->m3FC = 1;
    pObj->m3FE = 0;
    pObj->m3FF = 0;
    pObj->m400 = -1;
    pObj->m404 = -1;
    pObj->m408 = 0;
    pObj->m409 = 0;
    fn_801BEB18(&lbl_804A71B8);
    fn_801BEB00(&lbl_804A71B8, 1.5707964f, 0.0f, 0.0f);

    static RPUtlVec3 sVec(2.2f, 5.0f, 2.2f);

    mtx.makeS(sVec);
    PSMTXConcat(mtx, lbl_804A71B8, lbl_804A71B8);
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80263878(void* pObj, int size) {
    if (pObj != NULL) {
        fn_80259A50(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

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
        pUtl->mUnk18 = 0.0f;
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
    pObj->mUnk170.x = 0.0f;
    pObj->mUnk170.z = 0.0f;
}

/**
 * @brief Copies the object's position into its cached vectors
 *
 * @param pObj Object
 */
extern "C" void fn_80263158(Unk80260314Obj* pObj) {
    nw4r::math::VEC3 v;

    fn_80258978(&v, pObj);

    f32 z, y, x;
    x = v.x;
    pObj->mUnk17C.x = x;
    y = v.y;
    pObj->mUnk17C.y = y;
    z = v.z;
    pObj->mUnk17C.z = z;

    pObj->mUnk1C4.x = x;
    pObj->mUnk1C4.y = y;
    pObj->mUnk1C4.z = z;
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263150(Unk80260314Obj* pObj) {
    fn_802859B8(pObj->mpUnk230);
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263148(Unk80260314Obj* pObj) {
    fn_80288D88(pObj->mpUnk230);
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263140(Unk80260314Obj* pObj) {
    fn_80288C2C(pObj->mpUnk230);
}

/**
 * @brief Forwards to the object owned by this one
 *
 * @param pObj Object
 */
extern "C" void fn_80263138(Unk80260314Obj* pObj) {
    fn_80288D1C(pObj->mpUnk230);
}

/**
 * @brief Sets a parameter and initializes the object on first use
 *
 * @param pObj Object
 * @param value Parameter value
 */
extern "C" void fn_802630E8(Unk80260314Obj* pObj, u32 value) {
    s32 prev = pObj->mUnk40C;
    pObj->mUnk410 = value;

    if (prev == 0) {
        fn_8025892C(pObj, &pObj->mUnkDC);
        pObj->mUnk3FF = 0;
    }

    fn_80288C24(pObj->mpUnk230);
}

/**
 * @brief Updates the scene object with a delta time
 *
 * @param pThis Object
 * @param value Delta time
 */
extern "C" void fn_80262EDC(Unk80260314Obj* pThis, f32 value) {
    Vec v44;
    nw4r::math::VEC3 v38, v2C, v20, v14, v08;

    pThis->mUnk118 = value;
    fn_8025967C(pThis);
    pThis->mpUnk230->unk0C();
    fn_80258CF8(pThis, value);

    fn_80258978(&v38, pThis);
    fn_801BF1CC(&v44, &v38, &pThis->mUnk17C);

    f32 mag = PSVECMag(&v44);
    mag *= lbl_804BE190;
    nw4r::ut::Clamp(mag, 0.0f, 1.0f);

    fn_802613E0(pThis, value);

    fn_80258978(&v14, pThis);
    fn_801BF32C(&v20, &pThis->mUnk170, value);

    pThis->mUnk164.x += v20.x;
    pThis->mUnk164.y += v20.y;
    pThis->mUnk164.z += v20.z;

    fn_801BF32C(&v2C, &pThis->mUnk164, value);

    v14.x += v2C.x;
    v14.y += v2C.y;
    v14.z += v2C.z;
    fn_8025892C(pThis, &v14);

    fn_80258978(&v08, pThis);

    f32 z, y, x;
    x = v08.x;
    pThis->mUnk17C.x = x;
    y = v08.y;
    pThis->mUnk17C.y = y;
    z = v08.z;
    pThis->mUnk17C.z = z;
    pThis->mUnk1C4.x = x;
    pThis->mUnk1C4.y = y;
    pThis->mUnk1C4.z = z;

    static RPUtlVec3 sVec735C(1.0f, 1.0f, 1.0f);

    fn_80259164(pThis, (f32*)&sVec735C, &pThis->mMtx7C);
    fn_802590E0(pThis, value);
    pThis->VF_0x64(value);
    pThis->VF_0x68(1.0f);
}

/**
 * @brief Updates the scene object with a delta time
 *
 * @param pThis Object
 * @param value Delta time
 */
extern "C" void fn_80262D54(Unk80260314Obj* pThis, f32 value) {
    nw4r::math::VEC3 v2C, v20, v14, v08;

    pThis->mUnk118 = value;
    pThis->mpUnk230->unk0C();
    fn_802613E0(pThis, value);

    fn_80258978(&v14, pThis);
    fn_801BF32C(&v20, &pThis->mUnk170, value);

    pThis->mUnk164.x += v20.x;
    pThis->mUnk164.y += v20.y;
    pThis->mUnk164.z += v20.z;

    fn_801BF32C(&v2C, &pThis->mUnk164, value);

    v14.x += v2C.x;
    v14.y += v2C.y;
    v14.z += v2C.z;
    fn_8025892C(pThis, &v14);

    fn_80258978(&v08, pThis);

    f32 z, y, x;
    x = v08.x;
    pThis->mUnk17C.x = x;
    y = v08.y;
    pThis->mUnk17C.y = y;
    z = v08.z;
    pThis->mUnk17C.z = z;
    pThis->mUnk1C4.x = x;
    pThis->mUnk1C4.y = y;
    pThis->mUnk1C4.z = z;

    static RPUtlVec3 sVec7374(1.0f, 1.0f, 1.0f);

    fn_80259164(pThis, (f32*)&sVec7374, &pThis->mMtx7C);
    fn_802590E0(pThis, value);
}

/**
 * @brief Updates the scene object
 *
 * @param pThis Object
 */
extern "C" void fn_80262A98(Unk80260314Obj* pThis) {
    nw4r::math::VEC3 v20, v14, v08;

    fn_80258A74(pThis);

    pThis->VF_0x3C();
    pThis->VF_0x40();

    Unk80263878Obj* pMtx = pThis->mpMtx258;
    pMtx->mMtx._00 = pThis->mMtx25C._00;
    pMtx->mMtx._01 = pThis->mMtx25C._01;
    pMtx->mMtx._02 = pThis->mMtx25C._02;
    pMtx->mMtx._03 = pThis->mMtx25C._03;
    pMtx->mMtx._10 = pThis->mMtx25C._10;
    pMtx->mMtx._11 = pThis->mMtx25C._11;
    pMtx->mMtx._12 = pThis->mMtx25C._12;
    pMtx->mMtx._13 = pThis->mMtx25C._13;
    pMtx->mMtx._20 = pThis->mMtx25C._20;
    pMtx->mMtx._21 = pThis->mMtx25C._21;
    pMtx->mMtx._22 = pThis->mMtx25C._22;
    pMtx->mMtx._23 = pThis->mMtx25C._23;
    pThis->mpMtx258->unk18();

    if (pThis->mUnkF4) {
        if (pThis->mUnk248) {
            if (pThis->mpUnk64->mUnk0C != pThis->mUnk24C) {
                pThis->mpUnk238->fade();
                pThis->mpUnk23C->fade();

                pThis->mUnk248 = 0;
                if (pThis->mUnkF4) {
                    pThis->mUnk248 = 1;

                    switch (pThis->mpUnk64->mUnk0C) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        pThis->mpUnk238->create();
                        break;
                    case 5:
                        break;
                    case 6:
                    case 7:
                        pThis->mpUnk23C->create();
                        break;
                    }

                    pThis->mUnk24C = pThis->mpUnk64->mUnk0C;
                }
            }
        }

        pThis->mpMtx258->unk1C();

        if (pThis->mpMtx28C != NULL) {
            pThis->mpMtx28C->unk1C();
        }
        if (pThis->mpMtx290 != NULL) {
            pThis->mpMtx290->unk1C();
        }

        fn_802587B8(pThis);
    }

    fn_801BF308(&v14, &pThis->mUnk1C4, &pThis->mUnk1D0);
    pThis->mpUnk238->setPos(v14);
    pThis->mpUnk238->update();

    fn_801BF308(&v08, &pThis->mUnk1C4, &pThis->mUnk1D0);
    pThis->mpUnk23C->setPos(v08);
    pThis->mpUnk23C->update();

    pThis->mpUnk240->setMtx(pThis->mMtx1DC);
    pThis->mpUnk240->update();

    fn_80258978(&v20, pThis);
    pThis->mpSound5C->unk48(&v20);
}

/**
 * @brief Updates the scene object
 *
 * @param pObj Object
 */
extern "C" void fn_802629F0(Unk80260314Obj* pObj) {
    nw4r::math::VEC3 v1, v0;

    fn_80258A74(pObj);

    pObj->VF_0x40();

    fn_802587B8(pObj);
    fn_801BF308(&v0, &pObj->mUnk1C4, &pObj->mUnk1D0);

    pObj->mpUnk238->setPos(v0);
    pObj->mpUnk238->update();

    fn_80258978(&v1, pObj);

    pObj->mpSound5C->unk48(&v1);
}

/**
 * @brief Tests whether the state is in the valid range
 *
 * @param pObj Object
 */
extern "C" bool fn_802629CC(Unk80260314Obj* pObj) {
    s32 state = pObj->mUnk114;

    if (state >= 1 && state <= 6) {
        return true;
    } else {
        return false;
    }
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629C4(Unk80260314Obj* pObj) {
    fn_80288BCC(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629BC(Unk80260314Obj* pObj) {
    fn_80288BC4(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629B4(Unk80260314Obj* pObj) {
    fn_80288BBC(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629AC(Unk80260314Obj* pObj) {
    fn_80288B4C(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629A4(Unk80260314Obj* pObj) {
    fn_80288ADC(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_8026299C(Unk80260314Obj* pObj) {
    fn_80288AD4(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_80262994(Unk80260314Obj* pObj) {
    fn_80288DD8(pObj->mpUnk230);
}

/**
 * @brief Tests whether the sound object is in any active state
 *
 * @param pObj Object
 */
extern "C" int fn_80262930(Unk80260314Obj* pObj) {
    if (fn_80288ACC(pObj->mpUnk230) || fn_80288AC4(pObj->mpUnk230) ||
        fn_80288ABC(pObj->mpUnk230)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the sound object is in a playing state
 *
 * @param pObj Object
 */
extern "C" int fn_802628DC(Unk80260314Obj* pObj) {
    if (fn_80288ACC(pObj->mpUnk230) || fn_80288AC4(pObj->mpUnk230)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Draws the shadow volume of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802627AC(Unk80260314Obj* pObj) {
    RPUtlShadowDrawer drawer;

    drawer.unk30 = 2;

    drawer.mLocalMtx = lbl_804A71B8;
    drawer.mLocalMtx._03 = pObj->mUnk1C4.x;
    drawer.mLocalMtx._13 = pObj->mUnk1C4.y;
    drawer.mLocalMtx._23 = pObj->mUnk1C4.z;
    drawer.mLocalMtx._13 = 0.0f;
    drawer.mColor.r = lbl_804BE178.r;
    drawer.mColor.g = lbl_804BE178.g;
    drawer.mColor.b = lbl_804BE178.b;
    drawer.mColor.a = lbl_804BE178.a;

    if (pObj->mUnkF4 != 0) {
        EGG::DrawGX::BeginDrawShadowVolume(0);
        EGG::DrawGX::SetVtxState(EGG::DrawGX::VTXTYPE_CYLINDER);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_BACK);
        drawer.drawShadow();
        GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_FRONT);
        drawer.drawShadow();
    }
}

/**
 * @brief Tests whether the height difference is below the threshold
 *
 * @param pObj Object
 */
extern "C" bool fn_8026278C(Unk80260314Obj* pObj) {
    return pObj->mMtx25C._13 - pObj->mMtx7C._13 < 8.0f;
}

/**
 * @brief Copies the object's matrix to its matrix object and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_80262714(Unk80260314Obj* pObj) {
    Unk80263878Obj* pMtx = pObj->mpMtx258;

    pMtx->mMtx._00 = pObj->mMtx25C._00;
    pMtx->mMtx._01 = pObj->mMtx25C._01;
    pMtx->mMtx._02 = pObj->mMtx25C._02;
    pMtx->mMtx._03 = pObj->mMtx25C._03;
    pMtx->mMtx._10 = pObj->mMtx25C._10;
    pMtx->mMtx._11 = pObj->mMtx25C._11;
    pMtx->mMtx._12 = pObj->mMtx25C._12;
    pMtx->mMtx._13 = pObj->mMtx25C._13;
    pMtx->mMtx._20 = pObj->mMtx25C._20;
    pMtx->mMtx._21 = pObj->mMtx25C._21;
    pMtx->mMtx._22 = pObj->mMtx25C._22;
    pMtx->mMtx._23 = pObj->mMtx25C._23;

    pObj->mpMtx258->unk18();
}

/**
 * @brief Initializes the object
 *
 * @param pObj Object
 * @param arg Whether to use the alternative placement
 */
extern "C" void fn_8026256C(Unk80260314Obj* pObj, int arg) {
    pObj->mUnk3E0 = 1;
    pObj->mUnk3E8 = 0.0f;
    pObj->mUnk3C8 = 0.0f;
    pObj->mUnk3C4 = 0.0f;
    pObj->mUnk3C0 = 0.0f;
    pObj->mUnk3CC.z = 0.0f;
    pObj->mUnk3CC.y = 0.0f;
    pObj->mUnk3CC.x = 0.0f;
    pObj->mUnk1D0.z = 0.0f;
    pObj->mUnk1D0.y = 0.0f;
    pObj->mUnk1D0.x = 0.0f;

    for (int i = 0; i < 3; i++) {
        pObj->mMtx294[i] = pObj->mMtx324[i];
    }
    pObj->mUnk3E4 = 0.0f;

    if (arg != 0) {
        pObj->mUnk3B4 = lbl_804A714C.x;
        pObj->mUnk3B8 = lbl_804A714C.y;
        pObj->mUnk3BC = lbl_804A714C.z;
    } else {
        pObj->mUnk3B4 = lbl_804A7134.x;
        pObj->mUnk3B8 = lbl_804A7134.y;
        pObj->mUnk3BC = lbl_804A7134.z;
    }
}

/**
 * @brief Rebuilds the model matrix and forwards it to the attached objects
 */
extern "C" void fn_80262384(UnkCharacterModel* pObj) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 mtx2;

    fn_80258BE4(pObj, &mtx);

    RPGrpModel* pModel = pObj->mpKokeshi->GetNigaoeModel();
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pModel->Calc();

    pObj->mMtx._00 = mtx._00;
    pObj->mMtx._01 = mtx._01;
    pObj->mMtx._02 = mtx._02;
    pObj->mMtx._03 = mtx._03;
    pObj->mMtx._10 = mtx._10;
    pObj->mMtx._11 = mtx._11;
    pObj->mMtx._12 = mtx._12;
    pObj->mMtx._13 = mtx._13;
    pObj->mMtx._20 = mtx._20;
    pObj->mMtx._21 = mtx._21;
    pObj->mMtx._22 = mtx._22;
    pObj->mMtx._23 = mtx._23;

    UnkMtxObj* pMtxObj = pObj->mpUnk28C;
    if (pMtxObj != NULL) {
        pMtxObj->mMtx._00 = mtx._00;
        pMtxObj->mMtx._01 = mtx._01;
        pMtxObj->mMtx._02 = mtx._02;
        pMtxObj->mMtx._03 = mtx._03;
        pMtxObj->mMtx._10 = mtx._10;
        pMtxObj->mMtx._11 = mtx._11;
        pMtxObj->mMtx._12 = mtx._12;
        pMtxObj->mMtx._13 = mtx._13;
        pMtxObj->mMtx._20 = mtx._20;
        pMtxObj->mMtx._21 = mtx._21;
        pMtxObj->mMtx._22 = mtx._22;
        pMtxObj->mMtx._23 = mtx._23;
        pObj->mpUnk28C->v4();
    }

    pObj->mpKokeshi->GetBodyModel()->GetWorldMtx((u16)pObj->mUnk100, &mtx2);

    pMtxObj = pObj->mpUnk290;
    if (pMtxObj != NULL) {
        pMtxObj->mMtx._00 = mtx2._00;
        pMtxObj->mMtx._01 = mtx2._01;
        pMtxObj->mMtx._02 = mtx2._02;
        pMtxObj->mMtx._03 = mtx2._03;
        pMtxObj->mMtx._10 = mtx2._10;
        pMtxObj->mMtx._11 = mtx2._11;
        pMtxObj->mMtx._12 = mtx2._12;
        pMtxObj->mMtx._13 = mtx2._13;
        pMtxObj->mMtx._20 = mtx2._20;
        pMtxObj->mMtx._21 = mtx2._21;
        pMtxObj->mMtx._22 = mtx2._22;
        pMtxObj->mMtx._23 = mtx2._23;
        pObj->mpUnk290->v4();
    }
}

/**
 * @brief Stores a position and a value
 */
extern "C" void fn_80262364(Unk80260314Obj* pObj, const f32* pSrc, f32 value) {
    pObj->mUnk194.x = pSrc[0];
    pObj->mUnk194.y = pSrc[1];
    pObj->mUnk194.z = pSrc[2];
    pObj->mUnk228 = value;
}

/**
 * @brief Stores a position and a value
 */
extern "C" void fn_80262344(Unk80260314Obj* pObj, const f32* pSrc, f32 value) {
    pObj->mUnk1A0.x = pSrc[0];
    pObj->mUnk1A0.y = pSrc[1];
    pObj->mUnk1A0.z = pSrc[2];
    pObj->mUnk22C = value;
}

/**
 * @brief Forwards a scale to the object at 0x48
 */
extern "C" void fn_80262334(Unk80260314Obj* pObj) {
    fn_8026EAC8(pObj->mpUnk48, 1, 0.0f);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_80262320(Unk80260314Obj* pObj) {
    fn_8026EA24(pObj->mpUnk48, 1, 5.0f, 0.0f);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_8026230C(Unk80260314Obj* pObj) {
    fn_8026EA24(pObj->mpUnk48, 0, 5.0f, 0.0f);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622F8(Unk80260314Obj* pObj) {
    fn_8026E8EC(pObj->mpUnk48, 0, 5.0f, 0.0f);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622E4(Unk80260314Obj* pObj) {
    fn_8026E8EC(pObj->mpUnk48, 2, 5.0f, 0.0f);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622D0(Unk80260314Obj* pObj) {
    fn_8026E8EC(pObj->mpUnk48, 3, 5.0f, 0.0f);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622BC(Unk80260314Obj* pObj) {
    fn_8026EA24(pObj->mpUnk48, 5, 5.0f, 0.0f);
}

/**
 * @brief Returns the animation speed for the current state
 */
extern "C" f32 fn_802622A0(Unk80260314Obj* pObj) {
    if (pObj->mUnk114 == 1) {
        return lbl_804BE130;
    }

    return lbl_804BE12C;
}

/**
 * @brief Tests whether the model of the object has been hit
 */
extern "C" int fn_802621B4(Unk80260314Obj* pObj, int arg) {
    Vec c;
    Vec e;
    Vec a;
    Vec b;
    Vec d;

    Unk80260314Model* pModel = pObj->mpUnk54;
    Unk80260314ModelData* pData = pModel->mpUnk08;

    if (pModel->mUnk0D == 0) {
        return 0;
    }

    if (arg != 0 && pData->mUnkAD == 0) {
        return 0;
    }

    fn_80260A0C((f32*)&a, (u8*)pObj);
    fn_801BEC50(&b, (u8*)pObj + 0x25C, &a);

    c = b;

    fn_80254AD0(&d, pData);
    fn_801BF1CC(&e, &d, &c);

    if (PSVECMag(&e) < lbl_804BE17C) {
        if (pData->mUnkA9 == 0) {
            pData->mUnkA9 = 1;
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Tests the model direction against the collision limits
 */
extern "C" int fn_80262010(Unk80260314Obj* pObj) {
    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec e;
    Vec f;

    fn_80254AD0(&a, pData);
    fn_80253060(&b, pData);
    fn_80258978(&c, pObj);

    fn_801BF1CC(&d, &pObj->mUnkDC, &c);
    if (0.0f != d.x || 0.0f != d.y || 0.0f != d.z) {
        PSVECNormalize(&d, &d);
    }

    f32 s = lbl_804BE120;
    d.x *= s;
    d.y *= s;
    d.z *= s;

    fn_801BF308(&e, &c, &d);
    e.y += lbl_804BE124;

    fn_801BF1CC(&f, &a, &e);

    f32 magF = PSVECMag(&f);
    f32 magB = PSVECMag(&b);

    if (0.0f != b.x || 0.0f != b.y || 0.0f != b.z) {
        PSVECNormalize(&b, &b);
    }

    if (magF < lbl_804BE128 && b.y > lbl_804BE134 && b.y < lbl_804BE138 &&
        magB > lbl_804BE13C) {
        return 1;
    }

    return 0;
}

extern "C" int fn_80261DA0(Unk80260314Obj* pObj) {
    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    static RPUtlVec3 sVec738C(0.0f, 1.0f, 0.0f);

    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec e;
    Vec g;
    Vec i;
    Vec j;
    Vec k;
    Vec f;
    Vec h;

    fn_80254AD0(&a, pData);
    fn_80253060(&b, pData);
    fn_80258978(&c, pObj);

    fn_801BF1CC(&d, &pObj->mUnkDC, &c);
    if (0.0f != d.x || 0.0f != d.y || 0.0f != d.z) {
        PSVECNormalize(&d, &d);
    }

    f32 s = lbl_804BE140;
    d.x *= s;
    d.y *= s;
    d.z *= s;

    PSVECCrossProduct(sVec738C, &d, &e);
    if (0.0f != e.x || 0.0f != e.y || 0.0f != e.z) {
        PSVECNormalize(&e, &e);
    }

    f32 s2 = lbl_804BE144;
    e.x *= s2;
    e.y *= s2;
    e.z *= s2;

    fn_801BF308(&f, &c, &d);
    fn_801BF308(&g, &f, &e);
    g.y += lbl_804BE148;

    fn_801BF308(&h, &c, &d);
    fn_801BF1CC(&i, &h, &e);
    i.y += lbl_804BE148;

    fn_801BF1CC(&j, &a, &g);
    fn_801BF1CC(&k, &a, &i);

    f32 magJ = PSVECMag(&j);
    f32 magK = PSVECMag(&k);

    if (PSVECMag(&b) > lbl_804BE150) {
        if (magJ < lbl_804BE14C) {
            return 1;
        }
        if (magK < lbl_804BE14C) {
            return 2;
        }
    }

    return 0;
}

extern "C" void fn_80261CF0(Unk80260314Obj* pObj) {
    Vec a;
    Vec b;
    Vec c;
    Vec d;

    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    fn_80258978(&a, pObj);
    a.y = 0.0f;
    fn_80254AD0(&b, pData);
    b.y = 0.0f;
    fn_801BF1CC(&c, &b, &a);
    fn_801BF1CC(&d, &b, &pObj->mUnkDC);

    f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&c,
                                  (const nw4r::math::VEC3*)&d);

    if (dot > 0.0f) {
        pObj->mUnk3FD = 1;
    }
}

extern "C" void fn_80261AF4(Unk80260314Obj* pObj, f32 value) {
    Unk80260314Model* pModel = pObj->mpUnk54;

    if (pModel == NULL) {
        return;
    }
    if (pObj->mUnk409 != 0) {
        return;
    }

    Unk80260314ModelData* pData = pModel->mpUnk08;
    if (pData == NULL || fn_80254B08(pData, pObj->mUnk10C) == 0) {
        if (pObj->mUnk3E1 == 0) {
            return;
        }
    }

    Vec a;
    fn_80260A0C((f32*)&a, (u8*)pObj);

    Vec b;
    fn_801BEC50(&b, &pObj->mMtx25C, &a);

    Vec c = b;

    EGG::Matrix34f mtx = pData->mMtx;

    Vec g;
    g.x = mtx._03;
    g.y = mtx._13;
    g.z = mtx._23;

    Vec d;
    fn_801BF1CC(&d, &c, &g);

    Vec e;
    fn_801BF32C(&e, &d, value);

    Vec f;
    fn_801BF308(&f, &g, &e);

    mtx._03 = c.x;
    mtx._13 = c.y;
    mtx._23 = c.z;

    pData->mMtx = mtx;
    pObj->mUnk3E1 = 0;
}

/**
 * @brief Tests whether a scaled value exceeds a random threshold
 */
extern "C" int fn_80261A90(Unk80260314Obj* pObj, f32 value) {
    if (pObj->mpUnk54->mUnk0E != 0) {
        return 0;
    }

    f32 scaled = fn_802619E0(pObj) * value;
    f32 limit = fn_801BEB1C(1.0f);

    return limit < scaled;
}

/**
 * @brief Updates the model scale from the vector length and current ratio
 */
extern "C" f32 fn_802619E0(Unk80260314Obj* pObj) DECOMP_DONT_INLINE {
    Vec vec;

    fn_80253060(&vec, pObj->mpUnk54->mpUnk08);

    f32 value = PSVECMag(&vec) / lbl_804BE180;

    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    f32 ratio = pObj->mUnk3DC / pObj->mUnk3D8;

    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    return pObj->mpUnk50->VF_0x44(value, ratio);
}

extern "C" void fn_80261658(u8* pObj) {
    Vec a4;
    Vec b98;
    Vec c8c;
    Vec d80;
    Vec e74;
    Vec f68;
    Vec g5c;
    Vec h50;
    Vec i44;
    Vec j38;
    Vec k2c;
    Vec l20;
    Vec m14;
    Vec n08;

    fn_801BEC2C(&a4, pObj + 0x25C, lbl_804BE184);

    if (*(u8*)(pObj + 0xF5) != 0) {
        f32 s = -1.0f;
        a4.x *= s;
        a4.y *= s;
        a4.z *= s;
    }

    if (0.0f != a4.x || 0.0f != a4.y ||
        0.0f != a4.z) {
        PSVECNormalize(&a4, &a4);
    }

    fn_801BEC2C(&h50, pObj + 0x7C, 0);
    fn_801BEC2C(&i44, pObj + 0x7C, 1);
    fn_801BF308(&b98, &h50, &i44);
    b98.y = 0.0f;

    fn_80258978(&c8c, pObj);
    d80.x = *(f32*)(pObj + 0x268);
    d80.y = *(f32*)(pObj + 0x278);
    d80.z = *(f32*)(pObj + 0x288);
    fn_801BF1CC(&e74, &d80, &c8c);

    fn_801BF3E8(&j38, &e74, &b98);
    e74 = j38;
    if (0.0f != j38.x || 0.0f != j38.y ||
        0.0f != j38.z) {
        PSVECNormalize(&e74, &e74);
    }

    fn_801BF32C(&k2c, &e74, lbl_804BE188);

    a4.x += k2c.x;
    a4.y += k2c.y;
    a4.z += k2c.z;

    static RPUtlVec3 sVec73A4(0.0f, 0.5f, 0.0f);

    a4.x += sVec73A4.x;
    a4.y += sVec73A4.y;
    a4.z += sVec73A4.z;

    f32 len = a4.x * a4.x + a4.y * a4.y + a4.z * a4.z;
    bool flag = len <= 1.1920929e-07f;
    if (flag) {
        PSVECNormalize(&a4, &a4);
    } else {
        a4.x = 0.0f;
        a4.y = 1.0f;
        a4.z = 0.0f;
    }

    f32* pMtx = (f32*)(*(Unk80260314Model**)(pObj + 0x54))->mpUnk08;

    fn_80253060(&f68, pMtx);
    fn_801BF3E8(&l20, &f68, &a4);
    g5c = l20;
    fn_801BF32C(&m14, &g5c, 2.0f);

    f68.x -= m14.x;
    f68.y -= m14.y;
    f68.z -= m14.z;

    f32 len2 = f68.x * f68.x + f68.y * f68.y + f68.z * f68.z;
    bool flag2 = len2 <= 1.1920929e-07f;
    if (flag2) {
        PSVECNormalize(&f68, &f68);
        f32 s2 = lbl_804BE18C;
        f68.x *= s2;
        f68.y *= s2;
        f68.z *= s2;
    } else {
        fn_801BF32C(&n08, &a4, lbl_804BE18C);
        f68 = n08;
    }

    pMtx[27] = f68.x;
    pMtx[28] = f68.y;
    pMtx[29] = f68.z;
    fn_802548BC(pMtx, &a4);
}

/**
 * @brief Rebuilds the orientation matrix from the animation vectors
 */
extern "C" void fn_802613E0(Unk80260314Obj* pObj, f32 value) {
    Vec v38;
    Vec v2C;
    Vec v20;
    Vec v14;
    Vec v8;

    fn_801BEC2C(&v38, &pObj->mMtx7C, 2);
    fn_801BEC2C(&v2C, &pObj->mMtx7C, 1);

    fn_8025C0AC(&v14, &v38, &pObj->mUnk194, pObj->mUnk228 * value);
    v38 = v14;
    fn_8025C0AC(&v8, &v2C, &pObj->mUnk1A0, pObj->mUnk22C * value);
    v2C = v8;

    f32 len = v38.x * v38.x + v38.y * v38.y + v38.z * v38.z;
    bool flag = len <= 1.1920929e-07f;
    if (!flag) {
        PSVECNormalize(&v38, &v38);

        len = v2C.x * v2C.x + v2C.y * v2C.y + v2C.z * v2C.z;
        bool flag2 = len <= 1.1920929e-07f;
        if (!flag2) {
            PSVECNormalize(&v2C, &v2C);
        } else {
            v2C.x = 0.0f;
            v2C.y = 1.0f;
            v2C.z = 0.0f;
        }

        PSVECCrossProduct(&v2C, &v38, &v20);

        len = v20.x * v20.x + v20.y * v20.y + v20.z * v20.z;
        bool flag3 = len <= 1.1920929e-07f;
        if (!flag3) {
            PSVECNormalize(&v20, &v20);
        } else {
            v20.x = -1.0f;
            v20.y = 0.0f;
            v20.z = 1.0f;
            PSVECNormalize(&v20, &v20);
        }

        PSVECCrossProduct(&v20, &v2C, &v38);

        len = v38.x * v38.x + v38.y * v38.y + v38.z * v38.z;
        bool flag4 = len <= 1.1920929e-07f;
        if (!flag4) {
            PSVECNormalize(&v38, &v38);
        } else {
            v38.x = -1.0f;
            v38.y = 0.0f;
            v38.z = -1.0f;
            PSVECNormalize(&v38, &v38);
        }

        pObj->mMtx7C._00 = v20.x;
        pObj->mMtx7C._10 = v20.y;
        pObj->mMtx7C._20 = v20.z;
        pObj->mMtx7C._01 = v2C.x;
        pObj->mMtx7C._11 = v2C.y;
        pObj->mMtx7C._21 = v2C.z;
        pObj->mMtx7C._02 = v38.x;
        pObj->mMtx7C._12 = v38.y;
        pObj->mMtx7C._22 = v38.z;
    }
}

/**
 * @brief Picks the target the aim effect follows from the current state
 */
extern "C" void fn_802610CC(Unk80260314Obj* pObj) {
    Vec v38;
    Vec vB0;
    Vec vA4;
    Vec v98b;
    Vec v8C;
    Vec v98;
    Vec v74;
    Vec v68;
    Vec v5C;
    Vec v50;
    Vec v44;
    Vec v38b;
    Vec v2C;
    Vec v20;
    Vec v14;
    Vec tail;

    v38.x = 0.0f;
    v38.y = 0.0f;
    v38.z = 0.0f;

    fn_80258978(&vB0, pObj);
    fn_801BF1CC(&vA4, &pObj->mUnkDC, &vB0);

    vA4.y = 0.0f;
    if (0.0f != vA4.x || vA4.y != vA4.y || 0.0f != vA4.z) {
        PSVECNormalize(&vA4, &vA4);
    }

    f32 f31 = lbl_804BE194;

    switch (pObj->mUnk3F0) {
    case 0: {
        Unk80260314Model* pModel = pObj->mpUnk54;
        if (pModel != NULL) {
            Unk80260314ModelData* pData = pModel->mpUnk08;
            if (pModel->mUnk0D == 0) {
                break;
            }
            fn_80254AD0(&v98, pData);
            v38.x = v98.x;
            v38.y = v98.y;
            v38.z = v98.z;
        }
        break;
    }
    case 10:
        v38.x = pObj->mUnkE8.x;
        v38.y = pObj->mUnkE8.y;
        v38.z = pObj->mUnkE8.z;
        f31 = lbl_804BE15C;
        break;
    case 20:
        v38.x = pObj->mUnkE8.x;
        v38.y = pObj->mUnkE8.y;
        v38.z = pObj->mUnkE8.z;
        f31 = lbl_804BE160;
        break;
    case 30:
        pObj->mUnk3F0 = pObj->mUnk3F0 + 1;
        pObj->mUnk3F8 = 0.0f;
        // fall through
    case 31: {
        fn_801BF32C(&v74, &vA4, 20.0f);
        fn_801BF308(&v68, &vB0, &v74);
        v38.x = v68.x;
        v38.z = v68.z;
        v38.y = lbl_804BE16C;
        f31 = lbl_804BE164;
        f32 cur = pObj->mUnk3F8 + 1.0f;
        pObj->mUnk3F8 = cur;
        if (cur > lbl_804BE170) {
            fn_8025882C(pObj);
            pObj->mUnk3F0 = pObj->mUnk3F0 + 1;
            pObj->mUnk3F8 = 0.0f;
        }
        break;
    }
    case 32: {
        fn_801BF32C(&v5C, &vA4, 20.0f);
        fn_801BF308(&v50, &vB0, &v5C);
        v98b.x = v50.x;
        v98b.y = lbl_804BE16C;
        v98b.z = v50.z;
        fn_801BF308(&v44, &vA4, &lbl_804A71F4);
        fn_801BF32C(&v38b, &v44, 20.0f);
        fn_801BF308(&v2C, &vB0, &v38b);
        v8C.x = v2C.x;
        v8C.y = v2C.y;
        v8C.z = v2C.z;
        fn_8025C0AC(&v20, &v98b, &v8C, pObj->mUnk3F8 / lbl_804BE174);
        v38.x = v20.x;
        v38.y = v20.y;
        v38.z = v20.z;
        f32 cur = pObj->mUnk3F8 + 1.0f;
        pObj->mUnk3F8 = cur;
        if (cur > lbl_804BE174) {
            pObj->mUnk3F8 = lbl_804BE174;
        }
        f31 = 1.0f;
        break;
    }
    case 40:
        fn_802602F8(&v14, pObj, 1);
        v38.x = v14.x;
        v38.y = v14.y;
        v38.z = v14.z;
        f31 = lbl_804BE168;
        break;
    default:
        break;
    }

    fn_8025C0AC(&tail, (Vec*)&pObj->mUnk148, &v38, f31);
    v38.x = tail.x;
    v38.y = tail.y;
    v38.z = tail.z;
    pObj->mUnk148 = tail.x;
    pObj->mUnk14C = tail.y;
    pObj->mUnk150 = tail.z;
}

/**
 * @brief Resets the swing matrices from the base pose and refreshes the frame
 */
extern "C" void fn_80260ED8(Unk80260314Obj* pObj, const void* pArg, int arg,
                           f32 value) {
    pObj->mUnk3E0 = 0;

    for (s8 i = 0; i < 3; i++) {
        pObj->mMtx294[i] = pObj->mMtx324[i];
    }
    pObj->mUnk3E4 = 0.0f;

    if (pObj->mUnk114 == 2 && arg != 0) {
        pObj->mUnk3B4 = lbl_804A714C.x;
        pObj->mUnk3B8 = lbl_804A714C.y;
        pObj->mUnk3BC = lbl_804A714C.z;
    } else {
        pObj->mUnk3B4 = lbl_804A7134.x;
        pObj->mUnk3B8 = lbl_804A7134.y;
        pObj->mUnk3BC = lbl_804A7134.z;
    }

    fn_801BEB18(pObj->mMtx324[0].a);
    fn_802607C4(pObj, (const Vec*)pArg, pObj->mMtx324[1].a);
    fn_801BEB18(pObj->mMtx324[2].a);

    pObj->mUnk3DC = value;
}

extern "C" void fn_80260CD4(Unk80260314Obj* pObj, f32* pOut) {
    nw4r::math::MTX34 mtx;
    Vec t;
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    Vec v4;

    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BE158, &mtx);

    fn_801BEC2C(&t, &mtx, 3);

    pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BF7C8, &mtx);

    fn_801BEC2C(&v0, &mtx, 0);
    fn_801BEC2C(&v1, &mtx, 1);
    fn_801BEC2C(&v2, &mtx, 2);

    PSVECNormalize(&v0, &v0);
    PSVECNormalize(&v1, &v1);
    PSVECNormalize(&v2, &v2);

    pOut[0] = v0.x;
    pOut[4] = v0.y;
    pOut[8] = v0.z;
    pOut[1] = v1.x;
    pOut[5] = v1.y;
    pOut[9] = v1.z;
    pOut[2] = v2.x;
    pOut[6] = v2.y;
    pOut[10] = v2.z;

    f32 sx = pObj->mUnk3B4;
    v0.x *= sx;
    v0.y *= sx;
    v0.z *= sx;
    f32 sy = pObj->mUnk3B8;
    v1.x *= sy;
    v1.y *= sy;
    v1.z *= sy;
    f32 sz = pObj->mUnk3BC;
    v2.x *= sz;
    v2.y *= sz;
    v2.z *= sz;

    fn_801BF308(&v3, &v0, &v1);
    fn_801BF308(&v4, &v3, &v2);

    t.x += v4.x;
    t.y += v4.y;
    t.z += v4.z;

    pOut[3] = t.x;
    pOut[7] = t.y;
    pOut[11] = t.z;
}

/**
 * @brief Advances the swing and rebuilds the three matrices that hang off it
 */
extern "C" void fn_80260A48(Unk80260314Obj* pObj, f32 value) {
    EGG::Matrix34f a;
    EGG::Matrix34f b;
    EGG::Matrix34f c;
    EGG::Matrix34f d;
    EGG::Matrix34f e;
    EGG::Matrix34f f;
    EGG::Matrix34f g;
    EGG::Matrix34f h;
    Vec v;
    Vec offset;

    pObj->mUnk3E4 += lbl_804BE198 * value;
    if (pObj->mUnk3E4 > 1.0f) {
        pObj->mUnk3E4 = 1.0f;
    }

    fn_80260CD4(pObj, a.a);

    fn_801BEFC4(&f, &pObj->mMtx294[0], &pObj->mMtx324[0], pObj->mUnk3E4);
    c = f;
    PSMTXConcat(a.mtx, c.mtx, b.mtx);

    if (pObj->mUnk3E0 != 0) {
        Unk80260314Model* pModel = pObj->mpUnk54;
        if (pModel != NULL && pModel->mUnk0D != 0) {
            v.x = pObj->mMtx324[1]._03;
            v.y = pObj->mMtx324[1]._13;
            v.z = pObj->mMtx324[1]._23;
            fn_80260604(pObj, &b, &v);
        }
    }

    fn_801BEFC4(&g, &pObj->mMtx294[1], &pObj->mMtx324[1], pObj->mUnk3E4);
    d = g;
    PSMTXConcat(b.mtx, d.mtx, b.mtx);

    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.x = pObj->mUnk3DC;
    pObj->mMtx324[2]._03 = offset.x;
    pObj->mMtx324[2]._13 = offset.y;
    pObj->mMtx324[2]._23 = offset.z;

    fn_801BEFC4(&h, &pObj->mMtx294[2], &pObj->mMtx324[2], pObj->mUnk3E4);
    e = h;
    PSMTXConcat(b.mtx, e.mtx, pObj->mMtx25C.mtx);

    fn_802588A0(pObj, &pObj->mMtx25C, 2);

    pObj->mMtx25C._03 += pObj->mUnk3C0;
    pObj->mMtx25C._13 += pObj->mUnk3C4;
    pObj->mMtx25C._23 += pObj->mUnk3C8;
}

extern "C" void fn_80260A0C(f32* pDst, u8* pSrc) DECOMP_DONT_INLINE {
    *(Vec*)pDst = *(Vec*)&lbl_804A717C;

    if (pSrc[0xF5] != 0) {
        pDst[2] *= -1.0f;
    }
}

/**
 * @brief Builds an orientation frame from a direction vector
 */
// TODO(fork): 94.5% scheduling: t's constant loads and denominator are scheduled after the pOut stores
extern "C" void fn_802607C4(void* pObj, const Vec* pVec, f32* pOut) {
    (void)pObj;
    Vec v;
    Vec w;
    Vec x;
    Vec y;
    Vec tmp;
    Vec z;

    v.x = pVec->x;
    v.y = pVec->y;
    v.z = pVec->z;

    bool isZero = v.x * v.x + v.y * v.y + v.z * v.z <= 0.00000011920929f;
    if (!isZero) {
        PSVECNormalize(&v, &v);
    } else {
        v.x = 1.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    }

    w.x = v.x;
    w.y = v.y;
    w.z = 0.0f;

    f32 mag = PSVECMag(&w);
    f32 t;
    f32 vz = v.z;
    if (mag < lbl_804BE19C && vz > 0.0f) {
        PSVECNormalize(&w, &w);
        fn_801BF32C(&z, &w, lbl_804BE19C);
        v = z;

        t = 1.0f - lbl_804BE19C * lbl_804BE19C;
        f32 s = nw4r::math::FSqrt(t);
        f32 sign = (vz > 0.0f) ? 1.0f : -1.0f;
        v.z = sign * s;
    }

    x.x = 0.0f;
    x.y = 0.0f;
    x.z = 1.0f;
    PSVECCrossProduct(&x, &v, &y);
    PSVECCrossProduct(&v, &y, &x);

    pOut[0] = v.x;
    pOut[4] = v.y;
    pOut[8] = v.z;
    pOut[1] = y.x;
    pOut[5] = y.y;
    pOut[9] = y.z;
    pOut[2] = x.x;
    pOut[6] = x.y;
    pOut[10] = x.z;

    t = (v.z - lbl_804BE1A0) / (lbl_804BE1A4 - lbl_804BE1A0);
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }

    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = t * (lbl_804BE1AC - lbl_804BE1A8) + lbl_804BE1A8;
    pOut[3] = tmp.x;
    pOut[7] = tmp.y;
    pOut[11] = tmp.z;
}

/**
 * @brief Updates the aim vector and its distance from the bat matrix
 */
extern "C" void fn_80260604(Unk80260314Obj* pObj, const nw4r::math::MTX34* pMtx,
                            const Vec* pPos) {
    nw4r::math::MTX34 mtx;
    Vec v20;
    Vec v14;
    Vec v8;
    f32 mag;
    f32 scale;
    f32 value;

    fn_80254AD0(&v20, pObj->mpUnk54->mpUnk08);
    fn_801BEABC(&mtx, pMtx);
    fn_801BEC50(&v8, &mtx, &v20);

    v14 = v8;
    v14.x -= pPos->x;
    v14.y -= pPos->y;
    v14.z -= pPos->z;

    f32 f31 = 0.0f;
    f32 f30 = 1.0f;

    fn_802607C4(pObj, &v14, pObj->mMtx324[1].a);

    bool isZero = v14.x * v14.x + v14.y * v14.y + v14.z * v14.z <= 0.00000011920929f;
    if (!isZero) {
        mag = PSVECMag(&v14);
        f31 = mag - lbl_804BE1B0;
        if (f31 < 0.0f) {
            f30 = -1.0f;
        }
        scale = f31 / mag;
        v14.x *= scale;
        v14.y *= scale;
        v14.z *= scale;
    }

    if (v14.z > lbl_804BE1B4) {
        scale = lbl_804BE1B4 / v14.z;
        v14.x *= scale;
        v14.y *= scale;
        v14.z *= scale;
    }

    mag = PSVECMag(&v14);
    value = f30 * mag;
    pObj->mUnk3DC = value;
    if (pObj->mUnk3E8 > 0.0f) {
        pObj->mUnk3DC = pObj->mUnk3E8 * (f31 - value) + value;
    } else if (value > pObj->mUnk3D8) {
        pObj->mUnk3DC = pObj->mUnk3D8;
    }
}

extern "C" void fn_8026044C(Unk80260314Obj* pObj) {
    nw4r::math::MTX34 mtx;
    Vec t;
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    Vec v4;

    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BE158, &mtx);

    fn_801BEC2C(&t, &mtx, 3);

    pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BF7C8, &mtx);

    fn_801BEC2C(&v0, &mtx, 0);
    fn_801BEC2C(&v1, &mtx, 1);
    fn_801BEC2C(&v2, &mtx, 2);

    PSVECNormalize(&v0, &v0);
    PSVECNormalize(&v1, &v1);
    PSVECNormalize(&v2, &v2);

    f32 sx = lbl_804A711C.x;
    f32 sy = lbl_804A711C.y;
    f32 sz = lbl_804A711C.z;

    v0.x *= sx;
    v0.y *= sx;
    v0.z *= sx;
    v1.x *= sy;
    v1.y *= sy;
    v1.z *= sy;
    v2.x *= sz;
    v2.y *= sz;
    v2.z *= sz;

    fn_801BF308(&v3, &v0, &v1);
    fn_801BF308(&v4, &v3, &v2);

    t.x += v4.x;
    t.y += v4.y;
    t.z += v4.z;

    pObj->mUnk20C.x = t.x;
    pObj->mUnk20C.y = t.y;
    pObj->mUnk20C.z = t.z;
}

/**
 * @brief Creates the effect for the current state while the owner is active
 */
extern "C" void fn_8026038C(Unk80260314Obj* pObj, int arg) {
    if (pObj->mUnkF4 == 0) {
        return;
    }

    pObj->mUnk248 = 1;

    if (arg != 0) {
        pObj->mpUnk238->create();
    } else {
        u32 state = pObj->mpUnk64->mUnk0C;

        switch (state) {
        case 1:
        case 2:
        case 3:
        case 4:
            pObj->mpUnk238->create();
            break;
        case 6:
        case 7:
            pObj->mpUnk23C->create();
            break;
        }
    }

    pObj->mUnk24C = pObj->mpUnk64->mUnk0C;
}

/**
 * @brief Fades the two effects at 0x238, 0x23C out and clears the started flag
 */
extern "C" void fn_80260334(Unk80260314Obj* pObj) {
    pObj->mpUnk238->fade();
    pObj->mpUnk23C->fade();
    pObj->mUnk248 = 0;
}

/**
 * @brief Sets a scale on the object at 0x250 and resets its state
 */
extern "C" void fn_80260314(Unk80260314Obj* pObj) {
    Unk80260314UtlObj* pUtl = pObj->mpUnk250;

    pUtl->mUnk18 = lbl_804BE154;
    pUtl->mUnk14 = 0;
    fn_801BFD48(pUtl, 0x4000, 0);
}
