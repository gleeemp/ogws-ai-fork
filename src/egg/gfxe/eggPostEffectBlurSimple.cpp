#include <egg/gfxe.h>

namespace EGG {

PostEffectBlurSimple::PostEffectBlurSimple() {}

void PostEffectBlurSimple::reset() {
    unk28 = 0x80;
    mBlurScale = 1.0f;
    unk2C = 2;
    mColor = (GXColor){255, 255, 255, 255};
    unk30 = 1;
    mBlendMode = (BlendMode)6;
}

} // namespace EGG
