#include <egg/gfxe.h>
#include <egg/gfxe/eggPostEffectBlur.h>
#include <egg/gfxe/eggPostEffectBlurGather.h>
#include <egg/gfxe/eggPostEffectBlurSimple.h>
#include <egg/gfxe/eggPostEffectMask.h>
#include <egg/gfxe/eggPostEffectSimple.h>

namespace EGG {

template <> const char* IBinary<DrawPathBloom>::spExtension = "bblm";

static const PostEffectBase::BlendMode sBlendModeTable[4] = {
        PostEffectBase::cBlendMode_Add,      PostEffectBase::cBlendMode_4,
        PostEffectBase::cBlendMode_AddAlpha, PostEffectBase::cBlendMode_Normal,
};

// TODO(fork): 98.07% scheduling: retail spills the colorScale conversion to two
// temp slots (0x10 and 0x8, frame 0x50, f31 at 0x40); ours spills it once
// (frame 0x40, f31 at 0x30). Every operand and the loop pointer agree.
void DrawPathBloom::internalCalc() {
    if (mFlags & 0x1) {
        mpPostEffectMask->mIntensity = (219.0f * mData.threshold + 16.0f) / 255.0f;
        mpPostEffectMask->mColor = mData.maskColor;

        u8 colorScale = (u8)(255.0f * mData.unk10[1]);
        mpPostEffectBlurSimple->unk28 = colorScale;
        mpPostEffectBlurSimple->mBlurScale = mData.unk10[0];

        mpPostEffectBlur0->mNumBlurData = 1;
        mpPostEffectBlur0->mBlurData[0].BYTE_0x0 = 8;
        mpPostEffectBlur0->mBlurData[0].mColor =
                (GXColor){colorScale, colorScale, colorScale, colorScale};
        mpPostEffectBlur0->mBlurData[0].mRadius = mData.unk10[0];

        mData.unk50[1] = 0.5f * mData.unk30[1];
        mData.unk50[0] = 2.0f * mData.unk30[0];
        mpPostEffectBlur1->mNumBlurData = mData.numBlurData;

        // The per-pass blur powers run across the 8-float blocks.
        const f32* pBlurPower = &mData.unk30[1];
        for (int i = 0; i < mData.numBlurData; i++, pBlurPower += 8) {
            u8 blurScale = (u8)(255.0f * *pBlurPower);
            mpPostEffectBlur1->getBlurData(i)->mColor =
                    (GXColor){blurScale, blurScale, blurScale, blurScale};
            mpPostEffectBlur1->getBlurData(i)->mRadius = mData.unk30[0];
            mpPostEffectBlur1->getBlurData(i)->BYTE_0x0 = (i + 1) << 3;
        }

        mpPostEffectBlurGather->mBlurGatherData[0].mColorScale = mData.unk8C;
        mpPostEffectBlurGather->mBlurGatherData[1].mColorScale = mData.unk90;

        mpPostEffectSimple->mColor = mData.color;
        mpPostEffectSimple->setBlendMode(
                (PostEffectBase::BlendMode)sBlendModeTable[mData.unk70]);
    }

    mpPostEffectMask->unk20 = (mFlags >> 1) & 0x1;
}

void DrawPathBloom::internalDraw(u16 step) {
    const Screen& rScreen = IDrawGX::getScreen();

    switch (step) {
    case cStep_0: {
        TextureBuffer* pEfb = captureEfb(cBufferType_3, isFlag8());

        bool large = mData.unkC & 4;
        int div = 4;
        if (large) {
            div = 2;
        }

        bool half = false;
        if ((mFlags & 4) && !large) {
            half = true;
        }

        bool vfilter = (mData.unkC & 8) != 0;

        if (!isGlbFlag1()) {
            pushWorkBuffer(half && !isFlag8() ? cWorkBuffer_1 : cWorkBuffer_0);
        }

        const Screen::DataEfb& rEfb = rScreen.GetDataEfb();
        u16 texW = rEfb.vp.width / div;
        u16 texH = rEfb.vp.height / div;
        u16 texHalfW = texW / 2;
        u16 texHalfH = texH / 2;
        u16 drawW = rScreen.GetWidth() / div;
        u16 drawH = rScreen.GetHeight() / div;
        u32 drawHalfW = drawW >> 1;
        u32 drawHalfH = drawH >> 1;

        PostEffectBase::setProjection(rScreen);

        const f32* pVp = shiftWorkSpaceViewportGX();
        u16 x = pVp[0];
        u16 y = pVp[1];

        GXTexFmt fmt = GX_TF_I8;
        if (mFlags & 2) {
            fmt = GX_TF_IA8;
        }

        TextureBuffer* pMaskBuf = TextureBuffer::alloc(texW, texH, fmt);
        mpTexBuffer = TextureBuffer::alloc(texW, texH, GX_TF_RGBA8);

        StateGX::AutoAlphaUpdate alphaLock(true);
        StateGX::AutoDither ditherLock(false);
        GXInvalidateTexAll();

        pEfb->setLoadMap(GX_TEXMAP0);

        PostEffectSimple simple;
        simple.configure();
        simple.mBlendMode = PostEffectSimple::cBlendMode_Xlu;
        simple.setCapTexture(pEfb);
        f32 scale = 0.5f;
        if (half) {
            simple.setScale(scale, scale);
        }
        simple.draw(scale * rScreen.GetWidth(), scale * rScreen.GetHeight());

        pMaskBuf->capture(x, y);
        pMaskBuf->setLoadMap(GX_TEXMAP1);
        mpPostEffectMask->setCapTexture(pMaskBuf);
        mpPostEffectMask->draw(drawW, drawH);

        TextureBuffer* pBlurBuf = TextureBuffer::alloc(texW, texH, GX_TF_RGBA8);
        TextureBuffer* pGather0 = TextureBuffer::alloc(texW, texH, GX_TF_RGBA8);
        if (vfilter) {
            pBlurBuf->setVFilterBlur();
            pGather0->setVFilterBlur();
        }

        {
            StateGX::AutoDither ditherLock2(false);

            pBlurBuf->capture(x, y);
            StateGX::setPixelFormatGX(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
            mpPostEffectBlurSimple->setCapTexture(pBlurBuf);
            mpPostEffectBlur0->setCapTexture(pBlurBuf);

            if (vfilter) {
                mpPostEffectBlur0->draw(drawW, drawH);
            } else {
                mpPostEffectBlurSimple->setUnk30(0);
                mpPostEffectBlurSimple->setBlendMode(
                        PostEffectBase::cBlendMode_None);
                mpPostEffectBlurSimple->draw(drawW, drawH);

                if (mData.unkC & 2) {
                    pBlurBuf->capture(x, y);
                    pBlurBuf->setLoadMap(GX_TEXMAP1);
                    mpPostEffectBlurSimple->setUnk30(1);
                    mpPostEffectBlurSimple->setBlendMode(
                            PostEffectBase::cBlendMode_Normal);
                    mpPostEffectBlurSimple->draw(drawW, drawH);
                }
            }

            pGather0->capture(x, y);

            TextureBuffer* pBlur2Buf =
                    TextureBuffer::alloc(texHalfW, texHalfH, GX_TF_RGBA8);
            TextureBuffer* pGather1 =
                    TextureBuffer::alloc(texHalfW, texHalfH, GX_TF_RGBA8);
            if (vfilter) {
                pBlur2Buf->setVFilterBlur();
                pGather1->setVFilterBlur();
            }

            if (mData.unkC & 1) {
                pBlur2Buf->capture(x, y, true);
                mpPostEffectBlur1->setCapTexture(pBlur2Buf);
                mpPostEffectBlur1->draw(drawHalfW, drawHalfH);
                pGather1->capture(x, y);
            }

            pMaskBuf->setLoadMap(GX_TEXMAP2);
            mpPostEffectBlurGather->setCapTexture(pMaskBuf);
            mpPostEffectBlurGather->getBlurGatherData(0).mpCapTexture =
                    pGather0;
            mpPostEffectBlurGather->getBlurGatherData(1).mpCapTexture =
                    pGather1;
            mpPostEffectBlurGather->setNumBlurGather((mData.unkC & 1) + 1);
            pGather0->setLoadMap(GX_TEXMAP0);
            pGather1->setLoadMap(GX_TEXMAP1);
            mpPostEffectBlurGather->draw(drawW, drawH);

            mpTexBuffer->enableAlphaUpdate();
            GXColor clear = {0, 0, 0, 0};
            mpTexBuffer->setClearColor(clear);
            mpTexBuffer->capture(x, y);

            StateGX::setPixelFormatGX(StateGX::getDefaultPixelFormat(),
                                     StateGX::getDefaultZFmt16());

            pMaskBuf->free();
            pBlurBuf->free();
            pGather0->free();
            pBlur2Buf->free();
            pGather1->free();
        }
        break;
    }

    case cStep_1: {
        popWorkBuffer(false);
        releaseEfb(cBufferType_3);
        break;
    }

    case cStep_2: {
        StateGX::AutoColorUpdate colorLock(true);
        StateGX::AutoAlphaUpdate alphaLock(false);
        StateGX::AutoDither ditherLock(true);

        PostEffectBase::setProjection(rScreen);
        mpPostEffectSimple->setCapTexture(mpTexBuffer);
        mpPostEffectSimple->draw(rScreen.GetWidth(), rScreen.GetHeight());

        mpTexBuffer->free();
        mpTexBuffer = NULL;
        break;
    }
    }
}

DrawPathBloom::DrawPathBloom() {
    mFlags = 7;
    mpTexBuffer = NULL;

    mpPostEffectMask = new PostEffectMask();
    mpPostEffectMask->configure();

    mpPostEffectBlurSimple = new PostEffectBlurSimple();
    mpPostEffectBlurSimple->configure();

    mpPostEffectBlur0 = new PostEffectBlur();
    mpPostEffectBlur0->configure();

    mpPostEffectBlur1 = new PostEffectBlur();
    mpPostEffectBlur1->configure();

    mpPostEffectBlurGather = new PostEffectBlurGather();
    mpPostEffectBlurGather->configure();
    mpPostEffectBlurGather->setNumBlurGather(2);

    mpPostEffectSimple = new PostEffectSimple();
    mpPostEffectSimple->configure();
    mpPostEffectSimple->mBlendMode = PostEffectSimple::cBlendMode_Opa;

    mData.threshold = 0.5f;
    mData.maskColor = DrawGX::WHITE;
    mData.color = DrawGX::WHITE;
    mData.unkC = 0xB;
    mData.unk10[0] = 1.0f;
    mData.unk10[1] = 0.3f;
    mData.unk30[0] = 2.0f;
    mData.unk30[1] = 0.08f;
    mData.unk50[0] = 4.0f;
    mData.unk50[1] = 0.04f;
    mData.numBlurData = 2;
    mData.unk70 = 1;
    mData.unk90 = 0.0f;
    mData.unk8C = 0.0f;
}

u16 DrawPathBloom::getNumStep() const {
    return cStep_Max;
}

u32 DrawPathBloom::GetBinarySize() const {
    return sizeof(Bin);
}

u8 DrawPathBloom::GetVersion() const {
    return 1;
}

DrawPathBloom::~DrawPathBloom() {
    delete mpPostEffectMask;
    mpPostEffectMask = NULL;
    delete mpPostEffectBlurSimple;
    mpPostEffectBlurSimple = NULL;
    delete mpPostEffectBlur0;
    mpPostEffectBlur0 = NULL;
    delete mpPostEffectBlur1;
    mpPostEffectBlur1 = NULL;
    delete mpPostEffectBlurGather;
    mpPostEffectBlurGather = NULL;
    delete mpPostEffectSimple;
    mpPostEffectSimple = NULL;
}

const char* DrawPathBloom::GetBinaryType() const {
    return "PBLM";
}

void DrawPathBloom::SetBinaryInner(const Bin& rBinary) {
    switch (rBinary.version) {
    case 0:
        mData = rBinary.data;
        mData.unk90 = 0.0f;
        mData.unk8C = 0.0f;
        break;

    case 1:
        mData = rBinary.data;
        break;
    }
}

// TODO(fork): 99.17% layout/types: the copy matches; the unit's string pool
// puts __FILE__ at +0 and "pData" at +0x15, retail has +0xA and +0x1F because
// its pool opens with "bblm\0PBLM\0" (10 bytes) - the first two are literals
// there, not a static 10-byte object.
void DrawPathBloom::GetBinaryInner(Bin* pData) const {
#line 445
    EGG_ASSERT(pData);
    pData->data = mData;
}

} // namespace EGG
