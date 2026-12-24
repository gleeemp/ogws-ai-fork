#include <Pack/RPGraphics.h>

extern "C" bool fn_801B29A8(RPGrpModelMaterial* pMat, u8 index,
                            RPGrpModelMaterial::ChanColor* pColor);
extern "C" void fn_801B2B4C(RPGrpModelMaterial* pMat,
                            RPGrpModelMaterial::PixMode* pMode);

static inline nw4r::g3d::ResGenMode GetGenMode(RPGrpModelMaterial& rMat) {
    if (!rMat.mCopiedMatAccess.IsValid()) {
        return rMat.mResMat.GetResGenMode();
    }

    nw4r::g3d::ResGenMode genMode = rMat.mCopiedMatAccess.GetResGenMode(false);
    if (genMode.IsValid()) {
        return genMode;
    }
    return rMat.mResMat.GetResGenMode();
}

static inline nw4r::g3d::ResMatChan GetMatChan(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResMatChan();
    }

    nw4r::g3d::ResMatChan chan = pMat->mCopiedMatAccess.GetResMatChan(false);
    if (chan.IsValid()) {
        return chan;
    }
    return pMat->mResMat.GetResMatChan();
}

static inline nw4r::g3d::ResMatPix GetMatPix(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResMatPix();
    }

    nw4r::g3d::ResMatPix pix = pMat->mCopiedMatAccess.GetResMatPix(false);
    if (pix.IsValid()) {
        return pix;
    }
    return pMat->mResMat.GetResMatPix();
}

static inline nw4r::g3d::ResMatTevColor GetMatTevColor(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResMatTevColor();
    }

    nw4r::g3d::ResMatTevColor tevColor =
        pMat->mCopiedMatAccess.GetResMatTevColor(false);
    if (tevColor.IsValid()) {
        return tevColor;
    }
    return pMat->mResMat.GetResMatTevColor();
}

static inline nw4r::g3d::ResTev GetTev(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return static_cast<const nw4r::g3d::ResMat&>(pMat->mResMat).GetResTev();
    }

    nw4r::g3d::ResTev tev = pMat->mCopiedMatAccess.GetResTev(false);
    if (tev.IsValid()) {
        return tev;
    }
    return static_cast<const nw4r::g3d::ResMat&>(pMat->mResMat).GetResTev();
}

static inline nw4r::g3d::ResTexSrt GetTexSrt(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResTexSrt();
    }

    nw4r::g3d::ResTexSrt texSrt = pMat->mCopiedMatAccess.GetResTexSrt(false);
    if (texSrt.IsValid()) {
        return texSrt;
    }
    return pMat->mResMat.GetResTexSrt();
}

static inline void EndEditMatChan(RPGrpModelMaterial* pMat) {
    if (pMat->mCopiedMatAccess.IsValid()) {
        pMat->mCopiedMatAccess.GetResMatChan(false);
    }
}

// One colour index drives two channels: the colour, then its alpha. Each read
// site keeps its own copy of the table.
static const u8 sChanColorIds[GX_ALPHA1 - GX_COLOR0 + 1] = {GX_COLOR0, GX_ALPHA0,
                                                         GX_COLOR1, GX_ALPHA1};
static const u8 sChanAlphaIds[GX_ALPHA1 - GX_COLOR0 + 1] = {GX_COLOR0, GX_ALPHA0,
                                                         GX_COLOR1, GX_ALPHA1};

// Pixel engine defaults: alpha test always passes, z test/update on (LEQUAL),
// blending off with the usual source-alpha factors
static const RPGrpModelMaterial::PixMode sDefaultPixMode = {
    GX_ALWAYS,        GX_ALWAYS,         0,
    0,                GX_AOP_OR,         true,
    true,             GX_LEQUAL,         GX_BM_NONE,
    GX_BL_SRCALPHA,   GX_BL_INVSRCALPHA, GX_LO_CLEAR,
    false,            0,                 {0, 0}};

static inline void SyncGenMode(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResGenMode genMode = GetGenMode(*pMat);
    genMode.GXSetNumChans(pMat->mNumChans);
    genMode.GXSetNumTexGens(pMat->mNumTexGens);
    genMode.GXSetNumTevStages(pMat->mNumTevStages);
    genMode.GXSetNumIndStages(pMat->mNumIndStages);
    genMode.GXSetCullMode((pMat->unk6 & 1)
                              ? static_cast<GXCullMode>(pMat->mCullMode)
                              : GX_CULL_ALL);

    if (pMat->unk6 & 1) {
        pMat->unk6 |= 2;
    } else {
        pMat->unk6 &= ~2;
    }
}

// One channel's state; Calc runs the loop, so its index and pointer stay Calc's
// own locals
static inline void SyncChanCtrl(RPGrpModelMaterial* pMat, u8 chan,
                         const RPGrpModelMaterial::ChanCtrl& rCtrl) {
    GetMatChan(pMat).GXSetChanCtrl(
        static_cast<GXChannelID>(chan), rCtrl.enable,
        static_cast<GXColorSrc>(rCtrl.ambSrc),
        static_cast<GXColorSrc>(rCtrl.matSrc),
        static_cast<GXLightID>(rCtrl.lightMask),
        static_cast<GXDiffuseFn>(rCtrl.diffuseFn),
        static_cast<GXAttnFn>(rCtrl.attnFn));
    EndEditMatChan(pMat);
}

static inline void SyncChanColor(RPGrpModelMaterial* pMat) {
    int i;
    u8 id1;
    u8 id0;
    RPGrpModelMaterial::ChanColor* pColor;
    RPGrpModelMaterial* pObj = pMat;

    for (i = 0; i < 2; i++) {
        pColor = pObj->mpChanColors[0];
        if (pColor != NULL) {
            GetMatChan(pMat).GXSetChanMatColor(
                static_cast<GXChannelID>(id0 = sChanAlphaIds[(u8)i * 2 + 0]),
                pColor->mat);
            GetMatChan(pMat).GXSetChanMatColor(
                static_cast<GXChannelID>(id1 = sChanAlphaIds[(u8)i * 2 + 1]),
                pColor->mat);
            GetMatChan(pMat).GXSetChanAmbColor(static_cast<GXChannelID>(id0),
                                               pColor->amb);
            GetMatChan(pMat).GXSetChanAmbColor(static_cast<GXChannelID>(id1),
                                               pColor->amb);
            EndEditMatChan(pMat);
        }
        pObj = reinterpret_cast<RPGrpModelMaterial*>(
            reinterpret_cast<char*>(pObj) + 4);
    }
}

static inline void SyncPixMode(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResMatPix pix = GetMatPix(pMat);
    pix.GXSetAlphaCompare(
        static_cast<GXCompare>(pMat->mPixMode.comp0), pMat->mPixMode.ref0,
        static_cast<GXAlphaOp>(pMat->mPixMode.alphaOp),
        static_cast<GXCompare>(pMat->mPixMode.comp1), pMat->mPixMode.ref1);
    pix.GXSetZMode(pMat->mPixMode.zTest,
                   static_cast<GXCompare>(pMat->mPixMode.zComp),
                   pMat->mPixMode.zUpdate);
    pix.GXSetBlendMode(
        static_cast<GXBlendMode>(pMat->mPixMode.blendMode),
        static_cast<GXBlendFactor>(pMat->mPixMode.srcFactor),
        static_cast<GXBlendFactor>(pMat->mPixMode.dstFactor),
        static_cast<GXLogicOp>(pMat->mPixMode.logicOp));
    pix.GXSetDstAlpha(pMat->mPixMode.dstAlphaTest,
                      pMat->mPixMode.dstAlpha);
    pix.DCStore(false);
}

static inline void SyncTevColor(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResMatTevColor tevColor = GetMatTevColor(pMat);
    for (int i = 0; i < 4; i++) {
        tevColor.GXSetTevKColor(static_cast<GXTevKColorID>(i),
                                pMat->mTevKColors[i]);
    }
    for (int i = 0; i < 3; i++) {
        tevColor.GXSetTevColorS10(static_cast<GXTevRegID>(i + 1),
                                  pMat->mTevColors[i]);
    }
    tevColor.DCStore(false);
}

static inline void SyncTevSwap(RPGrpModelMaterial* pMat) {
    for (int i = 0; i < 4; i++) {
        GetTev(pMat).GXSetTevSwapModeTable(
            static_cast<GXTevSwapSel>(i),
            static_cast<GXTevColorChan>(pMat->mSwapTable[i][0]),
            static_cast<GXTevColorChan>(pMat->mSwapTable[i][1]),
            static_cast<GXTevColorChan>(pMat->mSwapTable[i][2]),
            static_cast<GXTevColorChan>(pMat->mSwapTable[i][3]));
    }
    GetTev(pMat).DCStore(false);
}

static inline void SyncEffectMtx(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResTexSrt texSrt = GetTexSrt(pMat);
    for (int i = 0; i < 8; i++) {
        if (pMat->mpEffectMtx[i] != NULL) {
            texSrt.SetEffectMtx(static_cast<u8>(i), pMat->mpEffectMtx[i]);
        }
    }
}

static inline bool GetChanCtrl(RPGrpModelMaterial* pMat, u8 chan,
                               RPGrpModelMaterial::ChanCtrl* pCtrl) {
    GXBool enable;
    GXColorSrc ambSrc;
    GXColorSrc matSrc;
    GXLightID lightMask;
    GXDiffuseFn diffuseFn;
    GXAttnFn attnFn;

    if (GetMatChan(pMat).GXGetChanCtrl(static_cast<GXChannelID>(chan), &enable,
                                       &ambSrc, &matSrc, &lightMask, &diffuseFn,
                                       &attnFn)) {
        pCtrl->enable = enable != GX_FALSE;
        pCtrl->lightMask = lightMask;
        pCtrl->ambSrc = ambSrc;
        pCtrl->matSrc = matSrc;
        pCtrl->diffuseFn = diffuseFn;
        pCtrl->attnFn = attnFn;
        return true;
    }
    return false;
}

static inline void ReadTevColors(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResMatTevColor tevColor = GetMatTevColor(pMat);
    for (int i = 0; i < 4; i++) {
        tevColor.GXGetTevKColor(static_cast<GXTevKColorID>(i),
                                &pMat->mTevKColors[i]);
    }
    for (int i = 0; i < 3; i++) {
        tevColor.GXGetTevColorS10(static_cast<GXTevRegID>(i + 1),
                                  &pMat->mTevColors[i]);
    }
}

static inline void ReadTevSwap(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResTev tev = GetTev(pMat);
    for (int i = 0; i < 4; i++) {
        GXTevColorChan red;
        GXTevColorChan green;
        GXTevColorChan blue;
        GXTevColorChan alpha;
        if (tev.GXGetTevSwapModeTable(static_cast<GXTevSwapSel>(i), &red,
                                      &green, &blue, &alpha)) {
            pMat->mSwapTable[i][0] = red;
            pMat->mSwapTable[i][1] = green;
            pMat->mSwapTable[i][2] = blue;
            pMat->mSwapTable[i][3] = alpha;
        }
    }
}

static inline void ReadEffectMtx(RPGrpModelMaterial* pMat) {
    nw4r::g3d::ResTexSrt texSrt = GetTexSrt(pMat);
    for (u32 i = 0; i < 8; i++) {
        nw4r::math::MTX34 mtx;
        if (texSrt.GetEffectMtx(i, &mtx)) {
            pMat->mpEffectMtx[i] =
                static_cast<nw4r::math::MTX34*>(&texSrt.ref().effect[i].effectMtx);
        }
    }
}

RPGrpModelMaterial::~RPGrpModelMaterial() {}

RPGrpModelMaterial::RPGrpModelMaterial(RPGrpModel* pModel, u16 idx)
    : mSyncFlags(0),
      unk4(0),
      unk6(3),
      mPixMode(sDefaultPixMode),
      mpTevStageBuf(NULL),
      mResMat(pModel->GetScnMdlSimple() != NULL
                  ? pModel->GetScnMdlSimple()->GetResMdl().GetResMat(idx)
                  : nw4r::g3d::ResMat(NULL)),
      mCopiedMatAccess(
          pModel->GetScnMdl() != NULL ? pModel->GetScnMdl() : NULL, idx) {
    for (int i = 0; i < 8; i++) {
        mpEffectMtx[i] = NULL;
    }
    for (int i = 0; i < 4; i++) {
        mpChanCtrls[i] = NULL;
    }
    for (int i = 0; i < 2; i++) {
        mpChanColors[i] = NULL;
    }
    for (int i = 0; i < 4; i++) {
        mSwapTable[i][0] = GX_CH_RED;
        mSwapTable[i][1] = GX_CH_GREEN;
        mSwapTable[i][2] = GX_CH_BLUE;
        mSwapTable[i][3] = GX_CH_ALPHA;
    }

    mNumChans = GetGenMode(*this).GXGetNumChans();
    mNumTevStages = GetGenMode(*this).GXGetNumTevStages();
    mNumTexGens = GetGenMode(*this).GXGetNumTexGens();
    mNumIndStages = GetGenMode(*this).GXGetNumIndStages();
    mCullMode = GetGenMode(*this).GXGetCullMode();

    ChanCtrl ctrl;
    for (int i = 0; i < 4; i++) {
        if (GetChanCtrl(this, i, &ctrl)) {
            if (mpChanCtrls[i] == NULL) {
                mpChanCtrls[i] = new ChanCtrl;
            }
            *mpChanCtrls[i] = ctrl;
        }
    }

    for (int i = 0; i < 2; i++) {
        ChanColor color;
        if (fn_801B29A8(this, i, &color)) {
            if (mpChanColors[i] == NULL) {
                mpChanColors[i] = new ChanColor;
            }
            *mpChanColors[i] = color;
        }
    }

    fn_801B2B4C(this, &mPixMode);
    mpTevStageBuf = new u8[mNumTevStages];

    ReadTevColors(this);
    ReadTevSwap(this);
    ReadEffectMtx(this);

    for (int i = 0; i < 8; i++) {
        nw4r::g3d::ResTexSrt srt = GetTexSrt(this);
        u32 mode;
        int camRef;
        int lightRef;
        if (srt.GetMapMode(static_cast<u8>(i), &mode, &camRef, &lightRef) &&
            camRef == 0) {
            camRef = -1;
            srt.SetMapMode(static_cast<u8>(i), mode, camRef, lightRef);
        }
    }
}

void RPGrpModelMaterial::Calc() {
    bool cullSynced = (unk6 & 1) == ((unk6 >> 1) & 1);
    if ((mSyncFlags & ESyncFlag_ResGenMode) || !cullSynced) {
        SyncGenMode(this);
    }

    if (mSyncFlags & ESyncFlag_ChanCtrl) {
        ChanCtrl* pCtrl;
        for (int i = 0; i < 4; i++) {
            pCtrl = mpChanCtrls[i];
            if (pCtrl != NULL) {
                SyncChanCtrl(this, static_cast<u8>(i), *pCtrl);
            }
        }
    }

    if (mSyncFlags & ESyncFlag_ChanColor) {
        SyncChanColor(this);
    }

    if (mSyncFlags & ESyncFlag_ResMatPix) {
        SyncPixMode(this);
    }

    if (mSyncFlags & ESyncFlag_ResMatTev) {
        SyncTevColor(this);
    }

    if (mSyncFlags & ESyncFlag_TevSwap) {
        SyncTevSwap(this);
    }

    if (mSyncFlags & ESyncFlag_EffectMtx) {
        SyncEffectMtx(this);
    }

    mSyncFlags = 0;
    unk4 = 0;
}

/**
 * @brief GenMode values read from a material
 */
struct GenModeInfo {
    u8 numChans;     // at 0x0
    u8 numTexGens;   // at 0x1
    u8 numTevStages; // at 0x2
    u8 numIndStages; // at 0x3
    u8 cullMode;     // at 0x4
};

extern "C" void fn_801B2CF0(RPGrpModelMaterial* pMat, GenModeInfo& rInfo) {
    rInfo.numChans = GetGenMode(*pMat).GXGetNumChans();
    rInfo.numTevStages = GetGenMode(*pMat).GXGetNumTevStages();
    rInfo.numTexGens = GetGenMode(*pMat).GXGetNumTexGens();
    rInfo.numIndStages = GetGenMode(*pMat).GXGetNumIndStages();
    rInfo.cullMode = GetGenMode(*pMat).GXGetCullMode();
}

extern "C" void fn_801B2B4C(RPGrpModelMaterial* pMat,
                            RPGrpModelMaterial::PixMode* pMode) {
    nw4r::g3d::ResMatPix pix = GetMatPix(pMat);
    GXCompare comp0;
    GXCompare comp1;
    GXAlphaOp alphaOp;
    GXCompare zFunc;
    GXBlendMode blendMode;
    GXBlendFactor blendSrc;
    GXBlendFactor blendDst;
    GXLogicOp logicOp;
    u8 ref0;
    u8 ref1;
    GXBool zEnable;
    GXBool zWrite;
    GXBool dstAlphaEnable;
    u8 dstAlpha;

    if (pix.GXGetAlphaCompare(&comp0, &ref0, &alphaOp, &comp1, &ref1)) {
        pMode->comp0 = comp0;
        pMode->comp1 = comp1;
        pMode->ref0 = ref0;
        pMode->ref1 = ref1;
        pMode->alphaOp = alphaOp;
    }

    if (pix.GXGetZMode(&zEnable, &zFunc, &zWrite)) {
        pMode->zTest = zEnable;
        pMode->zUpdate = zWrite != GX_FALSE;
        pMode->zComp = zFunc;
    }

    if (pix.GXGetBlendMode(&blendMode, &blendSrc, &blendDst, &logicOp)) {
        pMode->blendMode = blendMode;
        pMode->srcFactor = blendSrc;
        pMode->dstFactor = blendDst;
        pMode->logicOp = logicOp;
    }

    if (pix.GXGetDstAlpha(&dstAlphaEnable, &dstAlpha)) {
        pMode->dstAlphaTest = dstAlphaEnable;
        pMode->dstAlpha = dstAlpha;
    }
}

extern "C" bool fn_801B29A8(RPGrpModelMaterial* pMat, u8 index,
                            RPGrpModelMaterial::ChanColor* pColor) {
    const u8* pChan = sChanColorIds + index * 2;
    bool result = false;
    GXColor matColor;
    GXColor ambColor;

    for (int i = 0; i < 2; i++, pChan++) {
        bool matOk = GetMatChan(pMat).GXGetChanMatColor((GXChannelID)*pChan,
                                                        &matColor);
        bool ambOk = GetMatChan(pMat).GXGetChanAmbColor((GXChannelID)*pChan,
                                                        &ambColor);

        if (matOk || ambOk) {
            result = true;

            if (i == 0) {
                if (matOk) {
                    pColor->mat.r = matColor.r;
                    pColor->mat.g = matColor.g;
                    pColor->mat.b = matColor.b;
                } else {
                    pColor->mat.r = pColor->mat.g = pColor->mat.b = 0xFF;
                }

                if (ambOk) {
                    pColor->amb.r = ambColor.r;
                    pColor->amb.g = ambColor.g;
                    pColor->amb.b = ambColor.b;
                } else {
                    pColor->amb.r = pColor->amb.g = pColor->amb.b = 0xFF;
                }
            } else {
                if (matOk) {
                    pColor->mat.a = matColor.a;
                } else {
                    pColor->mat.a = 0xFF;
                }

                if (ambOk) {
                    pColor->amb.a = ambColor.a;
                } else {
                    pColor->amb.a = 0xFF;
                }
            }
        }
    }

    return result;
}

extern "C" void fn_801B28C8(RPGrpModelMaterial* pMat, const u8* pGenMode) {
    nw4r::g3d::ResGenMode genMode = GetGenMode(*pMat);

    genMode.GXSetNumChans(pGenMode[0]);
    genMode.GXSetNumTexGens(pGenMode[1]);
    genMode.GXSetNumTevStages(pGenMode[2]);
    genMode.GXSetNumIndStages(pGenMode[3]);
    genMode.GXSetCullMode((pMat->unk6 & 1) ? (GXCullMode)pGenMode[4]
                                           : GX_CULL_ALL);

    if (pMat->unk6 & 1) {
        pMat->unk6 |= 2;
    } else {
        pMat->unk6 &= ~2;
    }
}

extern "C" void fn_801B284C(RPGrpModelMaterial* pMat, u32 mapMode) {
    nw4r::g3d::ResTexSrt srt;

    if (!pMat->mCopiedMatAccess.IsValid()) {
        srt = pMat->mResMat.GetResTexSrt();
    } else {
        nw4r::g3d::ResTexSrt copied = pMat->mCopiedMatAccess.GetResTexSrt(false);

        if (copied.IsValid()) {
            srt = copied;
        } else {
            srt = pMat->mResMat.GetResTexSrt();
        }
    }

    EGG::G3DUtility::setManualMapMode(srt, mapMode);
}
