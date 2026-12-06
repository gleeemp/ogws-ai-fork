#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>

#include <egg/gfxe.h>

// Local types
struct VEC3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8

    VEC3() {}

    VEC3(f32 fx, f32 fy, f32 fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};

struct MTX34 {
    f32 m[3][4]; // at 0x0
};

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
extern "C" void* fn_801C143C(void* pObj);
extern "C" void* fn_801C1444(void* pObj);
extern "C" void Entry__10RPGrpModelFv(void* pModel);
extern "C" void fn_801B28C8(void* pObj, void* pArg);
extern "C" void fn_801B2CF0(void* pObj, void* pArg);
extern "C" void fn_801BEB18(MTX34* pMtx);
extern "C" f32 fn_801BEB1C(f32 value);
extern "C" void fn_801BEC2C(VEC3* pOut);
extern "C" void fn_801BF308(void* pOut, void* pArg1, const VEC3* pVec);
extern "C" void fn_801FFE88(void* pObj, int arg);
extern "C" void fn_801FFE90(void* pObj, void* pArg);
extern "C" void* fn_801FFE98(void* pObj);
extern "C" void fn_801FFCF8(void* pObj, f32 value);
extern "C" void fn_801FFD00(void* pObj);
extern "C" bool Clip__9RPGrpViewCFRCQ34nw4r4math4VEC3f(void* pView,
                                                       const VEC3& rVec,
                                                       f32 value);
extern "C" void Replace__18RPGrpShadowTextureFP10RPGrpModelPCce(
    void* pTexture, void* pModel, const char* pName, char flag);
extern "C" void CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(
    void* pAnm, int arg1, u16 arg2);
extern "C" void* fn_801BEA7C(void* pObj);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);
extern "C" void fn_801BF2E0(void* pDst, void* pParent, const VEC3* pVec);
extern "C" void* GetResTIMG__16RPSysKokeshiIconFv(void* pIcon);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__12RPGrpTextureFPCQ23EGG7ResTIMG(void* pTex,
                                                     const void* pTIMG);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pMgr,
                                                             u8 index);
extern "C" void SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(
    void* pDrawPath, void* pTexture);

// Local classes
struct RPGrpTexture {
    u32 pad[0x10];
};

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
extern "C" u8 lbl_804BDED4;
extern "C" void* spCurrent__13RPGrpRenderer;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" u8 lbl_8038C980[];
extern "C" u8 lbl_803C4018[];
extern "C" u8 lbl_803C5460[];
extern "C" u8 lbl_803C54B8[];
extern "C" u8 lbl_804A6638[];
extern "C" void* spCurrentView__13RPGrpRenderer;

extern "C" const f32 lbl_804C3360;
extern "C" const f32 lbl_804C336C;
extern "C" const f32 lbl_804C3398;
extern "C" const f32 lbl_804C339C;
extern "C" const f32 lbl_804C3370;
extern "C" const f32 lbl_804C3408;
extern "C" const f32 lbl_804C340C;
extern "C" const f32 lbl_804C33A0;
extern "C" const f32 lbl_804C33A4;
extern "C" const f32 lbl_804C33A8;
extern "C" const f32 lbl_804C33AC;
extern "C" const f32 lbl_804C33B0;
extern "C" const f32 lbl_804C33B4;
extern "C" const f32 lbl_804C33B8;
extern "C" const f32 lbl_804C33BC;
extern "C" const f32 lbl_804C33C0;
extern "C" const f32 lbl_804C33C4;
extern "C" const f32 lbl_804C33C8;
extern "C" const f32 lbl_804C33CC;
extern "C" const f32 lbl_804C33D0;
extern "C" const f32 lbl_804C33D4;
extern "C" const f32 lbl_804C33D8;
extern "C" const f32 lbl_804C33DC;
extern "C" const f32 lbl_804C33E0;
extern "C" const f32 lbl_804C33E4;
extern "C" const f32 lbl_804C33E8;
extern "C" const f32 lbl_804C33EC;
extern "C" const f32 lbl_804C33F0;
extern "C" const f32 lbl_804C33F4;
extern "C" const f32 lbl_804C33F8;
extern "C" const f32 lbl_804C33FC;
extern "C" const f32 lbl_804C3400;
extern "C" const f32 lbl_804C3404;
extern "C" const f32 lbl_804BDF08;

// Data (defined in this unit)
extern "C" u8 lbl_803C5480[];

/**
 * @brief Initializes the field cloud's render objects
 */
extern "C" void fn_80257804(void* pSelf) {
    u8* p = (u8*)pSelf;
    *(u8*)(p + 0x5C) = 1;

    void* pObj60 = *(void**)(p + 0x60);
    void (**vt60)() = *(void (***)())pObj60;
    vt60[5]();

    void* pObj64 = *(void**)(p + 0x64);
    void (**vt64)() = *(void (***)())pObj64;
    vt64[5]();

    for (int i = 0; i < 2; i++) {
        u8* pBase = (u8*)((u8*)lbl_803C5460 + i * 0x10);

        for (int j = 1; j <= 3; j++) {
            void* pMgr = *(void**)(p + 0x64);
            void* pAnmMgr = *(void**)((u8*)pMgr + 0x4);
            void* pAnm = *(void**)((u8*)pAnmMgr + 0x2C);
            void (**vtAnm)() = *(void (***)())pAnm;
            ((void (*)(int, u16, f32))vtAnm[0x54 / 4])(3,
                                                      (u16)(j + i * 4 - 1),
                                                      lbl_804C3360);

            void* pObj = *(void**)(p + 0x64);
            void* pAnm2 = *(void**)((u8*)pObj + 0x4);
            void* pMgr2 = *(void**)((u8*)pAnm2 + 0x44);
            void* pArray = *(void**)((u8*)pMgr2 + 0x30);
            int modelIdx = ((int (*)(void*))(
                *(void (***)())((u8*)pMgr2 + 0x64))[0x64 / 4])(pBase);
            void* pModel = *(void**)((u8*)pArray + (u16)modelIdx * 4);

            VEC3 vec;
            fn_801B2CF0(pModel, &vec);
            ((u8*)&vec)[0xC] = 1;
            fn_801B28C8(pModel, &vec);
        }

        void* pMgr = *(void**)(p + 0x64);
        void* pAnmMgr = *(void**)((u8*)pMgr + 0x4);
        void* pAnm = *(void**)((u8*)pAnmMgr + 0x2C);
        void (**vtAnm)() = *(void (***)())pAnm;
        ((void (*)(int, u16, f32))vtAnm[0x54 / 4])(3, (u16)(i + 3),
                                                  lbl_804C3360);

        void* pObj = *(void**)(p + 0x64);
        void* pAnm2 = *(void**)((u8*)pObj + 0x4);
        void* pMgr2 = *(void**)((u8*)pAnm2 + 0x44);
        void* pArray = *(void**)((u8*)pMgr2 + 0x30);
        int modelIdx = ((int (*)(void*))(
            *(void (***)())((u8*)pMgr2 + 0x64))[0x64 / 4])(pBase);
        void* pModel = *(void**)((u8*)pArray + (u16)modelIdx * 4);

        VEC3 vec;
        fn_801B2CF0(pModel, &vec);
        ((u8*)&vec)[0xC] = 2;
        fn_801B28C8(pModel, &vec);
    }
}

/**
 * @brief Initializes the field cloud's pin models
 */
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
        void* pModel =
            *(void**)((u8*)pModelAnm + 0x30 + i * 0x4);
        *(u8*)((u8*)pModel + 0x2C) = lbl_804BDED4;
        *(u8*)((u8*)pModel + 0x2D) = *((u8*)&lbl_804BDED4 + 1);
        *(u8*)((u8*)pModel + 0x2E) = *((u8*)&lbl_804BDED4 + 2);
        *(u8*)((u8*)pModel + 0x2F) = *((u8*)&lbl_804BDED4 + 3);
        *(u32*)((u8*)pModel + 0x0) |= 0x10;
    }

    void* pAnm = *(void**)(p + 0xC);
    void* pAnmBuf = *(void**)((u8*)pAnm + 0x2C);
    CreateBuffer__13RPGrpModelAnmFQ213RPGrpModelAnm3AnmUs(pAnmBuf, 3, 2);

    void (**vt)() = *(void (***)())pAnmBuf;
    ((void (*)(int, int, u16, void*, int))vt[0x10 / 4])(3, 0, (u16)pData,
                                                       lbl_804BDECC, 0);
    ((void (*)(int, int, f32))vt[0x40 / 4])(3, 0, lbl_804C3360);
    ((void (*)(int, int, u16, void*, int))vt[0x10 / 4])(3, 1, (u16)pData,
                                                       lbl_804BDED0, 0);
    ((void (*)(int, int, f32))vt[0x40 / 4])(3, 1, lbl_804C3360);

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
        RPGrpTexture tex;
        __ct__12RPGrpTextureFPCQ23EGG7ResTIMG(&tex, pTIMG);
        ((void (*)(const char*, RPGrpTexture*, int))(
            *(void (***)())(*(u8**)(p + 0x64) + 0x44))[0x20 / 4])(
            (const char*)(lbl_8038C980 + 0x18F), &tex, 1);
    }

    if (*(void**)(p + 0x80) != NULL) {
        void* pTIMG = GetResTIMG__16RPSysKokeshiIconFv(*(void**)(p + 0x80));
        RPGrpTexture tex;
        __ct__12RPGrpTextureFPCQ23EGG7ResTIMG(&tex, pTIMG);
        ((void (*)(const char*, RPGrpTexture*, int))(
            *(void (***)())(*(u8**)(p + 0x64) + 0x44))[0x20 / 4])(
            (const char*)(lbl_8038C980 + 0x19B), &tex, 1);
    }
}

/**
 * @brief Creates the field cloud's shadow textures
 */
extern "C" void fn_80257F30(void* pSelf) {
    u8* p = (u8*)pSelf;
    fn_8026E838(pSelf);
    void* pDrawPath = GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);

    u8* pConfig = lbl_803C4018;
    for (int i = 0; i < 2; i++) {
        EGG::ShadowTexture* pTexture = new EGG::ShadowTexture(0x80, 1, 4);
        *(void**)((u8*)pTexture + 0x14) = pConfig;
        *(void**)(p + 0x50 + i * 4) = pTexture;

        ((void (*)(void*))(*(void (***)())((u8*)pTexture + 0x14))[0x18 / 4])(pTexture);

        *(u16*)((u8*)pTexture + 0x70) |= 2;
        *(u8*)((u8*)pTexture + 0x72) = 0x78;
        *(f32*)((u8*)pTexture + 0x78) = lbl_804C3398;
        *(f32*)((u8*)pTexture + 0x7C) = lbl_804C3370;
        *(f32*)((u8*)pTexture + 0x80) = lbl_804C3360;

        SetTexture__26RPGrpDrawPathShadowTextureFP18RPGrpShadowTexture(
            *(void**)((u8*)pDrawPath + 0x1C), pTexture);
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
 * @brief Destructor
 */
extern "C" void* fn_802580CC(void* pObj, int freeFlag) DECOMP_DONT_INLINE;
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

extern "C" u8* fn_80258134(u8* pSelf) {
    u8* p = (u8*)pSelf;
    fn_8026E8BC(pSelf);
    fn_801C1908(p + 0x8);

    *(void**)p = lbl_803C5480;
    *(void**)(p + 0x8) = lbl_803C5480 + 0x14;

    *(void**)(p + 0x4C) = 0;
    *(f32*)(p + 0x58) = lbl_804C339C;
    *(u8*)(p + 0x5C) = 0;
    *(void**)(p + 0x60) = 0;
    *(void**)(p + 0x64) = 0;
    *(void**)(p + 0x68) = 0;
    *(f32*)(p + 0x10) = lbl_804C336C;
    *(f32*)(p + 0x14) = lbl_804C336C;
    *(f32*)(p + 0x18) = lbl_804C336C;

    fn_801BEB18((MTX34*)(p + 0x1C));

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
        *(f32*)(q + 0x70) = lbl_804C3360;
        *(f32*)(q + 0x6C) = lbl_804C3360;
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

/**
 * @brief Static initializer for the field cloud's global objects
 */
extern "C" void fn_80258294(void) {
    u8* pBase = lbl_804A6638;
    VEC3 vec;

    vec.x = lbl_804C33A0;
    vec.y = lbl_804C3360;
    vec.z = lbl_804C33A0;
    fn_801BF308(pBase + 0x24, pBase + 0xC, &vec);
    __register_global_object(pBase + 0x24, (void*)fn_801BEA7C, pBase + 0x18);
}

/**
 * @brief Destructor thunk
 */
extern "C" void* fn_80258760(void* pObj, int freeFlag) {
    return fn_802580CC((u8*)pObj - 0x8, freeFlag);
}

/**
 * @brief Enters a model
 */
extern "C" void fn_80258768(void* pSelf) {
    u8* p = (u8*)pSelf;
    Entry__10RPGrpModelFv(fn_801C143C(*(void**)(p + 0x40)));
}

/**
 * @brief Enters a model
 */
extern "C" void fn_80258790(void* pSelf) {
    u8* p = (u8*)pSelf;
    Entry__10RPGrpModelFv(fn_801C1444(*(void**)(p + 0x40)));
}

/**
 * @brief Enters the field cloud's models
 */
extern "C" void fn_802587B8(void* pSelf) {
    u8* p = (u8*)pSelf;
    void* pModelSet = *(void**)(p + 0x40);
    void* pModelA = *(void**)((u8*)pModelSet + 0xA4);
    void* pModelB = *(void**)((u8*)pModelSet + 0xA8);

    Entry__10RPGrpModelFv(pModelB);
    Entry__10RPGrpModelFv(pModelA);
}

/**
 * @brief Empty stub
 */
extern "C" void fn_802587F4(void) {}

/**
 * @brief Empty stub
 */
extern "C" void fn_802587F8(void) {}

/**
 * @brief Gets a state id
 */
extern "C" void fn_802587FC(void* pSelf, u16* pOut) {
    if (*(u32*)((u8*)pSelf + 0x104) == 0) {
        *pOut = 6;
    } else {
        *pOut = 7;
    }
}

/**
 * @brief Plays a sound
 */
extern "C" void fn_80258820(void* pSelf) {
    fn_801FFE88(*(void**)((u8*)pSelf + 0x44), 0);
}

/**
 * @brief Plays a sound
 */
extern "C" void fn_8025882C(void* pSelf) {
    fn_801FFE88(*(void**)((u8*)pSelf + 0x44), 5);
}

/**
 * @brief Creates the field cloud's audio object
 */
extern "C" void fn_80258838(void* pSelf) {
    u8* p = (u8*)pSelf;

    void* pObj = ::operator new(0x14);
    if (pObj != NULL) {
        pObj = fn_801FFE98(pObj);
    }
    *(void**)(p + 0x44) = pObj;

    fn_801FFE90(pObj, *(void**)((u8*)*(void**)(p + 0x40) + 0xA4));

    f32 value = fn_801BEB1C(lbl_804C3408);
    fn_801FFCF8(*(void**)(p + 0x44), lbl_804C3408 + value);
}

/**
 * @brief Empty stub
 */
extern "C" void fn_8025889C(void) {}

/**
 * @brief Writes a scaled vector into a matrix column
 */
extern "C" void fn_802588A0(void* pSelf, MTX34* pMtx, int column) {
    u8* p = (u8*)pSelf;

    if (*(u8*)(p + 0xF5) != 0) {
        VEC3 vec;
        fn_801BEC2C(&vec);

        vec.x *= lbl_804C340C;
        vec.y *= lbl_804C340C;
        vec.z *= lbl_804C340C;

        pMtx->m[0][column] = vec.x;
        pMtx->m[1][column] = vec.y;
        pMtx->m[2][column] = vec.z;
    }
}

/**
 * @brief Writes a rotation into the field cloud's matrix
 */
extern "C" void fn_8025892C(void* pSelf, void* pArg) {
    u8* p = (u8*)pSelf;

    VEC3 vec;
    fn_801BF308(&vec, pArg, (const VEC3*)(p + 0x70));

    *(f32*)(p + 0x88) = vec.x;
    *(f32*)(p + 0x98) = vec.y;
    *(f32*)(p + 0xA8) = vec.z;
}

/**
 * @brief Gets the field cloud's position delta
 */
extern "C" void fn_80258978(VEC3* pOut, void* pSelf) {
    u8* p = (u8*)pSelf;

    f32 x = *(f32*)(p + 0x88);
    pOut->x = x;
    f32 y = *(f32*)(p + 0x98);
    pOut->y = y;
    f32 z = *(f32*)(p + 0xA8);
    pOut->z = z;

    pOut->x -= *(f32*)(p + 0x70);
    pOut->y -= *(f32*)(p + 0x74);
    pOut->z -= *(f32*)(p + 0x78);
}

/**
 * @brief Sets a field cloud field
 */
extern "C" void fn_802589B8(void* pSelf, void* pValue) {
    *(void**)((u8*)pSelf + 0x50) = pValue;
}

/**
 * @brief Sets a field cloud field
 */
extern "C" void fn_802589C0(void* pSelf, void* pValue) {
    *(void**)((u8*)pSelf + 0x6C) = pValue;
}

/**
 * @brief Clips the field cloud and updates its shadow flags
 */
extern "C" void fn_802589C8(void* pSelf) {
    u8* p = (u8*)pSelf;

    VEC3 pos(*(f32*)(p + 0x88), *(f32*)(p + 0x98), *(f32*)(p + 0xA8));

    if (Clip__9RPGrpViewCFRCQ34nw4r4math4VEC3f(spCurrentView__13RPGrpRenderer,
                                              pos, lbl_804BDF08)) {
        u8* pModelA = *(u8**)((u8*)*(void**)(p + 0x40) + 0xA4);
        *(u16*)(pModelA + 0x8) &= ~1;
        u8* pModelB = *(u8**)((u8*)*(void**)(p + 0x40) + 0xA8);
        *(u16*)(pModelB + 0x8) &= ~1;
    } else {
        u8* pModelA = *(u8**)((u8*)*(void**)(p + 0x40) + 0xA4);
        *(u16*)(pModelA + 0x8) |= 1;
        u8* pModelB = *(u8**)((u8*)*(void**)(p + 0x40) + 0xA8);
        *(u16*)(pModelB + 0x8) |= 1;
    }
}

/**
 * @brief Stops the field cloud's audio object
 */
extern "C" void fn_80258A74(void* pSelf) {
    u8* p = (u8*)pSelf;

    if (*(void**)(p + 0x44) != NULL && *(u8*)(p + 0x154) != 0) {
        fn_801FFD00(*(void**)(p + 0x44));
        *(u8*)(p + 0x154) = 0;
    }
}
