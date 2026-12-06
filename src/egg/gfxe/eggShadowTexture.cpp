#include <egg/gfxe.h>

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

} // namespace EGG
