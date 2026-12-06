#include <egg/gfxe.h>
#include <egg/gfxe/eggPostEffectMaskDOF.h>

namespace EGG {

PostEffectMaskDOF::PostEffectMaskDOF() {
    unk20 = 8;
    unk24 = 0;
    unk34 = 0.5f;
    unk38 = 0.0f;
    unk3C = 1.0f;
    unk40 = 0.0f;
    unk44 = 0.0f;
    unk48 = 0.1f;
    unk4C = 3;

    unk28 = new CpuTexture(0x40, 0x40, GX_TF_RGBA8);
    unk28->configure();
    unk28->alloc();

    unk30 = new CpuTexture(0x100, 4, GX_TF_RGBA8);
    unk30->configure();
    unk30->alloc();

    unk28->setWrapS(GX_CLAMP);
    unk28->setWrapT(GX_CLAMP);
    unk30->setWrapS(GX_CLAMP);
    unk30->setWrapT(GX_CLAMP);

    setUpGradation();
}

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
