#include <egg/gfxe.h>

namespace EGG {

template <> const char* IBinary<LightManager>::spExtension = "blight";

LightManager::LightManager(u32 lightNum, u32 ambientNum, u8 viewNum)
    : m_numLight(lightNum), m_numLightObj(ambientNum), m_numLightSet(lightNum),
      m_numAmbientSet(ambientNum), m_ppLightSet(NULL), m_pAmbientSet(NULL),
      m_viewNum(viewNum), m_flags(0), m_pLightTextureManager(NULL),
      m_resAnmScn(NULL), m_resIndex(-1) {
    EGG_ASSERT_LINE(43, lightNum > 0);
    EGG_ASSERT_LINE(44, ambientNum > 0);

    m_pLightTextureManager = new LightTextureManager(this);
    EGG_ASSERT_LINE(47, m_pLightTextureManager != NULL);

    m_pObjSet = new _GXLightObj[m_viewNum * 8];
    EGG_ASSERT_LINE(50, m_pObjSet != NULL);

    m_ppLightSet = new LightObject*[m_numLight];
    EGG_ASSERT_LINE(53, m_ppLightSet != NULL);

    m_pAmbientSet = new AmbientData[m_numLightObj];
    EGG_ASSERT_LINE(56, m_pAmbientSet != NULL);

    for (u16 i_light = 0; i_light < GetNum(); i_light++) {
        m_ppLightSet[i_light] = new LightObject();
        EGG_ASSERT_LINE(61, m_ppLightSet[i_light] != NULL);
        GetLightSet(i_light)->SetIndex(i_light);
    }

    Reset();
}

u8 LightManager::GetVersion() const {
    return 2;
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

void LightManager::SetUseNum(u16 lightNum, u16 ambientNum) {
    EGG_ASSERT(lightNum <= GetNum());
    EGG_ASSERT(ambientNum <= GetAmbientNum());

    m_numLightSet = lightNum;
    m_numAmbientSet = ambientNum;
}

void LightManager::CalcView(const nw4r::math::MTX34& rCameraMtx, u8 viewNo,
                            nw4r::g3d::ScnRoot* pScnRoot) {
    EGG_ASSERT_LINE(169, viewNo < m_viewNum);

    m_currentView = viewNo;
    m_flags |= 8;

    _GXLightObj* pLightObj = &m_pObjSet[viewNo * 8];
    _GXLightObj* pObj = pLightObj;
    for (int i = 0; i < GetNum(); i++) {
        GetLightSet(i)->CalcView(rCameraMtx);

        if (i < 8) {
            GetLightSet(i)->InitGX(pObj);
        }
        pObj++;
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

    nw4r::g3d::LightSetting& l = pScnRoot->GetLightSetting();
    EGG_ASSERT_LINE(428, l.GetNumLightObj() >= GetNum());
    EGG_ASSERT_LINE(429, l.GetNumLightSet() >= GetAmbientNum());

    if (m_flags & 0x10) {
        bool is_success = G3DUtility::setUpLightSet(l, m_resAnmScn, m_resIndex);
        EGG_ASSERT_LINE(435, is_success);
    }

    for (int i = 0; i < GetAmbientNum(); i++) {
        reinterpret_cast<nw4r::ut::Color*>(l.GetAmbLightObjArray())[i] =
            m_pAmbientSet[i].color;
    }

    for (int i = 0; i < GetNum(); i++) {
        m_ppLightSet[i]->CopyToG3D_World(l.GetLightObjArray()[i]);
    }
}

void LightManager::CopyToG3D_View(nw4r::g3d::ScnRoot* pScnRoot,
                                  const nw4r::math::MTX34& rMtx) const {
    EGG_ASSERT_LINE(459, pScnRoot != NULL);

    nw4r::g3d::LightSetting& l = pScnRoot->GetLightSetting();
    for (int i = 0; i < GetNum(); i++) {
        m_ppLightSet[i]->CopyToG3D_View(l.GetLightObjArray()[i], rMtx);
    }
}

const char* LightManager::GetBinaryType() const {
    return "LGHT";
}

// TODO(fork): upstream names this LightManager::SetChanAmbColor; it stays a C
// function because RPGrpModelScene calls it by that name.
extern "C" void fn_8009047C(const LightManager* pLightMgr) {
    GXColor localColor = pLightMgr->GetAmbColor(0);

    GXSetChanAmbColor(GX_COLOR0A0, localColor);
    GXSetChanAmbColor(GX_COLOR1A1, DrawGX::BLACK);
}

static const GXLightID sLightId[8] = {
    GX_LIGHT0, GX_LIGHT1, GX_LIGHT2, GX_LIGHT3,
    GX_LIGHT4, GX_LIGHT5, GX_LIGHT6, GX_LIGHT7,
};

void LightManager::LoadObjIndxGX() const {
    GXSetArray(GX_LIGHT_ARRAY, (u8*)m_pObjSet + m_currentView * 0x200, 0x40);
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

void LightManager::SetBinaryInner(const Bin& rBin) {
    switch (rBin.version) {
    case 0: {
        struct BinData0 {
            u16 lightNum;       // at 0x10
            u8 unk12[2];        // at 0x12
            GXColor ambient[2]; // at 0x14
            u8 unk1C[0x30 - 0x1C]; // at 0x1C
            IBinary<LightObject>::Bin lights[1]; // at 0x30
        };

        const BinData0& r = reinterpret_cast<const BinData0&>(rBin.data);

        u16 lightNum = r.lightNum;
        if (lightNum >= m_numLight) {
            lightNum = m_numLight;
        }

        m_pAmbientSet[0].color = r.ambient[0];
        m_pAmbientSet[1].color = r.ambient[1];
        m_ambientColor = DrawGX::BLACK;

        const IBinary<LightObject>::Bin* pLights = r.lights;
        u32 n = lightNum;
        for (u16 i = 0; i < n; i++) {
            GetLightSet(i)->SetBinary(&pLights[i]);
        }
        break;
    }
    case 1: {
        struct BinData1 {
            u16 lightNum;        // at 0x10
            u8 unk12[2];         // at 0x12
            GXColor ambient[8];  // at 0x14
            GXColor lightTexColor; // at 0x34
            u8 unk38[0x48 - 0x38];  // at 0x38
            IBinary<LightObject>::Bin lights[1]; // at 0x48
        };

        u32 lightNumTmp;
        u16 ambNum;
        const BinData1* p;
        const IBinary<LightObject>::Bin* pLights;
        u16 lightNum;

        p = reinterpret_cast<const BinData1*>(&rBin.data);
        lightNumTmp = p->lightNum >= m_numLight ? m_numLight : p->lightNum;
        lightNum = lightNumTmp;

        ambNum = m_numLightObj > 8 ? 8 : m_numLightObj;
        for (int j = 0; j < ambNum; j++) {
            m_pAmbientSet[j].color = p->ambient[j];
        }

        m_ambientColor = p->lightTexColor;

        pLights = p->lights;
        for (u16 i = 0; i < lightNum; i++) {
            GetLightSet(i)->SetBinary(&pLights[i]);
        }
        break;
    }
    case 2: {
        u32 lightNumTmp;
        u32 ambNumTmp;
        const IBinary<LightObject>::Bin* pLights;
        u16 ambNum;
        u16 lightNum;
        const BinAmbient* pAmb;

        lightNumTmp = rBin.data.numLightSet;
        if (lightNumTmp >= m_numLightSet) {
            lightNumTmp = m_numLightSet;
        }
        lightNum = lightNumTmp;

        ambNumTmp = rBin.data.numAmbientSet;
        if (ambNumTmp >= m_numAmbientSet) {
            ambNumTmp = m_numAmbientSet;
        }
        ambNum = ambNumTmp;

        m_ambientColor = rBin.data.ambientColor;

        pLights = rBin.data.lightSet;
        for (u16 i = 0; i < lightNum; i++) {
            GetLightSet(i)->SetBinary(&pLights[i]);
        }

        pAmb = reinterpret_cast<const BinAmbient*>(&pLights[rBin.data.numLightSet]);
        for (u16 i = 0; i < ambNum; i++) {
            GXColor& rDst = m_pAmbientSet[i].color;
            rDst.r = pAmb[i].field_0x00;
            rDst.g = pAmb[i].field_0x01;
            rDst.b = pAmb[i].field_0x02;
            rDst.a = pAmb[i].field_0x03;
        }
        break;
    }
    }
}

void LightManager::LoadScnLightInner(nw4r::g3d::ResAnmScn scn, f32 frame,
                                     u32 refNumber) {
    if (!scn.IsValid()) {
        return;
    }

    m_resAnmScn = scn;
    m_resIndex = refNumber;
    m_flags |= 0x10;

    u32 ambNum;
    nw4r::g3d::ResLightSet lightSet(NULL);
    if (static_cast<int>(refNumber) != -1) {
        lightSet = scn.GetResLightSetByRefNumber(refNumber);
    }

    int ambId = -1;
    if (lightSet.IsValid()) {
        ambId = lightSet.GetAmbLightID();
    }

    ambNum = GetAmbientNum();
    if (scn.GetResAnmAmbLightMaxRefNumber() < ambNum) {
        ambNum = scn.GetResAnmAmbLightMaxRefNumber();
    }

    for (u32 i = 0; i < ambNum; i++) {
        if (ambId != -1 && i != ambId) {
            continue;
        }

        nw4r::g3d::AmbLightAnmResult result;
        nw4r::g3d::ResAnmAmbLight amb =
            m_resAnmScn.GetResAnmAmbLightByRefNumber(i);

        if (!amb.IsValid()) {
            result.flags = 0;
            result.color = 0xFFFFFFFF;
        } else {
            amb.GetAnmResult(&result, frame);
            const nw4r::g3d::ResAnmAmbLightData& r = amb.ref();
            m_pAmbientSet[i].unk4 =
                r.name != 0 ? reinterpret_cast<const char*>(&r) + r.name : NULL;
        }

        if (!(result.flags & nw4r::g3d::AmbLightAnmResult::FLAG_COLOR_ENABLE)) {
            result.color |= 0xFFFFFF00;
        }
        if (!(result.flags & nw4r::g3d::AmbLightAnmResult::FLAG_ALPHA_ENABLE)) {
            result.color |= 0x000000FF;
        }

        GXColor& rDst = m_pAmbientSet[i].color;
        u32 color = result.color;
        rDst.r = color >> 24;
        rDst.g = color >> 16;
        rDst.b = color >> 8;
        rDst.a = color;
    }

    u32 lightNum = GetNum();
    if (scn.GetResAnmLightMaxRefNumber() <= lightNum) {
        lightNum = scn.GetResAnmLightMaxRefNumber();
    }
    if (lightSet.IsValid()) {
        lightNum = lightSet.GetNumLight();
    }

    for (int i = 0; i < lightNum; i++) {
        m_ppLightSet[lightSet.IsValid()
                         ? *reinterpret_cast<const u16*>(
                               reinterpret_cast<const u8*>(lightSet.ref().lightId) + i * 2)
                         : i]
            ->Disable();
    }

    for (int i = 0; i < lightNum; i++) {
        nw4r::g3d::ResAnmLight light = m_resAnmScn.GetResAnmLightByRefNumber(i);
        if (light.IsValid()) {
            LightObject* pLight = m_ppLightSet[
                lightSet.IsValid()
                    ? *reinterpret_cast<const u16*>(
                          reinterpret_cast<const u8*>(lightSet.ref().lightId) + i * 2)
                    : i];
            if (!pLight->IsEnable()) {
                pLight->CopyFromG3D(light, frame);
            }
        }
    }
}

} // namespace EGG
