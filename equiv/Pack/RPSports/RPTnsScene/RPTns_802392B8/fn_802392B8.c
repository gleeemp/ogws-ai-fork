#include <Pack/RPSports/RPTnsScene.h>

#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggLightManager.h>
#include <revolution/GX.h>

// Behaviour-equivalent tier: the marker path's GX state setup. Sets the three
// vertex attributes with their arrays, loads the scene's light set, texture
// and TEV stage, then the alpha, cull and z modes. Types and externs as the
// unit RPTns_802392B8 declares them.

extern "C" EGG::LightManager* fn_801ADE90(void* pObj, u32 arg);
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" u8 lbl_8038B940[];

struct Unk802392B8Vtx {
    u8 pos[0x40]; // at 0x0
    u8 nrm[0x40]; // at 0x40
    u8 tex[0x40]; // at 0x80
};

struct Unk802392B8Obj {
    u8 pad_00[0x14];   // at 0x0
    EGG::ResTIMG* pTex; // at 0x14
};

extern "C" void fn_802392B8(Unk802392B8Obj* pObj) {
    GXLightID lightMask;
    GXColor ambColor;
    Unk802392B8Vtx* const pVtx = (Unk802392B8Vtx*)lbl_8038B940;

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxDesc(GX_VA_NRM, GX_INDEX8);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 14);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S16, 14);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 14);

    GXSetArray(GX_VA_POS, pVtx->pos, 6);
    GXSetArray(GX_VA_NRM, pVtx->nrm, 6);
    GXSetArray(GX_VA_TEX0, pVtx->tex, 4);

    EGG::LightManager* pLightMgr = fn_801ADE90(spCurrent__17RPGrpModelManager, 0);

    pLightMgr->LoadLightSetGD(0, (u32*)&lightMask, NULL, NULL, NULL, &ambColor);

    GXSetChanAmbColor(GX_COLOR0A0, ambColor);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightMask,
                  GX_DF_CLAMP, GX_AF_SPOT);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);

    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY,
                      GX_FALSE, 125);

    EGG::DrawGX::LoadTexture(pObj->pTex, GX_TEXMAP0);

    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVPREV);

    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
}
