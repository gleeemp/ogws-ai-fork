#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytMessage.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSound.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBoxEffect.h>
#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801F7FB0(void);
extern "C" void fn_801F9390(void* pObj);

// Extern Data
extern void* lbl_804BF740;

// Extern Functions for RPBoxScene::OnConfigure
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_802CB344(void* pObj);
extern "C" void* fn_801C2E04(void* pObj);
extern "C" void* fn_802F5A68();
extern "C" void* fn_802F7138(void* pObj);

// Extern Data for RPBoxScene::OnConfigure
extern void* lbl_804BF958;

/**
 * @brief Tears down and rebuilds the state owned by this unit
 */
extern "C" void fn_802CB9CC() {
    fn_801F9390(lbl_804BF740);
    fn_801F7FB0();
}

/**
 * @brief Always returns FALSE
 */
extern "C" BOOL fn_802CB9C4() {
    return FALSE;
}

/**
 * @brief Initializes the scene and creates the objects it owns
 */
void RPBoxScene::OnConfigure() {
    lbl_804BF958 = this;

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 0, (void*)0x67, (void*)3, NULL, NULL);

    RPSysKokeshiManager::CreateLightTexture(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x32);

    fn_802CB344(this);

    RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);

    mpAC = reinterpret_cast<RPBoxMainGameObjAC*>(new Unk803C8AF4());
    mpAC->vf01();

    mp9C = new RPBoxMainGameObj9C();
    mp9C->vf01();

    mpA0 = new RPBoxMainGameObjA0();

    void* pObj = ::operator new(0x1C);
    if (pObj != NULL) {
        pObj = fn_802F5A68();
    }
    mpA8 = (Unk802F5A68Msg*)pObj;

    mpA4 = new Unk802EE1DCObj();

    pObj = ::operator new(0x3C);
    if (pObj != NULL) {
        pObj = fn_802F7138(pObj);
    }
    mpB0 = (Unk802F6CD8*)pObj;

    mpB4 = new Unk80305E5C();

    m100 = 1;
    mF8 = 0;
    mFC = 1;
}

/**
 * @brief Destructor
 */
RPBoxScene::~RPBoxScene() {}
