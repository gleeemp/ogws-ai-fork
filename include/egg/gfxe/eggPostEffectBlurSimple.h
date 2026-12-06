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
