#ifndef EGG_GFXE_DRAW_PATH_DOF_H
#define EGG_GFXE_DRAW_PATH_DOF_H
#include <egg/types_egg.h>

#include <egg/gfxe/eggDrawPathBase.h>
#include <egg/prim/eggAssert.h>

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

    // Assumed names: the asserts give the parameter names and the lines
    void SetFocusDepth(f32 depth) {
        mFocusDepth = depth;
    }
    void SetFocusRange(f32 range) {
#line 119
        EGG_ASSERT(range > 0.f);
        mFocusRange = range;
    }
    void SetBlurRadius(f32 radius) {
#line 143
        EGG_ASSERT(radius > 0.f);
        unk90 = radius;
    }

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

    u16 unk7A;      // at 0x7A
    u16 mFlags;     // at 0x7C
    u8 mAlpha[2];   // at 0x7E

public:
    s32 unk80; // at 0x80

    // The game's scene code sets the focus fields from its own unit, with no
    // call in between, so the original build could reach them.
    f32 mFocusDepth; // at 0x84
    f32 mFocusRange; // at 0x88
    f32 unk8C;       // at 0x8C
    f32 unk90;       // at 0x90

private:
    char UNK_0x94[0x9C - 0x94];
    u32 unk9C;                         // at 0x9C
    PostEffectBlurSimple* mpBlurSimple; // at 0xA0
    PostEffectBlur* mpBlur;             // at 0xA4
    PostEffectMaskDOF* mpDOF;           // at 0xA8
    TextureBuffer* mpTextureBuffer;    // at 0xAC
    PostEffectMask* mpMask;            // at 0xB0
};

} // namespace EGG

#endif
