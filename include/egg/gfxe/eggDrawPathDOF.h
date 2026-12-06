#ifndef EGG_GFXE_DRAW_PATH_DOF_H
#define EGG_GFXE_DRAW_PATH_DOF_H
#include <egg/types_egg.h>

#include <egg/gfxe/eggDrawPathBase.h>

namespace EGG {

// Forward declarations
class PostEffectBlur;
class PostEffectBlurSimple;
class PostEffectMask;
class PostEffectMaskDOF;
class TextureBuffer;

class DrawPathDOF : public DrawPathBase {
    friend class ScnRenderer;

public:
    DrawPathDOF();
    virtual ~DrawPathDOF();         // at 0x8
    virtual u16 getNumStep() const; // at 0x1C
    virtual void internalCalc();    // at 0x24
    virtual void internalDraw(u16); // at 0x28

private:
    enum Step {
        cStep_0,
        cStep_1,
        cStep_2,

        cStep_Max
    };

private:
    void internalDrawLite(u16 step);
    void internalDrawStandard(u16 step);

    char UNK_0x7C[0x80 - 0x7C];

public:
    s32 unk80; // at 0x80

private:
    char UNK_0x84[0xA0 - 0x84];
    PostEffectBlurSimple* mpPostEffectBlurSimple; // at 0xA0
    PostEffectBlur* mpPostEffectBlur;             // at 0xA4
    PostEffectMaskDOF* mpPostEffectMaskDOF;       // at 0xA8
    TextureBuffer* mpTextureBuffer;                // at 0xAC
    PostEffectMask* mpPostEffectMask;             // at 0xB0
};

} // namespace EGG

#endif
