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
    unk7E = 0xFF;
    unk7F = 0xFF;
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
    }

    if (unk80 == 3) {
        internalDrawLite(step);
    } else {
        internalDrawStandard(step);
    }

    switch (step) {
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

static const u8 sBlurArray[4] = {4, 2, 1, 0};

// TODO(fork): the library method this mirrors (eggFrustum.h in the SS decomp).
static f32 TranslateDepthToViewSpace(const Screen& rScreen, f32 depth) {
    depth = -depth;
    f32 bound = -1e-6f;
    f32 val = depth >= bound ? bound : depth;
    f32 near = rScreen.GetNearZ();
    f32 far = rScreen.GetFarZ();
    f32 diff = far - near;
    f32 viewDepth;
    if (rScreen.GetProjectionType() == Frustum::PROJ_PERSP) {
        viewDepth = ((val * -near) / diff - (far * near) / diff) / -val + 1.0f;
    } else {
        viewDepth = (-val - near) / diff;
    }
    if (viewDepth < 0.0f) {
        return 0.0f;
    } else if (viewDepth > 1.0f) {
        return 1.0f;
    }
    return viewDepth;
}

void DrawPathDOF::internalCalc() {
    const Screen& rScreen = IDrawGX::getScreen();

    EGG_ASSERT_LINE(135, mFocusRange > 0.0f);

    f32 zMid = TranslateDepthToViewSpace(rScreen, mFocusDepth);
    f32 zNear = TranslateDepthToViewSpace(rScreen, mFocusDepth - mFocusRange * 0.5f);
    f32 zFar = TranslateDepthToViewSpace(rScreen, -(mFocusDepth + mFocusRange * 0.5f));

    mpDOF->setStart((f32)(u32)(zMid * 16777215.0f) / 16777215.0f);
    mpDOF->setEnd((f32)(u32)(zNear * 16777215.0f) / 16777215.0f);
    mpDOF->setCenter((f32)(u32)(zFar * 16777215.0f) / 16777215.0f);

    u8 blur = sBlurArray[unk9C];
    mpBlur->mBlurData[0].BYTE_0x0 = blur;
    mpBlur->mBlurData[0].mRadius = unk90;
    u8 color = (u8)(255.0f / (f32)blur + 0.5f);
    mpBlur->mBlurData[0].mColor = (GXColor){color, color, color, 200};
    mpBlurSimple->mBlurScale = unk90;
}

void DrawPathDOF::internalDrawLite(u16 step) {
    switch (step) {
    case 2: {
        StateGX::GXSetColorUpdate_(true);
        StateGX::GXSetAlphaUpdate_(false);
        StateGX::GXSetDither_(true);

        Screen screen(IDrawGX::getScreen());
        screen.SetProjectionAbsolute();
        screen.SetProjectionGX();

        // TODO(fork): the rest of the lite pass (quad draw, blur stages,
        // matrices) is not written yet.
        break;
    }
    }
}

} // namespace EGG
