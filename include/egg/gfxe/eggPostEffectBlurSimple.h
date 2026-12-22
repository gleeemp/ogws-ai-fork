#ifndef EGG_GFXE_POST_EFFECT_BLUR_SIMPLE_H
#define EGG_GFXE_POST_EFFECT_BLUR_SIMPLE_H
#include "eggPostEffectBase.h"
#include "types_egg.h"

namespace EGG {

class PostEffectBlurSimple : public PostEffectBase {
public:
    PostEffectBlurSimple();
    virtual ~PostEffectBlurSimple() {}  // at 0x8
    virtual void reset();               // at 0x14
    virtual void setMaterialInternal(); // at 0x18

    void setRadius(f32 radius) {
        mBlurScale = radius;
    }
    void setIntensity(u8 intensity) {
        unk28 = intensity;
    }
    void setUnk2C(u32 value) {
        unk2C = value;
    }
    void setUnk30(u8 value) {
        unk30 = value;
    }

public:
    f32 mBlurScale;    // at 0x20
    GXColor mColor;    // at 0x24
    u8 unk28;          // at 0x28
    u32 unk2C;         // at 0x2C
    u8 unk30;          // at 0x30
    char unk31[0x34 - 0x31];
};

} // namespace EGG

#endif
