#ifndef EGG_GFXE_POST_EFFECT_MASK_DOF_H
#define EGG_GFXE_POST_EFFECT_MASK_DOF_H
#include <egg/gfxe/eggPostEffectBase.h>

namespace EGG {

// Forward declarations
class CpuTexture;

class PostEffectMaskDOF : public PostEffectBase {
public:
    PostEffectMaskDOF();

    virtual void reset();               // at 0x14
    virtual void setMaterialInternal(); // at 0x18

    void setUpGradation();
    void draw(f32 x, f32 y);

    static const GXColor* getCenterColor();
    static const GXColor* getFarColor();
    static const GXColor* getNearColor();

    void setStart(f32 start) {
        EGG_ASSERT(start >= 0.f && start <= 1.f);
        unk38 = start;
    }
    void setEnd(f32 end) {
        EGG_ASSERT(end >= 0.f && end <= 1.f);
        unk34 = end;
    }
    void setCenter(f32 center) {
        EGG_ASSERT(center >= 0.f && center <= 1.f);
        unk3C = center;
    }

private:
    u8 unk20; // at 0x20
    u32 unk24; // at 0x24
    CpuTexture* unk28; // at 0x28
    u32 unk2C;         // at 0x2C
    CpuTexture* unk30; // at 0x30
    f32 unk34; // at 0x34
    f32 unk38; // at 0x38
    f32 unk3C; // at 0x3C
    f32 unk40; // at 0x40
    f32 unk44; // at 0x44
    f32 unk48; // at 0x48
    u32 unk4C; // at 0x4C
};

} // namespace EGG

#endif
