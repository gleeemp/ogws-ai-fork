#include <egg/gfxe.h>
#include <egg/gfxe/eggDrawPathDOF.h>
#include <egg/gfxe/eggPostEffectBlur.h>
#include <egg/gfxe/eggPostEffectBlurSimple.h>
#include <egg/gfxe/eggPostEffectMask.h>
#include <egg/gfxe/eggPostEffectMaskDOF.h>

namespace EGG {

u16 DrawPathDOF::getNumStep() const {
    return cStep_Max;
}

DrawPathDOF::~DrawPathDOF() {
    EGG_ASSERT(mpPostEffectMaskDOF);
    delete mpPostEffectMaskDOF;
    mpPostEffectMaskDOF = NULL;

    EGG_ASSERT(mpPostEffectBlur);
    delete mpPostEffectBlur;
    mpPostEffectBlur = NULL;

    EGG_ASSERT(mpPostEffectBlurSimple);
    delete mpPostEffectBlurSimple;
    mpPostEffectBlurSimple = NULL;

    EGG_ASSERT(mpPostEffectMask);
    delete mpPostEffectMask;
    mpPostEffectMask = NULL;
}

void DrawPathDOF::internalDraw(u16 step) {
    switch (step) {
    case 0:
        if (!isGlbFlag1()) {
            pushWorkBuffer(cWorkBuffer_0);
        }
        break;
    }

    if (unk80 == 3) {
        internalDrawLite(step);
    } else {
        internalDrawStandard(step);
    }

    switch (step) {
    case 1:
        popWorkBuffer(false);
        releaseEfb(cBufferType_3);
        break;

    case 2:
        if (mpTextureBuffer != NULL) {
            mpTextureBuffer->free();
            mpTextureBuffer = NULL;
        }
        break;
    }
}

} // namespace EGG
