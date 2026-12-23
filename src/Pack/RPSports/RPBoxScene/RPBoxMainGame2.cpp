#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Extern Data
//! @brief Resource file names for the boxing scene
extern char lbl_8038FB10[];

// Extern Functions
//! @brief Releases the effects of the object at 0xA4
extern "C" void fn_802EDB50(void* pObj);
extern "C" void fn_802EDAAC(void* pObj);
extern "C" void fn_802F59CC(void* pObj);
extern "C" void fn_802EC618(void* pObj);
extern "C" void fn_802F70E8(void* pObj);
extern "C" void fn_803068A0(void* pObj);

/**
 * @brief Sets up the screens and sub-objects of the boxing scene
 *
 * @param pScene Scene
 */
extern "C" void fn_802CAF30(RPBoxScene* pScene) {
    RPGrpDrawPathManager* pPathMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    pPathMgr->GetDrawPathXluSnap()->GetXluSnap()->BYTE_0x7D = 0xFF;
    pPathMgr->GetDrawPathShadowTexture()->GetShadowTextureManager()->Reset();

    for (s32 i = 0; i < 8; i++) {
        EGG::Screen* pScreen = pScene->mpScreens[i];

        switch (i) {
        case 3:
        case 5: {
            EGG::Screen::TVMode tvMode = EGG::Screen::GetTVMode();
            u32 height = EGG::Screen::GetSizeYMax(tvMode);
            u32 width = EGG::Screen::GetSizeXMax(tvMode);
            f32 sizeX;
            f32 sizeY;
            sizeY = (f32)(u16)height;
            sizeX = (f32)(u16)(width >> 1);
            pScreen->SetPositionX(0.0f);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(sizeX);
            pScreen->SetSizeY(sizeY);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            break;
        }

        case 4:
        case 6: {
            EGG::Screen::TVMode tvMode = EGG::Screen::GetTVMode();
            u32 height = EGG::Screen::GetSizeYMax(tvMode);
            u32 width = EGG::Screen::GetSizeXMax(tvMode);
            f32 sizeX;
            f32 sizeY;
            sizeY = (f32)(u16)height;
            sizeX = (f32)(u16)(width >> 1);
            f32 posX = (f32)(s16)(width >> 1);
            pScreen->SetPositionX(posX);
            pScreen->SetPositionY(0.0f);
            pScreen->SetSizeX(sizeX);
            pScreen->SetSizeY(sizeY);
            pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
            break;
        }
        }
    }

    fn_802EDAAC(pScene->mpA4);
    fn_802F59CC(pScene->mpA8);
    pScene->mpAC->vf03();
    pScene->mp9C->vf03();
    fn_802EC618(pScene->mpA0);
    fn_802F70E8(pScene->mpB0);
    fn_803068A0(pScene->mpB4);

    pScene->m100 &= ~8;

    s32 state = pScene->mpAC->m0;
    if (!(state != 2 && state != 3 && state != 4)) {
        pScene->m100 |= 8;
    }

    pScene->m104 = 0;
    pScene->m108 = 0;
}

/**
 * @brief Initialises the effects and sub-objects of the boxing scene
 *
 * @param pScene Scene
 */
// TODO(fork): 74.18% registers: retail computes pName + offset before each
// LoadGameCommonArchive call and keeps the name base in r31; ours rematerializes
// the offset after the call, with the base in r30 and the inlined creator
// accessor taking r31.
extern "C" void fn_802CB278(RPBoxScene* pScene) {
    const char* const pName = lbl_8038FB10;
    void* pBreff = RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameCommonArchive(-1, NULL), pName + 0xE,
        NULL);

    pScene->getEffectCreator()->setEffectResource(
        pBreff, RPSysResourceManager::GetFileFromArchive(
                    RPSysResourceManager::LoadGameCommonArchive(-1, NULL),
                    pName + 0x29, NULL));
    pScene->getEffectCreator()->createSlowSystem();
    fn_802EDB50(pScene->mpA4);
    pScene->mpAC->vf02();
    pScene->mp9C->vf02();
}
