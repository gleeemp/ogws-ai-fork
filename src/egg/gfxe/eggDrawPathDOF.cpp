#include <egg/gfxe.h>
#include <egg/gfxe/eggPostEffectMaskDOF.h>

namespace EGG {

u16 DrawPathDOF::getNumStep() const {
    return cStep_Max;
}

DrawPathDOF::~DrawPathDOF() {}

} // namespace EGG
