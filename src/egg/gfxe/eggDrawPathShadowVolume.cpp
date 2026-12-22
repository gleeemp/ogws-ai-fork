#include <egg/gfxe.h>

#include <nw4r/g3d/g3d_state.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>

namespace EGG {

DrawPathShadowVolume::DrawPathShadowVolume()
    : m_0x7C(0),
      m_0x7E(0),
      mpFull(NULL),
      m_0x84(NULL),
      m_0x88((GXColor){0, 0, 0, 255}),
      m_0x8C(2),
      m_0x90(0),
      m_0x94(-1) {}

DrawPathShadowVolume::~DrawPathShadowVolume() {}

void DrawPathShadowVolume::internalCalc() {}

void DrawPathShadowVolume::internalDraw(u16 step) {
    static const DrawGX::Blend cBlendTable[] = {DrawGX::BLEND_MUL_INV,
                                                DrawGX::BLEND_SUB,
                                                DrawGX::BLEND_NORMAL};

    const Screen& rScreen = IDrawGX::getScreen();
    const Screen::DataEfb& rEfb = rScreen.GetDataEfb();
    bool half;
    bool isAlpha = StateGX::getDefaultPixelFormat() == GX_PF_RGBA6_Z24;

    switch (step) {
    case cStep_0: {
        m_0x90 = IDrawGX::getDrawFlag();
        if (isAlpha && !(m_0x7C & 2)) {
            IDrawGX::disableAlphaUpdate();
        }
        break;
    }

    case cStep_1: {
        if (isAlpha) {
            if (m_0x7C & 2) {
                mpFull = TextureBuffer::alloc(rEfb.vp.width, rEfb.vp.height,
                                              GX_TF_I8);
                mpFull->enableAlphaUpdate();
                mpFull->setClearColor(StateGX::getEfbClearColor());
                mpFull->capture(rEfb.vp.x, rEfb.vp.y, false, 0x27);
            }
        } else {
            mpFull = TextureBuffer::alloc(rEfb.vp.width, rEfb.vp.height,
                                          GX_TF_RGBA8);
            mpFull->enableColorUpdate();
            mpFull->setClearColor(StateGX::getEfbClearColor());
            mpFull->capture(rEfb.vp.x, rEfb.vp.y);
        }

        if (mpFull != NULL) {
            mpFull->disablePixModeSync();
        }

        if (0 <= m_0x94 && m_0x94 < 32) {
            m_0x84 = TextureBuffer::alloc(rEfb.vp.width, rEfb.vp.height,
                                          GX_TF_RGBA8);
            m_0x84->capture(rEfb.vp.x, rEfb.vp.y, false, GX_TF_Z24X8);
            m_0x84->setMinFilter(GX_NEAR);
            m_0x84->setMagFilter(GX_NEAR);
        }

        IDrawGX::disableColorUpdate();
        IDrawGX::enableAlphaUpdate();
        DrawGX::BeginDrawShadowVolume(0);
        break;
    }

    case cStep_2: {
        IDrawGX::setDrawFlag(m_0x90);
        StateGX::GXSetColorUpdate_(true);
        StateGX::GXSetAlphaUpdate_(false);

        half = m_0x7C & 1;
        TextureBuffer* pBuffer = TextureBuffer::alloc(
            !half ? rEfb.vp.width : rEfb.vp.width / 2,
            !half ? rEfb.vp.height : rEfb.vp.height / 2, GX_TF_I8);
        pBuffer->setVFilterBlur();

        if (isAlpha) {
            if (!(m_0x7C & 2)) {
                GXColor clear = {0, 0, 0, 0};
                clear.a = m_0x7E;
                pBuffer->setClearColor(clear);
                pBuffer->enableAlphaUpdate();
            }
            pBuffer->capture(rEfb.vp.x, rEfb.vp.y, half, 0x27);
        } else {
            pBuffer->capture(rEfb.vp.x, rEfb.vp.y, half, 0x28);
        }

        GXInvalidateTexAll();
        PostEffectBase::setProjection(rScreen);

        PostEffectSimple simple;
        simple.configure();

        if (isAlpha) {
            if (m_0x7C & 2) {
#line 171
                EGG_ASSERT(mpFull);
                StateGX::AutoColorUpdate colorUpdate(false);
                StateGX::AutoAlphaUpdate alphaUpdate(true);
                mpFull->setLoadMap(GX_TEXMAP0);
                simple.setCapTexture(mpFull);
                simple.draw(rScreen.GetWidth(), rScreen.GetHeight());
                mpFull->free();
            }
        } else {
            if (!(m_0x7C & 0x20)) {
                simple.setCapTexture(mpFull);
                simple.draw(GetScreen().GetWidth(), GetScreen().GetHeight());
            }
            mpFull->free();
        }

        if (!(m_0x7C & 8)) {
            pBuffer->load(DrawGX::GetTexMapDefault());

            nw4r::math::MTX34 mtx;
            PSMTXScale(mtx, GetScreen().GetWidth(), GetScreen().GetHeight(),
                       1.0f);

            DrawGX::BeginDrawShadowVolumeTexture(true, m_0x88,
                                                 cBlendTable[m_0x8C]);

            if (m_0x84 != NULL) {
                nw4r::g3d::G3DState::LoadFog(m_0x94);
                m_0x84->load(GX_TEXMAP1);

                GXSetNumTevStages(2);
                GXSetTevDirect(GX_TEVSTAGE1);
                GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
                GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1,
                              GX_COLOR_NULL);
                GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO,
                                GX_CC_ZERO, GX_CC_CPREV);
                GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO,
                                GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO,
                                GX_CA_ZERO, GX_CA_APREV);
                GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO,
                                GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
                DrawGX::SetZMode(DrawGX::ZMODE_ALWAYS);
                GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z24X8, 0);
                GXSetZCompLoc(GX_FALSE);
                DrawGX::DrawScreenTexture(mtx);
                GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z24X8, 0);
                GXSetZCompLoc(GX_TRUE);
                m_0x84->free();
                m_0x84 = NULL;
            } else {
                DrawGX::DrawScreenTexture(mtx);
            }
        }

        pBuffer->free();
        break;
    }
    }
}

u16 DrawPathShadowVolume::getNumStep() const {
    return cStep_Max;
}

} // namespace EGG
