// Behaviour-equivalent tier: stage 0 picks its tables from the ST0 pairs, every other stage from ST1.
#include <revolution/GX.h>

// The tables the unit keeps in its data section, spelled with the values it stores there. The harness places
// retail's copies by their address; these are identified by what they hold.
const u32 TEVCOpTableST0[5] = {
    0xC008F8AF, 0xC008A89F, 0xC008AC8F, 0xC008FFF8, 0xC008FFFA,
};
const u32 TEVCOpTableST1[5] = {
    0xC008F80F, 0xC008089F, 0xC0080C8F, 0xC008FFF8, 0xC008FFF0,
};
const u32 TEVAOpTableST0[5] = {
    0xC108F2F0, 0xC108FFD0, 0xC108F2F0, 0xC108FFC0, 0xC108FFD0,
};
const u32 TEVAOpTableST1[5] = {
    0xC108F070, 0xC108FF80, 0xC108F070, 0xC108FFC0, 0xC108FF80,
};

void GXSetTevOp(GXTevStageID stage, GXTevMode mode) {
    const u32* color;
    const u32* alpha;
    u32 tevReg;

    if (stage == GX_TEVSTAGE0) {
        color = &TEVCOpTableST0[mode];
        alpha = &TEVAOpTableST0[mode];
    } else {
        color = &TEVCOpTableST1[mode];
        alpha = &TEVAOpTableST1[mode];
    }

    tevReg = gxdt->tevColor[stage];
    tevReg = (tevReg & 0xFF000000) | (*color & 0x00FFFFFF);
    GX_BP_LOAD_REG(tevReg);
    gxdt->tevColor[stage] = tevReg;

    tevReg = gxdt->tevAlpha[stage];
    tevReg = (tevReg & 0xF000000F) | (*alpha & 0x0FFFFFF0);
    GX_BP_LOAD_REG(tevReg);
    gxdt->tevAlpha[stage] = tevReg;
    gxdt->lastWriteWasXF = FALSE;
}
