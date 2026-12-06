#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpModelMisc.h>
#include <decomp/decomp.h>

// String table shared by every assert in the EGG binary headers.
extern "C" char lbl_8038DA40[];

// Out-of-line copy of the inline template member the unit's caller uses.
// The body is EGG::IBinary<T>::SetBinary with the assert strings taken from
// the shared table, as retail does.
template <>
void EGG::IBinary<RPGrpModelMisc>::SetBinary(const void* bin) DECOMP_DONT_INLINE {
    if (bin == NULL) {
        system_halt(lbl_8038DA40 + 0x9f, 0x56, lbl_8038DA40 + 0xac);
    }
    Bin* pBinary = (Bin*)bin;

    if (!(GetBinaryType()[0] == pBinary->magic[0]
                && GetBinaryType()[1] == pBinary->magic[1]
                && GetBinaryType()[2] == pBinary->magic[2]
                && GetBinaryType()[3] == pBinary->magic[3])) {
        system_halt(lbl_8038DA40 + 0x9f, 0x5d, lbl_8038DA40 + 0xb0);
    }

    SetBinaryInner(*pBinary);
}

// Declaration-only: forces this unit to emit the out-of-line
// EGG::IBinary<RPGrpModelMisc>::SetBinary instantiation its caller uses.
void (EGG::IBinary<RPGrpModelMisc>::*spSetBinary)(const void*) = &EGG::IBinary<RPGrpModelMisc>::SetBinary;

// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_80283AD8(void* pObj);
extern "C" void fn_80283ACC(void* pObj);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_802839F4(void* pObj);
extern "C" void fn_80283AA4(void* pObj);
extern "C" s32 fn_80284BC4(u8* pObj);
extern "C" s32 fn_80284D38(u8* pObj);
extern "C" void fn_80284D88(u8* pObj);
extern "C" void fn_80284F4C(u8* pObj);
extern "C" void* fn_8028533C(void* pObj, int size);

// Extern Data
extern f32 lbl_804C3D60;
extern f32 lbl_804C3D70;
extern f32 lbl_804C3D74;
extern f32 lbl_804BE644;
extern f32 lbl_804C3D7C;
extern u32 lbl_804BE664;
extern f32 lbl_804C3D78;
extern u32 lbl_804BE640;
extern u32 lbl_803C7100[];
extern u32 lbl_803C7130[];
extern void* lbl_804BF840;

extern "C" void fn_801C46AC(void* pObj);
extern "C" int fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_801BFE0C(void* pObj, int arg);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void __ptmf_scall(void* pThis, void* pPmf);
extern "C" u8* fn_80285398(u8* pObj);

class RPGrpCamera {
public:
    void CalcMatrix();
};

struct RPSportsInner {
    virtual void v0();
};

struct RPSportsCallback {
    u8 pad_0[0x8];
    void (*mpFn)(void*, int); // at 0x8
};

struct RPSportsOuter {
    u8 pad_0[0x4];
    RPSportsInner* mpObj;           // at 0x4
    void (RPSportsInner::*mpPmf)();  // at 0x8
    void (RPSportsInner::*mpPmf2)(); // at 0x14
};

//! @brief Dummy object used to read virtual function tables like the original
struct RPSportsVObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

struct RPBsbEnvironment {
    u32 unk00;      // at 0x00
    u8 pad04[0x10]; // at 0x04
    u32 unk14;      // at 0x14
    u32 unk18;      // at 0x18
    f32 unk1C;      // at 0x1C
    u32 unk20;      // at 0x20
    u8 pad24[0x8];  // at 0x24
    f32 unk2C;      // at 0x2C
};

extern "C" RPBsbEnvironment* fn_80283D90(RPBsbEnvironment* pObj) {
    fn_801C46AC(pObj);
    f32 value = lbl_804C3D60;
    pObj->unk00 = (u32)lbl_803C7100;
    pObj->unk2C = value;
    return pObj;
}

extern "C" void fn_80283EB4(void* pObj) {
    ((RPSportsVObj*)pObj)->v3();
    if (fn_801BFD0C(pObj) == 0) {
        *(u32*)((u8*)pObj + 0x20) = lbl_804BE640;
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

extern "C" void* fn_80283F34(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" RPBsbEnvironment* fn_80283F8C(RPBsbEnvironment* pObj) {
    fn_801BFE4C(pObj);
    f32 value = lbl_804C3D74;
    pObj->unk14 = 0;
    pObj->unk00 = (u32)lbl_803C7130;
    pObj->unk18 = 0;
    pObj->unk1C = value;
    pObj->unk20 = 0;
    return pObj;
}



extern "C" void fn_80284870(u8* pDst, u8* pSrc) {
    *(u8*)(pDst + 0x14) = 0;
    *(u32*)(pDst + 0x0) = 0;
    *(u32*)(pDst + 0x8) = 0;
    *(u8*)(pDst + 0x10) = 0;
    *(u8*)(pDst + 0x12) = 0;
    *(u32*)(pDst + 0x4) = 0;
    *(u32*)(pDst + 0xc) = 0;
    *(u8*)(pDst + 0x11) = 0;
    *(u8*)(pDst + 0x13) = 0;

    *(u32*)(pDst + 0x0) = *(u32*)(pSrc + 0xb0);
    *(u32*)(pDst + 0x8) = *(u32*)(pSrc + 0xb8);
    *(u32*)(pDst + 0x4) = *(u32*)(pSrc + 0xb4);
    *(u32*)(pDst + 0xc) = *(u32*)(pSrc + 0xbc);

    *(u8*)(pDst + 0x10) = 2;
    *(u8*)(pDst + 0x12) = 3;
    *(u8*)(pDst + 0x11) = 0;
    *(u8*)(pDst + 0x13) = 1;
    *(u8*)(pDst + 0x14) = 5;
}

struct RPBsbVTable {
    u8 pad_0[0xc];
    void (*mpFn)(void*); // at 0xC
};



extern "C" void* fn_8028533C(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801BFE0C((u8*)pObj + 0x2c, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802855F4(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}



struct RPBsbCallbackBase {
    u8 pad_0[0x28];
};

struct RPBsbCallback : RPBsbCallbackBase {
    virtual void v0(s32);
};

extern "C" void fn_80285634() {
    RPBsbCallback* pObj = (RPBsbCallback*)lbl_804BF840;
    if (pObj != NULL) {
        pObj->v0(1);
    }
    lbl_804BF840 = NULL;
}

extern "C" void fn_80285678() {
    u8* pObj = (u8*)::operator new(0xd4);
    if (pObj != NULL) {
        pObj = fn_80285398(pObj);
    }
    lbl_804BF840 = pObj;
}

extern "C" void fn_802856AC(RPSportsOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

extern "C" void fn_802856DC(RPSportsOuter* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

extern "C" void fn_80283DD4(void* pObj) {
    fn_801BFD20(pObj);
}

extern "C" s32 fn_80283DD8() {
    return 0;
}


extern "C" void fn_80283E98(u8* pObj) {
    *(u32*)(pObj + 0x18) = 2;
}

extern "C" void fn_80283EA4(u8* pObj) {
    fn_802839F4(*(void**)(pObj + 0x14));
}

extern "C" void fn_80283EAC(u8* pObj) {
    fn_80283AA4(*(void**)(pObj + 0x14));
}

extern "C" void fn_80283F14(u8* pObj) {
    f32 f = lbl_804C3D74;
    *(u32*)(pObj + 0x18) = 0;
    *(u32*)(pObj + 0x20) = 0;
    *(f32*)(pObj + 0x1c) = f;
}

extern "C" void fn_80283F2C() {}

extern "C" void fn_80283F30() {}

extern "C" void fn_80284860() {}

extern "C" void fn_80284864() {}

extern "C" void fn_80284868(void* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x40);
}

extern "C" void fn_80284BBC(u8* pObj) {
    fn_801BFD20(pObj + 0x2c);
}

extern "C" void fn_80284D84(void* pObj) {
    fn_801C4914(pObj);
}

extern "C" void fn_80285838(u8* pObj) {
    void (*fn)(u8*) = fn_80284BBC;
    fn(pObj - 0x2c);
}

extern "C" void fn_80285840(u8* pObj) {
    fn_80284BC4(pObj - 0x2c);
}

extern "C" void fn_80285848(u8* pObj) {
    s32 (*fn)(u8*) = fn_80284D38;
    fn(pObj - 0x2c);
}

extern "C" void fn_80285850(u8* pObj) {
    fn_80284D84(pObj - 0x2c);
}

extern "C" void fn_80285858(u8* pObj) {
    fn_80284D88(pObj - 0x2c);
}

extern "C" void fn_80285860(u8* pObj) {
    fn_80284F4C(pObj - 0x2c);
}

extern "C" void fn_80285868(u8* pObj) {
    void (*fn)(u8*) = (void (*)(u8*))fn_8028533C;
    fn(pObj - 0x2c);
}

// Extern Data
extern f32 lbl_804BE644;
extern f32 lbl_804C3D70;
extern void* spCurrent__13RPGrpRenderer;



extern "C" void fn_80283FE0(void* pObj, int arg2, int arg3) {
    (void)pObj;
    u8* pRenderer = (u8*)spCurrent__13RPGrpRenderer;
    if (arg2 != 0) {
        *(u16*)(*(u32*)(pRenderer + 0x1c) + 0x4) |= 1;
        *(u16*)(*(u32*)(pRenderer + 0x20) + 0x4) |= 1;
    } else {
        *(u16*)(*(u32*)(pRenderer + 0x1c) + 0x4) &= ~1;
        *(u16*)(*(u32*)(pRenderer + 0x20) + 0x4) &= ~1;
    }
    if (arg3 != 0) {
        *(u16*)(*(u32*)(pRenderer + 0x14) + 0x4) |= 1;
        *(u16*)(*(u32*)(pRenderer + 0x18) + 0x4) &= ~1;
    } else {
        *(u16*)(*(u32*)(pRenderer + 0x14) + 0x4) &= ~1;
        *(u16*)(*(u32*)(pRenderer + 0x18) + 0x4) &= ~1;
    }
}


// Extern Data
extern void* spCurrent__17RPGrpModelManager;
extern void* spCurrent__20RPGrpModelResManager;
extern void* spInstance__19RPSysKokeshiManager;
extern void* lbl_804BF698;
extern u32 lbl_804BE65C;
extern u32 lbl_804BE64C;
extern u32 lbl_804BE650;
extern u32 lbl_804BE654;
extern u32 lbl_804BE658;
extern char lbl_803979AC[];
extern char lbl_80397998[];
extern f32 lbl_804C3D90;
extern f32 lbl_804C3D94;

extern "C" void* fn_801ADE90(void* pObj, int arg);
extern "C" void* fn_801ADE80(void* pObj, int arg);
extern "C" void* fn_801C15D4(void* pObj, u32 id, int arg);
extern "C" u32 CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(void* pObj, int type, void* pArg, u32 size);
extern "C" void* LoadScnLight__17RPGrpLightManagerFUsPCcfUl(void* pObj, u16 arg1, const char* pName, f32 arg3, u32 arg4);
extern "C" void LoadScnFog__15RPGrpFogManagerFUsPCcf(void* pObj, u16 arg1, const char* pName, f32 arg3);
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 arg);
extern "C" void fn_801DABE8(void* pObj, void* pArg);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj, u8 arg);
extern "C" void fn_801DAABC(void* pObj, void* pArg);
extern "C" void fn_802328F4(void* pObj, void* pArg);
extern "C" void CalcDirDist__Q23EGG11LightObjectFv(void* pObj);




// Extern Data
extern u8 lbl_804BF615;
extern u32 lbl_804BDC0C;
extern void* spCurrentView__13RPGrpRenderer;
extern u8 lbl_804A4830[];

struct RPBsbVObj8 {
    u8 pad[8];
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(); // at 0x10
};



// Extern Data
extern f64 lbl_804C3D80;
extern f64 lbl_804C3D88;
extern u16 sTVModeWidths__Q23EGG6Screen[];
extern u16 sTVModeHeights__Q23EGG6Screen[];
extern u32 sTVMode__Q23EGG6Screen;
extern void __ct__11RPGrpCameraFv(void* pObj);
extern void __ct__Q23EGG6ScreenFv(void* pObj);
extern void fn_801AE1B4(void* pObj, int a1, int a2, int a3, int a4, int a5);
extern void fn_801C4994();
extern void fn_801BFE4C(void* pObj);
extern void* lbl_803C7158;
extern void* lbl_803C71A0;
extern void* lbl_803C7210;
extern void* __ptmf_null;

struct BsbBase0x28 {
    u8 pad[0x28];
};

struct BsbObj84D38 : BsbBase0x28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

extern "C" s32 fn_80284D38(u8* pObj) {
    ((BsbObj84D38*)pObj)->v1();
    ((RPGrpCamera*)*(void**)(pObj + 0xb0))->CalcMatrix();
    ((RPGrpCamera*)*(void**)(pObj + 0xb4))->CalcMatrix();
    return 0;
}


extern "C" s32 fn_80284BC4(u8* pObj) {
    u8 kind = lbl_804BF615;
    u8* pView = (u8*)spCurrentView__13RPGrpRenderer;
    s32 mode = lbl_804BDC0C;
    u8* pPath = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(spCurrent__17RPGrpModelManager, 0);
    u8* pTbl = lbl_804A4830;
    if (kind == pTbl[0x10]) {
        switch (mode) {
        case 1:
            if (pObj[0xac] != 0) {
                ((RPBsbVObj8*)*(void**)(pPath + 0x2c))->v1();
                ((RPBsbVObj8*)*(void**)(pPath + 0x1c))->v1();
                ((RPBsbVObj8*)*(void**)(pPath + 0x24))->v1();
                *(u16*)(pView + 4) |= 0x220;
            } else {
                ((RPBsbVObj8*)*(void**)(pPath + 0x2c))->v2();
                ((RPBsbVObj8*)*(void**)(pPath + 0x1c))->v2();
                ((RPBsbVObj8*)*(void**)(pPath + 0x24))->v2();
                *(u16*)(pView + 4) &= ~0x20;
                *(u16*)(pView + 4) &= ~0x200;
            }
            break;
        }
    } else if (kind == pTbl[0x11]) {
        switch (mode) {
        case 1:
            ((RPBsbVObj8*)*(void**)(pPath + 0x2c))->v2();
            ((RPBsbVObj8*)*(void**)(pPath + 0x1c))->v2();
            ((RPBsbVObj8*)*(void**)(pPath + 0x24))->v2();
            *(u16*)(pView + 4) &= ~0x20;
            *(u16*)(pView + 4) &= ~0x200;
            break;
        }
    }
    return 0;
}

extern "C" void fn_80284D88(u8* pObj) {
    (void)pObj;
    u8* pNameMgr = (u8*)lbl_804BF698;
    u8* pModelMgr = (u8*)spCurrent__17RPGrpModelManager;
    u8* pResMgr = (u8*)spCurrent__20RPGrpModelResManager;
    u8* pModel = (u8*)fn_801ADE90(pModelMgr, 0);
    void* pName = fn_801C15D4(pNameMgr, lbl_804BE65C, 0);
    u32 data = CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(pResMgr, 0xc, pName, 0);
    LoadScnLight__17RPGrpLightManagerFUsPCcfUl(pModel, (u16)data, (const char*)lbl_8038DA40 + 0x96, lbl_804C3D7C, -1);
    LoadScnFog__15RPGrpFogManagerFUsPCcf(fn_801ADE80(pModelMgr, 0), (u16)data, (const char*)&lbl_8038DA40[0x96], lbl_804C3D7C);
    CreateLightTexture__19RPSysKokeshiManagerFUc(0);
    *(u8*)((u8*)spInstance__19RPSysKokeshiManager + 0x34) = 0x10;
    fn_801DABE8(pModel, fn_801C15D4(pNameMgr, lbl_804BE64C, 0));
    void* pName2 = fn_801C15D4(pNameMgr, lbl_804BE650, 0);
    u8* pPath = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(pModelMgr, 0);
    fn_801DAABC(*(void**)(*(u8**)(pPath + 0x18) + 0xc), pName2);
    f32 vec[3];
    vec[0] = lbl_804C3D90;
    vec[1] = lbl_804C3D94;
    vec[2] = lbl_804C3D7C;
    if (*(u16*)(pModel + 0x4) == 0) {
        system_halt(lbl_803979AC, 0xa6, lbl_80397998);
    }
    u8* pLight = (u8*)*(void**)(*(void**)(pModel + 0xc));
    *(f32*)(pLight + 0x14) = vec[0];
    *(f32*)(pLight + 0x18) = vec[1];
    *(f32*)(pLight + 0x1c) = vec[2];
    CalcDirDist__Q23EGG11LightObjectFv(pLight);
    pName2 = fn_801C15D4(pNameMgr, lbl_804BE654, 0);
    pPath = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(pModelMgr, 0);
    fn_802328F4(*(u8**)(*(u8**)(pPath + 0x2c) + 0x10) + 0x7c, pName2);
    pName2 = *(void**)(pModelMgr + 0x34);
    ((RPGrpModelMisc*)pName2)->SetBinary(fn_801C15D4(pNameMgr, lbl_804BE658, 0));
}
