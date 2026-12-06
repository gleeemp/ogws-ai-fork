#include <egg/gfxe.h>

namespace EGG {

u8 LightManager::GetVersion() const {
    return 2;
}

static const struct {
    char pad[0x158];
    char type[5];
} sLightManagerType = {{0}, "LGHT"};

const char* LightManager::GetBinaryType() const {
    return sLightManagerType.type;
}

u32 LightManager::GetBinarySize() const {
    return (m_numLightSet - 1) * 0x50 + m_numAmbientSet * 8 + 0x78;
}

u32 LightObject::GetBinarySize() const {
    return 0x50;
}

LightManager::~LightManager() {}

void LightManager::Reset() {
    for (u16 i = 0; i < GetNum(); i++) {
        LightObject* pLight = GetLightSet(i);
        pLight->Reset();
        if (i != 0) {
            pLight->mFlags &= ~LightObject::cFlag_0;
        }
    }

    for (u16 i = 0; i < m_numLightObj; i++) {
        GXColor color = {100, 100, 100, 255};
        m_pAmbientSet[i].color = color;
        m_pAmbientSet[i].unk4 = 0;
    }

    m_ambientColor = DrawGX::BLACK;
    m_currentView = 0;
    m_flags = 0;
}

void LightManager::DoneDraw() {
    if (m_flags & 8) {
        if (m_flags & 4) {
            m_flags &= ~0x10;
        }
    }
    m_flags &= ~0xC;
}

void LightManager::Calc(nw4r::g3d::ScnRoot* pScnRoot) {
    if (!(m_flags & 4)) {
        for (int i = 0; i < GetNum(); i++) {
            GetLightSet(i)->Calc();
        }

        m_flags |= 4;
        m_pLightTextureManager->frameReset();
    }

    if (pScnRoot != NULL) {
        CopyToG3D_World(pScnRoot);
    }
}

void LightManager::CalcView(const nw4r::math::MTX34& rCameraMtx, u8 viewNo,
                            nw4r::g3d::ScnRoot* pScnRoot) {
    EGG_ASSERT_LINE(169, viewNo < m_viewNum);

    m_currentView = viewNo;
    m_flags |= 8;

    _GXLightObj* pLightObj = &m_pGXLightObjSet[viewNo * 8];
    for (int i = 0; i < GetNum(); i++) {
        GetLightSet(i)->CalcView(rCameraMtx);

        if (i < 8) {
            GetLightSet(i)->InitGX(&pLightObj[i]);
        }
    }

    DCFlushRange(pLightObj, 0x200);

    if (pScnRoot != NULL) {
        nw4r::math::MTX34 cameraInv;
        PSMTXInverse(rCameraMtx, cameraInv);
        CopyToG3D_View(pScnRoot, cameraInv);
    }
}

void LightManager::CopyToG3D_World(nw4r::g3d::ScnRoot* pScnRoot) const {
    EGG_ASSERT_LINE(424, pScnRoot != NULL);

    nw4r::g3d::LightSetting& rSetting = pScnRoot->GetLightSetting();
    EGG_ASSERT_LINE(428, rSetting.GetNumLightObj() < m_numLight);
    EGG_ASSERT_LINE(429, rSetting.GetNumLightSet() < m_numLightObj);

    if (m_flags & 0x10) {
        EGG_ASSERT_LINE(435, G3DUtility::setUpLightSet(rSetting, m_resAnmScn,
                                                      m_resIndex));
    }

    for (int i = 0; i < m_numLightObj; i++) {
        rSetting.GetAmbLightObjArray()[i] = m_pAmbientSet[i].ambObj;
    }

    for (int i = 0; i < GetNum(); i++) {
        m_ppLightSet[i]->CopyToG3D_World(rSetting.GetLightObjArray()[i]);
    }
}

void LightManager::CopyToG3D_View(nw4r::g3d::ScnRoot* pScnRoot,
                                  const nw4r::math::MTX34& rMtx) const {
    EGG_ASSERT_LINE(459, pScnRoot != NULL);

    for (int i = 0; i < GetNum(); i++) {
        m_ppLightSet[i]->CopyToG3D_View(
            pScnRoot->GetLightSetting().GetLightObjArray()[i], rMtx);
    }
}

static const GXLightID sLightId[8] = {
    GX_LIGHT0, GX_LIGHT1, GX_LIGHT2, GX_LIGHT3,
    GX_LIGHT4, GX_LIGHT5, GX_LIGHT6, GX_LIGHT7,
};

void LightManager::LoadObjIndxGX() const {
    GXSetArray(GX_LIGHT_ARRAY, (u8*)m_pGXLightObjSet + m_currentView * 0x200, 0x40);
    for (int i = 0; i < 8; i++) {
        GXLoadLightObjIndx(i, sLightId[i]);
    }
}

void LightManager::LoadLightSetGD(int id, u32* pDiffColorMask,
                                  u32* pDiffAlphaMask, u32* pSpecColorMask,
                                  u32* pSpecAlphaMask, GXColor* pColor) const {
    nw4r::g3d::AmbLightObj amb;
    nw4r::g3d::G3DState::LoadLightSet(id, pDiffColorMask, pDiffAlphaMask,
                                     pSpecColorMask, pSpecAlphaMask, &amb);
    if (pColor != NULL) {
        pColor->r = amb.r;
        pColor->g = amb.g;
        pColor->b = amb.b;
        pColor->a = amb.a;
    }
}

void LightManager::GetBinaryInner(Bin* pBin) const {
    u16 numLightSet = m_numLightSet;
    u16 numAmbientSet = m_numAmbientSet;
    pBin->data.numLightSet = numLightSet;
    pBin->data.numAmbientSet = numAmbientSet;

    LightObject::Bin* pLightSet = pBin->data.lightSet;
    for (u16 i = 0; i < numLightSet; i++) {
        GetLightObj(i)->GetBinary(&pLightSet[i]);
    }

    BinAmbient* pAmbientSet = (BinAmbient*)&pLightSet[numLightSet];
    for (u16 i = 0; i < numAmbientSet; i++) {
        AmbientData& rAmbient = m_pAmbientSet[i];
        pAmbientSet[i].field_0x00 = rAmbient.color.r;
        pAmbientSet[i].field_0x01 = rAmbient.color.g;
        pAmbientSet[i].field_0x02 = rAmbient.color.b;
        pAmbientSet[i].field_0x03 = rAmbient.color.a;
        pAmbientSet[i].field_0x07 = 0;
        pAmbientSet[i].field_0x06 = 0;
        pAmbientSet[i].field_0x05 = 0;
        pAmbientSet[i].field_0x04 = 0;
    }

    pBin->data.ambientColor = m_ambientColor;
}

} // namespace EGG
