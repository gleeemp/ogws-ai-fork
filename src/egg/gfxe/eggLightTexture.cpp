#include <string.h>

#include <egg/gfxe.h>

static const s32 lbl_803796A0[3] = {GX_CC_C0, GX_CC_C1, GX_CC_C2};
static const s32 lbl_803796AC[3] = {GX_TEV_KCSEL_K0, GX_TEV_KCSEL_K0_G,
                                   GX_TEV_KCSEL_K0_B};
static const s32 lbl_803796B8[4] = {GX_ITM_0, GX_ITM_1, GX_ITM_2, GX_ITM_OFF};

namespace EGG {

extern "C" void fn_80092280(LightTexture* pTexture, const GXColor& rColor);
extern "C" void fn_800928F0(LightTexture* pTexture);

LightTexture::~LightTexture() {
    if (mpEffectScale != NULL) {
        delete mpEffectScale;
    }
    if (mpPttrn != NULL) {
        delete mpPttrn;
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
    return (mLightNum - 1) * 8 + 0x44;
}

u8 LightTexture::GetVersion() const {
    return 0;
}

u16 LightTexture::sTextureSize = 32;
u16 LightTexture::sDrawPosX;
u16 LightTexture::sDrawPosY;
u16 LightTexture::sTexWidth;
u16 LightTexture::sTexHeight;
u16 LightTexture::sDrawNumX;

// fabricated name: the retail .sdata holds a pointer to this literal (0x804BD4B4)
// that no code in the unit reads; the bytes are the binary's.
static const char* scTextureName = "bltex";

// The four assert messages below are the ones the binary keeps in front of
// getDrawSetting's (posX..height) in the unit's pooled string table, so their
// order here is what that table is measured against.
// TODO(fork): 84% layout/types: the members named unkXX (0x30..0x48, 0x78) are
// unnamed, and the getWidth() chain that sets 0x30 is a bare level table.
LightTexture::LightTexture(u16 num, const char* name, const LightTextureManager* pManager)
    : CapTexture(sTextureSize, sTextureSize, GX_TF_RGBA8) {
    mLightNum = pManager->getLightObjectNum();
    unk34 = 0.0f;
    unk38 = 0.0f;
    unk3C = 0.0f;
    unk40 = 0;
    unk42 = 0;
    unk44 = num;
    unk48 = 0;
    mpEffectScale = NULL;
    mpPttrn = NULL;
    mpManager = pManager;

    EGG_ASSERT_LINE(338, mLightNum > 0);
    EGG_ASSERT_LINE(339, name);

    u32 len = strlen(name);
    if (len >= MAX_NAME_LEN) {
        len = MAX_NAME_LEN - 2;
    }
    for (u32 i = 0; i < len; i++) {
        mName[i] = name[i];
    }
    mName[len] = 0;

    if (getWidth() == 0x100) {
        unk30 = 1;
    } else if (getWidth() == 0x80) {
        unk30 = 0;
    } else if (getWidth() == 0x40) {
        unk30 = -1;
    } else if (getWidth() == 0x20) {
        unk30 = -2;
    } else if (getWidth() == 0x10) {
        unk30 = -3;
    } else if (getWidth() == 0x8) {
        unk30 = -4;
    } else if (getWidth() == 0x4) {
        unk30 = -5;
    }

    unk78 = 0;
    mpEffectScale = new f32[mLightNum];
    EGG_ASSERT_LINE(388, mpEffectScale != NULL);
    mpPttrn = new LightObject*[mLightNum];
    EGG_ASSERT_LINE(390, mpPttrn != NULL);

    for (int i = 0; i < mLightNum; i++) {
        mpPttrn[i] = NULL;
        mpEffectScale[i] = 1.0f;
    }
}

void LightTexture::getDrawSetting(u16* posX, u16* posY, u16* width, u16* height,
                                  u16 texNum) {
    EGG_ASSERT_LINE(498, posX);
    EGG_ASSERT_LINE(499, posY);
    EGG_ASSERT_LINE(500, width);
    EGG_ASSERT_LINE(501, height);

    *posX = sDrawPosX;
    *posY = sDrawPosY;

    u16 numX = texNum / (sDrawNumX + 1);
    u16 restX = texNum - numX * sDrawNumX;
    *width = restX * sTexWidth;
    *height = (numX + 1) * sTexHeight;
}

// TODO(fork): 91% layout/types: the manager's object count is named
// mLightObjNum here and the assert message in the binary says mLightObjectMax,
// so the accessor below reports a different line/message pair until that name
// is fixed in eggLightTextureManager.cpp.
void LightTexture::draw(int) {
    fn_80092280(this, mpManager->getLightManager()->GetAmbientColor());

    for (int i = 0; i < mpManager->getLightObjectNum(); i++) {
        LightObject* pLight = mpManager->getLightObject(i);
        if (pLight == NULL) {
            break;
        }
        addLight(*pLight);
    }

    fn_800928F0(this);
}


} // namespace EGG


// TODO(fork): 99.72% registers: the whole 107-instruction body matches except
// the base of the three argument tables (lbl_803796A0), which is r31 here and
// r30 in the target; the target therefore derives the three pointers from r30
// and gives the loop's hoisted GX_FALSE zero r31, while we reuse r31 for both.
// The allocator decides this, not the source: declaring the pointers in any
// other order, subscripting the tables inside the calls, a for loop, &table[0]
// and one base with +3/+6 offsets were all tried and none of them moves it.
extern "C" void fn_800915F4() {
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE,
                      GX_PTIDENTITY);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP0);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetNumTevStages(3);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE,
                          GX_CH_ALPHA);

    s32 colorArg;
    const s32* pKColorSel = lbl_803796AC;
    const s32* pColorArg = lbl_803796A0;
    const s32* pMtxId = lbl_803796B8;
    int i = 0;
    do {
        colorArg = GX_CC_CPREV;
        if (i == 0) {
            colorArg = GX_CC_ZERO;
        }
        GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevOrder((GXTevStageID)i, GX_TEXCOORD_NULL, (GXTexMapID)(i + 1),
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
        GXSetTevIndirect((GXTevStageID)i, GX_INDTEXSTAGE0, GX_ITF_8, GX_ITB_STU,
                         (GXIndTexMtxID)*pMtxId, GX_ITW_0, GX_ITW_0, GX_FALSE,
                         GX_FALSE, GX_ITBA_OFF);
        i++;
        pKColorSel++;
        pColorArg++;
        pMtxId++;
    } while (i < 3);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
}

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

