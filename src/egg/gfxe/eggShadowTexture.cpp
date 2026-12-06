#include <egg/gfxe.h>

#include <revolution/MTX/mtx.h>

namespace EGG {

ShadowTexture::~ShadowTexture() {}

void ShadowTexture::ResetModel() {
    ModelSnapshot::InitList();
    setVFilter(VFILTER_BLUR);
}

void ShadowTexture::BeginDrawQuad(Blend blend) {
    SetMaterial(blend);
    DrawGX::SetVtxState(DrawGX::VTXTYPE_QUAD_SHADOW);
}

void ShadowTexture::DrawQuad(const nw4r::math::MTX34& rMtx,
                             const GXColor& rColor) const {
    SetUpTextureAndColor(rMtx, rColor);

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34Mult(&mtx, &DrawGX::s_cameraMtx, &rMtx);
    DrawGX::DrawDL(DrawGX::DL_QUAD_TEXTURE, mtx);
}


static const DrawGX::Blend s_blendTable[3] = {DrawGX::BLEND_MUL, DrawGX::BLEND_SUB,
                                              DrawGX::BLEND_NORMAL};

// TODO(unsplit) Purpose not recoverable from the binary
static u16 s_alphaCompareFlags;

void ShadowTexture::SetMaterial(Blend blend) {
    DrawGX::SetMat_ColorChannel(DrawGX::COLORCHAN_COLOR);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0,
                      GX_FALSE, GX_PTIDENTITY);
    DrawGX::SetMat_Ind();

    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE,
                          GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);

    switch (blend) {
    case cBlend_0: {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ONE, GX_CC_KONST, GX_CC_TEXC,
                        GX_CC_ZERO);
        break;
    }
    case cBlend_2: {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO,
                        GX_CC_KONST);
        break;
    }
    case cBlend_1: {
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC,
                        GX_CC_ZERO);
        break;
    }
    }

    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO,
                    GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVPREV);

    if (s_alphaCompareFlags & 1) {
        GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_ALWAYS, 0);
    } else {
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    }

    DrawGX::SetZMode(DrawGX::ZMODE_XLU);
    DrawGX::SetBlendMode(s_blendTable[blend]);
}

void ShadowTexture::SetUpTextureAndColor(const nw4r::math::MTX34& rMtx,
                                         const GXColor& rColor) const {
    const_cast<ShadowTexture*>(this)->load(GX_TEXMAP0);
    GXSetTevKColor(GX_KCOLOR0, rColor);

    nw4r::math::MTX34 mtx;
    PSMTXConcat(mTexMtx, rMtx, mtx);
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX_3x4);
}

extern "C" void fn_8009B3BC(ShadowTexture* pTexture) {
    pTexture->UNK_0xFC[0x000] = 0;
    pTexture->UNK_0xFC[0x008] = 0;
    pTexture->UNK_0xFC[0x010] = 0;
    pTexture->UNK_0xFC[0x018] = 0;
    pTexture->UNK_0xFC[0x020] = 0;
    pTexture->UNK_0xFC[0x028] = 0;
    pTexture->UNK_0xFC[0x030] = 0;
    pTexture->UNK_0xFC[0x038] = 0;
    pTexture->UNK_0xFC[0x040] = 0;
    pTexture->UNK_0xFC[0x048] = 0;
    pTexture->UNK_0xFC[0x050] = 0;
    pTexture->UNK_0xFC[0x058] = 0;
    pTexture->UNK_0xFC[0x060] = 0;
    pTexture->UNK_0xFC[0x068] = 0;
    pTexture->UNK_0xFC[0x070] = 0;
    pTexture->UNK_0xFC[0x078] = 0;
    pTexture->UNK_0xFC[0x080] = 0;
    pTexture->UNK_0xFC[0x088] = 0;
    pTexture->UNK_0xFC[0x090] = 0;
    pTexture->UNK_0xFC[0x098] = 0;
    pTexture->UNK_0xFC[0x0A0] = 0;
    pTexture->UNK_0xFC[0x0A8] = 0;
    pTexture->UNK_0xFC[0x0B0] = 0;
    pTexture->UNK_0xFC[0x0B8] = 0;
    pTexture->UNK_0xFC[0x0C0] = 0;
    pTexture->UNK_0xFC[0x0C8] = 0;
    pTexture->UNK_0xFC[0x0D0] = 0;
    pTexture->UNK_0xFC[0x0D8] = 0;
    pTexture->UNK_0xFC[0x0E0] = 0;
    pTexture->UNK_0xFC[0x0E8] = 0;
    pTexture->UNK_0xFC[0x0F0] = 0;
    pTexture->UNK_0xFC[0x0F8] = 0;
    pTexture->UNK_0xFC[0x100] = 0;
}

} // namespace EGG
