// Behaviour-equivalent tier: the scene object's shadow volume draw, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>
#include <egg/gfxe/eggDrawGX.h>
#include <revolution/GX.h>

extern const f32 lbl_804C3660;
extern EGG::Matrix34f lbl_804A71B8;
extern GXColor lbl_804BE178;

/**
 * @brief Draws the shadow volume of the object, twice: additive, then subtractive
 *
 * @param pObj Object
 */
extern "C" void fn_802627AC(Unk80260314Obj* pObj) {
    RPUtlShadowDrawer drawer;

    drawer.unk30 = 2;

    drawer.mLocalMtx = lbl_804A71B8;
    drawer.mLocalMtx._03 = pObj->mUnk1C4.x;
    drawer.mLocalMtx._23 = pObj->mUnk1C4.z;
    drawer.mLocalMtx._13 = lbl_804C3660;
    drawer.mColor = lbl_804BE178;

    if (pObj->mUnkF4 != 0) {
        EGG::DrawGX::BeginDrawShadowVolume(0);
        EGG::DrawGX::SetVtxState(EGG::DrawGX::VTXTYPE_CYLINDER);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_BACK);
        drawer.drawShadow();
        GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_FRONT);
        drawer.drawShadow();
    }
}
