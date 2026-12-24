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
class TextureBuffer;

class DrawPathBloom : public DrawPathBase, public IBinary<DrawPathBloom> {
    friend class ScnRenderer;

public:
    struct BlurParam {
        f32 mRadius;    // at 0x0
        f32 mIntensity; // at 0x4
        u8 unk8[0x20 - 0x8];
    };

    struct BinData {
        f32 threshold;          // at 0x0
        GXColor maskColor;      // at 0x4
        GXColor color;          // at 0x8
        u16 unkC;               // at 0xC
        u16 unkE;               // at 0xE
        BlurParam mBlur0;       // at 0x10
        BlurParam mBlur1;       // at 0x30
        BlurParam mBlur2;       // at 0x50
        u8 unk70;               // at 0x70
        u8 numBlurData;         // at 0x71
        u8 unk72[0x1A];         // at 0x72
        f32 unk8C;              // at 0x8C
        f32 unk90;              // at 0x90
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
    bool isFlag8() const {
        return mFlags & 0x8;
    }

private:
    enum Step {
        cStep_0,
        cStep_1,
        cStep_2,

        cStep_Max
    };

private:
    u8 mFlags;                                  // at 0x80
    u8 UNK_0x81[0x84 - 0x81];                    // at 0x81
    PostEffectMask* mpPostEffectMask;            // at 0x84
    PostEffectBlur* mpPostEffectBlur0;           // at 0x88
    PostEffectBlur* mpPostEffectBlur1;           // at 0x8C
    PostEffectBlurSimple* mpPostEffectBlurSimple; // at 0x90
    PostEffectBlurGather* mpPostEffectBlurGather; // at 0x94
    PostEffectSimple* mpPostEffectSimple;        // at 0x98
    TextureBuffer* mpTexBuffer;                 // at 0x9C
    BinData mData;                              // at 0xA0
};

} // namespace EGG

#endif
