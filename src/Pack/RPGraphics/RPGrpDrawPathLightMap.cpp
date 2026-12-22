#include <Pack/RPGraphics.h>

/**
 * @brief Tests whether the light map draw path is enabled
 */
bool RPGrpDrawPathLightMap::IsEnable() const {
    return mpLightTextureManager->isEnable();
}

/**
 * @brief Turns the light map draw path off
 */
void RPGrpDrawPathLightMap::Off() {
    mpLightTextureManager->setEnable(false);
}

/**
 * @brief Turns the light map draw path on
 */
void RPGrpDrawPathLightMap::On() {
    mpLightTextureManager->setEnable(true);
}

/**
 * @brief Destructor
 */
RPGrpDrawPathLightMap::~RPGrpDrawPathLightMap() {}

/**
 * @brief Constructor
 *
 * @param pRenderer Scene renderer
 */
RPGrpDrawPathLightMap::RPGrpDrawPathLightMap(EGG::ScnRenderer* pRenderer)
    : RPGrpDrawPath(pRenderer) {
    mpLightTextureManager =
        pRenderer->getLightManager()->GetLightTextureManager();
}

/**
 * @brief Replaces a model texture with a light map texture
 *
 * @param index Texture index
 * @param pModel Model to update
 */
void RPGrpDrawPathLightMap::ReplaceModelTexture(u16 index, RPGrpModel* pModel) {
    if (pModel->GetKind() != RPGrpModel::Kind_RFL) {
        mpLightTextureManager->replaceModelTexture(index, pModel->GetModelEx());
    } else {
        RPGrpTexture texture(mpLightTextureManager->getLightTexture(index));

        pModel->ReplaceTexture(
            mpLightTextureManager->getLightTexture(index)->getName(), texture,
            true);
    }
}
