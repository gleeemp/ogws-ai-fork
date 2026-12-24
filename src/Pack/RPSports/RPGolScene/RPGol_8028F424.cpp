#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraSet.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraTilt.h>
#include <Pack/RPSports/RPGolScene/RPGol_802B4F2C.h>
#include <Pack/RPSports/RPGolScene/RPGol_802B831C.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C5B10.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C7384.h>

// Globals
RPGolCameraManager* lbl_804BF860; // at 0x804BF860

// sdata2 constant the split gives the camera manager's pool
extern "C" const f32 lbl_804C3ECC;

// Extern Functions
extern "C" s32 fn_802C5B18(void* pObj);
extern "C" s32 fn_802A7A00(void* pArg, void* pObj);
extern "C" s32 fn_802A79F8(void* pArg, void* pObj);
extern "C" s32 fn_802C5A14(void* pObj);

/**
 * @brief Creates the global camera manager
 */
extern "C" void fn_8028F96C(void) {
    lbl_804BF860 = new RPGolCameraManager();
}

/**
 * @brief Deletes the global camera manager
 */
extern "C" void fn_8028F928(void) {
    delete lbl_804BF860;
    lbl_804BF860 = NULL;
}

/**
 * @brief Constructor
 */
RPGolCameraManager::RPGolCameraManager() {
    RPGolCameraStub* pStub = new RPGolCameraStub();
    mp04 = pStub;
    mp08 = NULL;
    mp0C = NULL;
    mp18 = new RPGolCameraStatic();
    mp1C = new RPGolCameraTilt();
    mp20 = new RPGolCameraC7384();
    mp24 = new RPGolCameraC445C();
    mp28 = new RPGolCameraC5B10();
    mp2C = new RPGolCameraAnim();
    mp30 = new RPGolCameraB4F2C();
    mp34 = new RPGolCameraB8474();
    mp38 = new RPGolCameraB831C();
}

/**
 * @brief Destructor
 */
RPGolCameraManager::~RPGolCameraManager() {}

// fabricated: the switch is the state dispatch, split into a helper because only
// its parameters reproduce retail's callee-saved assignment (pMgr r30, state
// r31); no symbol names it
static inline void UpdateCamera(RPGolCameraManager* pMgr, s32 state) {
    switch (state) {
    case 1: {
        s32 result = fn_802C5B18(pMgr->mp18);
        if (result == 1) {
            RPGolCamera* pObj = pMgr->mp28;

            pMgr->SetObject(pObj);
        } else if (result == 2 && fn_802A7A00(pMgr->mp04, pMgr->mp18) != 0) {
            RPGolCamera* pObj = pMgr->mp1C;

            pMgr->SetObject(pObj);
        }
        break;
    }
    case 2:
        if (fn_802A79F8(pMgr->mp04, pMgr->mp1C) != 0) {
            RPGolCamera* pObj = pMgr->mp24;

            pMgr->SetObject(pObj);
        }
        break;
    case 5:
        if (fn_802C5A14(pMgr->mp28) != 0) {
            RPGolCamera* pObj = pMgr->mp24;

            pMgr->SetObject(pObj);
        }
        break;
    }
}

/**
 * @brief Updates the camera object for the manager's current state
 *
 * @param pMgr Camera manager
 */
extern "C" void fn_8028F424(RPGolCameraManager* pMgr) {
    s32 state = pMgr->mp08->mState;

    UpdateCamera(pMgr, state);

    if (state == 1 || state == 2 || state == 5) {
        if (pMgr->mp08->mpRow[1].y < lbl_804C3ECC) {
            RPGolCamera* pObj = pMgr->mp24;

            pMgr->SetObject(pObj);
        }
    }
}
