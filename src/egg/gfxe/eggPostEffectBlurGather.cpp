#include "eggPostEffectBlurGather.h"
#include "eggDrawGX.h"
#include "eggCapTexture.h"
#include <revolution/GX.h>

extern "C" const f32 lbl_804C07E0;

namespace EGG
{
    PostEffectBlurGather::PostEffectBlurGather()
    {
    }

    void PostEffectBlurGather::reset()
    {
        BlurGatherData* it = mBlurGatherData;
        for (int i = 0; i < eCnstBlurGather_Max; i++, it++){
            it->reset();
        }

        mNumBlurGatherData = 1;
        mFlags = 0x1;
        FLOAT_0x24 = 0.0f;
    }

    // https://decomp.me/scratch/7ue6S
    void PostEffectBlurGather::setMaterialInternal()
    {
        u8 texReady = textureReady();
        int tevStageNum = mNumBlurGatherData + texReady * 2;

        BlurGatherData* pData;
        setMatColorChannel();
        u8 texGenNum = mNumBlurGatherData + texReady;
        GXSetNumTexGens(texGenNum);

        for (int i = 0; i < texGenNum; i++) {
            GXSetTexCoordGen2((GXTexCoordID)i, GX_TG_MTX2x4, GX_TG_TEX0,
                              GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            if (i < mNumBlurGatherData) {
                mBlurGatherData[i].mpCapTexture->load(
                    mBlurGatherData[i].mpCapTexture->getLoadMap());
            } else {
                loadTextureInternal();
            }
        }

        GXColor color = {(u8)(lbl_804C07E0 * FLOAT_0x24),
                         (u8)(lbl_804C07E0 * FLOAT_0x24),
                         (u8)(lbl_804C07E0 * FLOAT_0x24),
                         (u8)(lbl_804C07E0 * FLOAT_0x24)};

        setMatInd();
        GXSetNumTevStages(tevStageNum);

        pData = mBlurGatherData;
        int i = 0;
        for (; i < tevStageNum; i++) {
            GXSetTevDirect((GXTevStageID)i);
            GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);

            if (i < mNumBlurGatherData) {
                GXColor kColor;
                scaleRGBA(&kColor, pData->mColor, pData->mColorScale, false);
                GXSetTevKColorSel((GXTevStageID)i, (GXTevKColorSel)(i + GX_TEV_KCSEL_K0));
                GXSetTevKAlphaSel((GXTevStageID)i, (GXTevKAlphaSel)(i + GX_TEV_KASEL_K0_A));
                GXSetTevKColor((GXTevKColorID)i, kColor);
                GXSetTevOrder((GXTevStageID)i, (GXTexCoordID)i,
                              pData->mpCapTexture->getLoadMap(), GX_COLOR_NULL);
                GXSetTevColorIn((GXTevStageID)i, GX_CC_ZERO, GX_CC_TEXC,
                                GX_CC_KONST, i == 0 ? GX_CC_ZERO : GX_CC_CPREV);
                GXSetTevColorOp((GXTevStageID)i, GX_TEV_ADD, GX_TB_ZERO,
                                GX_CS_SCALE_1, GX_TRUE,
                                (GXTevRegID)(i == mNumBlurGatherData - 1));
                GXSetTevAlphaIn((GXTevStageID)i, GX_CA_ZERO, GX_CA_TEXA,
                                GX_CA_KONST, i == 0 ? GX_CA_ZERO : GX_CA_APREV);
                GXSetTevAlphaOp((GXTevStageID)i, GX_TEV_ADD, GX_TB_ZERO,
                                GX_CS_SCALE_1, GX_TRUE,
                                (GXTevRegID)(i == mNumBlurGatherData - 1));
            } else if (i == mNumBlurGatherData) {
                GXSetTevKColorSel((GXTevStageID)i, GX_TEV_KCSEL_K2);
                GXSetTevKAlphaSel((GXTevStageID)i, GX_TEV_KASEL_K2_A);
                GXSetTevKColor(GX_KCOLOR2, color);
                GXSetTevOrder((GXTevStageID)i, (GXTexCoordID)i,
                              getCapTexture()->getLoadMap(), GX_COLOR_NULL);
                GXSetTevColorIn((GXTevStageID)i, GX_CC_KONST, GX_CC_ZERO,
                                GX_CC_ZERO, GX_CC_TEXC);
                GXSetTevColorOp((GXTevStageID)i, (GXTevOp)1, GX_TB_ZERO,
                                GX_CS_SCALE_4, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn((GXTevStageID)i, GX_CA_KONST, GX_CA_ZERO,
                                GX_CA_ZERO, GX_CA_TEXA);
                GXSetTevAlphaOp((GXTevStageID)i, (GXTevOp)1, GX_TB_ZERO,
                                GX_CS_SCALE_4, GX_TRUE, GX_TEVPREV);
            } else {
                GXSetTevOrder((GXTevStageID)i, GX_TEXCOORD_NULL,
                              GX_TEXMAP_NULL, GX_COLOR_NULL);
                GXSetTevColorIn((GXTevStageID)i, GX_CC_C0, GX_CC_ZERO,
                                GX_CC_CPREV, GX_CC_ZERO);
                GXSetTevColorOp((GXTevStageID)i, GX_TEV_ADD, GX_TB_ZERO,
                                GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn((GXTevStageID)i, GX_CA_A0, GX_CA_ZERO,
                                GX_CA_APREV, GX_CA_ZERO);
                GXSetTevAlphaOp((GXTevStageID)i, GX_TEV_ADD, GX_TB_ZERO,
                                GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            }
            pData++;
        }

        setMatPE();
    }
}
