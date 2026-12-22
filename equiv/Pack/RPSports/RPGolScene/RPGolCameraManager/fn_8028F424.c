// Behaviour-equivalent tier: the camera manager's per-frame state update. It moves the object given to the next
// update (+0x8) into the object in use (+0xC) when the state of that object calls for a change, then tests whether
// the static object is still in front of the camera.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

// Extern Functions
extern "C" void fn_80294A08(void* pMgr, void* pObj);
extern "C" void fn_8029B240(void* pMgr);
extern "C" void fn_8029BCFC();
extern "C" s32 fn_802C5B18(void* pObj);
extern "C" s32 fn_802A7A00(void* pArg, void* pObj);
extern "C" s32 fn_802A79F8(void* pArg, void* pObj);
extern "C" s32 fn_802C5A14(void* pObj);

// Extern Data
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" void* lbl_804BF870;
extern "C" void* lbl_804BF890;
extern "C" f32 lbl_804C3ECC;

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
 * @brief Updates the camera object for the manager's current state
 *
 * @param pMgr Camera manager
 */
extern "C" void fn_8028F424(RPGolCameraManager* pMgr) {
    s32 state = pMgr->mp08->mState;

    switch (state) {
    case 1: {
        s32 result = fn_802C5B18(pMgr->mp18);
        if (result == 1) {
            SetObject(pMgr, pMgr->mp28);
        } else if (result == 2 && fn_802A7A00(pMgr->mp04, pMgr->mp18) != 0) {
            SetObject(pMgr, pMgr->mp1C);
        }
        break;
    }
    case 2:
        if (fn_802A79F8(pMgr->mp04, pMgr->mp1C) != 0) {
            SetObject(pMgr, pMgr->mp24);
        }
        break;
    case 5:
        if (fn_802C5A14(pMgr->mp28) != 0) {
            SetObject(pMgr, pMgr->mp24);
        }
        break;
    }

    if (state == 1 || state == 2 || state == 5) {
        if (*(f32*)(*(u8**)((u8*)pMgr->mp08 + 0x3C) + 0x10) < lbl_804C3ECC) {
            SetObject(pMgr, pMgr->mp24);
        }
    }
}
