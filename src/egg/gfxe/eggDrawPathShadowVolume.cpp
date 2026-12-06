#include <egg/gfxe.h>

namespace EGG {

DrawPathShadowVolume::DrawPathShadowVolume() {
    m_0x7C = 0;
    m_0x7E = 0;
    m_0x80 = 0;
    m_0x84 = 0;
    m_0x88 = 0;
    m_0x89 = 0;
    m_0x8A = 0;
    m_0x8B = 0xFF;
    m_0x8C = 2;
    m_0x90 = 0;
    m_0x94 = (u16)-1;
}

DrawPathShadowVolume::~DrawPathShadowVolume() {}

u16 DrawPathShadowVolume::getNumStep() const {
    return cStep_Max;
}

void DrawPathShadowVolume::internalCalc() {}

} // namespace EGG
