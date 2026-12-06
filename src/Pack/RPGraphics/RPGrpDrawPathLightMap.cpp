#include <Pack/RPGraphics.h>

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
 * @brief Destructor
 */
RPGrpDrawPathLightMap::~RPGrpDrawPathLightMap() {}

/**
 * @brief Turns the light map draw path on
 */
void RPGrpDrawPathLightMap::On() {
    mpLightTextureManager->setEnable(true);
}

/**
 * @brief Turns the light map draw path off
 */
void RPGrpDrawPathLightMap::Off() {
    mpLightTextureManager->setEnable(false);
}

/**
 * @brief Tests whether the light map draw path is enabled
 */
bool RPGrpDrawPathLightMap::IsEnable() const {
    return mpLightTextureManager->isEnable();
}

/**
 * @brief Replaces a model texture with a light map texture
 *
 * @param index Texture index
 * @param pModel Model to update
 */
class UnkModelBase {
public:
    char pad[0x44];
};

class UnkModelIF : public UnkModelBase {
public:
    virtual void v0();   // at 0x8
    virtual void v1();   // at 0xC
    virtual void v2();   // at 0x10
    virtual int GetKind(); // at 0x14
    virtual void v4();   // at 0x18
    virtual void v5();   // at 0x1C
    virtual u16 ReplaceTexture(const char*, const RPGrpTexture&, bool); // at 0x20
};

void RPGrpDrawPathLightMap::ReplaceModelTexture(u16 index, RPGrpModel* pModel) {
    if (((UnkModelIF*)pModel)->GetKind() != 2) {
        mpLightTextureManager->replaceModelTexture(
            index, *(EGG::ModelEx**)((u8*)pModel + 0x40));
    } else {
        RPGrpTexture texture(mpLightTextureManager->getLightTexture(index));

        ((UnkModelIF*)pModel)->ReplaceTexture(
            mpLightTextureManager->getLightTexture(index)->getName(), texture,
            true);
    }
}
