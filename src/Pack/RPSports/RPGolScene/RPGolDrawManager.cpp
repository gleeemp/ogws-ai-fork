#include <types.h>

#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggFrustum.h>

#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

struct RPGolBytes4 {
    u8 a, b, c, d;
};

// Declarations of data defined in other units
extern "C" void* lbl_804BF948;
extern "C" void* lbl_804BF8C4;
extern "C" void* lbl_804BF860;
extern "C" RPGolDrawManager* lbl_804BF870;
extern "C" void* lbl_804BF850;
extern "C" void* lbl_804BE828;
extern "C" void* spCurrent__13RPGrpRenderer;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" void* spInstance__19RPSysKokeshiManager;
extern "C" const u8 lbl_804C3F70[4];
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];

// Declarations of functions defined in other units
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" void SinCosFIdx__Q24nw4r4mathFPfPff(f32* pSin, f32* pCos, f32 idx);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pMgr,
                                                             u8 index);
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 index);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void* hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, s32 archive);

// Declarations of functions defined in other units
extern "C" void fn_802BB044(void* pObj, int a, int b, int c, int d, int e,
                            int f);
extern "C" int fn_8029CB14(void);
extern "C" int fn_8028ED30(void* pObj);
extern "C" void SetTexture__26RPGrpDrawPathShadowTextureFUsP18RPGrpShadowTexture(
    void* pObj, u16 index, void* pTexture);

extern "C" void* lbl_804BF868;
extern "C" void* lbl_804BF890;
extern "C" void* lbl_804BF8D0;
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern "C" void* spInstance__15RPSysTextWriter;
extern "C" void fn_80290BA4(void* pObj);
extern "C" void fn_8029B2FC(void* pObj);
extern "C" void fn_802917A0(void* pObj);
extern "C" void fn_802A27E0(void* pObj);
extern "C" void fn_80291268(void* pObj);
extern "C" void fn_8029126C(void* pObj);

extern "C" s32 fn_802BA878(void* pMgr);
extern "C" s32 fn_802BA7D4(void* pMgr);
struct RPGolVec2 {
    f32 x, y;
};

extern "C" RPGolVec2 fn_802BA930(void* pMgr);
extern "C" RPGolVec2 fn_802BA9F8(void* pMgr);

/**
 * @brief Sets the screen size and position from the manager values
 *
 * @param pObj Object holding the screen pointer
 */
// TODO(fork): 91.45% scheduling/registers: retail reloads the screen pointer
// in a scratch register and schedules the constant loads earlier.
extern "C" void fn_80294184(u8* pObj) {
    void* pMgr = lbl_804BF948;
    s32 width = fn_802BA878(pMgr);
    s32 height = fn_802BA7D4(pMgr);
    RPGolVec2 pos = fn_802BA930(pMgr);

    *(u16*)((u8*)*(EGG::Frustum**)(pObj + 0x14) + 0x34) |= 1;
    *(f32*)((u8*)*(EGG::Frustum**)(pObj + 0x14) + 0x40) = (f32)(s16)(pos.x - (f32)(width / 2));

    RPGolVec2 pos2 = fn_802BA930(pMgr);
    *(u16*)((u8*)*(EGG::Frustum**)(pObj + 0x14) + 0x34) |= 1;
    *(f32*)((u8*)*(EGG::Frustum**)(pObj + 0x14) + 0x44) = (f32)(s16)((f32)(height / 2) + pos2.y);

    (*(EGG::Frustum**)(pObj + 0x14))->SetSizeX((f32)(u16)width);
    (*(EGG::Frustum**)(pObj + 0x14))->SetSizeY((f32)(u16)height);
}

/**
 * @brief Sets the screen size and position to fixed values
 *
 * @param pObj Object holding the screen pointer
 */
// TODO(fork): 89.78% scheduling/registers: same screen-pointer reload and
// constant-load scheduling left as in fn_80294184.
extern "C" void fn_80294390(u8* pObj) {
    void* pMgr = lbl_804BF948;
    s32 width = 194;
    s32 height = 250;
    RPGolVec2 pos = fn_802BA9F8(pMgr);
    EGG::Frustum* pScreen = *(EGG::Frustum**)(pObj + 0xC);

    *(u16*)((u8*)pScreen + 0x34) |= 1;
    *(f32*)((u8*)pScreen + 0x40) = (f32)(s16)(pos.x - (f32)(width / 2));

    RPGolVec2 pos2 = fn_802BA9F8(pMgr);
    *(u16*)((u8*)pScreen + 0x34) |= 1;
    *(f32*)((u8*)pScreen + 0x44) = (f32)(s16)((f32)(height / 2) + pos2.y);

    (pScreen)->SetSizeX((f32)(u16)width);
    (pScreen)->SetSizeY((f32)(u16)height);
}

/**
 * @brief Sets up the renderer's shadow settings
 */
extern "C" void fn_80294564(void) {
    fn_802BB044(lbl_804BF948, 3, 3, 0, 0, 6, 4);
}

/**
 * @brief Clears the initialized flag
 *
 * @param pObj Draw manager
 */
extern "C" void fn_80294584(RPGolDrawManager* pObj) {
    pObj->mUnk20 = 0;
}

/**
 * @brief Tests whether the draw path is ready
 *
 * @return 1 when ready
 */
extern "C" int fn_80294590(void) {
    s32 result;
    if (fn_8029CB14() != 0) {
        result = 1;
    } else {
        result = 0;
        if (*(s32*)((u8*)lbl_804BF8C4 + 0x94) == 1 && fn_8028ED30(lbl_804BF860) != 0) {
            result = 1;
        }
    }
    return result;
}

/**
 * @brief Sets the shadow texture on the current draw path
 *
 * @param pUnused Unused
 * @param index Texture index
 * @param pTexture Shadow texture
 */
extern "C" void fn_802946C4(void*, u32 index, RPGrpShadowTexture* pTexture) {
    RPGrpModelScene* pScene = RPGrpModelManager::GetCurrent()->GetModelScene(0);

    pScene->mpDrawPathManager->GetDrawPathShadowTexture()->SetTexture(
        (u8)index, pTexture);
}

// Vtable dispatch through the object at 0x1C of a renderer sub-object
struct RPGolDrawBase {
    u8 mPad[0x1C];
};

struct RPGolDrawObj : public RPGolDrawBase {
    virtual void v00();
    virtual void v04();
    virtual void v08(void* pArg);
};

#define DISPATCH(offset, pObj)                                                \
    do {                                                                      \
        void* obj = *(void**)((u8*)spCurrent__13RPGrpRenderer + (offset));    \
        ((RPGolDrawObj*)obj)->v08(*(void**)((u8*)(pObj) + 0x44));             \
    } while (0)

/**
 * @brief Dispatches the first renderer sub-object
 *
 * @param pUnused Unused
 * @param pObj Object holding the argument
 */
extern "C" void fn_802949B4(void*, void* pObj) {
    DISPATCH(0x24, pObj);
}

/**
 * @brief Dispatches the second renderer sub-object
 *
 * @param pUnused Unused
 * @param pObj Object holding the argument
 */
extern "C" void fn_802949D0(void*, void* pObj) {
    DISPATCH(0x18, pObj);
}

/**
 * @brief Dispatches the third renderer sub-object
 *
 * @param pUnused Unused
 * @param pObj Object holding the argument
 */
extern "C" void fn_802949EC(void*, void* pObj) {
    DISPATCH(0x28, pObj);
}

/**
 * @brief Dispatches the fourth renderer sub-object
 *
 * @param pUnused Unused
 * @param pObj Object holding the argument
 */
extern "C" void fn_80294A08(void*, void* pObj) {
    DISPATCH(0x14, pObj);
}

/**
 * @brief Stores one value into three floats of a sub-object
 *
 * @param pObj Object
 * @param value Value
 */
extern "C" void fn_802945F4(RPGolDrawManager* pObj, f32 value) {
    pObj->mpUnk0C->SetScale(nw4r::math::VEC3(value, value, value));
}

/**
 * @brief Clamps a ratio computed from two scaled values
 *
 * @param pObj Object
 * @param a First numerator factor
 * @param b Second numerator factor
 * @param scale Common scale
 * @param min Minimum value
 * @return Clamped ratio
 */
extern "C" f32 fn_80294620(RPGolDrawManager* pObj, f32 a, f32 b, f32 scale,
                           f32 min) {
    RPGrpScreen* pScreen = pObj->mpUnk0C;
    f32 ratioA = a * scale / (f32)pScreen->GetWidth();
    f32 ratioB;

    if (ratioA < min) {
        ratioA = min;
    }

    ratioB = b * scale / (f32)pScreen->GetHeight();
    min = ratioB < min ? min : ratioB;
    ratioA = ratioA > min ? ratioA : min;

    return ratioA;
}

/**
 * @brief Draws the shadow volume for the current path state
 */
extern "C" void fn_802946DC(void) {
    ((RPSysTextWriter*)spInstance__15RPSysTextWriter)->SetDrawFlag(0);
    fn_80290BA4(lbl_804BF868);

    switch (lbl_804BF615) {
    case 0:
        switch (lbl_804BDC0C) {
        case 9:
            EGG::DrawGX::BeginDrawShadowVolume(1);
            fn_8029B2FC(lbl_804BF890);
            break;
        case 6:
            fn_802917A0(lbl_804BF868);
            fn_802A27E0(lbl_804BF8D0);
            break;
        }
        break;
    case 5: {
        s32 ready = fn_80294590();
        if (ready == 0) {
            switch (lbl_804BDC0C) {
            case 2:
                fn_8029126C(lbl_804BF868);
                break;
            }
        }
        break;
    }
    case 4: {
        s32 ready = fn_80294590();
        if (ready == 0) {
            switch (lbl_804BDC0C) {
            case 2:
                fn_80291268(lbl_804BF868);
                break;
            }
        }
        break;
    }
    case 1:
    case 3:
        break;
    }
}

/**
 * @brief Updates the rotation of a renderer sub-object from an angle
 *
 * @param pUnused Unused
 * @param pObj Object holding the angle
 */
extern "C" void fn_8029484C(void*, RPGolCamera* pObj) {
    RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(4);

    pView->GetScreen()->SetFovy(pObj->mFovY);
}

/**
 * @brief Updates the rotation of another renderer sub-object from an angle
 *
 * @param pUnused Unused
 * @param pObj Object holding the angle
 */
extern "C" void fn_80294900(void*, RPGolCamera* pObj) {
    RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(0);

    pView->GetScreen()->SetFovy(pObj->mFovY);
}

/**
 * @brief Steps a value towards a target and applies it to a draw path
 *
 * @param pObj Object
 */
// TODO(fork): R4 and R13 kept: two objects of this function are still unnamed.
// The byte at 0x10 of lbl_804BF850 is the golf main object (RPGolMain.cpp keeps
// it as its own UnkGolMainObj), and the draw path's XluSnap path stores the edge
// in EGG::DrawPathXluSnap's BYTE_0x7D, reached through RPGrpDrawPathXluSnap's
// private mpXluSnap: both need accessors this unit cannot invent alone.
extern "C" void fn_80294A24(u8* pObj) {
    if (pObj[0x20] == 0) {
        u32 value = *(u32*)(pObj + 0x1C);
        pObj[0x20] = 1;
        *(u32*)(pObj + 0x18) = value;
    } else if (*(u8*)((u8*)lbl_804BF850 + 0x10) == 0) {
        s32 target = *(s32*)(pObj + 0x1C);
        s32 value = *(s32*)(pObj + 0x18);

        if (target > value) {
            value += 4;
            if (value > target) {
                value = target;
            }
            *(s32*)(pObj + 0x18) = value;
        } else {
            value -= 4;
            if (value < target) {
                value = target;
            }
            *(s32*)(pObj + 0x18) = value;
        }
    }

    u8 value = (u8) * (u32*)(pObj + 0x18);
    u8* pMgr = (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
        spCurrent__17RPGrpModelManager, 0);
    u8* pPath = *(u8**)(*(u8**)(pMgr + 0x20) + 0xC);

    pPath[0x7D] = value;
    *(u32*)(pObj + 0x1C) = 0xFF;
}

/**
 * @brief Loads a model binary and hands it to the model misc object
 */
extern "C" void fn_80295038(void) {
    RPGrpModelMisc* pMisc = RPGrpModelManager::GetCurrent()->GetModelMisc();
    void* pBin = RPGolResourceManager::hasFile(
        (const char*)lbl_804BE828, RPGolResourceManager::EArchive_GameCommon);

    pMisc->SetBinary(pBin);
}

/**
 * @brief Sets the draw path filter colors and creates the light texture
 */
extern "C" void fn_8029507C(void) {
    u8* pMgr =
        (u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
            spCurrent__17RPGrpModelManager, 0);
    u8* pDrawPath = *(u8**)(*(u8**)(pMgr + 0x24) + 0xC);

    *(RPGolBytes4*)(pDrawPath + 0x88) = *(RPGolBytes4*)lbl_804C3F70;

    *(u8*)((u8*)spInstance__19RPSysKokeshiManager + 0x34) = 0x40;
    CreateLightTexture__19RPSysKokeshiManagerFUc(0);
}

/**
 * @brief Deletes the global draw object
 */
extern "C" void fn_80295140(void) {
    delete lbl_804BF870;
    lbl_804BF870 = NULL;
}

// Declarations for the draw manager constructor
extern "C" void fn_801AE1B4(void* pMgr, u32 a, u32 b, u32 c, u32 d, u32 e);
extern "C" void fn_80294C08(RPGolDrawManager* pObj);
extern "C" void fn_80294AE8(RPGolDrawManager* pObj);
extern "C" void fn_801AF628(void* pRenderer, u32 a, u32 b, void* pObj);
extern "C" void fn_801AF58C(void* pRenderer, u32 a, void* pObj);
extern "C" void fn_801AF454(void* pRenderer);


inline RPGolDrawManager::RPGolDrawManager() {
    fn_80294C08(this);

    void* pMgr = spCurrent__17RPGrpModelManager;
    fn_801AE1B4(pMgr, 0, 0x2F, 1, 0, 0);
    fn_801AE1B4(pMgr, 4, 0, 1, 0, 0);
    fn_801AE1B4(pMgr, 1, 0, 1, 0, 0);
    fn_801AE1B4(pMgr, 2, 0, 1, 0, 0);
    fn_801AE1B4(pMgr, 3, 0, 1, 0, 0);

    fn_80294AE8(this);

    mUnk18 = 0xFF;
    mUnk1C = 0xFF;
    mUnk20 = 1;
}

/**
 * @brief Creates the global draw manager object
 */
extern "C" void fn_80295184(void) {
    lbl_804BF870 = new RPGolDrawManager();
}

/**
 * @brief Initializes the draw manager's renderer objects
 *
 * @param pObj Draw manager
 */
extern "C" void fn_80294AE8(RPGolDrawManager* pObj) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    fn_801AF628(pRenderer, 0, 0, pObj->mpUnk08);
    pObj->mpUnk08->SetNearZ(0.1f);
    fn_801AF628(pRenderer, 5, 0, pObj->mpUnk0C);

    pRenderer->GetView(5)->SetProjType(RPGrpView::EProjType_Ortho);
    pRenderer->GetView(5)->SetDrawScene(1);
    fn_801AF628(pRenderer, 1, 0, pObj->mpUnk10);

    pRenderer->GetView(1)->SetProjType(RPGrpView::EProjType_Ortho);
    pRenderer->GetView(1)->SetFlags(RPGrpView::EFlag_FillBufferTexture);
    pRenderer->GetView(1)->SetDrawScene(2);
    fn_801AF628(pRenderer, 4, 0, pObj->mpUnk14);

    pRenderer->GetView(4)->SetDrawScene(3);
    fn_801AF58C(pRenderer, 2, pObj->mpUnk04);
    fn_801AF58C(pRenderer, 3, pObj->mpUnk08);
    fn_801AF58C(pRenderer, 6, pObj->mpUnk08);

    pRenderer->GetView(3)->SetDrawScene(4);
    fn_801AF454(pRenderer);
}

/**
 * @brief Sets up the draw manager's screens
 *
 * @param pObj Draw manager
 */
extern "C" void fn_80294C08(RPGolDrawManager* pObj) {
    u16 width = EGG::Screen::GetSizeXMax();
    u16 height = EGG::Screen::GetSizeYMax();
    s32 halfWidth = width / 2;
    s32 halfHeight = height / 2;

    RPGrpScreen* pRoot = new RPGrpScreen(0.0f, 0.0f, (f32)width,
                                        (f32)height, NULL,
                                        EGG::Frustum::CANVAS_LU);
    pRoot->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    f32 zero = 0.0f;
    s32 smallWidth = 194;
    s32 smallHeight = 250;
    s32 tinyWidth = 80;
    s32 tinyHeight = 64;
    pObj->mpUnk04 = new RPGrpScreen(
        (f32)(s16)(-halfWidth), (f32)(s16)halfHeight, (f32)width,
        (f32)height, pRoot, EGG::Frustum::CANVAS_LU);
    pObj->mpUnk08 = new RPGrpScreen(
        (f32)(s16)(-halfWidth), (f32)(s16)halfHeight, (f32)width,
        (f32)height, pRoot, EGG::Frustum::CANVAS_LU);
    pObj->mpUnk0C = new RPGrpScreen(
        (f32)(s16)zero, (f32)(s16)zero, (f32)(u16)smallWidth,
        (f32)(u16)smallHeight, pRoot, EGG::Frustum::CANVAS_LU);
    pObj->mpUnk10 = new RPGrpScreen(
        (f32)(s16)(-halfWidth), (f32)(s16)halfHeight, (f32)width,
        (f32)height, pRoot, EGG::Frustum::CANVAS_LU);
    pObj->mpUnk14 = new RPGrpScreen(
        (f32)(s16)zero, (f32)(s16)zero, (f32)(u16)tinyWidth,
        (f32)(u16)tinyHeight, pRoot, EGG::Frustum::CANVAS_LU);

    pObj->mpUnk04->SetCanvasMode(EGG::Frustum::CANVAS_LU);
    pObj->mpUnk08->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pObj->mpUnk0C->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    pObj->mpUnk10->SetCanvasMode(EGG::Frustum::CANVAS_LU);
    pObj->mpUnk14->SetCanvasMode(EGG::Frustum::CANVAS_CC);
}
