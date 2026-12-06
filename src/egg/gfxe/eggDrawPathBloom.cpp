#include <egg/gfxe.h>
#include <egg/gfxe/eggPostEffectBlur.h>
#include <egg/gfxe/eggPostEffectBlurGather.h>
#include <egg/gfxe/eggPostEffectBlurSimple.h>
#include <egg/gfxe/eggPostEffectMask.h>
#include <egg/gfxe/eggPostEffectSimple.h>

namespace EGG {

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

DrawPathBloom::DrawPathBloom() {
    mFlags = 7;
    unk9C = 0;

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

static const struct {
    char unk[5];
    char type[5];
} sDrawPathBloomType = {"bblm", "PBLM"};

const char* DrawPathBloom::GetBinaryType() const {
    return sDrawPathBloomType.type;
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
