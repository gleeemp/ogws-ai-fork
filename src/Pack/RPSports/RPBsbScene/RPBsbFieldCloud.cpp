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
#include <Pack/RPSports/RPBsbScene/RPBsbFieldCloud.h>
#include <Pack/RPUtility/RPUtlModelDebugObj.h>

#include <egg/gfxe.h>
#include <nw4r/math.h>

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
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut);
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
u8 lbl_804BDED4 = 45;
extern "C" void* spCurrent__13RPGrpRenderer;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" u8 lbl_8038C980[];
extern "C" u8 lbl_803C4018[];
extern "C" const char* lbl_803C5460[];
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
    pSelf->mpUnk50 = pValue;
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
        fn_801BEC2C(&vec);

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
// TODO(fork): 93.7% frame-only: the light-direction temporary's 0x10-byte stack
// slot and one saved GPR are missing; the rest is register naming.
extern "C" void fn_80257F30(void* pSelf) {
    u8* p = (u8*)pSelf;
    fn_8026E838(pSelf);
    void* pDrawPath = GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);

    u8* pConfig = lbl_803C4018;
    EGG::ShadowTexture** ppTexture = (EGG::ShadowTexture**)(p + 0x50);
    for (int i = 0; i < 2; i++) {
        EGG::ShadowTexture* pTexture = new EGG::ShadowTexture(0x80, 1, 4);
        *(void**)((u8*)pTexture + 0x14) = pConfig;
        ppTexture[i] = pTexture;
        ((void (*)(void*))(*(void (***)())((u8*)pTexture + 0x14))[0x18 / 4])(
            pTexture);

        ppTexture[i]->SHORT_0x70 |= 2;
        ppTexture[i]->BYTE_0x72 = 0x78;
        nw4r::math::VEC3 lightDir(0.2f, -1.0f, 0.0f);
        ppTexture[i]->SetLightDir(lightDir);

        SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(
            *(void**)((u8*)pDrawPath + 0x1C), ppTexture[i]);
    }

    void* pObj = ::operator new(0xC);
    if (pObj != NULL) {
        fn_801C1908(pObj);
        *(void**)pObj = lbl_803C54B8;
        *(u8*)((u8*)pObj + 8) = 0;
    }
    *(void**)(p + 0x60) = pObj;

    pObj = ::operator new(0xC);
    if (pObj != NULL) {
        fn_801C1908(pObj);
        *(void**)pObj = lbl_803C54B8;
        *(u8*)((u8*)pObj + 8) = 0;
    }
    *(void**)(p + 0x64) = pObj;

    *(u8*)(*(u8**)(p + 0x60) + 8) = 1;
    *(u8*)(*(u8**)(p + 0x64) + 8) = 0;
}

/**
 * @brief Initializes the field cloud's pin models
 */
// TODO(fork): 91.9% registers: the frame is 0x10 small and one callee-saved GPR
// short; the rest is register naming in the unrolled model loop.
extern "C" void fn_80257998(void* pSelf) {
    u8* p = (u8*)pSelf;

    fn_801C15E8(lbl_804BF698, (const char*)((u8*)lbl_8038C980 + 0x17F));

    void* pData = fn_801C1838((u8*)pSelf + 0x8, lbl_804BDEAC, lbl_804BDEB0, 2,
                             0, 0);

    u8* pObj = *(u8**)(p + 0xC);
    pObj[0x2] = 2;
    pObj[0x3] = 4;
    pObj[0x4] = 4;

    fn_8026E7F8(pSelf, lbl_804BDEA8);

    void* pModelAnm = *(void**)(p + 0xC);
    int count = (u16)((int (*)(void*))(*(void (***)())((u8*)pModelAnm +
                                                     0x44))[0x5C / 4])(
        pModelAnm);

    for (int i = 0; i < count; i++) {
        RPGrpModelMaterial* pModel =
            ((RPGrpModel*)*(void**)(p + 0xC))->mppMaterials[i];
        *(u8*)((u8*)pModel + 0x2C) = lbl_804BDED4;
        *(u8*)((u8*)pModel + 0x2D) = *((u8*)&lbl_804BDED4 + 1);
        *(u8*)((u8*)pModel + 0x2E) = *((u8*)&lbl_804BDED4 + 2);
        *(u8*)((u8*)pModel + 0x2F) = *((u8*)&lbl_804BDED4 + 3);
        *(u32*)((u8*)pModel + 0x0) |= 0x10;
    }

    void* pAnm = *(void**)(p + 0xC);
    void* pAnmBuf = *(void**)((u8*)pAnm + 0x2C);
    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnmBuf, 3, 2);

    RPGrpModelAnm* pAnmObj = (RPGrpModelAnm*)pAnmBuf;
    pAnmObj->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, (u16)pData,
                               (const char*)lbl_804BDECC, 0);
    pAnmObj->Start(RPGrpModelAnm::Anm_TexSrt, 0, 0.0f);
    pAnmObj->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 1, (u16)pData,
                               (const char*)lbl_804BDED0, 0);
    pAnmObj->Start(RPGrpModelAnm::Anm_TexSrt, 1, 0.0f);

    Replace__18RPGrpShadowTextureFP10RPGrpModelPCce(
        *(void**)(p + 0x50), (void*)pData, (const char*)lbl_804BDEC4, 0);
    Replace__18RPGrpShadowTextureFP10RPGrpModelPCce(
        *(void**)(p + 0x54), (void*)pData, (const char*)lbl_804BDEC8, 0);

    void* pObj60 = *(void**)(p + 0x60);
    ((void (*)(void*, void*))(*(void (***)())pObj60)[0x10 / 4])(
        lbl_804BDEB4, lbl_804BDEB8);

    void* pObj64 = *(void**)(p + 0x64);
    ((void (*)(void*, void*))(*(void (***)())pObj64)[0xC / 4])(
        lbl_804BDEBC, lbl_804BDEC0);

    for (int i = 0; i < 2; i++) {
        void* pModel = *(void**)(p + 0x7C + i * 0x4);
        if (pModel != NULL) {
            ((void (*)(int))(*(void (***)())pModel)[0xC / 4])(0);
        }
    }

    void* pScreen = *(void**)((u8*)spCurrent__13RPGrpRenderer + 0x14);
    pScreen = *(void**)((u8*)pScreen + 0x10);
    RPGrpCaptureTexture* pCapture =
        new RPGrpCaptureTexture((RPGrpScreen*)pScreen, GX_TF_RGB565);
    *(void**)(p + 0x68) = pCapture;

    u32 zero = 0;
    u8* pCap = (u8*)pCapture;
    *(u8*)(*(u8**)(pCap + 0x4)) = 1;
    *(u16*)pCap = 6;
    u8* pTex = *(u8**)(pCap + 0x4);
    pTex[0x1C] = (u8)(zero >> 24);
    pTex[0x1D] = (u8)(zero >> 16);
    pTex[0x1E] = (u8)(zero >> 8);
    pTex[0x1F] = (u8)zero;

    if (*(void**)(p + 0x7C) != NULL) {
        void* pTIMG = GetResTIMG__16RPSysKokeshiIconFv(*(void**)(p + 0x7C));
        RPGrpTexture tex((const EGG::ResTIMG*)pTIMG);
        ((void (*)(const char*, RPGrpTexture*, int))(
            *(void (***)())(*(u8**)(p + 0x64) + 0x44))[0x20 / 4])(
            (const char*)(lbl_8038C980 + 0x18F), &tex, 1);
    }

    if (*(void**)(p + 0x80) != NULL) {
        void* pTIMG = GetResTIMG__16RPSysKokeshiIconFv(*(void**)(p + 0x80));
        RPGrpTexture tex((const EGG::ResTIMG*)pTIMG);
        ((void (*)(const char*, RPGrpTexture*, int))(
            *(void (***)())(*(u8**)(p + 0x64) + 0x44))[0x20 / 4])(
            (const char*)(lbl_8038C980 + 0x19B), &tex, 1);
    }
}

/**
 * @brief Initializes the field cloud's render objects
 */
// TODO(fork): 89.5% registers: the table walking pointers and the frame differ;
// the rest is register naming.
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
                pSelf->mpUnk64->mpModel->GetMaterial(lbl_803C5460[index]);

            u8 mode[8];
            fn_801B2CF0(pMaterial, mode);
            mode[4] = 1; // cull front faces
            fn_801B28C8(pMaterial, mode);
        }

        int index = i * 4 + 3;

        pSelf->mpUnk64->mpModel->GetModelAnm()->SetFrame(
            (RPGrpModelAnm::Anm)3, (u16)index, 0.0f);

        RPGrpModelMaterial* pMaterial =
            pSelf->mpUnk64->mpModel->GetMaterial(lbl_803C5460[index]);

        u8 mode[8];
        fn_801B2CF0(pMaterial, mode);
        mode[4] = 2; // cull back faces
        fn_801B28C8(pMaterial, mode);
    }
}


extern "C" f32 lbl_804BDEE4;
extern "C" void fn_80253060(Vec* pOut, void* pArg);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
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
    pShadow->AddModel((RPGrpModel*)((Unk80263878Obj*)pOther->mp2A8)->mUnk04, 1.0f);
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
    pShadow->AddModel((RPGrpModel*)((Unk80263878Obj*)pOther->mp258)->mUnk04, 1.0f);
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
        fn_801BF1CC(&v, pVec, sVec6644);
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
