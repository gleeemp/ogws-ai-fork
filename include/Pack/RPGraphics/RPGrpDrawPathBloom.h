#ifndef RP_GRAPHICS_DRAW_PATH_BLOOM_H
#define RP_GRAPHICS_DRAW_PATH_BLOOM_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpDrawPath.h>

#include <egg/gfxe.h>

//! @addtogroup rp_graphics
//! @{

class RPGrpDrawPathBloom : public RPGrpDrawPath {
public:
    RPGrpDrawPathBloom(EGG::ScnRenderer* pRenderer)
        : RPGrpDrawPath(pRenderer, pRenderer->getDrawPathBase(
                                       EGG::ScnRenderer::cDrawPath_Bloom)) {

        mpBloom = static_cast<EGG::DrawPathBloom*>(
            pRenderer->getDrawPathBase(EGG::ScnRenderer::cDrawPath_Bloom));
    }

    // fabricated: no surviving source shows this path being reached from the
    // manager; the binary interface is what the .pblm file is loaded into
    EGG::DrawPathBloom* GetBloom() const {
        return mpBloom;
    }

private:
    char unkC[0x10 - 0xC];
    EGG::DrawPathBloom* mpBloom; // at 0x10
    char UNK_0x14[0x34 - 0x14];
};

//! @}

#endif
