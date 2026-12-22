#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

// Functions defined in other units
extern "C" void* fn_801DC224(void* pObj, u8 field);

/**
 * @brief Builds the player-select screen's state and its layout holder
 *
 * The screen is visible unless a Pack title is running, or the next scene is
 * neither the 3rd nor the 7th.
 */
extern "C" RPSysLytPlayerSelect* fn_801DDE3C(RPSysLytPlayerSelect* pThis,
                                              void* p1C,
                                              Unk801E7EB4Node* p20) {
    pThis->mState = -1;
    pThis->mUnk18 = 0;
    pThis->mpUnk1C = p1C;
    pThis->mpUnk20 = p20;

    bool visible;
    if (RPSysProjectLocal::instance()->getPack() != 0) {
        visible = false;
    } else {
        s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
        visible = sceneID != 3 && sceneID != 7;
    }
    pThis->mVisible = visible;

    void* pObj = ::operator new(0x10C);
    if (pObj != NULL) {
        pObj = fn_801DC224(pObj, visible != 0);
    }
    pThis->mpUnk24 = (Unk801E7EB4Node*)pObj;
    return pThis;
}
