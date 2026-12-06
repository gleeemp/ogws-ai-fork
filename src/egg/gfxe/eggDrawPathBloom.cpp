#include <egg/gfxe.h>

namespace EGG {

u16 DrawPathBloom::getNumStep() const {
    return cStep_Max;
}

u32 DrawPathBloom::GetBinarySize() const {
    return sizeof(Bin);
}

u8 DrawPathBloom::GetVersion() const {
    return 1;
}

DrawPathBloom::~DrawPathBloom() {
    delete mpPostEffectMask;
    mpPostEffectMask = NULL;
    delete mpPostEffectBlurSimple;
    mpPostEffectBlurSimple = NULL;
    delete mpPostEffectBlur0;
    mpPostEffectBlur0 = NULL;
    delete mpPostEffectBlur1;
    mpPostEffectBlur1 = NULL;
    delete mpPostEffectBlurGather;
    mpPostEffectBlurGather = NULL;
    delete mpPostEffectSimple;
    mpPostEffectSimple = NULL;
}

static const struct {
    char unk[5];
    char type[5];
} sDrawPathBloomType = {"bbml", "PBLM"};

const char* DrawPathBloom::GetBinaryType() const {
    return sDrawPathBloomType.type;
}

} // namespace EGG
