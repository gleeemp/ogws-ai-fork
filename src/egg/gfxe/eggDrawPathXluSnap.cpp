#include <egg/gfxe.h>

namespace EGG {

DrawPathXluSnap::DrawPathXluSnap() {
    BYTE_0x7C = 2;
    BYTE_0x7D = 0xFF;
    WORD_0x80 = 0;
    BUF_0x84 = NULL;
    BUF_0x88 = NULL;
    BUF_0x8C = NULL;
}

DrawPathXluSnap::~DrawPathXluSnap() {}

u16 DrawPathXluSnap::getNumStep() const {
    return cStep_Max;
}

void DrawPathXluSnap::internalCalc() {
    BUF_0x84 = NULL;
    BUF_0x88 = NULL;
    BUF_0x8C = NULL;
}

} // namespace EGG
