#include <egg/gfxe.h>

#include <nw4r/math.h>

namespace EGG {

PostEffectBlurSimple::PostEffectBlurSimple() {}

void PostEffectBlurSimple::reset() {
    unk28 = 0x80;
    mBlurScale = 1.0f;
    unk2C = 2;
    mColor = (GXColor){255, 255, 255, 255};
    unk30 = 1;
    mBlendMode = (BlendMode)6;
}

void PostEffectBlurSimple::setMaterialInternal() {
    loadTextureInternal();
    setMatColorChannel();
    setMatInd();

    u8 num = 2 + (unk30 == 0);
    GXSetNumTexGens(num);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY,
                      GX_FALSE, GX_PTIDENTITY);

    f32 radius = mBlurScale / getCapTexture()->getWidth();

    for (int i = 0; i < 2; i++) {
        u32 texMtxID = GXUtility::getTexMtxID(i);

        f32 offsetX = radius * (2.0f * i - 1.0f);
        f32 offsetY = 0.0f;
        f32 scale = 1.0f;
        f32 rotate = 0.0f;
        nw4r::math::VEC3 center(0.0f, 0.0f, 0.0f);
        f32 rotSin;
        f32 rotCos;
        nw4r::math::SinCosFIdx(&rotSin, &rotCos, 40.743664f * rotate);

        f32 a = scale * rotCos;
        f32 b = scale * rotSin;
        f32 mtx[2][4];
        mtx[0][0] = a;
        mtx[0][1] = -b;
        mtx[1][0] = b;
        mtx[1][1] = a;
        mtx[1][3] = 0.0f;
        mtx[0][3] = 0.0f;
        mtx[0][2] = offsetX + (center.x + (-a * center.x + b * center.y));
        mtx[1][2] = offsetY + (center.y + (-b * center.x - a * center.y));

        GXSetTexCoordGen2(static_cast<GXTexCoordID>(i), GX_TG_MTX2x4,
                          GX_TG_TEX0, texMtxID, GX_FALSE, GX_PTIDENTITY);
        GXLoadTexMtxImm(mtx, texMtxID, GX_MTX_2x4);
    }

    GXColor color = {0, 0, 0, unk28};
    GXSetNumTevStages(num);
    GXSetTevKColor(GX_KCOLOR0, color);

    for (int i = 0; i < num; i++) {
        GXSetTevDirect(static_cast<GXTevStageID>(i));
        GXSetTevKColorSel(static_cast<GXTevStageID>(i), GX_TEV_KCSEL_K0);
        GXSetTevKAlphaSel(static_cast<GXTevStageID>(i), GX_TEV_KASEL_K0_A);

        if (i < 2) {
            GXSetTevOrder(static_cast<GXTevStageID>(i),
                          static_cast<GXTexCoordID>(i),
                          getCapTexture()->getLoadMap(), GX_COLOR_NULL);
        } else {
            GXSetTevOrder(static_cast<GXTevStageID>(i), GX_TEXCOORD2,
                          getCapTexture()->getLoadMap(), GX_COLOR_NULL);
        }

        GXSetTevSwapMode(static_cast<GXTevStageID>(i), GX_TEV_SWAP0,
                         GX_TEV_SWAP0);

        switch (i) {
        case 0:
            GXSetTevColorIn(static_cast<GXTevStageID>(i), GX_CC_ZERO,
                            GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
            GXSetTevAlphaIn(static_cast<GXTevStageID>(i), GX_CA_ZERO,
                            GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            GXSetTevColorOp(static_cast<GXTevStageID>(i), GX_TEV_ADD,
                            GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaOp(static_cast<GXTevStageID>(i), GX_TEV_ADD,
                            GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            break;
        case 1:
            GXSetTevColorIn(static_cast<GXTevStageID>(i), GX_CC_CPREV,
                            GX_CC_TEXC, GX_CC_HALF, GX_CC_ZERO);
            GXSetTevAlphaIn(static_cast<GXTevStageID>(i), GX_CA_ZERO,
                            GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
            GXSetTevColorOp(static_cast<GXTevStageID>(i), GX_TEV_ADD,
                            GX_TB_ZERO, static_cast<GXTevScale>(unk2C),
                            GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaOp(static_cast<GXTevStageID>(i), GX_TEV_ADD,
                            GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            break;
        case 2:
            GXSetTevColorIn(static_cast<GXTevStageID>(i), GX_CC_TEXC,
                            GX_CC_CPREV, GX_CC_APREV, GX_CC_ZERO);
            GXSetTevAlphaIn(static_cast<GXTevStageID>(i), GX_CA_ZERO,
                            GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
            GXSetTevColorOp(static_cast<GXTevStageID>(i), GX_TEV_ADD,
                            GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaOp(static_cast<GXTevStageID>(i), GX_TEV_ADD,
                            GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            break;
        }
    }

    setMatPE();
}

} // namespace EGG
