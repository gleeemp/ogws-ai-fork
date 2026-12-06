#include <egg/gfxe.h>

namespace EGG {

LightTexture::~LightTexture() {
    if (mpBuffer4C != NULL) {
        delete mpBuffer4C;
    }
    if (mpBuffer50 != NULL) {
        delete mpBuffer50;
    }
}

static const struct {
    char pad[0xFE];
    char type[5];
} sLightTextureType = {{0}, "LTEX"};

const char* LightTexture::GetBinaryType() const {
    return sLightTextureType.type;
}

void LightTexture::configure() {
    CapTexture::configure();
    allocWithHeaderDebug();
    setWrapS(0);
    setWrapT(0);
    disablePixModeSync();
}

u32 LightTexture::GetBinarySize() const {
    return (mNumTex - 1) * 8 + 0x44;
}

u8 LightTexture::GetVersion() const {
    return 0;
}


} // namespace EGG


static const s32 lbl_803796A0[3] = {GX_CC_C0, GX_CC_C1, GX_CC_C2};
static const s32 lbl_803796AC[3] = {GX_TEV_KCSEL_K0, GX_TEV_KCSEL_K0_G,
                                   GX_TEV_KCSEL_K0_B};
static const s32 lbl_803796B8[4] = {GX_ITM_0, GX_ITM_1, GX_ITM_2, GX_ITM_OFF};



extern "C" void fn_800917A0() {
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE,
                      GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE,
                      GX_PTIDENTITY);
    GXSetNumIndStages(0);
    GXSetNumTevStages(2);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE,
                          GX_CH_ALPHA);

    s32 colorArg;
    const s32* pKColorSel = lbl_803796AC;
    const s32* pColorArg = lbl_803796A0;
    int i = 0;
    do {
        colorArg = GX_CC_CPREV;
        if (i == 0) {
            colorArg = GX_CC_ZERO;
        }
        GXSetTevOrder((GXTevStageID)i, (GXTexCoordID)i, (GXTexMapID)i,
                      GX_COLOR_NULL);
        GXSetTevKColorSel((GXTevStageID)i, (GXTevKColorSel)*pKColorSel);
        GXSetTevColorIn((GXTevStageID)i, GX_CC_KONST,
                        (GXTevColorArg)*pColorArg, GX_CC_TEXC,
                        (GXTevColorArg)colorArg);
        GXSetTevColorOp((GXTevStageID)i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                        GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn((GXTevStageID)i, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO,
                        GX_CA_ZERO);
        GXSetTevAlphaOp((GXTevStageID)i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                        GX_TRUE, GX_TEVPREV);
        GXSetTevDirect((GXTevStageID)i);
        i++;
        pKColorSel++;
        pColorArg++;
    } while (i < 2);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
}

extern "C" void fn_800914A0(const GXColor& rColor) {
    GXSetNumTexGens(0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE,
                      GX_PTIDENTITY);
    GXSetNumIndStages(0);
    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE,
                          GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevKColor(GX_KCOLOR0, rColor);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_KONST, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE,
                    GX_TEVPREV);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
}

