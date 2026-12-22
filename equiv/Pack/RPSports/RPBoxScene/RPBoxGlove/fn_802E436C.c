// Behaviour-equivalent tier: draws the glove's shadow. The shadow matrix is a uniform scale, moved to
// the shadow texture's X/Z and to the model's Y plus an offset, then drawn as a quad in the object's
// color; the texture comes from the object the glove is bound to.
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>

// Shadow texture; only the object position it keeps in its matrix is reached here
struct ShadowTexture {
    char unk00[0x40]; // at 0x0
    f32 mPosX;              // at 0x40
    char unk44[0x60 - 0x44]; // at 0x44
    f32 mPosZ;              // at 0x60
};

// Object holding the shadow texture pointer the glove is bound to
struct GloveScene {
    char unk00[0xC4];      // at 0x0
    ShadowTexture* mpShadowTex; // at 0xC4
};

// The glove object that draws its own shadow
struct GloveShadowObj {
    char unk00[0x4];        // at 0x0
    GloveScene* mpScene;    // at 0x4
    char unk08[0x20 - 0x8]; // at 0x8
    ShadowTexture* mpShadowTex; // at 0x20
    char unk24[0x4C - 0x24]; // at 0x24
    GXColor mColor;         // at 0x4C
};

// Extern Functions
extern "C" f32 fn_802D97B0(void* pObj);
extern "C" void
DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(ShadowTexture* pThis,
                                                               const nw4r::math::MTX34& rMtx,
                                                               const GXColor& rColor);

// Extern Data
extern f32 lbl_804C4FF4;
extern f32 lbl_804C4FF8;
extern f32 lbl_804C4FFC;

extern "C" void fn_802E436C(GloveShadowObj* pObj) {
    nw4r::math::MTX34 mtx;
    ShadowTexture* pTex = pObj->mpScene->mpShadowTex;
    f32 scale = lbl_804C4FF4;
    f32 y;

    PSMTXScale(mtx, scale, lbl_804C4FF8, scale);
    y = fn_802D97B0(pObj->mpScene) + lbl_804C4FFC;
    PSMTXTransApply(mtx, mtx, pTex->mPosX, y, pTex->mPosZ);
    DrawQuad__Q23EGG13ShadowTextureCFRCQ34nw4r4math5MTX34RC8_GXColor(pObj->mpShadowTex, mtx,
                                                                   pObj->mColor);
}
