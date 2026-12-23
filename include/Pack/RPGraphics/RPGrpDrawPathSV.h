#ifndef RP_GRAPHICS_DRAW_PATH_SV_H
#define RP_GRAPHICS_DRAW_PATH_SV_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpDrawPath.h>

#include <egg/gfxe.h>

//! @addtogroup rp_graphics
//! @{

class RPGrpDrawPathSV : public RPGrpDrawPath {
public:
    RPGrpDrawPathSV(EGG::ScnRenderer* pRenderer)
        : RPGrpDrawPath(pRenderer, pRenderer->getDrawPathBase(
                                       EGG::ScnRenderer::cDrawPath_SV)) {

        mpSV = static_cast<EGG::DrawPathShadowVolume*>(
            pRenderer->getDrawPathBase(EGG::ScnRenderer::cDrawPath_SV));
    }

    // fabricated: accessor for the shadow volume color set by the caller
    EGG::DrawPathShadowVolume* GetDrawPathShadowVolume() const {
        return mpSV;
    }

private:
    EGG::DrawPathShadowVolume* mpSV; // at 0xC
};

//! @}

#endif
