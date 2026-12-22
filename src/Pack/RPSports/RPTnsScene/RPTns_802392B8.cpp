#include <Pack/RPSports/RPTnsScene.h>

#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggLightManager.h>
#include <revolution/GX.h>

// Declarations of functions defined in other units
extern "C" void fn_802392B8(void* pObj);
extern "C" void fn_8023B1F0(void* pValue, void* pArg0, void* pArg1);
extern "C" void fn_8023B3A8(void* pValue, void* pArg0, void* pArg1);

// Declarations of functions and data defined in other units
extern "C" void* fn_801ADE90(void* pObj, u32 arg);
extern "C" void* spCurrent__17RPGrpModelManager;

// Corner positions, face normals and texture coordinates of the marker box
// (fixed point, 14 fraction bits)
static const s16 scMarkerPos[8][3] ALIGN(32) = {
    {-8192, 8192, 8192},
    {8192, 8192, 8192},
    {8192, 8192, -8192},
    {-8192, 8192, -8192},
    {8192, -8192, -8192},
    {-8192, -8192, -8192},
    {-8192, -8192, 8192},
    {8192, -8192, 8192}};
static const s16 scMarkerNrm[6][3] ALIGN(32) = {
    {0, 16384, 0},
    {0, 0, 16384},
    {16384, 0, 0},
    {-16384, 0, 0},
    {0, 0, -16384},
    {0, -16384, 0}};
static const s16 scMarkerTex[12][2] ALIGN(32) = {
    {0, 0},
    {5461, 0},
    {10922, 0},
    {16384, 0},
    {0, 8192},
    {5461, 8192},
    {10922, 8192},
    {16384, 8192},
    {0, 16384},
    {5461, 16384},
    {10922, 16384},
    {16384, 16384}};

/**
 * @brief Player marker draw path, as seen by fn_802392B8
 */
struct Unk802392B8Obj {
    u8 pad_00[0x14]; // at 0x0
    EGG::ResTIMG* pTex; // at 0x14
};

/**
 * @brief Value of one entry of the list this unit walks
 */
struct Unk80239500Value {
    void* pUnk_0x0; // at 0x0
};

/**
 * @brief Entry of the list this unit walks
 */
struct Unk80239500Node {
    Unk80239500Value* pValue;     // at 0x0
    Unk80239500Node* pUnk_0x4;    // at 0x4
};

/**
 * @brief Iterator over the entries of the list
 */
struct Unk80239500Iter {
    u8 pad_00[0xC];              // at 0x0
    Unk80239500Node* pFirst;     // at 0xC
    u8 pad_10[0x10];             // at 0x10
    Unk80239500Node* pCurrent;   // at 0x20
    Unk80239500Node* pNextNode;  // at 0x24

    /**
     * @brief Moves the iterator back to the head of the list
     */
    void Reset() {
        pCurrent = NULL;
        pNextNode = pFirst;
    }

    /**
     * @brief Advances the iterator to the next entry
     *
     * @return Value of the entry, or NULL at the end of the list
     */
    void* Next();
};

/**
 * @brief Manager holding the iterator this unit walks
 */
struct Unk80239500Mgr {
    u8 pad_00[0xC];             // at 0x0
    Unk80239500Iter* pIter;     // at 0xC
};

/**
 * @brief Scene object drawn by this unit
 */
struct Unk802392B8 {
    u8 pad_00[0x8];            // at 0x0
    Unk80239500Mgr* pMgr;      // at 0x8
    void* pUnk_0xC;            // at 0xC
    void* pUnk_0x10;           // at 0x10
};

/**
 * @brief Draws the blends of the scene object with the blend mode of the
 * opponent
 *
 * @param pObj Scene object
 */
extern "C" void fn_802395A4(Unk802392B8* pObj) {
    fn_802392B8(pObj);

    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);

    pObj->pMgr->pIter->Reset();

    void* pValue;
    while ((pValue = pObj->pMgr->pIter->Next()) != NULL) {
        fn_8023B3A8(pValue, pObj->pUnk_0xC, pObj->pUnk_0x10);
    }
}

/**
 * @brief Draws the blends of the scene object with the blend mode of the
 * tennis scene
 *
 * @param pObj Scene object
 */
extern "C" void fn_80239500(Unk802392B8* pObj) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_FALSE);

    pObj->pMgr->pIter->Reset();

    void* pValue;
    while ((pValue = pObj->pMgr->pIter->Next()) != NULL) {
        fn_8023B1F0(pValue, pObj->pUnk_0xC, pObj->pUnk_0x10);
    }
}

/**
 * @brief Sets up the vertex arrays and the lighting of the tennis marker path
 *
 * @param pObj Scene object
 */
extern "C" void fn_802392B8(void* pObjV) {
    Unk802392B8Obj* pObj = (Unk802392B8Obj*)pObjV;
    GXLightID lightMask;
    GXColor ambColor;
    EGG::LightManager* pLightMgr;

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxDesc(GX_VA_NRM, GX_INDEX8);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);

    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 14);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_S16, 14);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 14);

    GXSetArray(GX_VA_POS, scMarkerPos, 6);
    GXSetArray(GX_VA_NRM, scMarkerNrm, 6);
    GXSetArray(GX_VA_TEX0, scMarkerTex, 4);

    pLightMgr =
        (EGG::LightManager*)fn_801ADE90(spCurrent__17RPGrpModelManager, 0);

    pLightMgr->LoadLightSetGD(0, (u32*)&lightMask, NULL, NULL, NULL,
                              &ambColor);

    GXSetChanAmbColor(GX_COLOR0A0, ambColor);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_TRUE, GX_SRC_REG, GX_SRC_REG, lightMask,
                  GX_DF_CLAMP, GX_AF_SPOT);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL,
                  GX_DF_NONE, GX_AF_NONE);

    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY,
                      GX_FALSE, 125);

    EGG::DrawGX::LoadTexture(pObj->pTex, GX_TEXMAP0);

    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC,
                    GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA,
                    GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1,
                    GX_TRUE, GX_TEVPREV);

    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
}

/**
 * @brief Advances the iterator to the next entry
 *
 * @return Value of the entry, or NULL at the end of the list
 */
void* Unk80239500Iter::Next() {
    if (pNextNode == NULL) {
        return NULL;
    }

    pCurrent = pNextNode;
    pNextNode = pCurrent->pUnk_0x4;

    return pCurrent->pValue->pUnk_0x0;
}
