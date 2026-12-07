#ifndef EGG_GFXE_SHADOW_TEXTURE_H
#define EGG_GFXE_SHADOW_TEXTURE_H
#include "eggModelSnapshot.h"
#include "eggPostEffectBase.h"
#include "types_egg.h"

namespace EGG {
class ShadowTexture : public ModelSnapshot {
public:
    ShadowTexture(u16, int, u16);
    virtual ~ShadowTexture();

    enum Blend {
        cBlend_0,
        cBlend_1,
        cBlend_2,
        cBlend_3,
        cBlend_4,
        cBlend_5,
        cBlend_6,
        cBlend_7,
    };

    static void BeginDrawQuad(Blend blend);
    void ResetModel();
    void DrawQuad(const nw4r::math::MTX34& rMtx, const GXColor& rColor) const;
    static void SetMaterial(Blend blend);
    void SetUpTextureAndColor(const nw4r::math::MTX34& rMtx,
                              const GXColor& rColor) const;

    void Calc();
    void Draw(Screen*, bool, bool, bool);

    void Replace(EGG::ModelEx* pModelEx, const char* pName);

    // Temporary names, needed for regalloc
    void SetCapTexture0(CapTexture* pCapTexture) {
        POST_EFF_0xE4->setCapTexture(pCapTexture);
    }
    void SetCapTexture1(CapTexture* pCapTexture) {
        POST_EFF_0xE8->setCapTexture(pCapTexture);
    }

    // private:
    u16 SHORT_0x70;
    char UNK_0x72[0x74 - 0x72];
    f32 mUnk74; // at 0x74
    char UNK_0x78[0xB4 - 0x78];
    nw4r::math::MTX34 mTexMtx; // at 0xB4
    // TO-DO: May not be base
    PostEffectBase* POST_EFF_0xE4;
    PostEffectBase* POST_EFF_0xE8;
    u8 UNK_0xEC[0xFC - 0xEC];
    u8 UNK_0xFC[33 * 8]; // per-model flags, one byte each, stride 0x8
};
} // namespace EGG

#endif
