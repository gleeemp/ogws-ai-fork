#include <revolution/GX.h>

static u32 TEVCOpTableST0[5] = {0xC008F8AF, 0xC008A89F, 0xC008AC8F,
                                0xC008FFF8, 0xC008FFFA};
static u32 TEVCOpTableST1[5] = {0xC008F80F, 0xC008089F, 0xC0080C8F,
                                0xC008FFF8, 0xC008FFF0};
static u32 TEVAOpTableST0[5] = {0xC108F2F0, 0xC108FFD0, 0xC108F2F0,
                                0xC108FFC0, 0xC108FFD0};
static u32 TEVAOpTableST1[5] = {0xC108F070, 0xC108FF80, 0xC108F070,
                                0xC108FFC0, 0xC108FF80};

void GXSetTevOp(GXTevStageID id, GXTevMode mode) {
    u32* ctmp;
    u32* atmp;
    u32 tevReg;

    if (id == GX_TEVSTAGE0) {
        ctmp = &TEVCOpTableST0[mode];
        atmp = &TEVAOpTableST0[mode];
    } else {
        ctmp = &TEVCOpTableST1[mode];
        atmp = &TEVAOpTableST1[mode];
    }

    tevReg = gxdt->tevColor[id];
    tevReg = (*ctmp & ~0xFF000000) | (tevReg & 0xFF000000);
    GX_BP_LOAD_REG(tevReg);
    gxdt->tevColor[id] = tevReg;

    tevReg = gxdt->tevAlpha[id];
    tevReg = (*atmp & ~0xFF00000F) | (tevReg & 0xFF00000F);
    GX_BP_LOAD_REG(tevReg);
    gxdt->tevAlpha[id] = tevReg;
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevColorIn(GXTevStageID stage, GXTevColorArg a, GXTevColorArg b,
                     GXTevColorArg c, GXTevColorArg d) {
    u32 cmd = gxdt->tevColor[stage];

    GX_BP_SET_TEVCOLORCOMBINER_A(cmd, a);
    GX_BP_SET_TEVCOLORCOMBINER_B(cmd, b);
    GX_BP_SET_TEVCOLORCOMBINER_C(cmd, c);
    GX_BP_SET_TEVCOLORCOMBINER_D(cmd, d);
    GX_BP_LOAD_REG(cmd);
    gxdt->tevColor[stage] = cmd;
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevAlphaIn(GXTevStageID stage, GXTevAlphaArg a, GXTevAlphaArg b,
                     GXTevAlphaArg c, GXTevAlphaArg d) {
    u32 cmd = gxdt->tevAlpha[stage];

    cmd = GX_BITSET(cmd, 16, 3, a);
    cmd = GX_BITSET(cmd, 19, 3, b);
    cmd = GX_BITSET(cmd, 22, 3, c);
    cmd = GX_BITSET(cmd, 25, 3, d);
    GX_BP_LOAD_REG(cmd);
    gxdt->tevAlpha[stage] = cmd;
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevColorOp(GXTevStageID stage, GXTevOp op, GXTevBias bias,
                     GXTevScale scale, GXBool clamp, GXTevRegID out_reg) {
    u32 tevReg = gxdt->tevColor[stage];

    GX_BP_SET_TEVCOLORCOMBINER_OP_OR_COMPARISON(tevReg, op & 1);
    if (op <= GX_TEV_SUB) {
        GX_BP_SET_TEVCOLORCOMBINER_SCALE_OR_COMPARE_MODE(tevReg, scale);
        GX_BP_SET_TEVCOLORCOMBINER_BIAS(tevReg, bias);
    } else {
        GX_BP_SET_TEVCOLORCOMBINER_SCALE_OR_COMPARE_MODE(tevReg,
                                                         (op >> 1) & 3);
        GX_BP_SET_TEVCOLORCOMBINER_BIAS(tevReg, GX_MAX_TEVBIAS);
    }

    GX_BP_SET_TEVCOLORCOMBINER_CLAMP(tevReg, clamp);
    GX_BP_SET_TEVCOLORCOMBINER_DEST(tevReg, out_reg);
    GX_BP_LOAD_REG(tevReg);
    gxdt->tevColor[stage] = tevReg;
    gxdt->lastWriteWasXF = GX_FALSE;
}

void GXSetTevAlphaOp(GXTevStageID stage, GXTevOp op, GXTevBias bias,
                     GXTevScale scale, GXBool clamp, GXTevRegID out_reg) {
    u32 tevReg = gxdt->tevAlpha[stage];

    // Alpha combiner fields: SUB [13], SCALE [10:11], BIAS [14:15],
    // CLAMP [12], DEST [8:9]
    tevReg = GX_BITSET(tevReg, 13, 1, op & 1);
    if (op <= GX_TEV_SUB) {
        tevReg = GX_BITSET(tevReg, 10, 2, scale);
        tevReg = GX_BITSET(tevReg, 14, 2, bias);
    } else {
        tevReg = GX_BITSET(tevReg, 10, 2, (op >> 1) & 3);
        tevReg = GX_BITSET(tevReg, 14, 2, GX_MAX_TEVBIAS);
    }

    tevReg = GX_BITSET(tevReg, 12, 1, clamp);
    tevReg = GX_BITSET(tevReg, 8, 2, out_reg);
    GX_BP_LOAD_REG(tevReg);
    gxdt->tevAlpha[stage] = tevReg;
    gxdt->lastWriteWasXF = GX_FALSE;
}

void GXSetTevColor(GXTevRegID id, GXColor color) {
    u32 rgba = *(u32*)&color;
    u32 regRA = (GX_BP_REG_TEVREG0LO + id * 2) << GX_BP_OPCODE_SHIFT;
    u32 regBG = (GX_BP_REG_TEVREG0HI + id * 2) << GX_BP_OPCODE_SHIFT;

    // 8-bit colors only fill the low byte of each 11-bit component.
    regRA = GX_BITSET(regRA, 24, 8, rgba >> 24);
    regRA = GX_BITSET(regRA, 12, 8, rgba);
    regBG = GX_BITSET(regBG, 24, 8, rgba >> 8);
    regBG = GX_BITSET(regBG, 12, 8, rgba >> 16);

    // The hardware needs the high register three times to latch it.
    GX_BP_LOAD_REG(regRA);
    GX_BP_LOAD_REG(regBG);
    GX_BP_LOAD_REG(regBG);
    GX_BP_LOAD_REG(regBG);

    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevColorS10(GXTevRegID id, GXColorS10 color) {
    u32 redGreen = *(u32*)&color.r;
    u32 blueAlpha = *(u32*)&color.b;
    u32 regRA;
    u32 regBG;

    regRA = (GX_BP_REG_TEVREG0LO + id * 2) << GX_BP_OPCODE_SHIFT;
    GX_BP_SET_TEVREGLO_RED(regRA, redGreen >> 16);
    GX_BP_SET_TEVREGLO_ALPHA(regRA, blueAlpha);

    regBG = (GX_BP_REG_TEVREG0HI + id * 2) << GX_BP_OPCODE_SHIFT;
    GX_BP_SET_TEVREGHI_BLUE(regBG, blueAlpha >> 16);
    GX_BP_SET_TEVREGHI_GREEN(regBG, redGreen);

    GX_BP_LOAD_REG(regRA);
    GX_BP_LOAD_REG(regBG);
    GX_BP_LOAD_REG(regBG);
    GX_BP_LOAD_REG(regBG);

    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevKColor(GXTevKColorID id, GXColor color) {
    u32 rgba = *(u32*)&color;
    u32 regRA = (GX_BP_REG_TEVREG0LO + id * 2) << GX_BP_OPCODE_SHIFT;
    u32 regBG = (GX_BP_REG_TEVREG0HI + id * 2) << GX_BP_OPCODE_SHIFT;

    // Bits 8-11 = 8 selects the konstant color registers.
    regRA = GX_BITSET(regRA, 24, 8, rgba >> 24);
    regRA = GX_BITSET(regRA, 12, 8, rgba);
    regRA = GX_BITSET(regRA, 8, 4, 8);
    regBG = GX_BITSET(regBG, 24, 8, rgba >> 8);
    regBG = GX_BITSET(regBG, 12, 8, rgba >> 16);
    regBG = GX_BITSET(regBG, 8, 4, 8);

    GX_BP_LOAD_REG(regRA);
    GX_BP_LOAD_REG(regBG);

    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel) {
    u32* reg = &gxdt->tevKSel[stage >> 1];

    if (stage & 1) {
        GX_BP_SET_TEVKSEL_KCSEL_ODD(*reg, sel);
    } else {
        GX_BP_SET_TEVKSEL_KCSEL_EVEN(*reg, sel);
    }
    GX_BP_LOAD_REG(*reg);
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel) {
    u32* reg = &gxdt->tevKSel[stage >> 1];

    if (stage & 1) {
        GX_BP_SET_TEVKSEL_KASEL_ODD(*reg, sel);
    } else {
        GX_BP_SET_TEVKSEL_KASEL_EVEN(*reg, sel);
    }
    GX_BP_LOAD_REG(*reg);
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel rasSel,
                      GXTevSwapSel texSel) {
    u32* reg = &gxdt->tevAlpha[stage];

    *reg = GX_BITSET(*reg, 30, 2, rasSel);
    *reg = GX_BITSET(*reg, 28, 2, texSel);
    GX_BP_LOAD_REG(*reg);
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red,
                           GXTevColorChan green, GXTevColorChan blue,
                           GXTevColorChan alpha) {
    GX_BP_SET_TEVKSEL_SWAP_RB(gxdt->tevKSel[table * 2], red);
    GX_BP_SET_TEVKSEL_SWAP_GA(gxdt->tevKSel[table * 2], green);
    GX_BP_LOAD_REG(gxdt->tevKSel[table * 2]);
    GX_BP_SET_TEVKSEL_SWAP_RB(gxdt->tevKSel[table * 2 + 1], blue);
    GX_BP_SET_TEVKSEL_SWAP_GA(gxdt->tevKSel[table * 2 + 1], alpha);
    GX_BP_LOAD_REG(gxdt->tevKSel[table * 2 + 1]);
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1,
                       u8 ref1) {
    u32 cmd = 0xF3000000;

    GX_BP_SET_ALPHACOMPARE_REF0(cmd, ref0);
    GX_BP_SET_ALPHACOMPARE_REF1(cmd, ref1);
    GX_BP_SET_ALPHACOMPARE_COMP0(cmd, comp0);
    GX_BP_SET_ALPHACOMPARE_COMP1(cmd, comp1);
    GX_BP_SET_ALPHACOMPARE_LOGIC(cmd, op);
    GX_BP_LOAD_REG(cmd);
    gxdt->lastWriteWasXF = FALSE;
}

void GXSetZTexture(GXZTexOp op, GXTexFmt fmt, u32 bias) {
    u32 zenv0;
    u32 zenv1;
    u32 type;

    zenv0 = GX_BITSET(0, 8, 24, bias);
    zenv0 = GX_BITSET(zenv0, 0, 8, 0xF4);

    switch (fmt) {
    case GX_TF_Z8:
        type = 0;
        break;
    case GX_TF_Z16:
        type = 1;
        break;
    case GX_TF_Z24X8:
        type = 2;
        break;
    default:
        type = 2;
        break;
    }

    zenv1 = GX_BITSET(0, 30, 2, type);
    zenv1 = GX_BITSET(zenv1, 28, 2, op);
    zenv1 = GX_BITSET(zenv1, 0, 8, 0xF5);

    GX_BP_LOAD_REG(zenv0);
    GX_BP_LOAD_REG(zenv1);
    gxdt->lastWriteWasXF = GX_FALSE;
}

void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map,
                   GXChannelID color) {
    u32* ptref;
    u32 tmap;
    u32 tcoord;
    static u32 c2r[] = {0, 1, 0, 1, 0, 1, 7, 5, 6};

    ptref = &gxdt->tref[stage / 2];
    gxdt->texmapId[stage] = map;
    tmap = map & ~GX_TEX_DISABLE;
    tmap = (tmap >= GX_MAX_TEXMAP) ? GX_TEXMAP0 : tmap;

    if (coord >= GX_MAX_TEXCOORD) {
        tcoord = GX_TEXCOORD0;
        gxdt->tevTcEnab = gxdt->tevTcEnab & ~(1 << stage);
    } else {
        tcoord = coord;
        gxdt->tevTcEnab = gxdt->tevTcEnab | (1 << stage);
    }

    if (stage & 1) {
        GX_BP_SET_RAS1_TREF_TEXMAP_ODD(*ptref, tmap);
        GX_BP_SET_RAS1_TREF_TEXCOORD_ODD(*ptref, tcoord);
        GX_BP_SET_RAS1_TREF_COLORCHAN_ODD(
            *ptref, (color == GX_COLOR_NULL) ? 7 : c2r[color]);
        GX_BP_SET_RAS1_TREF_ENABLE_TEX_ODD(
            *ptref, (map != GX_TEXMAP_NULL) && !(map & GX_TEX_DISABLE));
    } else {
        GX_BP_SET_RAS1_TREF_TEXMAP_EVEN(*ptref, tmap);
        GX_BP_SET_RAS1_TREF_TEXCOORD_EVEN(*ptref, tcoord);
        GX_BP_SET_RAS1_TREF_COLORCHAN_EVEN(
            *ptref, (color == GX_COLOR_NULL) ? 7 : c2r[color]);
        GX_BP_SET_RAS1_TREF_ENABLE_TEX_EVEN(
            *ptref, (map != GX_TEXMAP_NULL) && !(map & GX_TEX_DISABLE));
    }

    GX_BP_LOAD_REG(*ptref);
    gxdt->lastWriteWasXF = GX_FALSE;
    gxdt->gxDirtyFlags |= 1;
}

void GXSetNumTevStages(u8 num) {
    gxdt->genMode = GX_BITSET(gxdt->genMode, 18, 4, num - 1);
    gxdt->gxDirtyFlags |= 4;
}
