#include <revolution/GX.h>
#include <revolution/VI.h>

GXRenderModeObj GXNtsc480IntDf = {
    VI_TVMODE_NTSC_INT, // tvInfo
    640,                // fbWidth
    480,                // efbHeight
    480,                // xfbHeight
    40,                 // viXOrigin
    0,                  // viYOrigin
    640,                // viWidth
    480,                // viHeight
    VI_XFBMODE_DF,      // xfbMode
    GX_FALSE,           // field_rendering
    GX_FALSE,           // aa
    {
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
    },                       // sample_pattern
    {8, 8, 10, 12, 10, 8, 8} // vfilter
};

GXRenderModeObj GXMpal480IntDf = {
    VI_TVMODE_MPAL_INT, // tvInfo
    640,                // fbWidth
    480,                // efbHeight
    480,                // xfbHeight
    40,                 // viXOrigin
    0,                  // viYOrigin
    640,                // viWidth
    480,                // viHeight
    VI_XFBMODE_DF,      // xfbMode
    GX_FALSE,           // field_rendering
    GX_FALSE,           // aa
    {
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
    },                       // sample_pattern
    {8, 8, 10, 12, 10, 8, 8} // vfilter
};

GXRenderModeObj GXPal528IntDf = {
    VI_TVMODE_PAL_INT, // tvInfo
    640,               // fbWidth
    528,               // efbHeight
    528,               // xfbHeight
    40,                // viXOrigin
    23,                // viYOrigin
    640,               // viWidth
    528,               // viHeight
    VI_XFBMODE_DF,     // xfbMode
    GX_FALSE,          // field_rendering
    GX_FALSE,          // aa
    {
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
    },                       // sample_pattern
    {8, 8, 10, 12, 10, 8, 8} // vfilter
};

GXRenderModeObj GXEurgb60Hz480IntDf = {
    VI_TVMODE_EURGB60_INT, // tvInfo
    640,                   // fbWidth
    480,                   // efbHeight
    480,                   // xfbHeight
    40,                    // viXOrigin
    0,                     // viYOrigin
    640,                   // viWidth
    480,                   // viHeight
    VI_XFBMODE_DF,         // xfbMode
    GX_FALSE,              // field_rendering
    GX_FALSE,              // aa
    {
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
        {6, 6},
    },                       // sample_pattern
    {8, 8, 10, 12, 10, 8, 8} // vfilter
};

#define GEN_MSLOC(xs0, ys0, xs1, ys1, xs2, ys2, rid)                          \
    (((rid) << 24) | ((ys2) << 20) | ((xs2) << 16) | ((ys1) << 12) |           \
     ((xs1) << 8) | ((ys0) << 4) | (xs0))

static u32 __GXGetNumXfbLines(u32 efbHt, u32 iScale) {
    u32 count, realHt, iScaleD;

    count = (efbHt - 1) * 256;
    realHt = count / iScale + 1;

    iScaleD = iScale;
    if (iScaleD > 0x80 && iScaleD < 0x100) {
        while ((iScaleD & 0x01) == 0) {
            iScaleD >>= 1;
        }

        if ((efbHt % iScaleD) == 0) {
            ++realHt;
        }
    }

    if (realHt > 1024) {
        realHt = 1024;
    }

    return realHt;
}

void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    gxdt->dispCopySrc = 0;
    gxdt->dispCopySrc = GX_BITSET(gxdt->dispCopySrc, 22, 10, left);
    gxdt->dispCopySrc = GX_BITSET(gxdt->dispCopySrc, 12, 10, top);
    gxdt->dispCopySrc = GX_BITSET(gxdt->dispCopySrc, 0, 8, 0x49);

    gxdt->dispCopySize = 0;
    gxdt->dispCopySize = GX_BITSET(gxdt->dispCopySize, 22, 10, wd - 1);
    gxdt->dispCopySize = GX_BITSET(gxdt->dispCopySize, 12, 10, ht - 1);
    gxdt->dispCopySize = GX_BITSET(gxdt->dispCopySize, 0, 8, 0x4A);
}

void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht) {
    gxdt->texCopySrc = 0;
    gxdt->texCopySrc = GX_BITSET(gxdt->texCopySrc, 22, 10, left);
    gxdt->texCopySrc = GX_BITSET(gxdt->texCopySrc, 12, 10, top);
    gxdt->texCopySrc = GX_BITSET(gxdt->texCopySrc, 0, 8, 0x49);

    gxdt->texCopySize = 0;
    gxdt->texCopySize = GX_BITSET(gxdt->texCopySize, 22, 10, wd - 1);
    gxdt->texCopySize = GX_BITSET(gxdt->texCopySize, 12, 10, ht - 1);
    gxdt->texCopySize = GX_BITSET(gxdt->texCopySize, 0, 8, 0x4A);
}

void GXSetDispCopyDst(u16 wd, u16 ht) {
    u16 stride = wd * 2;

    gxdt->dispCopyDst = 0;
    gxdt->dispCopyDst = GX_BITSET_TRUNC(gxdt->dispCopyDst, 22, 10, stride >> 5);
    gxdt->dispCopyDst = GX_BITSET(gxdt->dispCopyDst, 0, 8, 0x4D);
}

void GXSetTexCopyDst(u16 wd, u16 ht, GXTexFmt fmt, GXBool mipmap) {
    u32 rowTiles, colTiles, cmpTiles;
    u32 peTexFmt;
    u32 peTexFmtH;

    gxdt->texCopyMipmap = 0;

    peTexFmt = (u32)(fmt & 0xF);
    if (fmt == GX_TF_Z16) {
        peTexFmt = 0xB;
    }

    switch (fmt) {
    case GX_TF_I4:
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_IA8:
    case GX_CTF_YUVA8:
        gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 15, 2, 3);
        break;
    default:
        gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 15, 2, 2);
        break;
    }

    gxdt->texCopyMipmap = (fmt & 0x10) != 0;

    peTexFmtH = (peTexFmt & 0x8) >> 3;
    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 28, 1, peTexFmtH);
    peTexFmt = peTexFmt & 0x7;

    __GetImageTileCount(fmt, wd, ht, &rowTiles, &colTiles, &cmpTiles);

    gxdt->texCopyDst = 0;
    gxdt->texCopyDst =
        GX_BITSET_TRUNC(gxdt->texCopyDst, 22, 10, rowTiles * cmpTiles);
    gxdt->texCopyDst = GX_BITSET(gxdt->texCopyDst, 0, 8, 0x4D);

    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 22, 1, mipmap);
    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 25, 3, peTexFmt);
}

void GXSetDispCopyFrame2Field(GXCopyMode mode) {
    gxdt->dispCopyMisc = GX_BITSET(gxdt->dispCopyMisc, 18, 2, mode);
    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 18, 2, 0);
}

void GXSetCopyClamp(GXCopyClamp clamp) {
    gxdt->dispCopyMisc = GX_BITSET_TRUNC(gxdt->dispCopyMisc, 31, 1, clamp);
    gxdt->dispCopyMisc = GX_BITSET_TRUNC(gxdt->dispCopyMisc, 30, 1, clamp);
    gxdt->texCopyMisc = GX_BITSET_TRUNC(gxdt->texCopyMisc, 31, 1, clamp);
    gxdt->texCopyMisc = GX_BITSET_TRUNC(gxdt->texCopyMisc, 30, 1, clamp);
}

u32 GXGetNumXfbLines(u16 efbHeight, f32 yScale) {
    u32 iScale;

    iScale = (u32)(256.0f / yScale) & 0x1FF;
    return (u16)__GXGetNumXfbLines((u32)efbHeight, iScale);
}

f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight) {
    f32 fScale, yScale;
    u32 iScale, tgtHt, realHt;

    tgtHt = xfbHeight;
    yScale = (f32)xfbHeight / (f32)efbHeight;
    iScale = (u32)(256.0f / yScale) & 0x1FF;
    realHt = __GXGetNumXfbLines((u32)efbHeight, iScale);

    while (realHt > xfbHeight) {
        tgtHt--;
        yScale = (f32)tgtHt / (f32)efbHeight;
        iScale = (u32)(256.0f / yScale) & 0x1FF;
        realHt = __GXGetNumXfbLines((u32)efbHeight, iScale);
    }

    fScale = yScale;
    while (realHt < xfbHeight) {
        fScale = yScale;
        tgtHt++;
        yScale = (f32)tgtHt / (f32)efbHeight;
        iScale = (u32)(256.0f / yScale) & 0x1FF;
        realHt = __GXGetNumXfbLines((u32)efbHeight, iScale);
    }

    return fScale;
}

u32 GXSetDispCopyYScale(f32 vscale) {
    GXBool enable;
    u32 iScale;
    u32 ht;
    u32 reg;

    iScale = (u32)(256.0f / vscale) & 0x1FF;
    enable = (iScale != 0x100);

    reg = 0;
    reg = GX_BITSET(reg, 23, 9, iScale);
    reg = GX_BITSET(reg, 0, 8, 0x4E);
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = reg;
    gxdt->lastWriteWasXF = 0;

    gxdt->dispCopyMisc = GX_BITSET(gxdt->dispCopyMisc, 21, 1, enable);
    ht = GX_BITGET(gxdt->dispCopySize, 12, 10) + 1;

    return __GXGetNumXfbLines(ht, iScale);
}

void GXSetCopyClear(GXColor clearClr, u32 clearZ) {
    u32 reg;

    reg = 0;
    reg = GX_BITSET(reg, 24, 8, clearClr.r);
    reg = GX_BITSET(reg, 16, 8, clearClr.a);
    reg = GX_BITSET(reg, 0, 8, 0x4F);
    GX_BP_LOAD_REG(reg);

    reg = 0;
    reg = GX_BITSET(reg, 24, 8, clearClr.b);
    reg = GX_BITSET(reg, 16, 8, clearClr.g);
    reg = GX_BITSET(reg, 0, 8, 0x50);
    GX_BP_LOAD_REG(reg);

    reg = 0;
    reg = GX_BITSET(reg, 8, 24, clearZ);
    reg = GX_BITSET(reg, 0, 8, 0x51);
    GX_BP_LOAD_REG(reg);

    gxdt->lastWriteWasXF = 0;
}

void GXSetCopyFilter(GXBool aa, const u8 sample_pattern[12][2], GXBool vf,
                     const u8 vfilter[7]) {
    u32 msLoc[4];
    u32 coeff0, coeff1;

    if (aa) {
        msLoc[0] = 0;
        msLoc[0] = GX_BITSET(msLoc[0], 28, 4, sample_pattern[0][0]);
        msLoc[0] = GX_BITSET(msLoc[0], 24, 4, sample_pattern[0][1]);
        msLoc[0] = GX_BITSET(msLoc[0], 20, 4, sample_pattern[1][0]);
        msLoc[0] = GX_BITSET(msLoc[0], 16, 4, sample_pattern[1][1]);
        msLoc[0] = GX_BITSET(msLoc[0], 12, 4, sample_pattern[2][0]);
        msLoc[0] = GX_BITSET(msLoc[0], 8, 4, sample_pattern[2][1]);
        msLoc[0] = GX_BITSET(msLoc[0], 0, 8, 1);

        msLoc[1] = 0;
        msLoc[1] = GX_BITSET(msLoc[1], 28, 4, sample_pattern[3][0]);
        msLoc[1] = GX_BITSET(msLoc[1], 24, 4, sample_pattern[3][1]);
        msLoc[1] = GX_BITSET(msLoc[1], 20, 4, sample_pattern[4][0]);
        msLoc[1] = GX_BITSET(msLoc[1], 16, 4, sample_pattern[4][1]);
        msLoc[1] = GX_BITSET(msLoc[1], 12, 4, sample_pattern[5][0]);
        msLoc[1] = GX_BITSET(msLoc[1], 8, 4, sample_pattern[5][1]);
        msLoc[1] = GX_BITSET(msLoc[1], 0, 8, 2);

        msLoc[2] = 0;
        msLoc[2] = GX_BITSET(msLoc[2], 28, 4, sample_pattern[6][0]);
        msLoc[2] = GX_BITSET(msLoc[2], 24, 4, sample_pattern[6][1]);
        msLoc[2] = GX_BITSET(msLoc[2], 20, 4, sample_pattern[7][0]);
        msLoc[2] = GX_BITSET(msLoc[2], 16, 4, sample_pattern[7][1]);
        msLoc[2] = GX_BITSET(msLoc[2], 12, 4, sample_pattern[8][0]);
        msLoc[2] = GX_BITSET(msLoc[2], 8, 4, sample_pattern[8][1]);
        msLoc[2] = GX_BITSET(msLoc[2], 0, 8, 3);

        msLoc[3] = 0;
        msLoc[3] = GX_BITSET(msLoc[3], 28, 4, sample_pattern[9][0]);
        msLoc[3] = GX_BITSET(msLoc[3], 24, 4, sample_pattern[9][1]);
        msLoc[3] = GX_BITSET(msLoc[3], 20, 4, sample_pattern[10][0]);
        msLoc[3] = GX_BITSET(msLoc[3], 16, 4, sample_pattern[10][1]);
        msLoc[3] = GX_BITSET(msLoc[3], 12, 4, sample_pattern[11][0]);
        msLoc[3] = GX_BITSET(msLoc[3], 8, 4, sample_pattern[11][1]);
        msLoc[3] = GX_BITSET(msLoc[3], 0, 8, 4);
    } else {
        msLoc[0] = GEN_MSLOC(6, 6, 6, 6, 6, 6, 1);
        msLoc[1] = GEN_MSLOC(6, 6, 6, 6, 6, 6, 2);
        msLoc[2] = GEN_MSLOC(6, 6, 6, 6, 6, 6, 3);
        msLoc[3] = GEN_MSLOC(6, 6, 6, 6, 6, 6, 4);
    }

    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = msLoc[0];
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = msLoc[1];
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = msLoc[2];
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = msLoc[3];

    coeff0 = 0;
    coeff0 = GX_BITSET(coeff0, 0, 8, 0x53);
    coeff1 = 0;
    coeff1 = GX_BITSET(coeff1, 0, 8, 0x54);

    if (vf) {
        coeff0 = GX_BITSET(coeff0, 26, 6, vfilter[0]);
        coeff0 = GX_BITSET(coeff0, 20, 6, vfilter[1]);
        coeff0 = GX_BITSET(coeff0, 14, 6, vfilter[2]);
        coeff0 = GX_BITSET(coeff0, 8, 6, vfilter[3]);
        coeff1 = GX_BITSET(coeff1, 26, 6, vfilter[4]);
        coeff1 = GX_BITSET(coeff1, 20, 6, vfilter[5]);
        coeff1 = GX_BITSET(coeff1, 14, 6, vfilter[6]);
    } else {
        coeff0 = GX_BITSET(coeff0, 26, 6, 0);
        coeff0 = GX_BITSET(coeff0, 20, 6, 0);
        coeff0 = GX_BITSET(coeff0, 14, 6, 21);
        coeff0 = GX_BITSET(coeff0, 8, 6, 22);
        coeff1 = GX_BITSET(coeff1, 26, 6, 21);
        coeff1 = GX_BITSET(coeff1, 20, 6, 0);
        coeff1 = GX_BITSET(coeff1, 14, 6, 0);
    }

    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = coeff0;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = coeff1;
    gxdt->lastWriteWasXF = 0;
}

void GXSetDispCopyGamma(u32 gamma) {
    gxdt->dispCopyMisc = GX_BITSET(gxdt->dispCopyMisc, 23, 2, gamma);
}

void GXCopyDisp(void* dest, GXBool clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    GXBool changePeCtrl;

    if (clear) {
        reg = gxdt->zMode;
        reg = GX_BITSET(reg, 31, 1, 1);
        reg = GX_BITSET(reg, 28, 3, 7);
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = reg;

        reg = gxdt->blendMode;
        reg = GX_BITSET(reg, 31, 1, 0);
        reg = GX_BITSET(reg, 30, 1, 0);
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = reg;
    }

    changePeCtrl = FALSE;
    if ((clear || GX_BITGET(gxdt->zControl, 29, 3) == 3) &&
        GX_BITGET(gxdt->zControl, 25, 1) == 1) {
        changePeCtrl = TRUE;
        tempPeCtrl = gxdt->zControl;
        tempPeCtrl = GX_BITSET(tempPeCtrl, 25, 1, 0);
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = tempPeCtrl;
    }

    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->dispCopySrc;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->dispCopySize;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->dispCopyDst;

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    reg = GX_BITSET(reg, 8, 24, phyAddr >> 5);
    reg = GX_BITSET(reg, 0, 8, 0x4B);
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = reg;

    gxdt->dispCopyMisc = GX_BITSET(gxdt->dispCopyMisc, 20, 1, clear);
    gxdt->dispCopyMisc = GX_BITSET(gxdt->dispCopyMisc, 17, 1, 1);
    gxdt->dispCopyMisc = GX_BITSET(gxdt->dispCopyMisc, 0, 8, 0x52);
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->dispCopyMisc;

    if (clear) {
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = gxdt->zMode;
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = gxdt->blendMode;
    }

    if (changePeCtrl) {
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = gxdt->zControl;
    }

    gxdt->lastWriteWasXF = 0;
}

void GXCopyTex(void* dest, GXBool clear) {
    u32 reg;
    u32 tempPeCtrl;
    u32 phyAddr;
    GXBool changePeCtrl;

    if (clear) {
        reg = gxdt->zMode;
        reg = GX_BITSET(reg, 31, 1, 1);
        reg = GX_BITSET(reg, 28, 3, 7);
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = reg;

        reg = gxdt->blendMode;
        reg = GX_BITSET(reg, 31, 1, 0);
        reg = GX_BITSET(reg, 30, 1, 0);
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = reg;
    }

    changePeCtrl = FALSE;
    tempPeCtrl = gxdt->zControl;

    if (gxdt->texCopyMipmap && GX_BITGET(tempPeCtrl, 29, 3) != 3) {
        changePeCtrl = TRUE;
        tempPeCtrl = GX_BITSET(tempPeCtrl, 29, 3, 3);
    }

    if (clear || GX_BITGET(tempPeCtrl, 29, 3) == 3) {
        if (GX_BITGET(tempPeCtrl, 25, 1) == 1) {
            changePeCtrl = TRUE;
            tempPeCtrl = GX_BITSET(tempPeCtrl, 25, 1, 0);
        }
    }

    if (changePeCtrl) {
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = tempPeCtrl;
    }

    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->texCopySrc;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->texCopySize;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->texCopyDst;

    phyAddr = (u32)dest & 0x3FFFFFFF;
    reg = 0;
    reg = GX_BITSET(reg, 8, 24, phyAddr >> 5);
    reg = GX_BITSET(reg, 0, 8, 0x4B);
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = reg;

    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 20, 1, clear);
    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 17, 1, 0);
    gxdt->texCopyMisc = GX_BITSET(gxdt->texCopyMisc, 0, 8, 0x52);
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = gxdt->texCopyMisc;

    if (clear) {
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = gxdt->zMode;
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = gxdt->blendMode;
    }

    if (changePeCtrl) {
        WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
        WGPIPE.ui = gxdt->zControl;
    }

    gxdt->lastWriteWasXF = 0;
}

void GXClearBoundingBox(void) {
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = 0x550003FF;
    WGPIPE.c = GX_FIFO_CMD_LOAD_BP_REG;
    WGPIPE.ui = 0x560003FF;
    gxdt->lastWriteWasXF = 0;
}
