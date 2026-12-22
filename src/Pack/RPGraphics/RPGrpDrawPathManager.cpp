#include <Pack/RPGraphics.h>

const u32 lbl_80383680[6] = {3, 4, 0, 1, 2, 5};

/**
 * @brief Constructor
 *
 * @param pathFlags Draw path types to create
 * @param pModelScene Model scene
 */
RPGrpDrawPathManager::RPGrpDrawPathManager(u32 pathFlags,
                                           RPGrpModelScene* pModelScene)
    : unkC(1),
      mpModelScene(pModelScene),
      unk14(NULL) {

    EGG::ScnRenderer* pRenderer = pModelScene->mpScnRenderer;
    mpDrawPathLightMap = NULL;
    mpDrawPathShadowTexture = NULL;
    mpDrawPathXluSnap = NULL;
    mpDrawPathSV = NULL;
    mpDrawPathHDR = NULL;
    mpDrawPathBloom = NULL;
    mpDrawPathDOF = NULL;

    if (pathFlags & EFlag_DrawPathSV) {
        mpDrawPathSV = RPGrpDrawPath::Construct<RPGrpDrawPathSV>(pRenderer);
    }

    if (pathFlags & EFlag_DrawPathHDR) {
        mpDrawPathHDR = RPGrpDrawPath::Construct<RPGrpDrawPathHDR>(pRenderer);
    }

    if (pathFlags & EFlag_DrawPathDOF) {
        mpDrawPathDOF = RPGrpDrawPath::Construct<RPGrpDrawPathDOF>(pRenderer);
    }

    if (pathFlags & EFlag_DrawPathBloom) {
        mpDrawPathBloom =
            RPGrpDrawPath::Construct<RPGrpDrawPathBloom>(pRenderer);

        if (pRenderer->getDrawPathBase(EGG::ScnRenderer::cDrawPath_SV) !=
            NULL) {
            // TODO(fork): what bit 1 of m_0x7C selects is unknown
            static_cast<EGG::DrawPathShadowVolume*>(
                pRenderer->getDrawPathBase(EGG::ScnRenderer::cDrawPath_SV))
                ->m_0x7C |= 2;
        }
    }

    if (pathFlags & EFlag_DrawPathXluSnap) {
        mpDrawPathXluSnap =
            RPGrpDrawPath::Construct<RPGrpDrawPathXluSnap>(pRenderer);
    }

    if (pathFlags & EFlag_DrawPathLightMap) {
        mpDrawPathLightMap =
            RPGrpDrawPath::Construct<RPGrpDrawPathLightMap>(pRenderer);
    }

    if (pathFlags & EFlag_DrawPathShadowTexture) {
        mpDrawPathShadowTexture =
            RPGrpDrawPath::Construct<RPGrpDrawPathShadowTexture>(pRenderer);
    }

    createScnProc(6, NULL);

    for (int i = 0; i < 6; i++) {
        u16 max = pRenderer->getLocalPriorityMax();
        pRenderer->setLocalPriorityScnProc(this, lbl_80383680[i], max, i);
    }
}

RPGrpDrawPathManager*
RPGrpDrawPathManager::Construct(u32 pathFlags, RPGrpModelScene* pModelScene) {

    return new RPGrpDrawPathManager(pathFlags, pModelScene);
}

template <>
RPGrpDrawPathShadowTexture*
RPGrpDrawPath::Construct<RPGrpDrawPathShadowTexture>(
    EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathShadowTexture(pRenderer);
}

template <>
RPGrpDrawPathLightMap*
RPGrpDrawPath::Construct<RPGrpDrawPathLightMap>(EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathLightMap(pRenderer);
}

template <>
RPGrpDrawPathXluSnap*
RPGrpDrawPath::Construct<RPGrpDrawPathXluSnap>(EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathXluSnap(pRenderer);
}

template <>
RPGrpDrawPathBloom*
RPGrpDrawPath::Construct<RPGrpDrawPathBloom>(EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathBloom(pRenderer);
}

template <>
RPGrpDrawPathDOF*
RPGrpDrawPath::Construct<RPGrpDrawPathDOF>(EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathDOF(pRenderer);
}

template <>
RPGrpDrawPathHDR*
RPGrpDrawPath::Construct<RPGrpDrawPathHDR>(EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathHDR(pRenderer);
}

template <>
RPGrpDrawPathSV*
RPGrpDrawPath::Construct<RPGrpDrawPathSV>(EGG::ScnRenderer* pRenderer) {

    return new RPGrpDrawPathSV(pRenderer);
}

RPGrpDrawPathManager::~RPGrpDrawPathManager() {}

void RPGrpDrawPathManager::scnProcDraw(u16 idx) {
    if (unk14 == NULL) {
        return;
    }
    if (idx == 4) {
        if (mpDrawPathSV == NULL || !mpDrawPathSV->IsEnable()) {
            return;
        }
    }
    unk14->scnProcDraw(idx);
}
