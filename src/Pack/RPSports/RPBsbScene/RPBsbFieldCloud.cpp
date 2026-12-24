#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPGraphics/RPGrpTexture.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPSports/RPBsbScene/RPBsbFieldCloud.h>
#include <Pack/RPUtility/RPUtlModelDebugObj.h>
#include <egg/gfxe.h>
#include <nw4r/math.h>
#include <types.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026E8D4.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <revolution/MTX/vec.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundObj.h>

// Extern Functions
extern "C" void fn_8026E8BC(void* pObj);

extern "C" void fn_8026E87C(void* pObj, int arg);
extern "C" void fn_8026E7F8(void* pObj, void* pArg);
extern "C" void fn_8026E838(void* pObj);
extern "C" void fn_801C1908(void* pObj);
extern "C" void fn_801C18B0(void* pObj, int arg);
extern "C" void fn_801C15E8(void* pObj, const char* pName);

extern "C" void* fn_801C1838(void* pObj, void* pArg1, void* pArg2, int arg3,
                            int arg4, int arg5);

extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi* pKokeshi);
extern "C" RPGrpModel* fn_801C1444(RPSysKokeshi* pKokeshi);
extern "C" void fn_801B28C8(void* pObj, void* pArg);
extern "C" void fn_801B2CF0(void* pObj, void* pArg);
extern "C" void fn_801BEB18(nw4r::math::MTX34* pMtx);
extern "C" f32 fn_801BEB1C(f32 value);
extern "C" void fn_801FFE88(Unk801FE230Expression* pExpression, int arg);

extern "C" void fn_801FFE90(Unk801FE230Expression* pExpression,
                           RPGrpModel* pModel);

extern "C" Unk801FE230Expression* fn_801FFE98(
    Unk801FE230Expression* pExpression);

extern "C" void fn_801FFCF8(Unk801FE230Expression* pExpression, f32 value);
extern "C" void fn_801FFD00(Unk801FE230Expression* pExpression);

extern "C" void Replace__18RPGrpShadowTextureFP10RPGrpModelPCce(
    void* pTexture, void* pModel, const char* pName, char flag);

extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, int arg1, u16 arg2);

extern "C" void fn_801BF2E0(void* pDst, void* pParent,
                           const nw4r::math::VEC3* pVec);

extern "C" void* GetResTIMG__16RPSysKokeshiIconFv(void* pIcon);

// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__12RPGrpTextureFPCQ23EGG7ResTIMG(void* pTex,
                                                     const void* pTIMG);

extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pMgr,
                                                             u8 index);

extern "C" void SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(
    void* pDrawPath, void* pTexture);

//! Sums two vectors into a new one, RPUtlMath.cpp
extern "C" RPUtlVec3 fn_801BF308(const RPUtlVec3& rA, const RPUtlVec3& rB);

// Static vectors of the unit
static RPUtlVec3 sVec6644(0.0f, 0.0f, 0.0f);

static RPUtlVec3 sVec665C = fn_801BF308(sVec6644, RPUtlVec3(-50.0f, 0.0f, -50.0f));
static RPUtlVec3 sVec6674 = fn_801BF308(sVec6644, RPUtlVec3(-15.0f, 0.0f, -15.0f));
static RPUtlVec3 sVec668C = fn_801BF308(sVec6644, RPUtlVec3(-50.0f, 0.0f, -50.0f));
static RPUtlVec3 sVec66A4(0.0f, 80.0f, 0.0f);
static RPUtlVec3 sVec66BC(0.0f, 2000.0f, 0.0f);

static RPUtlVec3 sVec66E0[2] = {
    RPUtlVec3(7.6000004f, 0.0f, -6.0f),
    RPUtlVec3(-6.0f, 0.0f, 7.6000004f),
};

static RPUtlVec3 sVec6734[5] = {
    sVec6644,
    RPUtlVec3(5.0f, 0.0f, 213.0f),
    RPUtlVec3(217.0f, 0.0f, 217.0f),
    RPUtlVec3(213.0f, 0.0f, 5.0f),
    RPUtlVec3(-50.0f, 0.0f, 0.0f),
};

static RPUtlVec3 sVec67E8[10] = {
    RPUtlVec3(0.0f, 0.0f, 0.0f), RPUtlVec3(108.8f, 3.6f, 108.8f),
    RPUtlVec3(-32.0f, 0.0f, -32.0f),     RPUtlVec3(27.0f, 0.0f, 227.0f),
    RPUtlVec3(150.0f, 0.0f, 230.0f),     RPUtlVec3(230.0f, 0.0f, 30.0f),
    RPUtlVec3(240.0f, 0.0f, 150.0f),     RPUtlVec3(580.0f, 0.0f, 180.0f),
    RPUtlVec3(512.0f, 0.0f, 512.0f),     RPUtlVec3(180.0f, 0.0f, 580.0f),
};

static RPUtlVec3 sVec6878[2] = {
    RPUtlVec3(120.0f, 0.0f, -145.0f),
    RPUtlVec3(-145.0f, 0.0f, 120.0f),
};

static RPUtlVec3 sVec689C(-150.0f, -1.5f, -150.0f);
static RPUtlVec3 sVec68B4 = fn_801BF308(sVec689C, sVec6644);
static RPUtlVec3 sVec68CC(-330.0f, 0.0f, -330.0f);
static RPUtlVec3 sVec68E4 = fn_801BF308(sVec68CC, sVec6644);

// Nothing in the unit reaches these 0x30 bytes
Vec lbl_804A68F0[4];

// Extern Data
extern "C" void* lbl_804BF698;

extern "C" void* lbl_804BDEA8;
extern "C" void* lbl_804BDEAC;
extern "C" void* lbl_804BDEB0;
extern "C" void* lbl_804BDEB4;
extern "C" void* lbl_804BDEB8;
extern "C" void* lbl_804BDEBC;
extern "C" void* lbl_804BDEC0;
extern "C" void* lbl_804BDEC4;
extern "C" void* lbl_804BDEC8;
extern "C" void* lbl_804BDECC;
extern "C" void* lbl_804BDED0;
GXColor lbl_804BDED4 = {45, 30, 0, 255};
extern "C" void* spCurrent__13RPGrpRenderer;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" u8 lbl_8038C980[];

const char* lbl_803C5460[8] = {
    "numA1",
    "numA2",
    "numA3",
    "numA4",
    "numB1",
    "numB2",
    "numB3",
    "numB4",
};

f32 lbl_804BDEE4 = 300.0f;
extern "C" u8 lbl_803C54B8[];
extern "C" const f32 lbl_804BDF08;

// Data (defined in this unit)
extern "C" u8 lbl_803C5480[];

/**
 * @brief Destructor
 */
extern "C" void* fn_802580CC(void* pObj, int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Constructor
 */
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);

// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__17RPSndMoveValueF32Fv(void* pObj);

// TODO(fork): mangled ctor/dtor kept as a function pointer: __construct_array is what MWCC
// emits for an array member of a class, not for a hand-written call.
extern "C" void __ct__Q34nw4r3snd11SoundHandleFv(void* pObj);

// TODO(fork): mangled ctor/dtor kept as a function pointer: __construct_array is what MWCC
// emits for an array member of a class, not for a hand-written call.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pObj);

extern "C" void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList, void* pObj);
extern "C" void* __construct_array(void* pArray, void* pCtor, void* pDtor, u32 elemSize, u32 count);

// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern "C" u8 __vt__19RPSndAudioActorBase[];

extern "C" u8 sActorList__19RPSndAudioActorBase[];
extern "C" u8 lbl_803C3FF8[];
extern "C" u8 lbl_803C52B0[];
extern "C" void fn_80253060(Vec* pOut, void* pArg);
extern "C" f64 acos(f64 x);

/**
 * @brief Second object handled by this unit
 *
 * TODO(fork): placeholder name; only the members this unit reaches are
 * declared.
 */
struct UnkOther {
    u8 pad_00[0x40];           // at 0x0
    RPSysKokeshi* mpKokeshi;   // at 0x40
    u8 pad_44[0x214];          // at 0x44
    void* mp258;               // at 0x258
    u8 pad_25C[0x4C];          // at 0x25C
    void* mp2A8;               // at 0x2A8
};

/**
 * @brief Object handled by this unit
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
struct Unk80256EDC {
    u8 pad_00[0x50];                        // at 0x0
    RPGrpShadowTexture* mpShadows[2];       // at 0x50
    u8 pad_58[0x8];                         // at 0x58
    RPUtlModelDebugObj* mpModels[2];        // at 0x60
    RPGrpCaptureTexture* mpCaptureTexture;  // at 0x68
    u32 m6C[2];                             // at 0x6C
    u32 m74[2];                             // at 0x74
};

//! Tests whether a point is below a limit on either ground axis // fabricated
static inline bool IsBelow(const Vec* pVec, const RPUtlVec3& rLimit) {
    if (pVec->x < rLimit.x || pVec->z < rLimit.z) {
        return true;
    }
    return false;
}

//! Tests whether a point is outside the region behind the origin // fabricated
static inline bool IsOutside(const Vec* pVec) {
    static RPUtlVec3 sOffset(-0.5f, 0.0f, -0.5f);

    RPUtlVec3 out = fn_801BF308(sVec6644, sOffset);
    return IsBelow(pVec, out);
}

// Extern Data
extern f32 lbl_804BDEF4;

extern f32 lbl_804BDF04;
extern f32 lbl_804BDEF8;
extern f32 lbl_804BDEFC;
extern f32 lbl_804BDF00;

// Extern Functions
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx);

extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut, const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 t);

extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);

extern "C" f32 fn_801BF354(const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB,
                           nw4r::math::VEC3* pOut);

extern "C" void fn_801BEC50(nw4r::math::VEC3* pOut, const Mtx pMtx,
                           const nw4r::math::VEC3* pVec);

extern "C" void fn_80258D64(Unk80260314Obj* pObj, const nw4r::math::MTX34* pA,
                           nw4r::math::MTX34* pB);

// Declarations of functions defined in other units
extern "C" void fn_8026EB8C(Unk8026E8ECObj* pObj, f32 value);

extern "C" void* fn_801F8E7C(Unk804BF730DB* pDB, s32 value);
extern "C" u32 fn_801F8DC4(void* pEntry);
extern "C" u32 fn_801F8DD4(void* pEntry);
extern "C" void* fn_801C15D4(void* pArg0, void* pArg1, u32 arg2);
extern "C" u8* fn_801C141C(RPSysKokeshi* pObj, u8 arg);
extern "C" void* fn_801F8D70(void* pEntry);
extern "C" u32 fn_801F8DEC(void* pEntry);

// Declarations of data defined in other units
extern u8* lbl_804BDEF0;

/**
 * @brief Data copied to the object at offset 0x64
 */
struct Unk80259124 {
    f32 field_0x00; // at 0x0
    f32 field_0x04; // at 0x4
    f32 field_0x08; // at 0x8
    u32 field_0x0C; // at 0xC
    u32 field_0x10; // at 0x10
    u8 field_0x14;  // at 0x14
    u8 field_0x15;  // at 0x15
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802597F4 {
    u8 unk00[0x3C - 0x0]; // at 0x0
    f32 mUnk3C;           // at 0x3C
    f32 mUnk40;           // at 0x40
    u8 unk44[0x48 - 0x44]; // at 0x44
    void* mpUnk48;        // at 0x48
    u8 unk4C[0x5C - 0x4C]; // at 0x4C
    RPBsbSoundObject* mpSound5C; // at 0x5C
    void* mpSound60;      // at 0x60
    RPBsbFieldData2* mpData2; // at 0x64
};

/**
 * @brief Value compared against the threshold above
 */
struct Unk80259BFC {
    u8 unk00[0x8 - 0x0]; // at 0x0
    f32 mUnk08;     // at 0x8
};

// Extern Functions
// TODO(fork): R13 kept, and R4 in the two functions below: lbl_803C54D8 is one
// 0x48-byte table. Its first six words are the object's own group (the
// destructor at 0x8, then fn_801C492C, fn_801C4B74 and fn_801C4B78) and are
// stored at 0x28; its last twelve are the debug stub section's group, stored at
// 0x2C (the adjustor thunk fn_80259BB4 at 0x8, then fn_802597F4, fn_802597F0,
// fn_80259688, fn_8025967C, fn_80258A74, fn_802589C8, fn_802587F8 and
// fn_802587F4). Declaring the object as a class re-emits the table from this
// unit and those eleven slots are functions of other units, defined under their
// fn_ names, so neither the class body nor a typed member can carry the two
// vtable pointers without changing retail's table; the 0x28 bytes of the base
// at 0x0 (constructor fn_801C4994) are unknown as well.
extern "C" {
void __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);
}

extern "C" void fn_801C4994(void* pObj);

// TODO(fork): R13 kept; see above.
extern "C" {
void __ct__15RP_DEBUG_STUB_1Fv(void* pStub);
}

// Extern Data
extern "C" u8 lbl_803C54D8[];

extern "C" void* fn_80259A50(void* pObj, int freeFlag);

/**
 * @brief Checks the value of the specified object against the threshold of
 *        this object
 *
 * @param pObj Object holding the threshold
 * @param pValue Object holding the value
 * @return Whether the value is below the threshold
 */
extern "C" BOOL fn_80259BFC(Unk802597F4* pObj, Unk80259BFC* pValue) {
    return pValue->mUnk08 < pObj->mUnk3C;
}

extern "C" BOOL fn_80259BBC(Unk802597F4* pObj, Vec* pVec) {
    return PSVECMag(pVec) < pObj->mUnk40;
}

/**
 * @brief Checks the magnitude of the specified vector against the threshold
 *        of this object
 *
 * @param pObj Object holding the threshold
 * @param pVec Vector to measure
 * @return Whether the magnitude is below the threshold
 */
extern "C" void* fn_80259BB4(void* pObj, int freeFlag) {
    void* (*fn)(void*, int) = fn_80259A50;
    return fn((u8*)pObj - 0x2C, freeFlag);
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" u8* fn_80259AAC(u8* pObj) {
    // RULE-EXCEPTION: R13, retail's body is the compiler-emitted constructor of
    // a class retail leaves unnamed (bases RPUtlBaseSequence + RP_DEBUG_STUB_1,
    // vtable lbl_803C54D8; instruction-for-instruction evidence in
    // wiisports-split-169.md). objdiff pairs by name, so the body must keep the
    // extern "C" fn_80259AAC name, and a base constructor has no C++ spelling
    // outside its class's own body: placement new adds a null check retail does
    // not have (97.5758% measured, wiisports-split-170.md).
    // RULE-EXCEPTION: R4, the stores initialise that unnamed class's members and
    // its two implicit vptrs; the vptrs have no C++ spelling outside a member
    // body, and declaring the class here re-emits lbl_803C54D8, whose slots are
    // other units' fn_ functions (see the TODO above), so the offsets stay raw.
    fn_801C4994(pObj);
    __ct__15RP_DEBUG_STUB_1Fv(pObj + 0x2C);

    u32 vt = (u32)lbl_803C54D8;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    *(u32*)(pObj + 0x28) = vt;
    *(u32*)(pObj + 0x2C) = vt + 0x18;
    *(u32*)(pObj + 0x30) = 0;
    *(u32*)(pObj + 0x34) = 1;
    *(u32*)(pObj + 0x38) = 0;
    *(u32*)(pObj + 0x3C) = 0;
    *(u32*)(pObj + 0x40) = 0;
    *(u32*)(pObj + 0x44) = 0;
    *(u32*)(pObj + 0x48) = 0;
    *(u32*)(pObj + 0x4C) = 0;
    *(u32*)(pObj + 0x50) = 0;
    *(u32*)(pObj + 0x54) = 0;
    *(u32*)(pObj + 0x58) = 0;
    *(u32*)(pObj + 0x5C) = 0;
    *(u32*)(pObj + 0x60) = 0;
    *(u32*)(pObj + 0x64) = 0;
    *(u32*)(pObj + 0x68) = 0;
    *(u32*)(pObj + 0x6C) = -1;
    *(u8*)(pObj + 0xF4) = 1;
    *(u8*)(pObj + 0xF5) = 0;
    *(u8*)(pObj + 0xF6) = 0;
    *(u8*)(pObj + 0xF7) = 2;
    *(u32*)(pObj + 0xF8) = 0;
    *(u32*)(pObj + 0xFC) = 0;
    *(u32*)(pObj + 0x100) = 0;
    *(u32*)(pObj + 0x104) = 0;
    *(u32*)(pObj + 0x108) = 0;
    *(u32*)(pObj + 0x10C) = 0;
    *(u32*)(pObj + 0x110) = 0;
    *(u32*)(pObj + 0x114) = 0;
    *(f32*)(pObj + 0x118) = one;
    *(u32*)(pObj + 0x11C) = 0;
    *(f32*)(pObj + 0x120) = zero;
    *(u8*)(pObj + 0x124) = 0;
    *(f32*)(pObj + 0x128) = zero;
    *(f32*)(pObj + 0x12C) = zero;
    *(f32*)(pObj + 0x130) = zero;
    *(f32*)(pObj + 0x134) = zero;
    *(f32*)(pObj + 0x138) = zero;
    *(f32*)(pObj + 0x13C) = zero;
    *(f32*)(pObj + 0x140) = zero;
    *(f32*)(pObj + 0x144) = one;
    *(u8*)(pObj + 0x154) = 0;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80259A50(void* pObj, int freeFlag) {
    // RULE-EXCEPTION: R13, retail's body is the compiler-emitted deleting
    // destructor of the same unnamed class (see fn_80259AAC and
    // wiisports-split-169.md): the body must keep the extern "C" fn_80259A50
    // name for objdiff pairing, and no rule-clean call form keeps retail's
    // direct base-destructor call with freeFlag 0 - a qualified call through
    // the real RP_DEBUG_STUB_1 passes -1 (99.9565% measured,
    // wiisports-split-170.md), virtual dispatch differs too.
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x2C, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Initializes the object's sound and animation objects
 *
 * @param pObj Object
 */
extern "C" void fn_802597F4(Unk802597F4* pObj) {
    pObj->mpUnk48 = new Unk8026EC9C();

    pObj->mpSound5C = (RPBsbSoundObject*)new RPBsbSoundObj4();
    pObj->mpSound60 = new RPBsbFieldSoundActorObj();
    pObj->mpData2 = new RPBsbFieldData2();
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802597F0() {}

/**
 * @brief Creates the model data of the object
 */
extern "C" void fn_802597B0() {
    void* pData = fn_801C15D4(lbl_804BF698, lbl_804BDEF0, 0);

    RPGrpModelResManager::GetCurrent()->CreateData(
        (RPGrpModelResManager::Type)0xC, pData, 0);
}

/**
 * @brief Forwards the call to the model
 *
 * @param pObj Object
 * @param arg0 First argument
 * @param arg1 Second argument
 * @param arg2 Third argument
 */
extern "C" void fn_80259784(Unk80260314Obj* pObj, u32 arg0, u32 arg1, u16 arg2) {
    RPGrpModelAnm* pAnm = pObj->mpKokeshi->GetBodyModel()->GetModelAnm();

    pAnm->RegistFromResFile(
        RPGrpModelAnm::Anm_Chr, (u16)arg0, arg2, (const char*)arg1, 0);
}

// TODO(fork): 90.38% scheduling: instruction set and size match retail (63 instructions, 0xFC bytes); only
// the position of the two argument loads for fn_801C141C and of the 0x11C store differ.
/**
 * @brief Resets the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_80259688(Unk80260314Obj* pObj) {
    {
        f32 zero = 0.0f;
        pObj->mUnk70.z = zero;
        pObj->mUnk70.y = zero;
        pObj->mUnk70.x = zero;
        pObj->mUnkE8.z = zero;
        pObj->mUnkE8.y = zero;
        pObj->mUnkE8.x = zero;
    }

    fn_801BEB18(&pObj->mMtx7C);
    fn_801BEB18(&pObj->mMtxAC);

    {
        f32 zero = 0.0f;
        f32 one = 1.0f;
        pObj->mUnk11C = 0;
        pObj->mUnk118 = one;
        pObj->mUnk120 = zero;
        pObj->mUnk124 = 0;
        pObj->mUnk128 = zero;
        pObj->mUnk144 = one;
        pObj->mUnk150 = zero;
        pObj->mUnk14C = zero;
        pObj->mUnk148 = zero;
    }

    fn_801C141C(pObj->mpKokeshi, pObj->mUnkF5);
    pObj->mpKokeshi->GetBodyModel()->unk3 = 0xC;
    pObj->mpKokeshi->GetBodyModel()->unk4 = 0xC;
    pObj->mpKokeshi->GetNigaoeModel()->unk3 = 0xC;
    pObj->mpKokeshi->GetNigaoeModel()->unk4 = 0xC;
    fn_801C1444(pObj->mpKokeshi)->unk3 = 0xC;
    fn_801C1444(pObj->mpKokeshi)->unk4 = 0xC;
    fn_801C143C(pObj->mpKokeshi)->unk3 = 0xC;
    fn_801C143C(pObj->mpKokeshi)->unk4 = 0xC;
}

/**
 * @brief Marks the object as ready
 *
 * @param pObj Object
 */
extern "C" void fn_8025967C(Unk80260314Obj* pObj) {
    pObj->mUnk154 = 1;
}

/**
 * @brief Tests the kokeshi generation info of the object
 *
 * @param pObj Object
 */
extern "C" int fn_80259538(Unk80260314Obj* pObj) {
    RPSysKokeshiGenInfo info = pObj->mpKokeshi->GetGenInfo();
    if (info.GetLocation().GetDataSource() == RFLDataSource_Official) {
        return 1;
    }
    return 0;
}

/**
 * @brief Gets the kokeshi generation info of the object
 *
 * @param pObj Object
 */
extern "C" void* fn_802593C8(Unk80260314Obj* pObj) {
    Unk804BF730DB* pSoundDB = lbl_804BF730->mpUnk90;
    RPSysKokeshiGenInfo info = pObj->mpKokeshi->GetGenInfo();

    if (info.GetLocation().GetDataSource() == RFLDataSource_Middle) {
        void* pEntry = fn_801F8E7C(pSoundDB, pObj->mUnk38);
        return fn_801F8D70(pEntry);
    }

    return pObj->mpKokeshi->GetAdditionalInfo();
}

/**
 * @brief Selects the kokeshi location of the object
 *
 * @param pObj Object
 * @param pInfo Generation info output
 */
extern "C" void fn_802592A4(Unk80260314Obj* pObj, RPSysKokeshiGenInfo* pInfo) {
    Unk804BF730DB* pSoundDB = lbl_804BF730->mpUnk90;
    RPSysMiddleDB* pMiddleDB = pSoundDB->mpMiddleDB;
    u8 playerNo = pObj->mUnk104;

    pInfo->SetViewNo(pObj->mUnkF7);

    if (pObj->mUnk34 == 0) {
        pInfo->SetPlayerNo(playerNo);
        pInfo->SetGenType(RPSysKokeshiManager::GenType_Player);
        return;
    }

    RPSysKokeshiLocation location;
    if (pObj->mUnk30 == 1 &&
        RPSysKokeshiManager::GetOfficialDBValidNum() != 0) {
        location.SetDataSource(RFLDataSource_Official);
        pInfo->SetGenType(RPSysKokeshiManager::GenType_Friend);
        pInfo->SetLocation(location);
        return;
    }

    void* pEntry = fn_801F8E7C(pSoundDB, pObj->mUnk38);
    u32 value = fn_801F8DEC(pEntry);
    pObj->mUnk3C = value;
    pMiddleDB->SetCurrentIndex(value);
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    pInfo->SetGenType(RPSysKokeshiManager::GenType_Friend);
    pInfo->SetLocation(location);
}

/**
 * @brief Updates the flag from the sound state
 *
 * @param pObj Object
 */
extern "C" void fn_8025924C(Unk80260314Obj* pObj) {
    void* pEntry = fn_801F8E7C(lbl_804BF730->mpUnk90, pObj->mUnk38);

    if (fn_801F8DD4(pEntry) == 0) {
        pObj->mUnkF5 = 0;
    } else {
        pObj->mUnkF5 = 1;
    }
}

/**
 * @brief Updates the flag from the sound state
 *
 * @param pObj Object
 */
extern "C" void fn_802591F4(Unk80260314Obj* pObj) {
    void* pEntry = fn_801F8E7C(lbl_804BF730->mpUnk90, pObj->mUnk38);

    if (fn_801F8DC4(pEntry) == 0) {
        pObj->mUnkF5 = 0;
    } else {
        pObj->mUnkF5 = 1;
    }
}

/**
 * @brief Sets the value and the shift mask
 *
 * @param pObj Object
 * @param value Value
 * @param shift Shift amount
 */
extern "C" void fn_802591CC(Unk80260314Obj* pObj, u32 value, s32 shift) {
    pObj->mUnk104 = value;

    if (shift < 0) {
        pObj->mUnk108 = 0;
    } else {
        pObj->mUnk108 = 1 << shift;
    }
}

/**
 * @brief Sets the transform of the model
 *
 * @param pObj Object
 * @param pScale Scale
 * @param pMtx Local matrix
 */
extern "C" void fn_80259164(Unk80260314Obj* pObj, const f32* pScale,
                            const nw4r::math::MTX34* pMtx) {
    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, pMtx);
    }

    pModel->SetBaseScale(pScale[0], pScale[1], pScale[2]);
}

/**
 * @brief Copies the data into the object at offset 0x64
 *
 * @param pObj Object
 * @param pSrc Source data
 */
extern "C" void fn_80259124(Unk80260314Obj* pObj, const Unk80259124* pSrc) {
    *(Unk80259124*)pObj->mpUnk64 = *pSrc;
}

/**
 * @brief Updates and calculates the model of the object
 *
 * @param pObj Object
 * @param value Frame delta forwarded to the shot parameter object
 */
extern "C" void fn_802590E0(Unk80260314Obj* pObj, f32 value) {
    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    fn_8026EB8C(pObj->mpUnk48, value);
    pModel->UpdateFrame();
    pModel->Calc();
}

/**
 * @brief Builds the bat swing basis matrix from the head matrix
 *
 * @param pObj Object
 * @param pA Head matrix
 * @param pB Output matrix
 */
extern "C" void fn_80258D64(Unk80260314Obj* pObj, const nw4r::math::MTX34* pA,
                           nw4r::math::MTX34* pB) {
    nw4r::math::VEC3 v0;
    fn_801BEC2C(&v0, pA, 0);

    nw4r::math::VEC3 v1;
    fn_801BEC2C(&v1, pA, 1);

    nw4r::math::VEC3 v3;
    fn_801BEC2C(&v3, pA, 3);

    nw4r::math::VEC3 tmp;
    tmp.x = lbl_804BDEF4;
    tmp.y = 0.0f;
    tmp.z = 0.0f;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3 proj2;
    nw4r::math::VEC3 side;
    nw4r::math::VEC3 up;
    nw4r::math::VEC3 tmp2;

    fn_801BEC50(&tmp2, pA->mtx, &tmp);
    tmp = tmp2;
    fn_801BF1CC(&dir, (nw4r::math::VEC3*)&pObj->mUnk148, &tmp);

    nw4r::math::VEC3 d1;
    nw4r::math::VEC3 d2;
    nw4r::math::VEC3 d3;

    bool shortDir = dir.LenSq() <= 1.1920929e-07f;
    if (shortDir) {
        dir.x = v1.x;
        dir.y = v1.y;
        dir.z = v1.z;
    } else {
        PSVECNormalize(dir, dir);
    }

    cross.x = v1.x;
    cross.y = v1.y;
    cross.z = v1.z;
    f32 dot = fn_801BF354(&dir, &cross, &proj2);
    if (dot < lbl_804BDF00) {
        cross.x *= lbl_804BDF00;
        cross.y *= lbl_804BDF00;
        cross.z *= lbl_804BDF00;

        fn_801BF1CC(&d1, &cross, &proj2);
        dir.x += d1.x;
        dir.y += d1.y;
        dir.z += d1.z;
        PSVECNormalize(dir, dir);
    }

    cross.x = v0.x;
    cross.y = v0.y;
    cross.z = v0.z;
    dot = fn_801BF354(&dir, &cross, &proj2);
    if (dot > lbl_804BDEFC) {
        cross.x *= lbl_804BDEFC;
        cross.y *= lbl_804BDEFC;
        cross.z *= lbl_804BDEFC;

        fn_801BF1CC(&d2, &cross, &proj2);
        dir.x += d2.x;
        dir.y += d2.y;
        dir.z += d2.z;
        PSVECNormalize(dir, dir);
    } else if (dot < lbl_804BDEF8) {
        cross.x *= lbl_804BDEF8;
        cross.y *= lbl_804BDEF8;
        cross.z *= lbl_804BDEF8;

        fn_801BF1CC(&d3, &cross, &proj2);
        dir.x += d3.x;
        dir.y += d3.y;
        dir.z += d3.z;
        PSVECNormalize(dir, dir);
    }

    side.x = v0.x;
    side.y = v0.y;
    side.z = v0.z;

    PSVECCrossProduct(side, dir, up);
    PSVECNormalize(up, up);
    PSVECCrossProduct(dir, up, side);

    pB->m[0][0] = side.x;
    pB->m[1][0] = side.y;
    pB->m[2][0] = side.z;
    pB->m[0][1] = dir.x;
    pB->m[1][1] = dir.y;
    pB->m[2][1] = dir.z;
    pB->m[0][2] = up.x;
    pB->m[1][2] = up.y;
    pB->m[2][2] = up.z;
    pB->m[0][3] = v3.x;
    pB->m[1][3] = v3.y;
    pB->m[2][3] = v3.z;
}

/**
 * @brief Updates the bat's swing value towards its target
 *
 * @param pObj Object
 * @param f1 Swing amount
 */
extern "C" void fn_80258CF8(Unk80260314Obj* pObj, f32 f1) {
    if (pObj->mUnk124) {
        f32 delta;
        f32 cur;
        f32 max;
        max = 1.0f;
        cur = pObj->mUnk128;
        delta = max - cur;
        f1 = f1 * (delta * lbl_804BDF04) + cur;
        pObj->mUnk128 = f1;
        if (f1 > 0.999f) {
            pObj->mUnk128 = max;
        }
    } else {
        f32 cur = pObj->mUnk128;
        f1 = f1 * (-cur * lbl_804BDF04) + cur;
        pObj->mUnk128 = f1;
        if (f1 < 0.001f) {
            pObj->mUnk128 = 0.0f;
        }
    }
}

/**
 * @brief Computes the bat's head matrix and copies it to the output
 *
 * @param pObj Object
 * @param pOut Output matrix
 */
extern "C" void fn_80258BE4(Unk80260314Obj* pObj, nw4r::math::MTX34* pOut) {
    nw4r::math::MTX34 headMtx;
    pObj->mpKokeshi->GetHeadJointMtx(
        reinterpret_cast<EGG::Matrix34f*>(&headMtx));

    if (pObj->mUnkF5) {
        nw4r::math::VEC3 vec;
        fn_801BEC2C(&vec, &headMtx, 2);
        vec.x *= -1.0f;
        vec.y *= -1.0f;
        vec.z *= -1.0f;
        headMtx.m[0][2] = vec.x;
        headMtx.m[1][2] = vec.y;
        headMtx.m[2][2] = vec.z;
    }

    nw4r::math::MTX34 swingMtx;
    fn_80258D64(pObj, &headMtx, &swingMtx);

    nw4r::math::MTX34 outMtx;
    fn_801BEFC4(&outMtx, &headMtx, &swingMtx, pObj->mUnk128);

    pOut->m[0][0] = outMtx.m[0][0];
    pOut->m[0][1] = outMtx.m[0][1];
    pOut->m[0][2] = outMtx.m[0][2];
    pOut->m[0][3] = outMtx.m[0][3];
    pOut->m[1][0] = outMtx.m[1][0];
    pOut->m[1][1] = outMtx.m[1][1];
    pOut->m[1][2] = outMtx.m[1][2];
    pOut->m[1][3] = outMtx.m[1][3];
    pOut->m[2][0] = outMtx.m[2][0];
    pOut->m[2][1] = outMtx.m[2][1];
    pOut->m[2][2] = outMtx.m[2][2];
    pOut->m[2][3] = outMtx.m[2][3];
}

/**
 * @brief Computes the bat's head matrix against the given matrix
 *
 * @param pObj Object
 * @param pMtxIn Input matrix
 * @param pOut Output matrix
 */
extern "C" void fn_80258AC4(Unk80260314Obj* pObj, nw4r::math::MTX34* pMtxIn,
                            nw4r::math::MTX34* pOut) {
    nw4r::math::MTX34 headMtx;
    pObj->mpKokeshi->GetHeadJointMtx(
        reinterpret_cast<EGG::Matrix34f*>(&headMtx));

    if (pObj->mUnkF5) {
        nw4r::math::VEC3 vec;
        fn_801BEC2C(&vec, &headMtx, 2);
        vec.x *= -1.0f;
        vec.y *= -1.0f;
        vec.z *= -1.0f;
        headMtx.m[0][2] = vec.x;
        headMtx.m[1][2] = vec.y;
        headMtx.m[2][2] = vec.z;
    }

    nw4r::math::MTX34 swingMtx;
    fn_80258D64(pObj, pMtxIn, &swingMtx);

    nw4r::math::MTX34 outMtx;
    fn_801BEFC4(&outMtx, &headMtx, &swingMtx, pObj->mUnk128);

    pOut->m[0][0] = outMtx.m[0][0];
    pOut->m[0][1] = outMtx.m[0][1];
    pOut->m[0][2] = outMtx.m[0][2];
    pOut->m[0][3] = outMtx.m[0][3];
    pOut->m[1][0] = outMtx.m[1][0];
    pOut->m[1][1] = outMtx.m[1][1];
    pOut->m[1][2] = outMtx.m[1][2];
    pOut->m[1][3] = outMtx.m[1][3];
    pOut->m[2][0] = outMtx.m[2][0];
    pOut->m[2][1] = outMtx.m[2][1];
    pOut->m[2][2] = outMtx.m[2][2];
    pOut->m[2][3] = outMtx.m[2][3];
}

/**
 * @brief Stops the field cloud's audio object
 */
extern "C" void fn_80258A74(RPBsbFieldCloud* pSelf) {
    if (pSelf->mPointers.mpExpression != NULL && pSelf->mUnk154 != 0) {
        fn_801FFD00(pSelf->mPointers.mpExpression);
        pSelf->mUnk154 = 0;
    }
}

/**
 * @brief Clips the field cloud and updates its shadow flags
 */
extern "C" void fn_802589C8(RPBsbFieldCloud* pSelf) {
    nw4r::math::VEC3 pos(pSelf->mUnk88.m[0][0], pSelf->mUnk88.m[1][0],
                        pSelf->mUnk88.m[2][0]);

    if (RPGrpRenderer::GetCurrentView()->Clip(pos, lbl_804BDF08)) {
        pSelf->mPointers.mpKokeshi->GetNigaoeModel()->mFlags &= ~1;
        pSelf->mPointers.mpKokeshi->GetBodyModel()->mFlags &= ~1;
    } else {
        pSelf->mPointers.mpKokeshi->GetNigaoeModel()->mFlags |= 1;
        pSelf->mPointers.mpKokeshi->GetBodyModel()->mFlags |= 1;
    }
}

/**
 * @brief Sets a field cloud field
 */
extern "C" void fn_802589C0(RPBsbFieldCloud* pSelf, void* pValue) {
    pSelf->mpUnk6C = pValue;
}

/**
 * @brief Sets a field cloud field
 */
extern "C" void fn_802589B8(RPBsbFieldCloud* pSelf, void* pValue) {
    pSelf->mpUnk50 = (RPGrpShadowTexture*)pValue;
}

/**
 * @brief Gets the field cloud's position delta
 */
extern "C" void fn_80258978(nw4r::math::VEC3* pOut, RPBsbFieldCloud* pSelf) {
    f32 x = pSelf->mUnk88.m[0][0];
    pOut->x = x;
    f32 y = pSelf->mUnk88.m[1][0];
    pOut->y = y;
    f32 z = pSelf->mUnk88.m[2][0];
    pOut->z = z;

    pOut->x -= pSelf->mUnk70.x;
    pOut->y -= pSelf->mUnk70.y;
    pOut->z -= pSelf->mUnk70.z;
}

/**
 * @brief Writes a rotation into the field cloud's matrix
 */
extern "C" void fn_8025892C(RPBsbFieldCloud* pSelf, void* pArg) {
    RPUtlVec3 vec = fn_801BF308(*(RPUtlVec3*)pArg, *(RPUtlVec3*)&pSelf->mUnk70);

    pSelf->mUnk88.m[0][0] = vec.x;
    pSelf->mUnk88.m[1][0] = vec.y;
    pSelf->mUnk88.m[2][0] = vec.z;
}

/**
 * @brief Writes a scaled vector into a matrix column
 */
extern "C" void fn_802588A0(RPBsbFieldCloud* pSelf, nw4r::math::MTX34* pMtx,
                            int column) {
    if (pSelf->mUnkF5 != 0) {
        nw4r::math::VEC3 vec;
        fn_801BEC2C(&vec, pMtx, column);

        vec.x *= -1.0f;
        vec.y *= -1.0f;
        vec.z *= -1.0f;

        pMtx->m[0][column] = vec.x;
        pMtx->m[1][column] = vec.y;
        pMtx->m[2][column] = vec.z;
    }
}

/**
 * @brief Empty stub
 */
extern "C" void fn_8025889C(void) {}

/**
 * @brief Creates the field cloud's audio object
 */
extern "C" void fn_80258838(RPBsbFieldCloud* pSelf) {
    Unk801FE230Expression* pExpression =
        (Unk801FE230Expression*)::operator new(0x14);
    if (pExpression != NULL) {
        pExpression = fn_801FFE98(pExpression);
    }
    pSelf->mPointers.mpExpression = pExpression;

    fn_801FFE90(pExpression, pSelf->mPointers.mpKokeshi->GetNigaoeModel());

    f32 value = fn_801BEB1C(1.0f);
    fn_801FFCF8(pSelf->mPointers.mpExpression, 1.0f + value);
}

/**
 * @brief Plays a sound
 */
extern "C" void fn_8025882C(RPBsbFieldCloud* pSelf) {
    fn_801FFE88(pSelf->mPointers.mpExpression, 5);
}

/**
 * @brief Plays a sound
 */
extern "C" void fn_80258820(RPBsbFieldCloud* pSelf) {
    fn_801FFE88(pSelf->mPointers.mpExpression, 0);
}

/**
 * @brief Gets a state id
 */
extern "C" void fn_802587FC(RPBsbFieldCloud* pSelf, u16* pOut) {
    if (pSelf->mUnk104 == 0) {
        *pOut = 6;
    } else {
        *pOut = 7;
    }
}

/**
 * @brief Empty stub
 */
extern "C" void fn_802587F8(void) {}

/**
 * @brief Empty stub
 */
extern "C" void fn_802587F4(void) {}

/**
 * @brief Enters the field cloud's models
 */
extern "C" void fn_802587B8(RPBsbFieldCloud* pSelf) {
    RPGrpModel* pModelA = pSelf->mPointers.mpKokeshi->GetNigaoeModel();
    RPGrpModel* pModelB = pSelf->mPointers.mpKokeshi->GetBodyModel();

    pModelB->Entry();
    pModelA->Entry();
}

/**
 * @brief Enters a model
 */
extern "C" void fn_80258790(RPBsbFieldCloud* pSelf) {
    fn_801C1444(pSelf->mPointers.mpKokeshi)->Entry();
}

/**
 * @brief Enters a model
 */
extern "C" void fn_80258768(RPBsbFieldCloud* pSelf) {
    fn_801C143C(pSelf->mPointers.mpKokeshi)->Entry();
}

/**
 * @brief Destructor thunk
 */
extern "C" void* fn_80258760(void* pObj, int freeFlag) {
    return fn_802580CC((u8*)pObj - 0x8, freeFlag);
}

extern "C" u8* fn_80258134(u8* pSelf) {
    u8* p = (u8*)pSelf;
    fn_8026E8BC(pSelf);
    fn_801C1908(p + 0x8);

    *(void**)p = lbl_803C5480;
    *(void**)(p + 0x8) = lbl_803C5480 + 0x14;

    *(void**)(p + 0x4C) = 0;
    *(f32*)(p + 0x58) = 0.4f;
    *(u8*)(p + 0x5C) = 0;
    *(void**)(p + 0x60) = 0;
    *(void**)(p + 0x64) = 0;
    *(void**)(p + 0x68) = 0;
    *(f32*)(p + 0x10) = 1.0f;
    *(f32*)(p + 0x14) = 1.0f;
    *(f32*)(p + 0x18) = 1.0f;

    fn_801BEB18((nw4r::math::MTX34*)(p + 0x1C));

    void* pObj = ::operator new(0x78);
    if (pObj != NULL) {
        u8* q = (u8*)pObj;
        __ct__Q23EGG8DisposerFv(q);
        *(void**)q = __vt__19RPSndAudioActorBase;
        __ct__17RPSndMoveValueF32Fv(q + 0x20);
        *(u8*)(q + 0x10) = 0;
        *(u32*)(q + 0x14) = 1;
        List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(sActorList__19RPSndAudioActorBase, q);
        *(void**)(q + 0x3C) = lbl_803C3FF8;
        __construct_array(q + 0x48, (void*)__ct__Q34nw4r3snd11SoundHandleFv, (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
        *(u32*)(q + 0x40) = 8;
        *(u32*)(q + 0x44) = 8;
        *(void**)q = lbl_803C52B0;
        *(void**)(q + 0x3C) = lbl_803C52B0 + 0x24;
        *(f32*)(q + 0x70) = 0.0f;
        *(f32*)(q + 0x6C) = 0.0f;
        *(u32*)(q + 0x74) = 0;
    }
    *(void**)(p + 0x4C) = pObj;
    *(void**)(p + 0x50) = 0;
    *(void**)(p + 0x54) = 0;
    *(void**)(p + 0x6C) = 0;
    *(void**)(p + 0x74) = 0;
    *(void**)(p + 0x7C) = 0;
    *(void**)(p + 0x70) = 0;
    *(void**)(p + 0x78) = 0;
    *(void**)(p + 0x80) = 0;
    return pSelf;
}

extern "C" void* fn_802580CC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C18B0((u8*)pObj + 0x8, 0);
        fn_8026E87C(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the field cloud's shadow textures
 */
// TODO(fork): 93.7% frame-only: retail's frame is 0x10 larger and saves one
// more GPR (the walking texture base); the instructions otherwise pair 1:1.
extern "C" void fn_80257F30(void* pSelf) {
    u8* p = (u8*)pSelf;
    fn_8026E838(pSelf);
    void* pDrawPath = GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);

    RPGrpShadowTexture** ppTexture = (RPGrpShadowTexture**)(p + 0x50);
    for (int i = 0; i < 2; i++) {
        ppTexture[i] = new RPGrpShadowTexture(0x80, 1, 4);
        ppTexture[i]->InitList();

        ppTexture[i]->SHORT_0x70 |= 2;
        ppTexture[i]->BYTE_0x72 = 0x78;
        nw4r::math::VEC3 lightDir(0.2f, -1.0f, 0.0f);
        ppTexture[i]->SetLightDir(lightDir);

        SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(
            *(void**)((u8*)pDrawPath + 0x1C), ppTexture[i]);
    }

    RPUtlModelDebugObj* pObj = new RPUtlModelDebugObj();
    *(void**)(p + 0x60) = pObj;

    pObj = new RPUtlModelDebugObj();
    *(void**)(p + 0x64) = pObj;

    *(u8*)(*(u8**)(p + 0x60) + 8) = 1;
    *(u8*)(*(u8**)(p + 0x64) + 8) = 0;
}

/**
 * @brief Initializes the field cloud's pin models
 */
// TODO(fork): 99.66% registers: in the unrolled material loop the index takes
// r6 and its byte offset r4 where retail has r4 and r6; the loop form, the
// index type, the declaration order and an inline helper for the body all keep
// that swap, so it is the allocator's. Every other instruction and the frame
// match.
extern "C" void fn_80257998(RPBsbFieldCloud* pSelf) {
    fn_801C15E8(lbl_804BF698, (const char*)(lbl_8038C980 + 0x17F));

    void* pData =
        fn_801C1838(&pSelf->mUnk08, lbl_804BDEAC, lbl_804BDEB0, 2, 0, 0);

    RPGrpModel* pModel = pSelf->mpModel;
    pModel->mDrawGroup = 2;
    pModel->unk3 = 4;
    pModel->unk4 = 4;

    fn_8026E7F8(pSelf, lbl_804BDEA8);

    int count = pSelf->mpModel->GetMaterialNum();
    for (int i = 0; i < count; i++) {
        RPGrpModelMaterial* pMaterial = pSelf->mpModel->mppMaterials[i];
        pMaterial->SetTevKColor(RPGrpModelMaterial::ETevKColor_Reg3,
                                lbl_804BDED4);
        pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
    }

    RPGrpModelAnm* pAnm = pModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 2);

    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, (u16)pData,
                            (const char*)lbl_804BDECC, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 1, (u16)pData,
                            (const char*)lbl_804BDED0, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 1, 0.0f);

    pSelf->mpUnk50->Replace(pModel, (const char*)lbl_804BDEC4);
    pSelf->mpUnk54->Replace(pModel, (const char*)lbl_804BDEC8);

    pSelf->mpUnk60->unk10((const char*)lbl_804BDEB4,
                          (const char*)lbl_804BDEB8);
    pSelf->mpUnk64->unk0C((const char*)lbl_804BDEBC,
                          (const char*)lbl_804BDEC0);

    for (int i = 0; i < 2; i++) {
        RPSysKokeshiIcon* pIcon = pSelf->mpUnk7C[i];
        if (pIcon != NULL) {
            pIcon->LoadResource();
        }
    }

    RPGrpScreen* pScreen = RPGrpRenderer::GetCurrent()->GetView(0)->GetScreen();
    pSelf->mpUnk68 = new RPGrpCaptureTexture(pScreen, GX_TF_RGB565);

    pSelf->mpUnk68->GetCapTexture()->setWrapS(GX_REPEAT);
    pSelf->mpUnk68->GetCapTexture()->setWrapT(GX_REPEAT);
    pSelf->mpUnk68->SetEfbFlags(6);
    GXColor clearColor = {0, 0, 0, 0};
    pSelf->mpUnk68->GetCapTexture()->setClearColor(clearColor);

    if (pSelf->mpUnk7C[0] != NULL) {
        RPGrpTexture tex(pSelf->mpUnk7C[0]->GetResTIMG());
        pSelf->mpUnk64->mpModel->ReplaceTexture(
            (const char*)(lbl_8038C980 + 0x18F), tex, true);
    }

    if (pSelf->mpUnk7C[1] != NULL) {
        RPGrpTexture tex(pSelf->mpUnk7C[1]->GetResTIMG());
        pSelf->mpUnk64->mpModel->ReplaceTexture(
            (const char*)(lbl_8038C980 + 0x19B), tex, true);
    }
}

/**
 * @brief Initializes the field cloud's render objects
 */
extern "C" void fn_80257804(RPBsbFieldCloud* pSelf) {
    pSelf->mUnk5C = 1;

    pSelf->mpUnk60->unk14();
    pSelf->mpUnk64->unk14();

    for (int i = 0; i < 2; i++) {
        for (int j = 1; j <= 3; j++) {
            int index = j + i * 4 - 1;

            pSelf->mpUnk64->mpModel->GetModelAnm()->SetFrame(
                (RPGrpModelAnm::Anm)3, (u16)index, 0.0f);

            RPGrpModelMaterial* pMaterial =
                pSelf->mpUnk64->mpModel->GetMaterial(lbl_803C5460[i * 4 + j - 1]);

            u8 mode[8];
            fn_801B2CF0(pMaterial, mode);
            mode[4] = 1; // cull front faces
            fn_801B28C8(pMaterial, mode);
        }

        int index = i * 4 + 3;

        pSelf->mpUnk64->mpModel->GetModelAnm()->SetFrame(
            (RPGrpModelAnm::Anm)3, (u16)index, 0.0f);

        RPGrpModelMaterial* pMaterial =
            pSelf->mpUnk64->mpModel->GetMaterial(lbl_803C5460[i * 4 + 3]);

        u8 mode[8];
        fn_801B2CF0(pMaterial, mode);
        mode[4] = 2; // cull back faces
        fn_801B28C8(pMaterial, mode);
    }
}

/**
 * @brief Creates a texture and replaces it on a model
 *
 * @param pObj Object
 */
extern "C" void fn_802577A4(Unk80256EDC* pObj) {
    RPGrpTexture tex(pObj->mpCaptureTexture);
    RPGrpModel* pModel = pObj->mpModels[0]->mpModel;

    pModel->ReplaceTexture((const char*)(lbl_8038C980 + 0x174), tex, true);
}

/**
 * @brief Stores a value in the array at 0x6C
 *
 * @param pObj Object
 * @param index Index
 * @param value Value
 */
extern "C" void fn_80257794(Unk80256EDC* pObj, int index, u32 value) {
    pObj->m6C[index] = value;
}

/**
 * @brief Stores a value in the array at 0x74
 *
 * @param pObj Object
 * @param index Index
 * @param value Value
 */
extern "C" void fn_80257784(Unk80256EDC* pObj, int index, u32 value) {
    pObj->m74[index] = value;
}

/**
 * @brief Selects which of two objects is active
 *
 * @param pObj Object
 * @param mode Mode (0 or 1)
 */
extern "C" void fn_80257738(Unk80256EDC* pObj, int mode) {
    switch (mode) {
    case 0:
        pObj->mpModels[0]->mUnk8 = true;
        pObj->mpModels[1]->mUnk8 = false;
        break;
    case 1:
        pObj->mpModels[0]->mUnk8 = false;
        pObj->mpModels[1]->mUnk8 = true;
        break;
    }
}

/**
 * @brief Sets a model material's animation frame and cull mode
 *
 * @param pSelf Object
 * @param flag Whether to cull back faces
 * @param group Animation group (0 or 1)
 * @param entry Entry inside the group
 * @param angle Animation frame
 */
extern "C" void fn_8025762C(RPBsbFieldCloud* pSelf, int flag, int group,
                            int entry, int angle) {
    int index = entry + group * 4 - 1;

    pSelf->mpUnk64->mpModel->GetModelAnm()->SetFrame((RPGrpModelAnm::Anm)3,
                                                    (u16)index, (f32)angle);

    RPGrpModel* pModel = pSelf->mpUnk64->mpModel;
    u16 materialIdx = (u16)pModel->GetMaterialIndex(lbl_803C5460[index]);
    RPGrpModelMaterial* pMaterial = pModel->mppMaterials[materialIdx];

    if (flag != 0) {
        u8 mode[8];
        fn_801B2CF0(pMaterial, mode);
        mode[4] = 2;
        fn_801B28C8(pMaterial, mode);
    } else {
        u8 mode[8];
        fn_801B2CF0(pMaterial, mode);
        mode[4] = 1;
        fn_801B28C8(pMaterial, mode);
    }
}

/**
 * @brief Calls a virtual function on the object at the given index
 *
 * @param pObj Object
 * @param index Index
 */
extern "C" void fn_80257610(Unk80256EDC* pObj, int index) {
    pObj->mpShadows[index]->ResetList();
}

/**
 * @brief Draws the shadow texture for this object
 *
 * @param pObj Object
 * @param pOther Other object
 */
extern "C" void fn_80257568(Unk80256EDC* pObj, UnkOther* pOther) {
    RPSysKokeshi* pKokeshi = pOther->mpKokeshi;
    RPGrpShadowTexture* pShadow = pObj->mpShadows[0];

    pShadow->ResetList();
    pShadow->mUnk74 = 1.5f;
    pShadow->AddModel(pKokeshi->GetBodyModel(), 1.0f);
    pShadow->AddModel(pKokeshi->GetNigaoeModel(), 1.0f);
    pShadow->AddModel(fn_801C1444(pKokeshi), 1.0f);
    pShadow->AddModel(((Unk80263878Obj*)pOther->mp2A8)->mpModel, 1.0f);
}

/**
 * @brief Draws the shadow texture for this object
 *
 * @param pObj Object
 * @param pOther Other object
 */
extern "C" void fn_802574C0(Unk80256EDC* pObj, UnkOther* pOther) {
    RPSysKokeshi* pKokeshi = pOther->mpKokeshi;
    RPGrpShadowTexture* pShadow = pObj->mpShadows[1];

    pShadow->ResetList();
    pShadow->mUnk74 = 1.5f;
    pShadow->AddModel(pKokeshi->GetBodyModel(), 1.0f);
    pShadow->AddModel(pKokeshi->GetNigaoeModel(), 1.0f);
    pShadow->AddModel(fn_801C143C(pKokeshi), 1.0f);
    pShadow->AddModel(((Unk80263878Obj*)pOther->mp258)->mpModel, 1.0f);
}

/**
 * @brief Copies a global vector into an output
 *
 * @param pOut Output
 */
extern "C" void fn_8025749C(Vec* pOut) {
    pOut->x = sVec6644.x;
    pOut->y = sVec6644.y;
    pOut->z = sVec6644.z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_80257470(Vec* pOut, int, int index) {
    pOut->x = sVec6734[index].x;
    pOut->y = sVec6734[index].y;
    pOut->z = sVec6734[index].z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_80257444(Vec* pOut, int, int index) {
    pOut->x = sVec66E0[index].x;
    pOut->y = sVec66E0[index].y;
    pOut->z = sVec66E0[index].z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_80257418(Vec* pOut, int, int index) {
    pOut->x = sVec67E8[index].x;
    pOut->y = sVec67E8[index].y;
    pOut->z = sVec67E8[index].z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_802573EC(Vec* pOut, int, int index) {
    pOut->x = sVec6878[index].x;
    pOut->y = sVec6878[index].y;
    pOut->z = sVec6878[index].z;
}

/**
 * @brief Tests whether a point is outside a lazily initialized region
 *
 * @param pVec Point
 * @return Whether the point is outside
 */
extern "C" bool fn_8025733C(int, Vec* pVec) {
    return IsOutside(pVec);
}

/**
 * @brief Tests whether a point is outside a lazily initialized region
 *
 * @param pVec Point
 * @return Whether the point is outside
 */
extern "C" bool fn_8025728C(int, Vec* pVec) {
    static RPUtlVec3 sOffset(-20.0f, 0.0f, -20.0f);

    RPUtlVec3 out = fn_801BF308(sVec6644, sOffset);
    return IsBelow(pVec, out);
}

/**
 * @brief Tests whether a point is outside a lazily initialized region
 *
 * @param pVec Point
 * @return Whether the point is outside
 */
extern "C" bool fn_802571DC(int, Vec* pVec) {
    static RPUtlVec3 sOffset(-130.0f, 0.0f, -130.0f);

    RPUtlVec3 out = fn_801BF308(sVec6644, sOffset);
    return IsBelow(pVec, out);
}

/**
 * @brief Tests whether a weighted sum of a vector is negative
 *
 * @param pVec Vector
 * @return Whether the sum is negative
 */
extern "C" u32 fn_802571A0(int, Vec* pVec) {
    return (-1.0f) * sVec6674.x + (pVec->x + pVec->z) +
               (-1.0f) * sVec6674.z <
           0.0f;
}

/**
 * @brief Tests whether a weighted sum of a vector is negative
 *
 * @param pVec Vector
 * @return Whether the sum is negative
 */
extern "C" u32 fn_80257164(int, Vec* pVec) {
    return (-1.0f) * sVec668C.x + (pVec->x + pVec->z) +
               (-1.0f) * sVec668C.z <
           0.0f;
}

/**
 * @brief Tests whether a point lies outside a region, then checks its height
 *
 * @param pVec Point
 * @return Whether the point is outside the region
 */
extern "C" bool fn_80257074(int, Vec* pVec) {
    if (!IsOutside(pVec)) {
        Vec v;
        fn_801BF1CC((nw4r::math::VEC3*)&v, (const nw4r::math::VEC3*)pVec,
                    &sVec6644);
        v.y = 0.0f;
        if (PSVECMag(&v) > lbl_804BDEE4) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Tests whether a point is below a lazily initialized limit
 *
 * @param pVec Point
 * @return Whether the point is below the limit
 */
extern "C" bool fn_80256FD4(int, Vec* pVec) {
    static RPUtlVec3 sLimit(209.0f, 0.0f, 209.0f);

    if (pVec->x < sLimit.x) {
        if (pVec->z < sLimit.z) {
            return true;
        }
    }

    return false;
}

/**
 * @brief Tests whether the reference direction is within the given angle
 *
 * @param pObj Object
 * @param angle Angle limit
 * @return Whether the direction is within the angle
 */
extern "C" bool fn_80256EDC(int, RPBsbField* pField, f32 angle) {
    Vec dir;
    Vec ref;

    fn_80253060(&dir, pField->mpData);

    ref.x = 1.0f;
    ref.y = 0.0f;
    ref.z = 1.0f;
    PSVECNormalize(&ref, &ref);

    dir.y = 0.0f;
    bool degenerate = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z <= 0.00000011920929f;
    if (degenerate) {
        dir.x = -1.0f;
        dir.y = 0.0f;
        dir.z = -1.0f;
    } else {
        PSVECNormalize(&dir, &dir);
    }

    f32 ang = (f32)acos(nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&ref,
                                            (const nw4r::math::VEC3*)&dir));
    if (ang < 0.017453292f * (0.5f * angle)) {
        return true;
    }
    return false;
}
