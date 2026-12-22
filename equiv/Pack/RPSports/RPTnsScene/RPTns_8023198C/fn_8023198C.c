#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

// Behaviour-equivalent tier: projects a view-space point through one of the
// scene's screens into the screen space of that screen.
// Types and externs as the unit RPTns_8023198C declares them.

//! Object at lbl_804BF768 + 0x14
struct TnsScreenMgr {
    u8 pad_00[0x8];            // at 0x0
    EGG::Screen* mpScreens[4]; // at 0x8
    void* mpMtxObjs[2];        // at 0x18
    s32 mUnk20;                // at 0x20
};

//! Object reached through TnsScreenMgr::mpMtxObjs
struct TnsMtxObj {
    u8 pad_00[0x8];  // at 0x0
    f32 (*mpMtx)[4]; // at 0x8
};

extern "C" const f32 lbl_804C2AC8;
extern "C" const f32 lbl_804C2ACC;

extern "C" s32 fn_8023198C(TnsScreenMgr* pMgr, s32 index,
                           const EGG::Vector3f* pSrc, EGG::Vector3f* pDst) {
    EGG::Vector3f screen;
    EGG::Vector3f vec;

    PSMTXMultVec(((TnsMtxObj*)pMgr->mpMtxObjs[index])->mpMtx,
                 (const Vec*)pSrc, (Vec*)&vec);
    EGG::Screen* pScreen = pMgr->mpScreens[index];
    pScreen->GetViewToScreen(&screen, vec);

    if (!RPGrpRenderer::GetCurrent()->GetView((u8)index)->IsSysCalc()) {
        return 0;
    }

    f32 halfW = lbl_804C2AC8 * (f32)pScreen->GetWidth();
    f32 halfH = lbl_804C2AC8 * (f32)pScreen->GetHeight();

    if (screen.z < lbl_804C2ACC) {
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

    s16 posX = (s16)pScreen->GetPosition().x;
    s16 posY = (s16)pScreen->GetPosition().y;

    f32 dy = posY - halfH;
    f32 dx = posX + halfW;

    pDst->x = screen.x + dx;
    pDst->y = screen.y + dy;
    pDst->z = screen.z;

    return 1;
}
