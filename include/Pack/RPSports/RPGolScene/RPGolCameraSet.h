#ifndef RP_SPORTS_GOL_CAMERA_SET_H
#define RP_SPORTS_GOL_CAMERA_SET_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

// Extern Functions
extern "C" void fn_80294A08(void* pMgr, void* pObj);
extern "C" void fn_8029B240(void* pMgr);
extern "C" void fn_8029BCFC();

// Extern Data
extern RPGolCameraManager* lbl_804BF860;
extern void* lbl_804BF870;

inline void RPGolCameraManager::SetObject(RPGolCamera* pObj) {
    if (mp08 != NULL) {
        pObj->unk18(mp08);
    } else {
        pObj->unk14();
    }

    if (mp0C == mp08) {
        mp08 = pObj;
        mp0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        mp08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    m14 = 0;
}

#endif
