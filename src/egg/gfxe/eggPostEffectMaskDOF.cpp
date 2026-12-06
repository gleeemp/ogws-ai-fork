#include <egg/gfxe.h>
#include <egg/gfxe/eggPostEffectMaskDOF.h>

namespace EGG {

void PostEffectMaskDOF::reset() {
    unk24 = 0;
    mBlendMode = cBlendMode_None;
}

const GXColor* PostEffectMaskDOF::getCenterColor() {
    static const GXColor color = {0, 255, 0, 255};
    return &color;
}

const GXColor* PostEffectMaskDOF::getFarColor() {
    static const GXColor color = {255, 0, 0, 0};
    return &color;
}

const GXColor* PostEffectMaskDOF::getNearColor() {
    static const GXColor color = {0, 0, 0, 0};
    return &color;
}

} // namespace EGG
