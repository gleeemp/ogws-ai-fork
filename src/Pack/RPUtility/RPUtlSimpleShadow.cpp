#include <Pack/RPUtility.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

//! View matrix, owned by the RPGrpRenderer unit
extern "C" nw4r::math::MTX34 lbl_804A4508;

//! Builds a transform matrix from the specified position, basis and scale
extern "C" void fn_801BE004(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::MTX33& rBasis,
                            const nw4r::math::VEC3& rScale);

RPUtlSimpleShadow::RPUtlSimpleShadow() {
    mpTexture = NULL;
    mWidth = 0.0f;
    mHeight = 0.0f;
}

/**
 * @brief Initializes this shadow with the specified texture
 *
 * @param pTexture Shadow texture
 */
void RPUtlSimpleShadow::init(EGG::ResTIMG* pTexture) {
    mpTexture = pTexture;

    mWidth = pTexture->width;
    mHeight = pTexture->height;
}

extern "C" nw4r::math::MTX34& fn_801BD5DC() {
    return lbl_804A4508;
}

/**
 * @brief Draws this shadow
 *
 * @param rPos Shadow position
 * @param rBasis Shadow orientation
 * @param alpha Shadow opacity
 * @param scale Shadow scale
 */
void RPUtlSimpleShadow::draw(const nw4r::math::VEC3& rPos,
                             const nw4r::math::MTX33& rBasis, f32 alpha,
                             f32 scale) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 viewMtx;
    GXColor color = {0xFF, 0xFF, 0xFF, (u8)alpha};
    nw4r::math::VEC3 scaleVec(scale, scale, 1.0f);

    fn_801BE004(&mtx, rPos, rBasis, scaleVec);
    PSMTXConcat(fn_801BD5DC(), mtx, viewMtx);

    EGG::DrawGX::LoadTexture(mpTexture, GX_TEXMAP0);
    EGG::DrawGX::BeginDrawQuad(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_XLU,
                               EGG::DrawGX::BLEND_NORMAL, true, false);
    GXSetAlphaUpdate(FALSE);
    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_QUAD_TEXTURE, viewMtx, color);
}
