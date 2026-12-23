#ifndef EGG_GFXE_DRAW_PATH_SHADOW_VOLUME_H
#define EGG_GFXE_DRAW_PATH_SHADOW_VOLUME_H
#include <egg/types_egg.h>

#include <egg/gfxe/eggDrawPathBase.h>

namespace EGG {

class DrawPathShadowVolume : public DrawPathBase {
    friend class ScnRenderer;

public:
    DrawPathShadowVolume();
    virtual ~DrawPathShadowVolume(); // at 0x8
    virtual u16 getNumStep() const;  // at 0x1C
    virtual void internalCalc();     // at 0x24
    virtual void internalDraw(u16);  // at 0x28

private:
    enum Step {
        cStep_0,
        cStep_1,
        cStep_2,

        cStep_Max
    };

public:
    u16 m_0x7A; // at 0x7A
    //! Flag word the draw path setup sets; public for RPGrpDrawPathManager
    u16 m_0x7C; // at 0x7C

    //! Sets the color used by the shadow volume outline
    void SetColor(const GXColor& rColor) { // fabricated
        m_0x88 = rColor;
    }

private:
    u8 m_0x7E;
    u8 m_0x7F;
    TextureBuffer* mpFull;
    TextureBuffer* m_0x84;
    GXColor m_0x88;
    int m_0x8C;
    u32 m_0x90;
    s16 m_0x94;
    u16 m_0x96;
};

} // namespace EGG

#endif
