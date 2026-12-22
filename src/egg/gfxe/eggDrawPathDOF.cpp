#include <egg/gfxe.h>
#include <egg/gfxe/eggDrawPathDOF.h>
#include <egg/gfxe/eggPostEffectBlur.h>
#include <egg/gfxe/eggPostEffectBlurSimple.h>
#include <egg/gfxe/eggPostEffectMask.h>
#include <egg/gfxe/eggPostEffectMaskDOF.h>

extern "C" const f32 lbl_804C0698;
extern "C" const f32 lbl_804C069C;
extern "C" const f32 lbl_804C06A0;
extern "C" const f32 lbl_804C06A4;
extern "C" const f32 lbl_804C06A8;

namespace EGG {

DrawPathDOF::DrawPathDOF()
    : mFlags(0x111), unk80(1), mFocusDepth(lbl_804C0698), mFocusRange(lbl_804C069C),
      unk8C(lbl_804C069C), unk90(lbl_804C06A0), unk9C(0), mpBlurSimple(NULL),
      mpBlur(NULL), mpDOF(NULL), mpMask(NULL) {
    mpDOF = new PostEffectMaskDOF();
    EGG_ASSERT_LINE(66, mpDOF);
    mpDOF->configure();

    mpBlur = new PostEffectBlur();
    EGG_ASSERT_LINE(70, mpBlur);
    mpBlur->configure();
    mpBlur->mNumBlurData = 1;
    mpBlur->mBlurData[0].mRadius = lbl_804C06A4;

    mpBlurSimple = new PostEffectBlurSimple();
    EGG_ASSERT_LINE(76, mpBlurSimple);
    mpBlurSimple->configure();
    mpBlurSimple->setBlendMode(PostEffectBase::cBlendMode_None);
    mpBlurSimple->unk2C = 0;
    mpBlurSimple->unk28 = 200;
    mpBlurSimple->unk30 = 0;

    mpMask = new PostEffectMask();
    EGG_ASSERT_LINE(84, mpMask);
    mpMask->configure();
    mpMask->setBlendMode(PostEffectBase::cBlendMode_None);
    mpMask->mIntensity = lbl_804C06A8;
    mpMask->unk20 = 0;

    mpTextureBuffer = NULL;
    mAlpha[0] = 0xFF;
    mAlpha[1] = 0xFF;
}

u16 DrawPathDOF::getNumStep() const {
    return cStep_Max;
}

DrawPathDOF::~DrawPathDOF() {
    EGG_ASSERT_LINE(111, mpDOF);
    delete mpDOF;
    mpDOF = NULL;

    EGG_ASSERT_LINE(115, mpBlur);
    delete mpBlur;
    mpBlur = NULL;

    EGG_ASSERT_LINE(119, mpBlurSimple);
    delete mpBlurSimple;
    mpBlurSimple = NULL;

    EGG_ASSERT_LINE(123, mpMask);
    delete mpMask;
    mpMask = NULL;
}

void DrawPathDOF::internalDraw(u16 step) {
    switch (step) {
    case 0:
        if (!isGlbFlag1()) {
            pushWorkBuffer(cWorkBuffer_0);
        }
        break;

    case 1:
        break;

    case 2:
        break;
    }

    if (unk80 == 3) {
        internalDrawLite(step);
    } else {
        internalDrawStandard(step);
    }

    switch (step) {
    case 0:
        break;

    case 1:
        popWorkBuffer(false);
        releaseEfb(cBufferType_3);
        break;

    case 2:
        if (mpTextureBuffer != NULL) {
            mpTextureBuffer->free();
            mpTextureBuffer = NULL;
        }
        break;
    }
}

static const u8 sBlurArray[] = {4, 2};

//! Converts a view-space depth to the 24-bit depth the DOF mask compares against.
static f32 CalcDepth(const Screen& rScreen, f32 z) {
    z = z >= -0.000001f ? -0.000001f : z;

    f32 nearZ = rScreen.GetNearZ();
    f32 farZ = rScreen.GetFarZ();

    f32 clip = (z * -nearZ) / (farZ - nearZ) - (farZ * nearZ) / (farZ - nearZ);
    f32 depth = 1.0f + clip / -z;

    u32 depth24 = 16777215.0f * depth;
    return depth24 / 16777215.0f;
}

void DrawPathDOF::internalCalc() {
    const Screen& rScreen = IDrawGX::getScreen();

    EGG_ASSERT_LINE(135, mFocusRange > 0.f);

    f32 center = CalcDepth(rScreen, -mFocusDepth);
    f32 start = CalcDepth(rScreen, -(mFocusDepth - mFocusRange / 2));
    f32 end = CalcDepth(rScreen, -(mFocusDepth + mFocusRange / 2));

    if (end - start <= 0.0f) {
        end = start + 0.000001f;
    }

    mpDOF->setStart(start);
    mpDOF->setCenter(center);
    mpDOF->setEnd(end);

    u8 blur = sBlurArray[unk9C];
    mpBlur->mBlurData[0].BYTE_0x0 = blur;
    mpBlur->mBlurData[0].mRadius = unk90;

    u8 intensity = 0.5f + 255.0f / sBlurArray[unk9C];
    GXColor color = {intensity, intensity, intensity, 200};
    mpBlur->mBlurData[0].mColor = color;

    mpBlurSimple->mBlurScale = unk90;
}

namespace {

inline u8 ScaleAlpha(u8 alpha, int n, int d) {
    return (f32)n * alpha / d;
}

} // namespace

void DrawPathDOF::internalDrawStandard(u16 step) {
    const Screen& rScreen = IDrawGX::getScreen();
    const Screen::DataEfb& rEfb = rScreen.GetDataEfb();

    u16 efbX = rEfb.vp.x;
    u16 efbY = rEfb.vp.y;
    bool alpha = mFlags & 1;

    switch (step) {
    case cStep_0: {
        StateGX::GXSetColorUpdate_(true);
        StateGX::GXSetAlphaUpdate_(true);
        StateGX::GXSetDither_(true);

        u16 texHalfW = rEfb.vp.width / 2;
        u16 texHalfH = rEfb.vp.height / 2;
        u16 drawHalfW = rScreen.GetWidth() / 2;
        u16 drawHalfH = rScreen.GetHeight() / 2;

        TextureBuffer* pEfb = captureEfb(cBufferType_3, true);
        pEfb->setLoadMap(GX_TEXMAP0);

        PostEffectBase::setProjection(rScreen);

        TextureBuffer* pDepth = NULL;

        switch (unk80) {
        case 0: {
            mpDOF->setMode(PostEffectMaskDOF::cMode_0);
            pDepth = TextureBuffer::alloc(rEfb.vp.width, rEfb.vp.height, GX_TF_IA8);
            pDepth->setMinFilter(GX_NEAR);
            pDepth->setMagFilter(GX_NEAR);
            pDepth->capture(efbX, efbY, false, GX_TF_Z16);
            pDepth->setLoadMap(GX_TEXMAP0);
            break;
        }

        case 1: {
            EGG_ASSERT_LINE(284, StateGX::getDefaultPixelFormat() == GX_PF_RGBA6_Z24);
            mpDOF->setMode(PostEffectMaskDOF::cMode_3);

            TextureBuffer* pZ = TextureBuffer::alloc(rEfb.vp.width, rEfb.vp.height, GX_TF_RGBA8);
            pZ->setMinFilter(GX_NEAR);
            pZ->setMagFilter(GX_NEAR);
            pZ->capture(efbX, efbY, false, GX_TF_Z24X8);
            pZ->load(GX_TEXMAP0);

            nw4r::math::MTX34 mtx;
            PSMTXScale(mtx, drawHalfW, drawHalfH, 1.0f);
            GXColor drawColor = {0, 0, 0, 0};

            StateGX::setPixelFormatGX(GX_PF_RGB8_Z24, GX_ZC_LINEAR);

            GXColor fogColor = {0x00, 0x00, 0x3F, 0xFF};
            GXSetFog(GX_FOG_PERSP_LIN, fogColor, mFocusDepth - mFocusRange / 2,
                     mFocusDepth + mFocusRange / 2, rScreen.GetNearZ(), rScreen.GetFarZ());
            GXSetFogRangeAdj(GX_FALSE, 0, NULL);

            DrawGX::SetMat_ColorChannel(DrawGX::COLORCHAN_COLOR);
            DrawGX::SetMat_TexGen(DrawGX::TEXGEN_ENABLE);
            DrawGX::SetMat_Ind();

            GXColor tevColor = {0, 0, 0, 0};
            GXSetTevColor(GX_TEVREG0, tevColor);
            GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            GXSetNumTevStages(1);
            GXSetTevDirect(GX_TEVSTAGE0);
            GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z24X8, 0);
            GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
            GXSetZCompLoc(GX_FALSE);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
            GXSetBlendMode(GX_BM_LOGIC, GX_BL_ONE, GX_BL_ONE, GX_LO_OR);
            DrawGX::SetVtxState(DrawGX::VTX_TYPE_SCREEN_TEXTURE_LU);

            DrawGX::DrawScreenTexture(mtx, drawColor);

            GXColor fogOff = {0x00, 0x00, 0x00, 0xFF};
            GXSetFog(GX_FOG_NONE, fogOff, 0.0f, 1.0f, 0.0f, 1.0f);

            StateGX::setPixelFormatGX(StateGX::getDefaultPixelFormat(), StateGX::getDefaultZFmt16());
            pZ->free();

            pDepth = TextureBuffer::alloc(texHalfW, texHalfH, GX_TF_I8);
            pDepth->capture(efbX, efbY, false, GX_CTF_A8);
            pDepth->setLoadMap(GX_TEXMAP1);
            break;
        }

        case 2: {
            break;
        }

        default: {
            break;
        }
        }

        const f32* pVp = shiftWorkSpaceViewportGX();
        u16 x = pVp[0];
        u16 y = pVp[1];

        mpDOF->setCapTexture(pDepth);
        mpDOF->draw(drawHalfW, drawHalfH);

        TextureBuffer* pMaskBuf = TextureBuffer::alloc(texHalfW, texHalfH, GX_TF_I8);
        pMaskBuf->setVFilterBlur();
        pMaskBuf->capture(x, y, false, GX_CTF_R8);
        pMaskBuf->setLoadMap(GX_TEXMAP0);

        {
            StateGX::AutoColorUpdate colorLock(true);
            StateGX::AutoAlphaUpdate alphaLock(false);
            StateGX::AutoDither ditherLock(false);

            PostEffectSimple simple;
            simple.configure();
            simple.mBlendMode = PostEffectSimple::cBlendMode_Opa;
            simple.setBlendMode(PostEffectBase::cBlendMode_None);
            simple.setCapTexture(pEfb);
            simple.draw(drawHalfW, drawHalfH);
        }

        TextureBuffer* pBlurBuf = TextureBuffer::alloc(texHalfW, texHalfH, GX_TF_RGBA8);
        pBlurBuf->setVFilterBlur();
        pBlurBuf->capture(x, y);
        pBlurBuf->setLoadMap(GX_TEXMAP0);

        mpTextureBuffer = TextureBuffer::alloc(texHalfW, texHalfH, GX_TF_RGBA8);

        {
            StateGX::AutoAlphaUpdate alphaLock(alpha);

            mpBlur->setCapTexture(pBlurBuf);
            mpBlur->draw(drawHalfW, drawHalfH);

            {
                StateGX::AutoColorUpdate colorLock(false);
                StateGX::AutoAlphaUpdate alphaLock2(true);

                PostEffectSimple simple;
                simple.configure();
                simple.mBlendMode = PostEffectSimple::cBlendMode_Xlu;
                simple.setBlendMode(PostEffectBase::cBlendMode_Add);
                simple.setCapTexture(pMaskBuf);
                simple.draw(drawHalfW, drawHalfH);
            }
        }

        mpTextureBuffer->capture(x, y);
        mpTextureBuffer->setLoadMap(GX_TEXMAP0);

        pBlurBuf->free();
        pMaskBuf->free();
        pDepth->free();
        break;
    }

    case cStep_2: {
        StateGX::AutoColorUpdate colorLock(true);
        StateGX::AutoAlphaUpdate alphaLock(false);
        StateGX::AutoDither ditherLock(false);

        PostEffectBase::setProjection(rScreen);

        PostEffectSimple simple;
        simple.configure();
        simple.mBlendMode = PostEffectSimple::cBlendMode_Xlu;
        simple.setBlendMode(PostEffectBase::cBlendMode_Normal);
        simple.setCapTexture(mpTextureBuffer);
        simple.draw(rScreen.GetWidth(), rScreen.GetHeight());
        break;
    }
    }
}

void DrawPathDOF::internalDrawLite(u16 step) {
    const Screen& rScreen = IDrawGX::getScreen();
    const Screen::DataEfb& rEfb = rScreen.GetDataEfb();

    u16 drawHalfW = rScreen.GetWidth() / 2;
    u16 drawHalfH = rScreen.GetHeight() / 2;

    switch (step) {
    case cStep_0: {
        TextureBuffer* pEfb = captureEfb(cBufferType_3, false);
        pEfb->setLoadMap(GX_TEXMAP0);

        u16 w = rEfb.vp.width / 2;
        u16 h = rEfb.vp.height / 2;
        mpTextureBuffer = TextureBuffer::alloc(w, h, GX_TF_RGBA8);
        mpBlur->setCapTexture(pEfb);

        if (mFlags & 0x10) {
            StateGX::setPixelFormatGX(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
        }

        StateGX::AutoColorUpdate colorLock(true);
        StateGX::AutoAlphaUpdate alphaLock(false);
        StateGX::AutoDither ditherLock(false);

        PostEffectBase::setProjection(rScreen);
        const f32* pVp = shiftWorkSpaceViewportGX();

        mpBlur->draw(drawHalfW, drawHalfH);
        mpTextureBuffer->capture(pVp[0], pVp[1]);

        StateGX::setPixelFormatGX(StateGX::getDefaultPixelFormat(), StateGX::getDefaultZFmt16());
        break;
    }

    case cStep_1: {
        break;
    }

    case cStep_2: {
        StateGX::AutoColorUpdate colorLock(true);
        StateGX::AutoAlphaUpdate alphaLock(false);
        StateGX::AutoDither ditherLock(true);

        Screen screen(IDrawGX::getScreen());
        screen.SetProjectionAbsolute();
        screen.SetProjectionGX();

        DrawGX::BeginDrawQuad(DrawGX::COLORCHAN_COLOR, DrawGX::ZMODE_XLU,
                              DrawGX::BLEND_NORMAL, true, true);
        mpTextureBuffer->load(GX_TEXMAP0);

        int num = 1;
        for (int i = 0; i < 2; i++) {
            f32 offsets[] = {-unk8C, mFocusRange};
            u8 a = ScaleAlpha(mAlpha[i], num, num);
            f32 t = 0.0f;
            f32 z = mFocusDepth + offsets[i] / 2 + t * offsets[i] / 2;

            if (a == 0) {
                continue;
            }

            if ((i == 0 && z >= screen.GetNearZ()) || (i == 1 && z <= screen.GetFarZ())) {
                if (i == 0) {
                    GXSetZMode(GX_TRUE, GX_GEQUAL, GX_FALSE);
                } else {
                    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
                }

                GXColor color = {0xFF, 0xFF, 0xFF, a};
                f32 w = screen.GetWidth();
                f32 h = screen.GetHeight();

                nw4r::math::MTX34 mtx;
                PSMTXScale(mtx, w * nw4r::math::FAbs(z) / screen.GetScreenDistance(),
                           h * nw4r::math::FAbs(z) / screen.GetScreenDistance(), 1.0f);
                PSMTXTransApply(mtx, mtx, 0.0f, 0.0f, -z);

                GXSetZCompLoc((mFlags >> 8) & 1);
                DrawGX::DrawDL(DrawGX::DL_QUAD_TEXTURE, mtx, color);
            }
        }
        break;
    }
    }
}

} // namespace EGG
