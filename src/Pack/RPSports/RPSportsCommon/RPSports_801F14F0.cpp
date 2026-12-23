#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" void fn_801F133C(void* pObj, int arg);

// Extern Data
extern char lbl_80387DE0[];

/**
 * @brief Interface of the virtual object at offset 0x14
 */
class Unk801F14F0Iface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
};

/**
 * @brief Object reached through the pointer at 0x40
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
    // total size: 0x44
    u32 field_0x0;                 // offset 0x0, size 0x4
    RPSysLayout* pLayout;          // offset 0x4, size 0x4
    nw4r::lyt::Pane* pPane;         // offset 0x8, size 0x4
    RPSysLytBounding* pBounding;    // offset 0xC, size 0x4
    u32 field_0x10;                // offset 0x10, size 0x4
    Unk801F14F0Iface* pIface;       // offset 0x14, size 0x4
    u32 field_0x18;                // offset 0x18, size 0x4
    u32 field_0x1C;                // offset 0x1C, size 0x4
    u32 field_0x20;                // offset 0x20, size 0x4
    u32 field_0x24;                // offset 0x24, size 0x4
    //! Animation objects, ordered newest first
    RPSysLytAnmObj* anmObjs[3];     // offset 0x28, size 0xC
    s32 state;                     // offset 0x34, size 0x4
    u32 flags;                     // offset 0x38, size 0x4
    u32 field_0x3C;                // offset 0x3C, size 0x4
    Unk801F14F0Sub* pSub40;        // offset 0x40, size 0x4
};

extern "C" {
extern const f32 lbl_804C2038;
}

/**
 * @brief Descriptor read by fn_801F17D4
 *
 * fabricated: the fields are named by their offset; the types come from the
 * calls they are passed to.
 */
struct Unk801F17D4Desc {
    u32 field_0x0;                  // at 0x0
    RPSysLayout* pLayout;           // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;          // at 0xC
    const char* pBoundingName;      // at 0x10
    const char* pAnmName0;          // at 0x14
    const char* pAnmName1;          // at 0x18
    const char* pAnmName2;          // at 0x1C
};


/**
 * @brief Calls the virtual function at offset 0x14 of the object at 0x14
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801F18E8(Unk801F14F0* pObj) {
    pObj->pIface->unk14();
}

/**
 * @brief Sets up the layout, panes and animation objects of the object
 *
 * @param pObj Object
 * @param pDesc Descriptor
 * @return Object
 */
// TODO(fork): 86.74% registers: the prologue stores come before the argument
// loads retail hoists into them, and the clear loop keeps pointer/counter in
// the opposite registers.
extern "C" Unk801F14F0* fn_801F17D4(Unk801F14F0* pObj,
                                     const Unk801F17D4Desc* pDesc) {
    u32* pField;
    s32 i;

    pObj->field_0x0 = pDesc->field_0x0;
    pObj->pLayout = pDesc->pLayout;
    pObj->pPane = pObj->pLayout->findPane(pDesc->pPaneName);
    pObj->pBounding = RPSysLayout::castToBounding(
        pObj->pLayout->findPane(pDesc->pBoundingName));
    pObj->anmObjs[0] =
        pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor, pDesc->pAnmName0);
    if (pDesc->pAnmName1 == NULL) {
        pObj->field_0x3C = 1;
        pObj->anmObjs[1] = pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor,
                                                      pDesc->pAnmName0);
    } else {
        pObj->field_0x3C = 0;
        pObj->anmObjs[1] = pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor,
                                                      pDesc->pAnmName1);
    }
    pObj->anmObjs[2] =
        pObj->pLayout->createAnmObj(NULL, pDesc->pAccessor, pDesc->pAnmName2);

    i = 3;
    pField = (u32*)((u8*)pObj + 0xC);
    do {
        pField[4] = 0;
        pField--;
    } while ((i -= 1) >= 0);

    pObj->field_0x20 = 0;
    pObj->field_0x24 = 0;
    pObj->pSub40 = NULL;
    return pObj;
}

/**
 * @brief Resets the animation objects and starts the layout
 */
extern "C" void fn_801F1770(Unk801F14F0* pObj) {
    s32 i = 2;

    do {
        pObj->anmObjs[i]->setFrame(lbl_804C2038);
    } while (--i >= 0);
    pObj->state = 1;
    fn_801F133C(pObj, 1);
    pObj->flags = 0;
}

/**
 * @brief Updates the layout state
 */
// TODO(fork): 91.62% registers: pSub lands in r6 where retail has r4 (which
// moves the flags/status loads to r4/r0 instead of r0/r3), and the label base
// is kept as r28+0x1B where retail materializes the +0x1B once in r28.
extern "C" s32 fn_801F14F0(Unk801F14F0* pObj, u32 button, s32 bind) {
    s32 result = 0;
    s32 i = 2;
    s32 pressed;

    do {
        RPSysLayout::unbindAnmObjToPane(pObj->anmObjs[i], pObj->pPane, true);
    } while (--i >= 0);

    Unk801F14F0Sub* pSub = pObj->pSub40;

    if (pSub->field_18 != 0 && pSub->field_1C != 0) {
        button |= pObj->flags;
        pressed = RPSysCoreController::getActiveController()->getCoreStatus()
                      ->getTrigger() >>
                  11 & 1;
    } else {
        pressed = 0;
        button = 0;
    }

    switch (pObj->state) {
    case 1:
        if (button != 0) {
            fn_801F133C(pObj, 0);
        }
        break;
    case 0:
        if (button != 0) {
            if (pressed == 0) {
                break;
            }

            {
                RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                u32 id = pMgr->changeNameToIdRP(&lbl_80387DE0[0x1B]);
                if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                    pMgr->setRemote(0xF);
                }
            }

            {
                RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                u32 id = pMgr->changeNameToIdRP(&lbl_80387DE0[0x3B]);
                if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                    pMgr->setRemote(1);
                }
            }

            RPSndAudioMgr::instance()->setAutoFadeOnRetry();
            pObj->pSub40->field_1C = 0;
            fn_801F133C(pObj, 2);
        } else if (pSub->field_18 != 0 && pSub->field_1C != 0) {
            fn_801F133C(pObj, 1);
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
