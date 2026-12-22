// Behaviour-equivalent tier: the scene's extra user-interface teardown - the
// state flag, the pointer control and every sub-object's exit call.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsBaseScene.h>

#include <Pack/RPKernel/RPSysController.h>

// Extern Functions
extern "C" void fn_801FB91C(void* pObj);
extern "C" void fn_801F60F4(void* pObj);
extern "C" void fn_801F0B24(void* pObj);
extern "C" void fn_801F8C2C(void* pObj);
extern "C" void fn_801FC378(void* pObj);
extern "C" void fn_801FD088(void* pObj);
extern "C" void fn_801FFC74(void* pObj);
extern "C" void fn_80202E20(void* pObj);
extern "C" void fn_80200A88(void* pObj);
extern "C" void fn_80206B6C(void* pObj);
extern "C" void fn_801D21A8(void* pObj);

/**
 * @brief Tears down this scene's extra user-interface state
 *
 * @param pScene Scene to tear down
 */
extern "C" void fn_801EEA8C(RPSportsBaseScene* pScene) {
    switch (pScene->unk44) {
    case 0:
    case 2:
        pScene->unk58 = 1;
        break;
    case 1:
        pScene->unk58 = 0;
        break;
    }

    RPSysCoreController::disableDpdCtrlAll();
    fn_801FB91C(pScene->unk94);
    pScene->unk4C = 0;
    pScene->unk50 = 0.0f;
    fn_801F60F4(pScene->mpUnk6C);
    if (pScene->unk68 != NULL) {
        fn_801F0B24(pScene->unk68);
    }
    fn_801F8C2C(pScene->unk70);
    if (pScene->unk74 != NULL) {
        fn_801FC378(pScene->unk74);
    }
    if (pScene->unk78 != NULL) {
        fn_801FD088(pScene->unk78);
    }
    fn_801FFC74(pScene->unk7C);
    if (pScene->unk80 != NULL) {
        fn_80202E20(pScene->unk80);
    }
    if (pScene->unk84 != NULL) {
        fn_80200A88(pScene->unk84);
    }
    fn_80206B6C(pScene->unk88);
    fn_801D21A8(pScene->unk98);
    pScene->unk5C = 1;
}
