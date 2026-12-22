// Behaviour-equivalent tier: advances the layout state from the current button
// and controller trigger, plays the retry sound effects when the state starts,
// and binds the state's animation object to the layout pane.
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon.h>

// Functions defined in other units
extern "C" void fn_801F133C(void* pObj, int arg);

// Data defined in this unit
extern char lbl_80387DE0[];

/**
 * @brief Object reached through the pointer at offset 0x40
 */
struct Unk801F14F0Sub {
    u8 pad_00[0x18]; // at 0x0
    s32 field_18;    // at 0x18
    s32 field_1C;    // at 0x1C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801F14F0 {
    u32 field_0x0;               // at 0x0
    RPSysLayout* pLayout;        // at 0x4
    nw4r::lyt::Pane* pPane;      // at 0x8
    RPSysLytBounding* pBounding; // at 0xC
    u32 field_0x10;              // at 0x10
    u32 field_0x14;              // at 0x14
    u32 field_0x18;              // at 0x18
    u32 field_0x1C;              // at 0x1C
    u32 field_0x20;              // at 0x20
    u32 field_0x24;              // at 0x24
    RPSysLytAnmObj* anmObjs[3];  // at 0x28
    s32 state;                   // at 0x34
    u32 flags;                   // at 0x38
    u32 field_0x3C;              // at 0x3C
    Unk801F14F0Sub* pSub40;      // at 0x40
};

/**
 * @brief Updates the layout state from the button and controller trigger
 *
 * @param pObj Object
 * @param button Button state
 * @param bind Whether to force-bind the animation object to the pane
 * @return Whether the state's animation has finished
 */
extern "C" s32 fn_801F14F0(Unk801F14F0* pObj, u32 button, s32 bind) {
    s32 result = 0;
    s32 pressed;

    for (s32 i = 2; i >= 0; i--) {
        RPSysLayout::unbindAnmObjToPane(pObj->anmObjs[i], pObj->pPane, true);
    }

    bool active =
        pObj->pSub40->field_18 != 0 && pObj->pSub40->field_1C != 0;

    if (active) {
        button |= pObj->flags;
        pressed = (RPSysCoreController::getActiveController()
                       ->getCoreStatus()
                       ->getTrigger() >>
                   11) &
                  1;
    } else {
        pressed = 0;
        button = 0;
    }

    switch (pObj->state) {
    case 0:
        if (button != 0) {
            if (pressed == 0) {
                break;
            }

            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

            u32 id = pSnd->changeNameToIdRP(&lbl_80387DE0[0x1B]);
            if (((RPSndAudioMgrVt*)pSnd)->V43((u8*)pSnd + 0x928, id)) {
                pSnd->setRemote(0xF);
            }

            id = pSnd->changeNameToIdRP(&lbl_80387DE0[0x3B]);
            if (((RPSndAudioMgrVt*)pSnd)->V43((u8*)pSnd + 0x928, id)) {
                pSnd->setRemote(1);
            }

            pSnd->setAutoFadeOnRetry();
            pObj->pSub40->field_1C = 0;
            fn_801F133C(pObj, 2);
        } else if (active) {
            fn_801F133C(pObj, 1);
        }
        break;

    case 1:
        if (button != 0) {
            fn_801F133C(pObj, 0);
        }
        break;

    case 2:
        if (pObj->anmObjs[2]->isFinished()) {
            result = 1;
        }
        break;
    }

    if (bind != 0) {
        RPSysLayout::forceBindAnmObjToPane(pObj->anmObjs[pObj->state],
                                          pObj->pPane, true);
    } else {
        RPSysLayout::bindAnmObjToPane(pObj->anmObjs[pObj->state], pObj->pPane,
                                     true);
    }

    return result;
}
