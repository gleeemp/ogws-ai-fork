#ifndef EGG_GFXE_DRAW_PATH_BLOOM_H
#define EGG_GFXE_DRAW_PATH_BLOOM_H
#include <egg/types_egg.h>

#include <egg/core.h>
#include <egg/gfxe/eggDrawPathBase.h>

namespace EGG {

// Forward declarations
class PostEffectBlur;
class PostEffectBlurGather;
class PostEffectBlurSimple;
class PostEffectMask;
class PostEffectSimple;

class DrawPathBloom : public DrawPathBase, public IBinary<DrawPathBloom> {
    friend class ScnRenderer;

public:
    struct BinData {
        char UNK_0x10[0xA4 - 0x10];
    };

public:
    DrawPathBloom();
    virtual ~DrawPathBloom();       // at 0x8
    virtual u16 getNumStep() const; // at 0x1C
    virtual void internalCalc();    // at 0x24
    virtual void internalDraw(u16); // at 0x28

    virtual void SetBinaryInner(const Bin&);   // at 0x8
    virtual void GetBinaryInner(Bin*) const;   // at 0xC
    virtual const char* GetBinaryType() const; // at 0x10
    virtual u32 GetBinarySize() const;         // at 0x14
    virtual u8 GetVersion() const;             // at 0x18

    void setFlag8() {
        mFlags |= 0x8;
    }
    void clearFlag8() {
        mFlags &= ~0x8;
    }

private:
    enum Step {
        cStep_0,
        cStep_1,
        cStep_2,

        cStep_Max
    };

private:
    u8 mFlags; // at 0x80
    char UNK_0x81[0x84 - 0x81];
    PostEffectMask* mpPostEffectMask;             // at 0x84
    PostEffectBlur* mpPostEffectBlur0;            // at 0x88
    PostEffectBlur* mpPostEffectBlur1;            // at 0x8C
    PostEffectBlurSimple* mpPostEffectBlurSimple; // at 0x90
    PostEffectBlurGather* mpPostEffectBlurGather; // at 0x94
    PostEffectSimple* mpPostEffectSimple;         // at 0x98
    char UNK_0x9C[0x134 - 0x9C];
};

} // namespace EGG

#endif
