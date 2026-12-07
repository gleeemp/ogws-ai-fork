#include <revolution/GX.h>

// register field insert, compiled to one rlwimi
#define TX_INSERT(reg, value, shift, size)                                     \
    ((reg) = (u32)__rlwimi((int)(reg), (int)(value), (shift),                  \
                           32 - (shift) - (size), 31 - (shift)))

// TMEM/RA register ids of the eight texture maps
static u8 GXTexMode0Ids[8] = {0x80, 0x81, 0x82, 0x83, 0xA0, 0xA1, 0xA2, 0xA3};
static u8 GXTexMode1Ids[8] = {0x84, 0x85, 0x86, 0x87, 0xA4, 0xA5, 0xA6, 0xA7};
static u8 GXTexImage0Ids[8] = {0x88, 0x89, 0x8A, 0x8B, 0xA8, 0xA9, 0xAA, 0xAB};
static u8 GXTexImage1Ids[8] = {0x8C, 0x8D, 0x8E, 0x8F, 0xAC, 0xAD, 0xAE, 0xAF};
static u8 GXTexImage2Ids[8] = {0x90, 0x91, 0x92, 0x93, 0xB0, 0xB1, 0xB2, 0xB3};
static u8 GXTexImage3Ids[8] = {0x94, 0x95, 0x96, 0x97, 0xB4, 0xB5, 0xB6, 0xB7};
static u8 GXTexTlutIds[8] = {0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F};

static u8 GX2HWFiltConv[] = {
    0,  // GX_NEAR
    4,  // GX_LINEAR
    1,  // GX_NEAR_MIP_NEAR
    5,  // GX_LIN_MIP_NEAR
    2,  // GX_NEAR_MIP_LIN
    6,  // GX_LIN_MIP_LIN
};

static u8 HW2GXFiltConv[] = {
    GX_NEAR,          // 0
    GX_NEAR_MIP_NEAR, // 1
    GX_NEAR_MIP_LIN,  // 2
    GX_NEAR,          // 3
    GX_LINEAR,        // 4
    GX_LIN_MIP_NEAR,  // 5
    GX_LIN_MIP_LIN,   // 6
    GX_LINEAR,        // 7
};

static void __GXGetTexTileShift(GXTexFmt fmt, u32* rowTileS, u32* colTileS) {
    switch (fmt) {
    case GX_TF_C4:
    case GX_TF_I4:
    case GX_TF_CMPR:
    case GX_CTF_R4:
    case GX_CTF_Z4:
        *rowTileS = 3;
        *colTileS = 3;
        break;
    case GX_TF_C8:
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_CTF_A8:
    case GX_TF_Z8:
    case GX_CTF_RA4:
    case GX_CTF_R8:
    case GX_CTF_G8:
    case GX_CTF_B8:
    case GX_CTF_Z8M:
    case GX_CTF_Z8L:
        *rowTileS = 3;
        *colTileS = 2;
        break;
    case GX_TF_C14X2:
    case GX_TF_IA8:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
    case GX_TF_RGBA8:
    case GX_TF_Z16:
    case GX_TF_Z24X8:
    case GX_CTF_RA8:
    case GX_CTF_RG8:
    case GX_CTF_GB8:
    case GX_CTF_Z16L:
        *rowTileS = 2;
        *colTileS = 2;
        break;
    default:
        *rowTileS = *colTileS = 0;
        break;
    }
}

u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, GXBool mipmap,
                       u8 max_lod) {
    u32 tileShiftX, tileShiftY;
    u32 tileBytes;
    u32 bufferSize;
    u32 nx, ny, level;

    __GXGetTexTileShift((GXTexFmt)format, &tileShiftX, &tileShiftY);

    if (format == GX_TF_RGBA8 || format == GX_TF_Z24X8) {
        tileBytes = 64;
    } else {
        tileBytes = 32;
    }

    if (mipmap == GX_TRUE) {
        bufferSize = 0;

        for (level = 0; level < max_lod; level++) {
            nx = (u32)((width + (1 << tileShiftX) - 1) >> tileShiftX);
            ny = (u32)((height + (1 << tileShiftY) - 1) >> tileShiftY);

            bufferSize += nx * ny * tileBytes;

            if (width == 1 && height == 1) {
                break;
            }

            width = (width > 1) ? (u16)(width >> 1) : 1;
            height = (height > 1) ? (u16)(height >> 1) : 1;
        }
    } else {
        nx = (u32)((width + (1 << tileShiftX) - 1) >> tileShiftX);
        ny = (u32)((height + (1 << tileShiftY) - 1) >> tileShiftY);

        bufferSize = nx * ny * tileBytes;
    }

    return bufferSize;
}

void __GetImageTileCount(GXTexFmt fmt, u16 wd, u16 ht, u32* rowTiles,
                         u32* colTiles, u32* cmpTiles) {
    u32 texRowShift, texColShift;

    __GXGetTexTileShift(fmt, &texRowShift, &texColShift);

    if (wd == 0) {
        wd = 1;
    }
    if (ht == 0) {
        ht = 1;
    }
    *rowTiles = (u32)((wd + (1 << texRowShift) - 1) >> texRowShift);
    *colTiles = (u32)((ht + (1 << texColShift) - 1) >> texColShift);
    *cmpTiles = (fmt == GX_TF_RGBA8 || fmt == GX_TF_Z24X8) ? 2 : 1;
}

// TODO(fork): 93.89% registers: retail keeps the image0/image3 words in r3/r0 and stores them in the other order,
// and holds the flags constant in r5; ours picks r4 and the reverse store order.
void GXInitTexObj(GXTexObj* obj, void* image, u16 w, u16 h, GXTexFmt fmt,
                  GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, GXBool mipmap) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    u32 imageBase;
    u32 maxLOD;
    u16 rowT, colT;
    u32 rowC, colC;
    u8 lmax;

    memset(t, 0, sizeof(GXTexObj));

    TX_INSERT(t->mode0, wrap_s, 0, 2);
    TX_INSERT(t->mode0, wrap_t, 2, 2);
    t->mode0 |= 0x10;

    if (mipmap) {
        t->flags |= 1;

        if (fmt == GX_TF_C4 || fmt == GX_TF_C8 || fmt == GX_TF_C14X2) {
            TX_INSERT(t->mode0, 5, 5, 3);
        } else {
            TX_INSERT(t->mode0, 6, 5, 3);
        }

        if (w > h) {
            maxLOD = (u32)(31 - __cntlzw(w));
        } else {
            maxLOD = (u32)(31 - __cntlzw(h));
        }
        lmax = (u8)(maxLOD * 16.0f);
        TX_INSERT(t->mode1, lmax, 8, 8);
    } else {
        TX_INSERT(t->mode0, 4, 5, 3);
    }

    t->fmt = fmt;
    TX_INSERT(t->image0, w - 1, 0, 10);
    TX_INSERT(t->image0, h - 1, 10, 10);
    TX_INSERT(t->image0, fmt, 20, 4);

    imageBase = ((u32)image & 0x3FFFFFFF) >> 5;
    TX_INSERT(t->image3, imageBase, 0, 24);

    switch (fmt & 0xF) {
    case GX_TF_I4:
    case GX_TF_C4:
        t->loadFmt = 1;
        rowT = 3;
        colT = 3;
        break;
    case GX_TF_I8:
    case GX_TF_IA4:
    case GX_TF_C8:
        t->loadFmt = 2;
        rowT = 3;
        colT = 2;
        break;
    case GX_TF_IA8:
    case GX_TF_C14X2:
    case GX_TF_RGB565:
    case GX_TF_RGB5A3:
        t->loadFmt = 2;
        rowT = 2;
        colT = 2;
        break;
    case GX_TF_RGBA8:
        t->loadFmt = 3;
        rowT = 2;
        colT = 2;
        break;
    case GX_TF_CMPR:
        t->loadFmt = 0;
        rowT = 3;
        colT = 3;
        break;
    default:
        t->loadFmt = 2;
        rowT = 2;
        colT = 2;
        break;
    }

    t->flags |= 2;
    rowC = (u32)((w + (1 << rowT) - 1) >> rowT);
    colC = (u32)((h + (1 << colT) - 1) >> colT);
    t->loadCnt = (u16)((rowC * colC) & 0x7FFF);
}



void GXInitTexObjCI(GXTexObj* obj, void* image, u16 w, u16 h, GXTexFmt fmt,
                    GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, GXBool mipmap,
                    u32 tlut_name) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    GXInitTexObj(obj, image, w, h, fmt, wrap_s, wrap_t, mipmap);

    t->flags &= ~2;
    t->tlutName = tlut_name;
}

void GXInitTexObjLOD(GXTexObj* obj, GXTexFilter min_filt, GXTexFilter mag_filt,
                     f32 min_lod, f32 max_lod, f32 lod_bias, GXBool bias_clamp,
                     GXBool do_edge_lod, GXAnisotropy max_aniso) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    u8 lbias;
    u8 lmin, lmax;

    if (lod_bias < -4.0f) {
        lod_bias = -4.0f;
    } else if (lod_bias >= 4.0f) {
        lod_bias = 3.99f;
    }
    lbias = (u8)((s8)(lod_bias * 32.0f));

    TX_INSERT(t->mode0, lbias, 9, 8);
    TX_INSERT(t->mode0, mag_filt == GX_LINEAR, 4, 1);
    TX_INSERT(t->mode0, GX2HWFiltConv[min_filt], 5, 3);
    TX_INSERT(t->mode0, !do_edge_lod, 8, 1);
    t->mode0 = (t->mode0 & ~0x60000);
    TX_INSERT(t->mode0, max_aniso, 19, 2);
    TX_INSERT(t->mode0, bias_clamp, 21, 1);

    if (min_lod < 0) {
        min_lod = 0;
    } else if (min_lod > 10.0f) {
        min_lod = 10.0f;
    }
    lmin = (u8)(min_lod * 16.0f);

    if (max_lod < 0) {
        max_lod = 0;
    } else if (max_lod > 10.0f) {
        max_lod = 10.0f;
    }
    lmax = (u8)(max_lod * 16.0f);

    TX_INSERT(t->mode1, lmin, 0, 8);
    TX_INSERT(t->mode1, lmax, 8, 8);
}


void GXInitTexObjWrapMode(GXTexObj* obj, GXTexWrapMode wrap_s,
                          GXTexWrapMode wrap_t) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    TX_INSERT(t->mode0, wrap_s, 0, 2);
    TX_INSERT(t->mode0, wrap_t, 2, 2);
}

void GXInitTexObjTlut(GXTexObj* obj, u32 tlut_name) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    t->tlutName = tlut_name;
}

void GXInitTexObjFilter(GXTexObj* obj, GXTexFilter min_filt,
                        GXTexFilter mag_filt) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    t->mode0 = __rlwimi(t->mode0, mag_filt == GX_LINEAR, 4, 27, 27);
    TX_INSERT(t->mode0, GX2HWFiltConv[min_filt], 5, 3);
}

void GXGetTexObjAll(GXTexObj* obj, void** image_ptr, u16* width, u16* height,
                    GXTexFmt* format, GXTexWrapMode* wrap_s,
                    GXTexWrapMode* wrap_t, GXBool* mipmap) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    u32 image0 = t->image0;
    u32 mode0 = t->mode0;
    u32 imageBase = (t->image3 & 0xFFFFFF) << 5;

    *image_ptr = (void*)imageBase;
    *width = (u16)((image0 & 0x3FF) + 1);
    *height = (u16)(((image0 & 0xFFC00) >> 10) + 1);
    *format = t->fmt;
    *wrap_s = (GXTexWrapMode)(mode0 & 0x3);
    *wrap_t = (GXTexWrapMode)((mode0 & 0xC) >> 2);
    *mipmap = (GXBool)((t->flags & 1) == 1);
}

u16 GXGetTexObjWidth(const GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return (u16)((t->image0 & 0x3FF) + 1);
}

u16 GXGetTexObjHeight(const GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return (u16)(((t->image0 & 0xFFC00) >> 10) + 1);
}

GXTexFmt GXGetTexObjFmt(const GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return t->fmt;
}

GXTexWrapMode GXGetTexObjWrapS(GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return (GXTexWrapMode)(t->mode0 & 0x3);
}

GXTexWrapMode GXGetTexObjWrapT(GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return (GXTexWrapMode)((t->mode0 & 0xC) >> 2);
}

GXBool GXGetTexObjMipMap(const GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return (GXBool)(t->flags & 1);
}

void GXGetTexObjLODAll(GXTexObj* obj, GXTexFilter* min_filt,
                       GXTexFilter* mag_filt, f32* minLod, f32* maxLod,
                       f32* lodBias, GXBool* biasClampEnable,
                       GXBool* edgeLodEnable, GXAnisotropy* anisotropy) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    u32 mode1 = t->mode1;
    u32 mode0 = t->mode0;
    s8 tmp;

    *min_filt = (GXTexFilter)HW2GXFiltConv[(mode0 & 0xE0) >> 5];
    *mag_filt = (GXTexFilter)((mode0 & 0x10) >> 4);
    *minLod = (mode1 & 0xFF) / 16.0f;
    *maxLod = ((mode1 & 0xFF00) >> 8) / 16.0f;
    tmp = (s8)((s16)((mode0 & 0x1FE00) >> 9));
    *lodBias = tmp / 32.0f;
    *biasClampEnable = (GXBool)((mode0 & 0x200000) >> 21);
    *edgeLodEnable = (GXBool)!((mode0 & 0x100) >> 8);
    *anisotropy = (GXAnisotropy)((mode0 & 0x180000) >> 19);
}


u32 GXGetTexObjTlut(GXTexObj* obj) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;

    return t->tlutName;
}

void GXLoadTexObjPreLoaded(const GXTexObj* obj, const GXTexRegion* region,
                           GXTexMapID id) {
    GXTexObjImpl* t = (GXTexObjImpl*)obj;
    GXTexRegionImpl* r = (GXTexRegionImpl*)region;
    GXTlutRegionImpl* tlr;

    TX_INSERT(t->mode0, GXTexMode0Ids[id], 24, 8);
    TX_INSERT(t->mode1, GXTexMode1Ids[id], 24, 8);
    TX_INSERT(t->image0, GXTexImage0Ids[id], 24, 8);
    TX_INSERT(r->image1, GXTexImage1Ids[id], 24, 8);
    TX_INSERT(r->image2, GXTexImage2Ids[id], 24, 8);
    TX_INSERT(t->image3, GXTexImage3Ids[id], 24, 8);
    GX_BP_LOAD_REG(t->mode0);
    GX_BP_LOAD_REG(t->mode1);
    GX_BP_LOAD_REG(t->image0);
    GX_BP_LOAD_REG(r->image1);
    GX_BP_LOAD_REG(r->image2);
    GX_BP_LOAD_REG(t->image3);

    if (!(t->flags & 2)) {
        tlr = (GXTlutRegionImpl*)(gxdt->tlutRegionCallback)(t->tlutName);

        TX_INSERT(tlr->tlutObj.tlut, GXTexTlutIds[id], 24, 8);
        GX_BP_LOAD_REG(tlr->tlutObj.tlut);
    }

    gxdt->tImage0[id] = t->image0;
    gxdt->tMode0[id] = t->mode0;
    gxdt->gxDirtyFlags |= 1;
    gxdt->lastWriteWasXF = GX_FALSE;
}



void GXLoadTexObj(const GXTexObj* obj, GXTexMapID id) {
    GXTexRegion* r;

    r = (gxdt->texRegionCallback)(obj, id);
    GXLoadTexObjPreLoaded(obj, r, id);
}

void GXInitTlutObj(GXTlutObj* tlut_obj, void* lut, GXTlutFmt fmt, u16 n_entries) {
    GXTlutObjImpl* t = (GXTlutObjImpl*)tlut_obj;
    u32 tlut = 0;

    TX_INSERT(tlut, fmt, 10, 2);
    t->tlut = tlut;
    TX_INSERT(t->loadTlut0, ((u32)lut & 0x3FFFFFFF) >> 5, 0, 24);
    t->numEntries = n_entries;
    TX_INSERT(t->loadTlut0, 0x64, 24, 8);
}

void GXLoadTlut(GXTlutObj* tlut_obj, u32 tlut_name) {
    GXTlutObjImpl* t = (GXTlutObjImpl*)tlut_obj;
    GXTlutRegionImpl* r;

    r = (GXTlutRegionImpl*)(gxdt->tlutRegionCallback)(tlut_name);

    __GXFlushTextureState();

    GX_BP_LOAD_REG(t->loadTlut0);
    GX_BP_LOAD_REG(r->loadTlut1);

    __GXFlushTextureState();

    t->tlut = __rlwimi(t->tlut, r->loadTlut1, 0, 22, 31);
    r->tlutObj = *t;
}


void GXInitTexCacheRegion(GXTexRegion* pRegion, GXBool is_32b_mipmap,
                          u32 tmem_even, GXTexCacheSize size_even, u32 tmem_odd,
                          GXTexCacheSize size_odd) {
    GXTexRegionImpl* t = (GXTexRegionImpl*)pRegion;
    u32 widthExp2;

    switch (size_even) {
    case GX_TEXCACHE_32K:
        widthExp2 = 3;
        break;
    case GX_TEXCACHE_128K:
        widthExp2 = 4;
        break;
    case GX_TEXCACHE_512K:
        widthExp2 = 5;
        break;
    }

    t->image1 = 0;
    TX_INSERT(t->image1, tmem_even >> 5, 0, 15);
    TX_INSERT(t->image1, widthExp2, 15, 3);
    TX_INSERT(t->image1, widthExp2, 18, 3);

    switch (size_odd) {
    case GX_TEXCACHE_32K:
        widthExp2 = 3;
        break;
    case GX_TEXCACHE_128K:
        widthExp2 = 4;
        break;
    case GX_TEXCACHE_512K:
        widthExp2 = 5;
        break;
    case GX_TEXCACHE_NONE:
        widthExp2 = 0;
        break;
    default:
        break;
    }

    t->image2 = 0;
    TX_INSERT(t->image2, tmem_odd >> 5, 0, 15);
    TX_INSERT(t->image2, widthExp2, 15, 3);
    TX_INSERT(t->image2, widthExp2, 18, 3);

    t->is32bMipmap = (u8)is_32b_mipmap;
    t->isCached = GX_TRUE;
}


void GXInitTlutRegion(GXTlutRegion* pRegion, u32 tmem_addr,
                      GXTlutSize tlut_size) {
    GXTlutRegionImpl* t = (GXTlutRegionImpl*)pRegion;
    u32 reg = 0;

    tmem_addr -= 0x80000;
    TX_INSERT(reg, tmem_addr >> 9, 0, 10);
    TX_INSERT(reg, tlut_size, 10, 11);
    TX_INSERT(reg, 0x65, 24, 8);
    t->loadTlut1 = reg;
}

void GXInvalidateTexAll(void) {
    __GXFlushTextureState();
    GX_BP_LOAD_REG(0x66001000);
    GX_BP_LOAD_REG(0x66001100);
    __GXFlushTextureState();
}

GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback callback) {
    GXTexRegionCallback oldcb = gxdt->texRegionCallback;

    gxdt->texRegionCallback = callback;
    return oldcb;
}

GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback callback) {
    GXTlutRegionCallback oldcb = gxdt->tlutRegionCallback;

    gxdt->tlutRegionCallback = callback;
    return oldcb;
}

void GXSetTexCoordCylWrap(GXTexCoordID coord, GXBool s_enable,
                          GXBool t_enable) {
    TX_INSERT(gxdt->txcRegs[coord], s_enable, 16, 1);
    TX_INSERT(gxdt->txcRegsT[coord], t_enable, 16, 1);

    if (gxdt->texCoordScale & (1 << coord)) {
        GX_BP_LOAD_REG(gxdt->txcRegs[coord]);
        GX_BP_LOAD_REG(gxdt->txcRegsT[coord]);
        gxdt->lastWriteWasXF = GX_FALSE;
    }
}

void GXSetTexCoordScaleManually(GXTexCoordID coord, GXBool enable, u16 ss,
                                u16 ts) {
    u32 mask = 1 << coord;
    u32 ssVal;
    u32 tsVal;

    gxdt->texCoordScale = (gxdt->texCoordScale & ~mask) | (enable << coord);

    if (!enable) {
        return;
    }

    ssVal = ss - 1;
    tsVal = ts - 1;
    TX_INSERT(gxdt->txcRegs[coord], ssVal, 0, 16);
    TX_INSERT(gxdt->txcRegsT[coord], tsVal, 0, 16);
    GX_BP_LOAD_REG(gxdt->txcRegs[coord]);
    GX_BP_LOAD_REG(gxdt->txcRegsT[coord]);
    gxdt->lastWriteWasXF = GX_FALSE;
}

void __SetSURegs(u32 texStage, u32 tevStage) {
    u32 tImage0 = gxdt->tImage0[texStage];
    u32 tMode0;

    gxdt->txcRegs[tevStage] = GX_BITSET(gxdt->txcRegs[tevStage], 16, 16, tImage0 & 0x3FF);
    gxdt->txcRegsT[tevStage] = GX_BITSET(gxdt->txcRegsT[tevStage], 16, 16, (tImage0 >> 10) & 0x3FF);
    tMode0 = gxdt->tMode0[texStage];
    gxdt->txcRegs[tevStage] = GX_BITSET(gxdt->txcRegs[tevStage], 15, 1, (tMode0 & 3) == 1);
    gxdt->txcRegsT[tevStage] = GX_BITSET(gxdt->txcRegsT[tevStage], 15, 1, ((tMode0 >> 2) & 3) == 1);

    GX_BP_LOAD_REG(gxdt->txcRegs[tevStage]);
    GX_BP_LOAD_REG(gxdt->txcRegsT[tevStage]);
    gxdt->lastWriteWasXF = GX_FALSE;
}

// TODO(fork): 98.44% registers: every instruction matches except the __GXData base, which retail
// keeps in r29 (and reloads into r28 before the second loop); ours lands in r30 and reloads r29.
void __GXSetSUTexRegs(void) {
    u32* pTref;
    u32 nstage;
    u32 tmap;
    u32 tcoord;
    u32 nind;
    u32 i;

    if (gxdt->texCoordScale == 0xFF) {
        return;
    }

    nstage = ((gxdt->genMode & 0x3C00) >> 10) + 1;
    nind = (gxdt->genMode & 0x70000) >> 16;

    for (i = 0; i < nind; i++) {
        switch (i) {
        case 0:
            tmap = gxdt->ras1_iref & 7;
            tcoord = (gxdt->ras1_iref >> 3) & 7;
            break;
        case 1:
            tmap = (gxdt->ras1_iref >> 6) & 7;
            tcoord = (gxdt->ras1_iref >> 9) & 7;
            break;
        case 2:
            tmap = (gxdt->ras1_iref >> 12) & 7;
            tcoord = (gxdt->ras1_iref >> 15) & 7;
            break;
        case 3:
            tmap = (gxdt->ras1_iref >> 18) & 7;
            tcoord = (gxdt->ras1_iref >> 21) & 7;
            break;
        default:
            break;
        }

        if ((gxdt->texCoordScale & (1 << tcoord)) == 0) {
            ((void (*)(u32, u32))__SetSURegs)(tmap, tcoord);
        }
    }

    pTref = gxdt->tref;
    for (i = 0; i < nstage; i++) {
        u32* p;

        tmap = gxdt->texmapId[i] & ~0x100;
        p = pTref + i / 2;

        if (i & 1) {
            tcoord = (*p >> 15) & 7;
        } else {
            tcoord = (*p >> 3) & 7;
        }

        if (tmap == 0xFF) {
            continue;
        }
        if (gxdt->texCoordScale & (1 << tcoord)) {
            continue;
        }
        if ((gxdt->tevTcEnab & (1 << i)) == 0) {
            continue;
        }

        ((void (*)(u32, u32))__SetSURegs)(tmap, tcoord);
    }
}

void __GXSetTmemConfig(u32 config) {
    // Each register sets one texture map's even/odd TMEM cache region.
    switch (config) {
    case 2:
        GX_BP_LOAD_REG(0x8C0D8000);
        GX_BP_LOAD_REG(0x900DC000);
        GX_BP_LOAD_REG(0x8D0D8800);
        GX_BP_LOAD_REG(0x910DC800);
        GX_BP_LOAD_REG(0x8E0D9000);
        GX_BP_LOAD_REG(0x920DD000);
        GX_BP_LOAD_REG(0x8F0D9800);
        GX_BP_LOAD_REG(0x930DD800);
        GX_BP_LOAD_REG(0xAC0DA000);
        GX_BP_LOAD_REG(0xB00DC400);
        GX_BP_LOAD_REG(0xAD0DA800);
        GX_BP_LOAD_REG(0xB10DCC00);
        GX_BP_LOAD_REG(0xAE0DB000);
        GX_BP_LOAD_REG(0xB20DD400);
        GX_BP_LOAD_REG(0xAF0DB800);
        GX_BP_LOAD_REG(0xB30DDC00);
        break;
    case 1:
        GX_BP_LOAD_REG(0x8C0D8000);
        GX_BP_LOAD_REG(0x900DC000);
        GX_BP_LOAD_REG(0x8D0D8800);
        GX_BP_LOAD_REG(0x910DC800);
        GX_BP_LOAD_REG(0x8E0D9000);
        GX_BP_LOAD_REG(0x920DD000);
        GX_BP_LOAD_REG(0x8F0D9800);
        GX_BP_LOAD_REG(0x930DD800);
        GX_BP_LOAD_REG(0xAC0DA000);
        GX_BP_LOAD_REG(0xB00DE000);
        GX_BP_LOAD_REG(0xAD0DA800);
        GX_BP_LOAD_REG(0xB10DE800);
        GX_BP_LOAD_REG(0xAE0DB000);
        GX_BP_LOAD_REG(0xB20DF000);
        GX_BP_LOAD_REG(0xAF0DB800);
        GX_BP_LOAD_REG(0xB30DF800);
        break;
    case 0:
    default:
        GX_BP_LOAD_REG(0x8C0D8000);
        GX_BP_LOAD_REG(0x900DC000);
        GX_BP_LOAD_REG(0x8D0D8400);
        GX_BP_LOAD_REG(0x910DC400);
        GX_BP_LOAD_REG(0x8E0D8800);
        GX_BP_LOAD_REG(0x920DC800);
        GX_BP_LOAD_REG(0x8F0D8C00);
        GX_BP_LOAD_REG(0x930DCC00);
        GX_BP_LOAD_REG(0xAC0D9000);
        GX_BP_LOAD_REG(0xB00DD000);
        GX_BP_LOAD_REG(0xAD0D9400);
        GX_BP_LOAD_REG(0xB10DD400);
        GX_BP_LOAD_REG(0xAE0D9800);
        GX_BP_LOAD_REG(0xB20DD800);
        GX_BP_LOAD_REG(0xAF0D9C00);
        GX_BP_LOAD_REG(0xB30DDC00);
        break;
    }
}
