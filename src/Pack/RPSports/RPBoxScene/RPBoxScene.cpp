#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxEffect.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801F7FB0(void);
extern "C" void fn_801F9390(void* pObj);

// Extern Data
extern void* lbl_804BF740;

/**
 * @brief Destructor
 */
RPBoxScene::~RPBoxScene() {}

/**
 * @brief Always returns FALSE
 */
extern "C" BOOL fn_802CB9C4() {
    return FALSE;
}

/**
 * @brief Tears down and rebuilds the state owned by this unit
 */
extern "C" void fn_802CB9CC() {
    fn_801F9390(lbl_804BF740);
    fn_801F7FB0();
}

// Extern Functions for fn_802CB7F4
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_802CB344(void* pObj);
extern "C" void* fn_801C2E04(void* pObj);
extern "C" void* fn_802F5A68();
extern "C" void* fn_802EE1DC(void* pObj);
extern "C" void* fn_802F7138(void* pObj);
extern "C" void* fn_803069C8(void* pObj);

/**
 * @brief Constructor
 */
RPBoxMainGameObj9CBase::RPBoxMainGameObj9CBase() {
    fn_801C2E04(this);
}

/**
 * @brief Constructor
 */
RPBoxMainGameObj9C::RPBoxMainGameObj9C() {}

// Extern Data for fn_802CB7F4
extern void* lbl_804BF958;

/**
 * @brief Initializes the scene and creates the objects it owns
 *
 * @param pScene Scene
 */
extern "C" void fn_802CB7F4(RPBoxScene* pScene) {
    lbl_804BF958 = pScene;

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, (void*)0x67, (void*)3, NULL, NULL);

    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x32);

    fn_802CB344(pScene);

    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    pScene->mpAC = reinterpret_cast<RPBoxMainGameObjAC*>(new Unk803C8AF4());
    pScene->mpAC->vf01();

    pScene->mp9C = new RPBoxMainGameObj9C();
    pScene->mp9C->vf01();

    pScene->mpA0 = new RPBoxMainGameObjA0();

    void* pObj = ::operator new(0x1C);
    if (pObj != NULL) {
        pObj = fn_802F5A68();
    }
    pScene->mpA8 = (Unk802F5A68Msg*)pObj;

    pObj = ::operator new(0x78);
    if (pObj != NULL) {
        pObj = fn_802EE1DC(pObj);
    }
    pScene->mpA4 = pObj;

    pObj = ::operator new(0x3C);
    if (pObj != NULL) {
        pObj = fn_802F7138(pObj);
    }
    pScene->mpB0 = (Unk802F6CD8*)pObj;

    pObj = ::operator new(0x4C);
    if (pObj != NULL) {
        pObj = fn_803069C8(pObj);
    }
    pScene->mpB4 = pObj;

    pScene->m100 = 1;
    pScene->mF8 = 0;
    pScene->mFC = 1;
}
