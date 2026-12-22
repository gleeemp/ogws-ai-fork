#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

// Functions defined in this unit
extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag);

// Functions defined in other units
extern "C" s32 fn_801DB49C(void* pObj);
extern "C" s32 fn_801DB854(void* pObj, s32 idx, const void* pPos);
extern "C" void fn_801DB97C(void* pObj, s32 idx, s32 value);
extern "C" void fn_801C9778(void* pObj, s32 value);

extern "C" void fn_801DD40C(RPSysLytPlayerSelect* pThis) {
    if (fn_801DB49C(pThis->mpUnk24) != 0) {
        return;
    }

    EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    fn_801DB97C(pThis->mpUnk24, 5, 0);
    pThis->mUnk10 = 4;
    fn_801C9778(pThis->mpUnk20, 1);

    for (s32 i = 0; i < 5; i++) {
        if (fn_801DB854(pThis->mpUnk24, i, &pos) != 0) {
            pThis->mUnk10 = i;
            fn_801C9778(pThis->mpUnk20, 0);
        }
    }

    bool enabled = true;
    if (pThis->mUnk10 == 4) {
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
            if (sceneID == 3 || sceneID == 7) {
                enabled = pThis->mUnk0C < 2;
            } else {
                enabled = pThis->mUnk0C < 4;
            }
        } else {
            enabled = pThis->mUnk0C < 2;
        }
    }

    if (enabled) {
        fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 1);
    }
    pThis->mState = 1;
}
