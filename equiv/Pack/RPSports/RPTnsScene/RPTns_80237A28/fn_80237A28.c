// Behaviour-equivalent tier: the tennis scene's per-frame menu update. Clean C
// from the disassembly; the harness decides, the build does not link it.
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80235CD0.h>
#include <types.h>

//! Tennis scene context at lbl_804BF768, as this function reads it
struct TnsContext {
    char unk00[0x14];              // at 0x0
    Unk803C4658* mpView;           // at 0x14
    RPTnsSndObject** mppSndObject; // at 0x18
    char unk1C[0x8];               // at 0x1C
    void* mpMgr;                   // at 0x24
};

extern "C" TnsContext* lbl_804BF768;          // tennis scene context
extern "C" Unk80235CD0System* lbl_804BF730;   // Sports Pack system
extern "C" Unk802356E4At770* lbl_804BF770;    // tennis game state
extern "C" s32 sTVMode__Q23EGG6Screen;

extern "C" u8 lbl_804C2B50;
extern "C" u8 lbl_804C2B51;
extern "C" u8 lbl_804C2B52;
extern "C" u8 lbl_804C2B53;
extern "C" f32 lbl_804C2B54;
extern "C" f32 lbl_804C2B58;

extern "C" bool fn_802341BC(void* pMgr, s32 id);
extern "C" int fn_80234204(void* pMgr, s32 id, s32 value);
extern "C" void fn_80234128(void* pMgr, s32 id);
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802318A4(void* pObject);
extern "C" void fn_801F5634(void* pObject, int a, int b, void* pColor);

extern "C" void fn_80237A28(void) {
    TnsContext* pCtx = lbl_804BF768;

    if (fn_802341BC(pCtx->mpMgr, 0x1F8)) {
        u8 color[4];

        color[0] = lbl_804C2B50;
        color[1] = lbl_804C2B51;
        color[2] = lbl_804C2B52;
        color[3] = lbl_804C2B53;
        fn_801F5634(lbl_804BF730->mpUnk6C, 7, 1, color);
    }

    if (fn_80234204(pCtx->mpMgr, 0x1F9, 1) != 0) {
        return;
    }

    if (fn_802341BC(pCtx->mpMgr, 0x216)) {
        Unk803C42D0* pScene = pCtx->mpView->mpUnk18;

        fn_802287E4(pScene, 0, 0);
        pScene->mpActor->mUnk70 = 0;

        f32 value = lbl_804C2B54;
        if (pCtx->mppSndObject[1]->mpUnk38->mUnk14 != 0 &&
            sTVMode__Q23EGG6Screen == 0 && lbl_804BF770->mUnk8 == 2) {
            value = lbl_804C2B58;
        }

        pScene->mpActor->mUnk5C = value;
        fn_802318A4(pCtx->mpView);
    }

    if (fn_80234204(pCtx->mpMgr, 0x219, 0x1E) != 0) {
        return;
    }

    switch (lbl_804BF770->mUnk8) {
    case 1:
        fn_80234128(pCtx->mpMgr, 0xF);
        break;
    case 2:
        fn_80234128(pCtx->mpMgr, 0x14);
        break;
    case 3:
        fn_80234128(pCtx->mpMgr, 0x19);
        break;
    }
}
