#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

// Behaviour-equivalent tier: drives the tennis scene's sound objects and the
// debug quad of one screen from the game state.
// Types and externs as the units RPTns_8023198C and RPTns_80214F44 declare them.

// Globals of the scene's draw/audio state (defined in RPGolMain.cpp)
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804C2AB8;
extern "C" u8 lbl_804C2AB9;
extern "C" u8 lbl_804C2ABA;
extern "C" u8 lbl_804C2ABB;

// Declarations of functions defined in other units
extern "C" void fn_8022CAF0(void* pObj);
extern "C" void fn_80220D88(void* pObj);
extern "C" void fn_80232BDC(void* pObj);
extern "C" void fn_8022CA70(void* pObj);
extern "C" void fn_80232CE4(void* pObj);
extern "C" void fn_8023F6FC(void* pObj);
extern "C" void fn_80232C60(void* pObj);

/**
 * @brief Drives the scene's debug quad and its audio objects from the game state
 *
 * @param pObj Scene node holding the five screens
 */
extern "C" void fn_80231C54(Unk803C4658* pObj) {
    Unk803C3870* pCtx = lbl_804BF768;

    switch (lbl_804BF615) {
    case 0:
    case 1:
        switch (lbl_804BDC0C) {
        case 6:
            fn_8022CAF0(pCtx->mpUnk1C);
            fn_80220D88(pCtx->mppSndObject);
            fn_80232BDC(pCtx->mpUnk28);
            fn_8022CA70(pCtx->mpUnk1C);
            fn_80232CE4(pCtx->mpUnk28);
            break;
        }
        break;
    case 6:
        if (lbl_804BDC0C == 3 && pObj->mUnk20 != 0) {
            RPGrpScreen* pScreen = pObj->mpScreens[3];
            s32 halfWidth = (s32)(pScreen->GetWidth() * 0.5f);
            s32 height = pScreen->GetHeight();

            pScreen->BeginDrawQuad();

            GXColor color;
            color.r = lbl_804C2AB8;
            color.g = lbl_804C2AB9;
            color.b = lbl_804C2ABA;
            color.a = lbl_804C2ABB;

            pScreen->DrawQuad((f32)halfWidth - 1.0f, 0.0f, (f32)height + 1.0f,
                              (f32)height, color);

            EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                                      EGG::DrawGX::ZMODE_XLU);
        }
        break;
    case 7:
        if (lbl_804BDC0C == 5) {
            fn_8023F6FC(pCtx->mpUnk30);
            fn_80232C60(pCtx->mpUnk28);
        }
        break;
    }
}
