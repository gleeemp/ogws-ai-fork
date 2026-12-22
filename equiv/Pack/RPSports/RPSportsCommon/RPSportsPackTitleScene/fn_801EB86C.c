// Behaviour-equivalent tier: runs the Pack title screen's time stamp screen.
#include <types.h>

#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>

// Functions defined in other units
extern "C" s32 fn_801EB7A0(void* pObj);
extern "C" void fn_801A40BC(void* pObj, int a1, int a2, int a3, int a4);

/**
 * @brief Runs the time stamp screen of the title screen
 *
 * @param pObj Scene
 */
extern "C" void fn_801EB86C(RPSportsPackTitleScene* pObj) {
    if (--pObj->mUnk98 < 0) {
        pObj->mUnk98 = 0;

        bool found = false;
        for (int i = 3; i >= 0; i--) {
            if (fn_801EB7A0(&pObj->unk54[i]) == 3) {
                found = true;
            }
        }

        if (found) {
            pObj->mState = 0x14;
            fn_801A40BC(pObj->mpWinMgr, 1, 0x96, 0, 0);

            for (int i = 3; i >= 0; i--) {
                pObj->unk54[i].unk4 = 0;
                pObj->unk54[i].unk8 = 0;
            }
            return;
        }
    }

    RPSysCoreController* pController = RPSysCoreController::getActiveController();
    Unk8020A5F0* pLayout = pObj->mpUnk94->mpUnk08;
    u32 hold = pController->getCoreStatus()->getHold();
    pLayout->field_0x48 = (void*)((hold >> 11) & 1);
    pLayout->field_0x4C = (void*)((hold >> 10) & 1);

    if (pLayout->mState == 3) {
        pObj->mState = 0x16;
        pObj->mUnk98 = 0xA;
    }
}
