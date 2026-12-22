// Behaviour-equivalent tier: the camera manager's update of the static object. It hands the static object
// (+0x18) to SetObject, then marks that object's active flag (+0x55) set.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

// Extern Functions
extern "C" void fn_80294A08(void* pMgr, void* pObj);
extern "C" void fn_8029B240(void* pMgr);
extern "C" void fn_8029BCFC();

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" void* lbl_804BF870;
extern "C" void* lbl_804BF890;

//! Makes pObj the object in use and restarts the change timer
static void SetObject(RPGolCameraManager* pMgr, RPGolCameraObject* pObj) {
    if (pMgr->mp08 != NULL) {
        pObj->unk18(pMgr->mp08);
    } else {
        pObj->unk14();
    }

    if (pMgr->mp0C == pMgr->mp08) {
        pMgr->mp08 = pObj;
        pMgr->mp0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->mp08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->m14 = 0;
}

/**
 * @brief Updates the current object and marks it active
 */
extern "C" void fn_8028EBCC() {
    RPGolCameraManager* pMgr = lbl_804BF860;
    RPGolCameraObject* pObj = pMgr->mp18;

    SetObject(pMgr, pObj);
    pMgr->mp18->m55 = 1;
}
