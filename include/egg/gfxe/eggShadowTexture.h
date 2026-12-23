#ifndef EGG_GFXE_SHADOW_TEXTURE_H
#define EGG_GFXE_SHADOW_TEXTURE_H
#include "eggModelSnapshot.h"
#include "eggPostEffectBlur.h"
#include "eggPostEffectBlurSimple.h"
#include "types_egg.h"

#include <nw4r/g3d.h>
#include <nw4r/math.h>

namespace EGG {

// Forward declarations
class ModelEx;
class Screen;

class ShadowTexture : public ModelSnapshot {
public:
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

    enum {
        EFFECT_MTX_MAX = 32,
    };

    ShadowTexture(u16 size, u16 format, u16 mdlMax);
    virtual ~ShadowTexture();

    static void BeginDrawQuad(Blend blend);
    void ResetModel();
    void DrawQuad(const nw4r::math::MTX34& rMtx, const GXColor& rColor) const;
    static void SetMaterial(Blend blend);
    void SetUpTextureAndColor(const nw4r::math::MTX34& rMtx,
                              const GXColor& rColor) const;

    void Calc();
    void Draw(Screen*, bool, bool, bool);

    void Replace(EGG::ModelEx* pModelEx, const char* pName);
    void ResetEffectMtx();

    // Assumed names: the light direction and blur radius setters
    void SetLightDir(const nw4r::math::VEC3& rDir) {
        VEC_0x78 = rDir;
    }
    // Assumed name: the assert gives the parameter name and the line
    void SetAdjust(f32 adjust) {
#line 191
        EGG_ASSERT(adjust >= 0.f);
        mUnk74 = adjust;
    }
    void SetBlurRadius(int i, f32 radius) {
        BlurParam param = mBlurParam[i];
        param.radius = radius;
        mBlurParam[i] = param;
    }
    void SetBlurParam(int i, f32 radius, u8 alpha) {
        BlurParam param = {radius, alpha};
        mBlurParam[i] = param;
    }

    // Temporary names, needed for regalloc
    void SetCapTexture0(CapTexture* pCapTexture) {
        POST_EFF_0xE4->setCapTexture(pCapTexture);
    }
    void SetCapTexture1(CapTexture* pCapTexture) {
        POST_EFF_0xE8->setCapTexture(pCapTexture);
    }

private:
    struct BlurParam {
        f32 radius; // at 0x0
        u8 alpha;   // at 0x4
    };

    struct EffectMtxSet {
        nw4r::g3d::ResTexSrt texSrt; // at 0x0
        u8 texMapID;                // at 0x4
    };

    void CalcShadow();
    void CalcProjectionMatrix();
    void DrawShape();

public:
    u16 SHORT_0x70;
    union {
        u8 BYTE_0x72;
        char UNK_0x72[0x74 - 0x72];
    };
    f32 mUnk74;
    nw4r::math::VEC3 VEC_0x78;
    nw4r::math::MTX34 mLightMtx;      // at 0x84
    nw4r::math::MTX34 mProjectionMtx; // at 0xB4
    PostEffectBlur* POST_EFF_0xE4;
    PostEffectBlurSimple* POST_EFF_0xE8;
    BlurParam mBlurParam[2];                   // at 0xEC
    u8 mEffectMtxNum;                          // at 0xFC
    EffectMtxSet mEffectMtxSet[EFFECT_MTX_MAX]; // at 0x100
};

} // namespace EGG

#endif
