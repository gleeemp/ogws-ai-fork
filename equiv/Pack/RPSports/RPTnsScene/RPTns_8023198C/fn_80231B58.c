#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

// Behaviour-equivalent tier: maps a model-space point through one view entry's
// matrix and screen, then normalises the screen position to the canvas.
// Types and externs as the unit RPTns_8023198C declares them.

//! Object at lbl_804BF768 + 0x14
struct TnsFrustumMgr {
    u8 pad_00[0x8];            // at 0x0
    EGG::Screen* mpScreens[4]; // at 0x8
    void* mpMtxObjs[2];        // at 0x18
};

//! Object reached through TnsFrustumMgr::mpMtxObjs
struct TnsMtxObj {
    u8 pad_00[0x8];  // at 0x0
    f32 (*mpMtx)[4]; // at 0x8
};

//! Canvas fields of the screen reached through TnsFrustumMgr::mpScreens
struct TnsCanvas {
    u8 pad_00[0x4]; // at 0x0
    s32 mMode;      // at 0x4, 0 = centre canvas, 1 = left-upper canvas
    f32 mSizeX;     // at 0x8
    f32 mSizeY;     // at 0xC
};

extern "C" const f32 lbl_804C2AC8;

extern "C" void fn_80231B58(TnsFrustumMgr* pMgr, u32 index,
                            const EGG::Vector3f* pSrc, EGG::Vector3f* pDst) {
    EGG::Vector3f viewPos;

    PSMTXMultVec(((TnsMtxObj*)pMgr->mpMtxObjs[index])->mpMtx,
                 (const Vec*)pSrc, (Vec*)&viewPos);
    pMgr->mpScreens[index]->GetViewToScreen(pDst, viewPos);

    const TnsCanvas* pCanvas = (const TnsCanvas*)pMgr->mpScreens[index];
    f32 y = pDst->y;
    f32 x = pDst->x;

    if (pCanvas->mMode == 1) {
        f32 newX = x - pCanvas->mSizeX * lbl_804C2AC8;
        pDst->x = newX;

        f32 newY = -(y - pCanvas->mSizeY * lbl_804C2AC8);
        pDst->y = newY;

        pDst->x = newX / (pCanvas->mSizeX * lbl_804C2AC8);
        pDst->y = newY / (pCanvas->mSizeY * lbl_804C2AC8);
    } else if (pCanvas->mMode == 0) {
        pDst->x = x / (pCanvas->mSizeX * lbl_804C2AC8);
        pDst->y = y / (pCanvas->mSizeY * lbl_804C2AC8);
    }
}
