#include <Pack/RPGraphics.h>

extern "C" void* fn_801B3DB0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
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

static nw4r::g3d::ResMatChan GetMatChan(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResMatChan();
    }

    nw4r::g3d::ResMatChan chan = pMat->mCopiedMatAccess.GetResMatChan(false);
    if (chan.IsValid()) {
        return chan;
    }
    return pMat->mResMat.GetResMatChan();
}

static nw4r::g3d::ResMatPix GetMatPix(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResMatPix();
    }

    nw4r::g3d::ResMatPix pix = pMat->mCopiedMatAccess.GetResMatPix(false);
    if (pix.IsValid()) {
        return pix;
    }
    return pMat->mResMat.GetResMatPix();
}

static nw4r::g3d::ResMatTevColor GetMatTevColor(RPGrpModelMaterial* pMat) {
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

static nw4r::g3d::ResTev GetTev(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return static_cast<const nw4r::g3d::ResMat&>(pMat->mResMat).GetResTev();
    }

    nw4r::g3d::ResTev tev = pMat->mCopiedMatAccess.GetResTev(false);
    if (tev.IsValid()) {
        return tev;
    }
    return static_cast<const nw4r::g3d::ResMat&>(pMat->mResMat).GetResTev();
}

static nw4r::g3d::ResTexSrt GetTexSrt(RPGrpModelMaterial* pMat) {
    if (!pMat->mCopiedMatAccess.IsValid()) {
        return pMat->mResMat.GetResTexSrt();
    }

    nw4r::g3d::ResTexSrt texSrt = pMat->mCopiedMatAccess.GetResTexSrt(false);
    if (texSrt.IsValid()) {
        return texSrt;
    }
    return pMat->mResMat.GetResTexSrt();
}

static void EndEditMatChan(RPGrpModelMaterial* pMat) {
    if (pMat->mCopiedMatAccess.IsValid()) {
        pMat->mCopiedMatAccess.GetResMatChan(false);
    }
}

DECL_SECTION(".sdata2") extern u8 lbl_804C18D0[];
DECL_SECTION(".sdata2") extern u8 lbl_804C18D4[];

extern "C" bool fn_801B29A8(RPGrpModelMaterial* pMat, u8 index,
                            RPGrpModelMaterial::ChanColor* pColor) {
    const u8* pChan = lbl_804C18D0 + index * 2;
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

// Pixel engine defaults: alpha test always passes, z test/update on (LEQUAL),
// blending off with the usual source-alpha factors
static const RPGrpModelMaterial::PixMode sDefaultPixMode = {
    GX_ALWAYS,        GX_ALWAYS,         0,
    0,                GX_AOP_OR,         true,
    true,             GX_LEQUAL,         GX_BM_NONE,
    GX_BL_SRCALPHA,   GX_BL_INVSRCALPHA, GX_LO_CLEAR,
    false,            0,                 {0, 0}};

// TODO(fork): 99.10% registers: the shape is right, the remaining differences are the
// compiler's stack slots and register order for the ResMatChan/GXColor temporaries.
void RPGrpModelMaterial::Calc() {
    bool cullSynced = (unk6 & 1) == ((unk6 >> 1) & 1);
    if ((mSyncFlags & ESyncFlag_ResGenMode) || !cullSynced) {
        nw4r::g3d::ResGenMode genMode = GetGenMode(*this);
        genMode.GXSetNumChans(mNumChans);
        genMode.GXSetNumTexGens(mNumTexGens);
        genMode.GXSetNumTevStages(mNumTevStages);
        genMode.GXSetNumIndStages(mNumIndStages);
        genMode.GXSetCullMode((unk6 & 1) ? static_cast<GXCullMode>(mCullMode)
                                        : GX_CULL_ALL);

        if (unk6 & 1) {
            unk6 |= 2;
        } else {
            unk6 &= ~2;
        }
    }

    if (mSyncFlags & ESyncFlag_ChanCtrl) {
        ChanCtrl* pCtrl;
        for (int i = 0; i < 4; i++) {
            pCtrl = mpChanCtrls[i];
            if (pCtrl != NULL) {
                GetMatChan(this).GXSetChanCtrl(
                    static_cast<GXChannelID>((u8)i), pCtrl->enable,
                    static_cast<GXColorSrc>(pCtrl->ambSrc),
                    static_cast<GXColorSrc>(pCtrl->matSrc),
                    static_cast<GXLightID>(pCtrl->lightMask),
                    static_cast<GXDiffuseFn>(pCtrl->diffuseFn),
                    static_cast<GXAttnFn>(pCtrl->attnFn));
                EndEditMatChan(this);
            }
        }
    }

    if (mSyncFlags & ESyncFlag_ChanColor) {
        for (int i = 0; i < 2; i++) {
            ChanColor* pColor = mpChanColors[i];
            if (pColor != NULL) {
                u8 id1;
                u8 id0;
                GetMatChan(this).GXSetChanMatColor(
                    static_cast<GXChannelID>(id0 = lbl_804C18D4[(u8)i * 2 + 0]),
                    pColor->mat);
                GetMatChan(this).GXSetChanMatColor(
                    static_cast<GXChannelID>(id1 = lbl_804C18D4[(u8)i * 2 + 1]),
                    pColor->mat);
                GetMatChan(this).GXSetChanAmbColor(
                    static_cast<GXChannelID>(id0), pColor->amb);
                GetMatChan(this).GXSetChanAmbColor(
                    static_cast<GXChannelID>(id1), pColor->amb);
                EndEditMatChan(this);
            }
        }
    }

    if (mSyncFlags & ESyncFlag_ResMatPix) {
        nw4r::g3d::ResMatPix pix = GetMatPix(this);
        pix.GXSetAlphaCompare(
            static_cast<GXCompare>(mPixMode.comp0), mPixMode.ref0,
            static_cast<GXAlphaOp>(mPixMode.alphaOp),
            static_cast<GXCompare>(mPixMode.comp1), mPixMode.ref1);
        pix.GXSetZMode(mPixMode.zTest,
                       static_cast<GXCompare>(mPixMode.zComp),
                       mPixMode.zUpdate);
        pix.GXSetBlendMode(static_cast<GXBlendMode>(mPixMode.blendMode),
                           static_cast<GXBlendFactor>(mPixMode.srcFactor),
                           static_cast<GXBlendFactor>(mPixMode.dstFactor),
                           static_cast<GXLogicOp>(mPixMode.logicOp));
        pix.GXSetDstAlpha(mPixMode.dstAlphaTest, mPixMode.dstAlpha);
        pix.DCStore(false);
    }

    if (mSyncFlags & ESyncFlag_ResMatTev) {
        nw4r::g3d::ResMatTevColor tevColor = GetMatTevColor(this);
        for (int i = 0; i < 4; i++) {
            tevColor.GXSetTevKColor(static_cast<GXTevKColorID>(i),
                                    mTevKColors[i]);
        }
        for (int i = 0; i < 3; i++) {
            tevColor.GXSetTevColorS10(static_cast<GXTevRegID>(i + 1),
                                     mTevColors[i]);
        }
        tevColor.DCStore(false);
    }

    if (mSyncFlags & ESyncFlag_TevSwap) {
        for (int i = 0; i < 4; i++) {
            GetTev(this).GXSetTevSwapModeTable(
                static_cast<GXTevSwapSel>(i),
                static_cast<GXTevColorChan>(mSwapTable[i][0]),
                static_cast<GXTevColorChan>(mSwapTable[i][1]),
                static_cast<GXTevColorChan>(mSwapTable[i][2]),
                static_cast<GXTevColorChan>(mSwapTable[i][3]));
        }
        GetTev(this).DCStore(false);
    }

    if (mSyncFlags & ESyncFlag_EffectMtx) {
        nw4r::g3d::ResTexSrt texSrt = GetTexSrt(this);
        for (int i = 0; i < 8; i++) {
            if (mpEffectMtx[i] != NULL) {
                texSrt.SetEffectMtx(static_cast<u8>(i), mpEffectMtx[i]);
            }
        }
    }

    mSyncFlags = 0;
    unk4 = 0;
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

// TODO(fork): 99.83% registers: every instruction is there, only stack slots of the
// inlined helpers' temporaries and one loop register pair differ.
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

    nw4r::g3d::ResMatTevColor tevColor = GetMatTevColor(this);
    for (int i = 0; i < 4; i++) {
        tevColor.GXGetTevKColor(static_cast<GXTevKColorID>(i), &mTevKColors[i]);
    }
    for (int i = 0; i < 3; i++) {
        tevColor.GXGetTevColorS10(static_cast<GXTevRegID>(i + 1),
                                 &mTevColors[i]);
    }

    nw4r::g3d::ResTev tev = GetTev(this);
    for (int i = 0; i < 4; i++) {
        GXTevColorChan red;
        GXTevColorChan green;
        GXTevColorChan blue;
        GXTevColorChan alpha;
        if (tev.GXGetTevSwapModeTable(static_cast<GXTevSwapSel>(i), &red,
                                      &green, &blue, &alpha)) {
            mSwapTable[i][0] = red;
            mSwapTable[i][1] = green;
            mSwapTable[i][2] = blue;
            mSwapTable[i][3] = alpha;
        }
    }

    nw4r::g3d::ResTexSrt texSrt = GetTexSrt(this);
    for (u32 i = 0; i < 8; i++) {
        nw4r::math::MTX34 mtx;
        if (texSrt.GetEffectMtx(i, &mtx)) {
            mpEffectMtx[i] =
                static_cast<nw4r::math::MTX34*>(&texSrt.ref().effect[i].effectMtx);
        }
    }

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
