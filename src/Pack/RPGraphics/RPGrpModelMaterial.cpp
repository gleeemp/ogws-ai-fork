#include <Pack/RPGraphics.h>

extern "C" void* fn_801B3DB0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Field view of RPGrpModelMaterial used by its unnamed functions
 */
struct T2102MaterialView {
    char pad[0x98];
    u8* mpModel;                                // at 0x98
    nw4r::g3d::ScnMdl::CopiedMatAccess mAccess; // at 0x9C
};

extern "C" void fn_801B284C(RPGrpModelMaterial* pMat, u32 mapMode) {
    T2102MaterialView* pView = (T2102MaterialView*)pMat;
    nw4r::g3d::ResTexSrt srt;

    if (*(void**)((u8*)pMat + 0x9C) == NULL) {
        srt = nw4r::g3d::ResTexSrt(pView->mpModel + 0x1A4);
    } else {
        srt = pView->mAccess.GetResTexSrt(false);

        if (srt.IsValid()) {
            srt = srt;
        } else {
            srt = nw4r::g3d::ResTexSrt(pView->mpModel + 0x1A4);
        }
    }

    EGG::G3DUtility::setManualMapMode(srt, mapMode);
}

static inline nw4r::g3d::ResGenMode GetGenMode(RPGrpModelMaterial& rMat) {
    T2102MaterialView* pView = (T2102MaterialView*)&rMat;

    if (*(void**)((u8*)pView + 0x9C) == NULL) {
        return nw4r::g3d::ResGenMode(pView->mpModel + 0x14);
    }

    nw4r::g3d::ResGenMode genMode = pView->mAccess.GetResGenMode(false);
    if (genMode.IsValid()) {
        return genMode;
    }
    return nw4r::g3d::ResGenMode(pView->mpModel + 0x14);
}

extern "C" void fn_801B28C8(RPGrpModelMaterial* pMat, const u8* pGenMode) {
    nw4r::g3d::ResGenMode genMode = GetGenMode(*pMat);

    genMode.GXSetNumChans(pGenMode[0]);
    genMode.GXSetNumTexGens(pGenMode[1]);
    genMode.GXSetNumTevStages(pGenMode[2]);
    genMode.GXSetNumIndStages(pGenMode[3]);
    genMode.GXSetCullMode((*(u8*)((u8*)pMat + 6) & 1) ? (GXCullMode)pGenMode[4]
                                                     : GX_CULL_ALL);

    if (*(u8*)((u8*)pMat + 6) & 1) {
        *(u8*)((u8*)pMat + 6) |= 2;
    } else {
        *(u8*)((u8*)pMat + 6) &= ~2;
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

static nw4r::g3d::ResMatChan GetMatChan(T2102MaterialView* pView) {
    if (*(void**)((u8*)pView + 0x9C) == NULL) {
        return nw4r::g3d::ResMat(pView->mpModel).GetResMatChan();
    }

    nw4r::g3d::ResMatChan chan = pView->mAccess.GetResMatChan(false);
    if (chan.IsValid()) {
        return chan;
    }
    return nw4r::g3d::ResMat(pView->mpModel).GetResMatChan();
}

static nw4r::g3d::ResMatPix GetMatPix(T2102MaterialView* pView) {
    if (*(void**)((u8*)pView + 0x9C) == NULL) {
        return nw4r::g3d::ResMat(pView->mpModel).GetResMatPix();
    }

    nw4r::g3d::ResMatPix pix = pView->mAccess.GetResMatPix(false);
    if (pix.IsValid()) {
        return pix;
    }
    return nw4r::g3d::ResMat(pView->mpModel).GetResMatPix();
}

/**
 * @brief Channel colours read from a material
 */
struct MaterialColor {
    GXColor amb; // at 0x0
    GXColor mat; // at 0x4
};

DECL_SECTION(".sdata2") extern u8 lbl_804C18D0[];

extern "C" bool fn_801B29A8(RPGrpModelMaterial* pMat, u8 index,
                            MaterialColor* pColor) {
    T2102MaterialView* pView = (T2102MaterialView*)pMat;
    const u8* pChan = lbl_804C18D0 + index * 2;
    bool result = false;
    GXColor matColor;
    GXColor ambColor;

    for (int i = 0; i < 2; i++, pChan++) {
        bool matOk = GetMatChan(pView).GXGetChanMatColor((GXChannelID)*pChan, &matColor);
        bool ambOk = GetMatChan(pView).GXGetChanAmbColor((GXChannelID)*pChan, &ambColor);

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

/**
 * @brief Pixel state read from a material
 */
struct MaterialPixInfo {
    u8 comp0;            // at 0x0
    u8 comp1;            // at 0x1
    u8 ref0;             // at 0x2
    u8 ref1;             // at 0x3
    u8 alphaOp;          // at 0x4
    bool zEnable;        // at 0x5
    bool zWrite;         // at 0x6
    u8 zFunc;            // at 0x7
    u8 blendMode;        // at 0x8
    u8 blendSrc;         // at 0x9
    u8 blendDst;         // at 0xA
    u8 logicOp;          // at 0xB
    bool dstAlphaEnable; // at 0xC
    u8 dstAlpha;         // at 0xD
};

extern "C" void fn_801B2B4C(RPGrpModelMaterial* pMat, MaterialPixInfo* pInfo) {
    T2102MaterialView* pView = (T2102MaterialView*)pMat;
    nw4r::g3d::ResMatPix pix = GetMatPix(pView);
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
        pInfo->comp0 = comp0;
        pInfo->comp1 = comp1;
        pInfo->ref0 = ref0;
        pInfo->ref1 = ref1;
        pInfo->alphaOp = alphaOp;
    }

    if (pix.GXGetZMode(&zEnable, &zFunc, &zWrite)) {
        pInfo->zEnable = zEnable;
        pInfo->zWrite = zWrite;
        pInfo->zFunc = zFunc;
    }

    if (pix.GXGetBlendMode(&blendMode, &blendSrc, &blendDst, &logicOp)) {
        pInfo->blendMode = blendMode;
        pInfo->blendSrc = blendSrc;
        pInfo->blendDst = blendDst;
        pInfo->logicOp = logicOp;
    }

    if (pix.GXGetDstAlpha(&dstAlphaEnable, &dstAlpha)) {
        pInfo->dstAlphaEnable = dstAlphaEnable;
        pInfo->dstAlpha = dstAlpha;
    }
}
