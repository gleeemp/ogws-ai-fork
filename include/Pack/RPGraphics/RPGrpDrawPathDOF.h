#ifndef RP_GRAPHICS_DRAW_PATH_DOF_H
#define RP_GRAPHICS_DRAW_PATH_DOF_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpDrawPath.h>

#include <egg/gfxe.h>

//! @addtogroup rp_graphics
//! @{

class RPGrpDrawPathDOF : public RPGrpDrawPath {
public:
    RPGrpDrawPathDOF(EGG::ScnRenderer* pRenderer)
        : RPGrpDrawPath(pRenderer, pRenderer->getDrawPathBase(
                                       EGG::ScnRenderer::cDrawPath_DOF)) {

        mpDOF = static_cast<EGG::DrawPathDOF*>(
            pRenderer->getDrawPathBase(EGG::ScnRenderer::cDrawPath_DOF));

        mpDOF->unk80 = 0;
    }

    // The game's scene code reaches the EGG path straight through this member
    // (retail stores into its fields with no call in between).
    EGG::DrawPathDOF* mpDOF; // at 0xC
};

//! @}

#endif
