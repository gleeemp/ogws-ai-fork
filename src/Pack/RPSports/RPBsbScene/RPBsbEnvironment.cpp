#include <Pack/types_pack.h>
#include <egg/gfxe/eggScreen.h>
#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>
#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathSV.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpFogManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelMisc.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <decomp/decomp.h>
#include <Pack/RPUtility/RPUtlObject.h>

// String table shared by every assert in the EGG binary headers.
extern "C" char lbl_8038DA40[];

// Forward declarations
class RPBsbEnvironment;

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


// Extern Functions
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_80283AD8(void* pObj);
extern "C" void fn_80283ACC(void* pObj);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_802839F4(void* pObj);
extern "C" void fn_80283AA4(void* pObj);
extern "C" s32 fn_80284BC4(RPBsbEnvironment* pObj);
extern "C" s32 fn_80284D38(RPBsbEnvironment* pObj);
extern "C" void fn_80284D88(RPBsbEnvironment* pObj);
extern "C" void fn_80284F4C(RPBsbEnvironment* pObj);
extern "C" void fn_801AE1B4(void* pMgr, int a, int b, int c, int d, int e);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpScreen* pScreen);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                           RPGrpCamera* pCamera, RPGrpScreen* pScreen);

// Extern Data
extern GXColor lbl_804BE648;
extern f32 lbl_804C3D60;
extern f32 lbl_804C3D70;
extern f32 lbl_804C3D74;
extern f32 lbl_804BE644;
extern f32 lbl_804C3D7C;
extern f32 lbl_804BE664;
extern f32 lbl_804C3D78;
u32 lbl_804BE640 = 10;
extern u32 lbl_803C7100[];
extern u32 lbl_803C7130[];
extern RPBsbEnvironment* lbl_804BF840;

extern "C" void fn_801C46AC(void* pObj);
extern "C" int fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_801BFE4C(void* pObj);
extern "C" void __ptmf_scall(void* pThis, void* pPmf);
extern "C" u8* fn_80285398(u8* pObj);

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

/**
 * @brief Object with a vtable at 0 built by this unit
 *
 * TODO(fork): placeholder name. fn_80283D90 builds the scene whose vtable is
 * lbl_803C7100 and fn_80283F8C the hit checker whose vtable is lbl_803C7130,
 * so this view only carries the fields both constructors write.
 */
struct RPBsbEnvObject {
    u32 unk00;      // at 0x00
    u8 pad04[0x10]; // at 0x04
    u32 unk14;      // at 0x14
    u32 unk18;      // at 0x18
    f32 unk1C;      // at 0x1C
    u32 unk20;      // at 0x20
    u8 pad24[0x8];  // at 0x24
    f32 unk2C;      // at 0x2C
};

extern "C" RPBsbEnvObject* fn_80283D90(RPBsbEnvObject* pObj) {
    fn_801C46AC(pObj);
    f32 value = lbl_804C3D60;
    pObj->unk00 = (u32)lbl_803C7100;
    pObj->unk2C = value;
    return pObj;
}

extern "C" void fn_80283EB4(RPBsbAreaHitChecker* pObj) {
    pObj->unk14();
    if (fn_801BFD0C(pObj) == 0) {
        pObj->mUnk20 = lbl_804BE640;
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80283F34 : public Unk803C17F8 {
public:
    virtual ~Unk80283F34(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80283F34::~Unk80283F34() {}

extern "C" RPBsbEnvObject* fn_80283F8C(RPBsbEnvObject* pObj) {
    fn_801BFE4C(pObj);
    f32 value = lbl_804C3D74;
    pObj->unk14 = 0;
    pObj->unk00 = (u32)lbl_803C7130;
    pObj->unk18 = 0;
    pObj->unk1C = value;
    pObj->unk20 = 0;
    return pObj;
}



/**
 * @brief Render targets of the environment and their order
 *
 * TODO(fork): placeholder name; no symbol in the binary names this type. The
 * four pointers are the two cameras and the two screens the environment holds,
 * and the bytes are indices into them.
 */
struct RPBsbRenderTargets {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    u8 unk10;  // at 0x10
    u8 unk11;  // at 0x11
    u8 unk12;  // at 0x12
    u8 unk13;  // at 0x13
    u8 unk14;  // at 0x14
};

/**
 * @brief Object the render targets are copied out of
 *
 * TODO(fork): placeholder name; only the four words at 0xb0..0xbc are read.
 */
struct RPBsbRenderSource {
    char unk00[0xb0]; // at 0x0
    u32 unkB0;        // at 0xb0
    u32 unkB4;        // at 0xb4
    u32 unkB8;        // at 0xb8
    u32 unkBC;        // at 0xbc
};

extern "C" void fn_80284870(RPBsbRenderTargets* pDst,
                           RPBsbRenderSource* pSrc) {
    pDst->unk14 = 0;
    pDst->unk00 = 0;
    pDst->unk08 = 0;
    pDst->unk10 = 0;
    pDst->unk12 = 0;
    pDst->unk04 = 0;
    pDst->unk0C = 0;
    pDst->unk11 = 0;
    pDst->unk13 = 0;

    pDst->unk00 = pSrc->unkB0;
    pDst->unk08 = pSrc->unkB8;
    pDst->unk04 = pSrc->unkB4;
    pDst->unk0C = pSrc->unkBC;

    pDst->unk10 = 2;
    pDst->unk12 = 3;
    pDst->unk11 = 0;
    pDst->unk13 = 1;
    pDst->unk14 = 5;
}

struct RPBsbVTable {
    u8 pad_0[0xc];
    void (*mpFn)(void*); // at 0xC
};



/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8028533C : public Unk801C4994, public Unk803C17F8 {
public:
    virtual ~Unk8028533C(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8028533C::~Unk8028533C() {}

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
    delete lbl_804BF840;
    lbl_804BF840 = NULL;
}

extern "C" void fn_80285678() {
    u8* pObj = (u8*)::operator new(0xd4);
    if (pObj != NULL) {
        pObj = fn_80285398(pObj);
    }
    lbl_804BF840 = (RPBsbEnvironment*)pObj;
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


extern "C" void fn_80283E98(RPBsbAreaHitChecker* pObj) {
    pObj->mUnk18 = 2;
}

extern "C" void fn_80283EA4(RPBsbAreaHitChecker* pObj) {
    fn_802839F4(pObj->mpUnk14);
}

extern "C" void fn_80283EAC(RPBsbAreaHitChecker* pObj) {
    fn_80283AA4(pObj->mpUnk14);
}

extern "C" void fn_80283F14(RPBsbAreaHitChecker* pObj) {
    f32 f = lbl_804C3D74;
    pObj->mUnk18 = 0;
    pObj->mUnk20 = 0;
    pObj->mUnk1C = f;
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

// fn_80285850 below branches here; retail does not inline the body into it.
extern "C" void fn_80284D84(void* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_80284D84(void* pObj) {
    fn_801C4914(pObj);
}

extern "C" void fn_80285838(u8* pObj) {
    void (*fn)(u8*) = fn_80284BBC;
    fn(pObj - 0x2c);
}

extern "C" void fn_80285840(u8* pObj) {
    fn_80284BC4((RPBsbEnvironment*)(pObj - 0x2c));
}

extern "C" void fn_80285848(u8* pObj) {
    s32 (*fn)(RPBsbEnvironment*) = fn_80284D38;
    fn((RPBsbEnvironment*)(pObj - 0x2c));
}

extern "C" void fn_80285850(u8* pObj) {
    fn_80284D84(pObj - 0x2c);
}

extern "C" void fn_80285858(u8* pObj) {
    fn_80284D88((RPBsbEnvironment*)(pObj - 0x2c));
}

extern "C" void fn_80285860(u8* pObj) {
    fn_80284F4C((RPBsbEnvironment*)(pObj - 0x2c));
}

// Extern Data
extern f32 lbl_804BE644;
extern f32 lbl_804C3D70;

extern "C" void fn_80283FE0(void* pObj, int arg2, int arg3) {
    (void)pObj;
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    if (arg2 != 0) {
        pRenderer->GetView(2)->SetSysCalc(true);
        pRenderer->GetView(3)->SetSysCalc(true);
    } else {
        pRenderer->GetView(2)->SetSysCalc(false);
        pRenderer->GetView(3)->SetSysCalc(false);
    }
    if (arg3 != 0) {
        pRenderer->GetView(0)->SetSysCalc(true);
        pRenderer->GetView(1)->SetSysCalc(false);
    } else {
        pRenderer->GetView(0)->SetSysCalc(false);
        pRenderer->GetView(1)->SetSysCalc(false);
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
extern RPGrpView* spCurrentView__13RPGrpRenderer;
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
extern void fn_801AE1B4(void* pObj, int a1, int a2, int a3, int a4, int a5);
extern "C" void fn_801C4994(void* pObj);
extern "C" void fn_801BFE4C(void* pObj);
typedef void (RPBsbEnvironment::*RPBsbCallbackFn)();
extern u8 lbl_803C71A0[];
extern u8 lbl_803C7210[];
extern RPBsbCallbackFn __ptmf_null;

struct BsbBase0x28 {
    u8 pad[0x28];
};

struct BsbObj84D38 : BsbBase0x28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

extern "C" s32 fn_80284D38(RPBsbEnvironment* pObj) {
    pObj->unk0C();
    pObj->mpCamera0->CalcMatrix();
    pObj->mpCamera1->CalcMatrix();
    return 0;
}


extern "C" s32 fn_80284BC4(RPBsbEnvironment* pObj) {
    u8 kind = lbl_804BF615;
    RPGrpView* pView = spCurrentView__13RPGrpRenderer;
    s32 mode = lbl_804BDC0C;
    RPGrpDrawPathManager* pPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    u8* pTbl = lbl_804A4830;
    if (kind == pTbl[0x10]) {
        switch (mode) {
        case 1:
            if (pObj->mUnkAC != 0) {
                pPath->GetDrawPathBloom()->On();
                pPath->GetDrawPathShadowTexture()->On();
                pPath->GetDrawPathSV()->On();
                pView->EnableFlags(0x220);
            } else {
                pPath->GetDrawPathBloom()->Off();
                pPath->GetDrawPathShadowTexture()->Off();
                pPath->GetDrawPathSV()->Off();
                pView->DisableFlags(0x20);
                pView->DisableFlags(0x200);
            }
            break;
        }
    } else if (kind == pTbl[0x11]) {
        switch (mode) {
        case 1:
            pPath->GetDrawPathBloom()->Off();
            pPath->GetDrawPathShadowTexture()->Off();
            pPath->GetDrawPathSV()->Off();
            pView->DisableFlags(0x20);
            pView->DisableFlags(0x200);
            break;
        }
    }
    return 0;
}

extern "C" void fn_80284D88(RPBsbEnvironment* pObj) {
    (void)pObj;
    u8* pNameMgr = (u8*)lbl_804BF698;
    u8* pModelMgr = (u8*)RPGrpModelManager::GetCurrent();
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    u8* pModel = (u8*)fn_801ADE90(pModelMgr, 0);
    void* pName = fn_801C15D4(pNameMgr, lbl_804BE65C, 0);
    RPGrpHandle data = pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pName, 0);
    ((RPGrpLightManager*)pModel)->LoadScnLight(data, (const char*)lbl_8038DA40 + 0x96, lbl_804C3D7C, -1);
    ((RPGrpFogManager*)fn_801ADE80(pModelMgr, 0))->LoadScnFog(data, (const char*)&lbl_8038DA40[0x96], lbl_804C3D7C);
    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x10);
    fn_801DABE8(pModel, fn_801C15D4(pNameMgr, lbl_804BE64C, 0));
    void* pName2 = fn_801C15D4(pNameMgr, lbl_804BE650, 0);
    RPGrpDrawPathManager* pPath = ((RPGrpModelManager*)pModelMgr)->GetDrawPathManager(0);
    fn_801DAABC(pPath->GetDrawPathLightMap()->GetLightTextureManager(), pName2);
    f32 vec[3];
    vec[0] = lbl_804C3D90;
    vec[1] = lbl_804C3D94;
    vec[2] = lbl_804C3D7C;
    if (((EGG::LightManager*)pModel)->GetNum() == 0) {
        system_halt(lbl_803979AC, 0xa6, lbl_80397998);
    }
    u8* pLight = (u8*)((EGG::LightManager*)pModel)->GetLightSetArray()[0];
    ((EGG::LightObject*)pLight)->SetPos(vec[0], vec[1], vec[2]);
    ((EGG::LightObject*)pLight)->CalcDirDist();
    pName2 = fn_801C15D4(pNameMgr, lbl_804BE654, 0);
    pPath = ((RPGrpModelManager*)pModelMgr)->GetDrawPathManager(0);
    fn_802328F4((u8*)pPath->GetDrawPathBloom()->GetBloom() + 0x7c, pName2);
    pName2 = ((RPGrpModelManager*)pModelMgr)->GetModelMisc();
    ((RPGrpModelMisc*)pName2)->SetBinary(fn_801C15D4(pNameMgr, lbl_804BE658, 0));
}

// TODO(fork): 98.33% registers: pObj and pModelMgr hold r29/r30 here, r30/r29 in retail.
extern "C" void fn_80284F4C(RPBsbEnvironment* pObj) {
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, 0x6b, 2, 0, 0);

    RPGrpDrawPathManager* pPath = pModelMgr->GetDrawPathManager(0);
    pPath->GetDrawPathSV()->GetDrawPathShadowVolume()->SetColor(lbl_804BE648);

    pObj->mpCamera0 = new RPGrpCamera();
    pObj->mpCamera1 = new RPGrpCamera();
    pObj->mpCamera0->SetCameraType(RPGrpCamera::ECameraType_LookAt);
    pObj->mpCamera1->SetCameraType(RPGrpCamera::ECameraType_LookAt);

    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpScreen* pScreen0 = new RPGrpScreen();
    pObj->mpScreens[0] = pScreen0;
    pScreen0->SetNearZ(1.0f);

    RPGrpScreen* pScreen1 = new RPGrpScreen();
    pObj->mpScreens[1] = pScreen1;
    pScreen1->SetNearZ(1.0f);
    pObj->mpScreens[1]->SetFarZ(10000.0f);

    RPGrpScreen* pScreen2 = new RPGrpScreen();
    pObj->mpScreens[2] = pScreen2;
    pScreen2->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF628(pRenderer, 2, pObj->mpCamera0, pObj->mpScreens[0]);
    fn_801AF628(pRenderer, 0, pObj->mpCamera1, pObj->mpScreens[1]);
    fn_801AF628(pRenderer, 4, NULL, NULL);
    fn_801AF58C(pRenderer, 3, NULL);
    fn_801AF58C(pRenderer, 1, NULL);
    fn_801AF58C(pRenderer, 5, pObj->mpScreens[2]);
    fn_801AF454(pRenderer);

    pRenderer->GetView(2)->SetFlags(RPGrpView::EFlag_FillBufferColor);
    GXColor clearColor = {0, 255, 0, 255};
    pRenderer->GetView(2)->SetClearColor(clearColor);
    pRenderer->GetView(4)->DisableFlags(RPGrpView::EFlag_SysCalc);

    pRenderer = RPGrpRenderer::GetCurrent();
    pRenderer->GetView(2)->SetSysCalc(true);
    pRenderer->GetView(3)->SetSysCalc(true);
    pRenderer->GetView(0)->SetSysCalc(false);
    pRenderer->GetView(1)->SetSysCalc(false);

    EGG::Screen* pScreen = pObj->mpScreens[0];
    u32 width;
    u32 height;
    height = EGG::Screen::GetSizeYMax();
    width = EGG::Screen::GetSizeXMax();

    pScreen->SetPositionX((f32)(s16)((s16)(width / 2) - width / 2));
    pScreen->SetPositionY((f32)(s16)((s16)(height / 2) - height / 2));
    pScreen->SetSizeX((f32)width);
    pScreen->SetSizeY((f32)height);
}

// ---- retry functions ----

extern f32 lbl_804BE660;

/**
 * @brief Interpolates the stored screen rectangle toward its previous one
 *
 * @param pCurrent Current screen rectangle
 * @param pPrevious Previous screen rectangle
 * @param ratio Interpolation ratio
 * @return Interpolated screen rectangle
 *
 * TODO(fork): fabricated helper name and form; the call sites inline it.
 */
static inline RPBsbScreenRect LerpScreenRect(const RPBsbScreenRect& rCurrent,
                                             const RPBsbScreenRect& rPrevious,
                                             f32 ratio) {
    RPBsbScreenRect rect = {};
    rect.centerX =
        rCurrent.centerX + (rPrevious.centerX - rCurrent.centerX) * ratio;
    rect.centerY =
        rCurrent.centerY + (rPrevious.centerY - rCurrent.centerY) * ratio;
    rect.width = rCurrent.width + (rPrevious.width - rCurrent.width) * ratio;
    rect.height =
        rCurrent.height + (rPrevious.height - rCurrent.height) * ratio;
    return rect;
}

// TODO(fork): 85.77% scheduling: the rect zero init and the position/size
// conversion order differ from retail.
extern "C" void fn_80284080(RPBsbEnvironment* pObj) {
    f32 ratio = pObj->mParts.mUnkA4 / lbl_804BE664;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    RPBsbScreenRect rect =
        LerpScreenRect(pObj->mRects.mCurrent, pObj->mRects.mPrevious, ratio);
    EGG::Screen* pScreen = pObj->mpScreens[pObj->mParts.mUnkA8];

    u16 width = rect.width;
    u16 height = rect.height;
    f32 posX = (f32)(s16)(rect.centerX - width / 2);
    f32 posY = (f32)(s16)(rect.centerY - height / 2);
    pScreen->SetPositionX(posX);
    pScreen->SetPositionY(posY);
    pScreen->SetSizeX((f32)width);
    pScreen->SetSizeY((f32)height);

    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    pRenderer->GetView(2)->SetSysCalc(true);
    pRenderer->GetView(3)->SetSysCalc(true);
    pRenderer->GetView(0)->SetSysCalc(true);
    pRenderer->GetView(1)->SetSysCalc(false);

    pObj->mParts.mUnkA4 = pObj->mParts.mUnkA4 + 1.0f;
    if (pObj->mParts.mUnkA4 > lbl_804BE664) {
        fn_801C48F4(pObj, &pObj->mParts.mCallbacks[0]);
    }
}

// TODO(fork): 85.63% scheduling: the rect zero init and the position/size
// conversion order differ from retail.
extern "C" void fn_80284450(RPBsbEnvironment* pObj) {
    f32 ratio = pObj->mParts.mUnkA4 / lbl_804BE660;
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    RPBsbScreenRect rect =
        LerpScreenRect(pObj->mRects.mCurrent, pObj->mRects.mPrevious, ratio);
    EGG::Screen* pScreen = pObj->mpScreens[pObj->mParts.mUnkA8];

    u16 width = rect.width;
    u16 height = rect.height;
    f32 posX = (f32)(s16)(rect.centerX - width / 2);
    f32 posY = (f32)(s16)(rect.centerY - height / 2);
    pScreen->SetPositionX(posX);
    pScreen->SetPositionY(posY);
    pScreen->SetSizeX((f32)width);
    pScreen->SetSizeY((f32)height);
    pObj->mParts.mUnkA4 = pObj->mParts.mUnkA4 + 1.0f;
    if (pObj->mParts.mUnkA4 > lbl_804BE660) {
        pObj->mParts.mUnkA4 = lbl_804BE660;
        RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
        pRenderer->GetView(2)->SetSysCalc(true);
        pRenderer->GetView(3)->SetSysCalc(true);
        pRenderer->GetView(0)->SetSysCalc(false);
        pRenderer->GetView(1)->SetSysCalc(false);
    }
}

extern "C" void* spCurrent__13RPGrpRenderer;

// TODO(fork): 99% registers: the FPR assignment of the timer case is rotated.
extern "C" s32 fn_80283DE0(RPBsbAreaHitChecker* pObj) {
    switch (pObj->mUnk18) {
    case 0:
        fn_80283AD8(pObj->mpUnk14);
        pObj->mUnk18++;
        break;
    case 2:
        fn_80283ACC(pObj->mpUnk14);
        pObj->mUnk1C = 1.0f;
        pObj->mUnk18++;
        break;
    case 3:
        pObj->mUnk1C -= lbl_804BE644;
        if (pObj->mUnk1C < 0.0f) {
            pObj->mUnk1C = 0.0f;
            pObj->mUnk18++;
            fn_801BFD20(pObj);
        }
        break;
    }
    return 0;
}

// TODO(fork): 88% registers: the fctiwz destinations and the half-size adds.
extern "C" void fn_802843AC(u8* pObj) {
    f32 zero = 0.0f;
    u8* p7 = (u8*)*(void**)(pObj + 0xb8 + (*(u32*)(pObj + 0xa8) << 2));
    *(s16*)(pObj + 0xcc) = *(s16*)(pObj + 0xc4);
    *(s16*)(pObj + 0xce) = *(s16*)(pObj + 0xc6);
    *(u16*)(pObj + 0xd0) = *(u16*)(pObj + 0xc8);
    *(u16*)(pObj + 0xd2) = *(u16*)(pObj + 0xca);
    s32 i1 = (s32) * (f32*)(p7 + 0xc);
    s32 i3 = (s32) * (f32*)(p7 + 0x8);
    s32 i2 = (s32) * (f32*)(p7 + 0x44);
    s32 i4 = (s32) * (f32*)(p7 + 0x40);
    *(s16*)(pObj + 0xc8) = (s16)i3;
    *(s16*)(pObj + 0xc4) = (s16)(i4 + ((u32)i3 >> 1 & 0x7fff));
    *(s16*)(pObj + 0xc6) = (s16)(i2 + ((u32)i1 >> 1 & 0x7fff));
    *(s16*)(pObj + 0xca) = (s16)i1;
    *(f32*)(pObj + 0xa4) = zero;
}

// TODO(fork): 93% registers: same iw conversion pattern as fn_802843AC.
extern "C" void fn_80284774(u8* pObj) {
    u8* p5 = (u8*)*(void**)(pObj + 0xb8 + (*(u32*)(pObj + 0xa8) << 2));
    s32 i1 = (s32) * (f32*)(p5 + 0xc);
    s32 i3 = (s32) * (f32*)(p5 + 0x8);
    s32 i2 = (s32) * (f32*)(p5 + 0x44);
    s32 i4 = (s32) * (f32*)(p5 + 0x40);
    *(s16*)(pObj + 0xc8) = (s16)i3;
    *(s16*)(pObj + 0xc4) = (s16)(i4 + ((u32)i3 >> 1 & 0x7fff));
    *(s16*)(pObj + 0xc6) = (s16)(i2 + ((u32)i1 >> 1 & 0x7fff));
    *(s16*)(pObj + 0xca) = (s16)i1;
    s32 i2b = (s32) * (f32*)(p5 + 0x44);
    s32 i1b = (s32) * (f32*)(p5 + 0xc);
    s32 i3b = (s32) * (f32*)(p5 + 0x8);
    s32 i4b = (s32) * (f32*)(p5 + 0x40);
    s16 tmp = (s16)(i2b - 0x8c);
    *(s16*)(pObj + 0xce) = (s16)(((u32)i1b >> 1 & 0x7fff) + tmp);
    *(s16*)(pObj + 0xcc) = (s16)(i4b + ((u32)i3b >> 1 & 0x7fff));
    *(s16*)(pObj + 0xd0) = (s16)i3b;
    *(s16*)(pObj + 0xd2) = (s16)i1b;
    *(f32*)(pObj + 0xa4) = 0.0f;
}

// TODO(fork): 16% big: the screen sizes and the frustum flags are the rest.
extern "C" void fn_802848E0(RPBsbEnvironment* pObj) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    pRenderer->GetView(2)->SetSysCalc(true);
    pRenderer->GetView(3)->SetSysCalc(true);
    pRenderer->GetView(0)->SetSysCalc(true);
    pRenderer->GetView(1)->SetSysCalc(false);

    EGG::Screen* pScreen = pObj->mpScreens[0];
    u32 width;
    u32 height;
    height = EGG::Screen::GetSizeYMax();
    width = EGG::Screen::GetSizeXMax();

    pScreen->SetPositionX((f32)(s16)((s16)(width / 2) - width / 2));
    pScreen->SetPositionY((f32)(s16)((s16)(height / 2) - height / 2));
    pScreen->SetSizeX((f32)width);
    pScreen->SetSizeY((f32)height);

    pScreen = pObj->mpScreens[1];
    u16 smallWidth = 128;
    u16 smallHeight = 64;
    pScreen->SetPositionX(0.0f);
    pScreen->SetPositionY(0.0f);
    pScreen->SetSizeX((f32)smallWidth);
    pScreen->SetSizeY((f32)smallHeight);
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pScreen->SetVpSizeAbsolute();
}

// fabricated: bundles the two member function pointers a callback block gets
struct RPBsbCallbackPair {
    RPBsbCallbackFn mpUpdate;
    RPBsbCallbackFn mpCallback;
};

// TODO(fork): 92.58% scheduling: the constructor stores and the constant
// address computations are the same instructions in a slightly different order.
extern "C" u8* fn_80285398(u8* pObjRaw) {
    RPBsbEnvironment* pObj = (RPBsbEnvironment*)pObjRaw;
    fn_801C4994(pObj);
    fn_801BFE4C(&pObj->mParts);

    *(void**)((u8*)pObj + 0x28) = lbl_803C71A0;
    pObj->mParts.mpNodeVTable = lbl_803C71A0 + 0x18;

    RPBsbCallbackBlock* pCallback0 = &pObj->mParts.mCallbacks[0];
    RPBsbCallbackBlock* pCallback1 = &pObj->mParts.mCallbacks[1];
    RPBsbCallbackBlock* pCallback2 = &pObj->mParts.mCallbacks[2];

    pCallback0->mpVTable = lbl_803C7210;
    pCallback0->mpTarget = NULL;
    pCallback0->mpCallback = __ptmf_null;
    pCallback0->mpUpdate = __ptmf_null;

    pCallback1->mpVTable = lbl_803C7210;
    pCallback1->mpTarget = NULL;
    pCallback1->mpCallback = __ptmf_null;
    pCallback1->mpUpdate = __ptmf_null;

    pCallback2->mpVTable = lbl_803C7210;
    pCallback2->mpTarget = NULL;
    pCallback2->mpCallback = __ptmf_null;
    pCallback2->mpUpdate = __ptmf_null;

    pObj->mParts.mUnkA0 = 0;
    pObj->mParts.mUnkA4 = 0.0f;
    pObj->mParts.mUnkA8 = 0;
    pObj->mUnkAC = 1;
    pObj->mUnkC4[0] = 0;
    pObj->mUnkC4[1] = 0;
    pObj->mUnkC4[2] = 0;
    pObj->mUnkC4[3] = 0;
    pObj->mUnkC4[4] = 0;
    pObj->mUnkC4[5] = 0;
    pObj->mUnkC4[6] = 0;
    pObj->mUnkC4[7] = 0;
    pObj->mpCamera1 = NULL;
    pObj->mpCamera0 = NULL;
    pObj->mpScreens[2] = NULL;
    pObj->mpScreens[1] = NULL;
    pObj->mpScreens[0] = NULL;

    {
        RPBsbCallbackPair pair;
        pair.mpUpdate = &RPBsbEnvironment::unk5C;
        pair.mpCallback = &RPBsbEnvironment::unk58;
        pCallback0->mpTarget = pObj;
        pCallback0->mpCallback = pair.mpCallback;
        pCallback0->mpUpdate = pair.mpUpdate;
    }
    {
        RPBsbCallbackPair pair;
        pair.mpUpdate = &RPBsbEnvironment::unk64;
        pair.mpCallback = &RPBsbEnvironment::unk60;
        pCallback1->mpTarget = pObj;
        pCallback1->mpCallback = pair.mpCallback;
        pCallback1->mpUpdate = pair.mpUpdate;
    }
    {
        RPBsbCallbackPair pair;
        pair.mpUpdate = &RPBsbEnvironment::unk6C;
        pair.mpCallback = &RPBsbEnvironment::unk68;
        pCallback2->mpTarget = pObj;
        pCallback2->mpCallback = pair.mpCallback;
        pCallback2->mpUpdate = pair.mpUpdate;
    }
    return (u8*)pObj;
}
