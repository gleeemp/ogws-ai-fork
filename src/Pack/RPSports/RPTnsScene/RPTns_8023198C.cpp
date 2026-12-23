#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

// Declarations of functions defined in other units
extern "C" void fn_8022880C(Unk803C42D0* pObj);
extern "C" void fn_80228A9C(Unk803C42D0* pObj);
extern "C" void fn_80228B30(Unk803C42D0* pObj);

// Globals of the scene's draw/audio state (defined in RPGolMain.cpp)
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" GXColor lbl_804C2AB8;
extern "C" f32 lbl_804C2ACC;
extern "C" f32 lbl_804C2AD8;

// Declarations of functions defined in other units
extern "C" void fn_8022CAF0(void* pObj);
extern "C" void fn_80220D88(void* pObj);
extern "C" void fn_80232BDC(void* pObj);
extern "C" void fn_8022CA70(void* pObj);
extern "C" void fn_80232CE4(void* pObj);
extern "C" void fn_8023F6FC(void* pObj);
extern "C" void fn_80232C60(void* pObj);

//! Object at lbl_804BF768 + 0x14, as fn_8023198C sees it
struct Unk8023198CMgr {
    u8 pad_00[0x8];            // at 0x0
    EGG::Screen* mpScreens[4]; // at 0x8
    void* mpMtxObjs[2];        // at 0x18
    s32 mUnk20;                // at 0x20
};

//! Object reached through Unk8023198CMgr::mpMtxObjs
struct Unk8023198CMtxObj {
    u8 pad_00[0x8];  // at 0x0
    f32 (*mpMtx)[4]; // at 0x8
};

//! Matrix source of one view entry, as fn_80231B58 sees it
struct Unk80231B58Entry {
    u8 unk00[0x8]; // at 0x0
    Mtx* pMtx;     // at 0x8
};

//! The view matrices and frustums of one scene, as fn_80231B58 sees it
struct Unk80231B58 {
    u8 unk00[0x8];               // at 0x0
    EGG::Frustum* pFrustum[4];   // at 0x8
    Unk80231B58Entry* pEntry[4]; // at 0x18
};

/**
 * @brief Turns the depth of field of the scene off
 *
 * @param pObj Scene node
 */
extern "C" void fn_802320C0(Unk803C4658* pObj) {
    fn_80228B30(pObj->mpUnk18);
    fn_80228B30(pObj->mpUnk1C);

    RPGrpModelManager::GetCurrent()
        ->GetDrawPathManager(0)
        ->GetDrawPathDOF()
        ->Off();
}

/**
 * @brief Updates the second pair of objects of the unit
 *
 * @param pObj Scene node
 */
extern "C" void fn_80232088(Unk803C4658* pObj) {
    fn_80228A9C(pObj->mpUnk18);
    fn_80228A9C(pObj->mpUnk1C);
}

/**
 * @brief Updates the first pair of objects of the unit
 *
 * @param pObj Scene node
 */
extern "C" void fn_80232050(Unk803C4658* pObj) {
    fn_8022880C(pObj->mpUnk18);
    fn_8022880C(pObj->mpUnk1C);
}

/**
 * @brief Selects the screen sizes used while a scene change is prepared
 *
 * @param pObj Scene node holding the five screens
 * @param arg Non-zero for the half-size layout, zero for the full-size one
 */
extern "C" void fn_80231E30(Unk803C4658* pObj, s32 arg) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    pObj->mUnk20 = arg;

    if (arg != 0) {
        pRenderer->GetView(1)->SetFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(5)->SetFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(3)->SetFlags(RPGrpView::EFlag_SysCalc);

        s32 width = (s32)(EGG::Screen::GetSizeXMax() * 0.5f);
        pObj->mpScreens[1]->SetSizeX((f32)(u16)width);
        pObj->mpScreens[2]->SetSizeX((f32)(u16)width);
    } else {
        pRenderer->GetView(1)->ClearFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(5)->ClearFlags(RPGrpView::EFlag_SysCalc);
        pRenderer->GetView(3)->ClearFlags(RPGrpView::EFlag_SysCalc);

        u16 maxWidth = EGG::Screen::GetSizeXMax();
        pObj->mpScreens[1]->SetSizeX((f32)maxWidth);
    }
}

/**
 * @brief Drives the scene's debug quad and its audio objects from the game state
 *
 * @param pObj Scene node
 */
// TODO(fork): 89.56% registers: the quad arguments' FPR order (the 1.0 and
// 2^52+2^31 constants swap and one is reloaded) and case 7's switch tree,
// where retail tests case 4 apart from the default.
extern "C" void fn_80231C54(Unk803C4658* pObj) {
    Unk803C3870* pMgr = lbl_804BF768;

    switch (lbl_804BF615) {
    case 0:
    case 1:
        switch (lbl_804BDC0C) {
        case 6:
            fn_8022CAF0(pMgr->mpUnk1C);
            fn_80220D88(pMgr->mppSndObject);
            fn_80232BDC(pMgr->mpUnk28);
            fn_8022CA70(pMgr->mpUnk1C);
            fn_80232CE4(pMgr->mpUnk28);
            break;
        case 7:
            break;
        }
        break;
    case 6:
        switch (lbl_804BDC0C) {
        case 3:
            if (pObj->mUnk20 != 0) {
                f32 height = pObj->mpScreens[3]->GetSize().y;
                f32 width = pObj->mpScreens[3]->GetSize().x;
                s32 h;
                s32 half;
                half = (s32)(0.5f * (u16)width);
                h = (s32)height;

                pObj->mpScreens[3]->BeginDrawQuad();

                pObj->mpScreens[3]->DrawQuad((f32)half - lbl_804C2AD8,
                                            lbl_804C2ACC,
                                            lbl_804C2AD8 + (f32)half,
                                            (f32)(u16)h, lbl_804C2AB8);
                EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                          EGG::DrawGX::ZMODE_XLU);
            }
            break;
        }
        break;
    case 7:
        switch (lbl_804BDC0C) {
        case 4:
            break;
        case 5:
            fn_8023F6FC(pMgr->mpUnk30);
            fn_80232C60(pMgr->mpUnk28);
            break;
        }
        break;
    case 8:
        break;
    }
}

/**
 * @brief Projects a view-space point to the canvas of one view
 *
 * @param pObj Object
 * @param index View index
 * @param pSrc Point in view space
 * @param pDst Point in canvas space
 */
// TODO(fork): 98.17% registers: the 0.5 constant and the canvas x
// share two float registers in the other order; every instruction
// and operand matches.
extern "C" void fn_80231B58(Unk80231B58* pObj, u32 index,
                            const EGG::Vector3f* pSrc, EGG::Vector3f* pDst) {
    EGG::Vector3f viewPos;

    PSMTXMultVec(*pObj->pEntry[index]->pMtx, (const Vec*)pSrc,
                 (Vec*)&viewPos);
    pObj->pFrustum[index]->GetViewToScreen(pDst, viewPos);
    pObj->pFrustum[index]->ConvertToNormalCC(pDst->x, pDst->y, &pDst->x,
                                             &pDst->y);
}

/**
 * @brief Projects a point of one of the scene's screens onto the screen
 *
 * @param pMgr Manager holding the screens
 * @param index Screen index
 * @param pSrc Point in view space
 * @param pDst Point in screen space
 *
 * @return Whether the point is inside the screen
 */
// TODO(fork): 99.79% registers: retail keeps dx in f1 and halfH's box in f4
// where MWCC reuses f4 for dx, and orders four instructions around 0x90
// differently; instruction selection is identical.
extern "C" s32 fn_8023198C(Unk8023198CMgr* pMgr, s32 index,
                           const EGG::Vector3f* pSrc, EGG::Vector3f* pDst) {
    EGG::Vector3f screen;
    EGG::Vector3f vec;

    PSMTXMultVec(((Unk8023198CMtxObj*)pMgr->mpMtxObjs[index])->mpMtx,
                 (const Vec*)pSrc, (Vec*)&vec);
    EGG::Screen*& rpScreen = pMgr->mpScreens[index];
    rpScreen->GetViewToScreen(&screen, vec);

    if (!RPGrpRenderer::GetCurrent()->GetView((u8)index)->IsSysCalc()) {
        return 0;
    }

    f32 halfW = 0.5f * (f32)rpScreen->GetWidth();
    f32 halfH = 0.5f * (f32)rpScreen->GetHeight();

    if (screen.z < 0.0f) {
        return 0;
    }

    if (pMgr->mUnk20 != 0) {
        if (index == 0) {
            if (screen.x > halfW) {
                return 0;
            }
        } else if (screen.x < -halfW) {
            return 0;
        }
    }

    s16 posX = (s16)rpScreen->GetPosition().x;
    s16 posY = (s16)rpScreen->GetPosition().y;

    f32 dy = posY - halfH;
    f32 dx = posX + halfW;

    pDst->x = screen.x + dx;
    pDst->y = screen.y + dy;
    pDst->z = screen.z;

    return 1;
}
