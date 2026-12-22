// Behaviour-equivalent tier: handles the queued events of the intro medal scene.
// The unit has no header of its own, so the object layouts are declared here at the offsets
// the unit's code uses, and the externals keep the names the retail binary gives them.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF760;
extern "C" f32 lbl_804C20E8;
extern "C" u32 lbl_803C2FE8[3];

// Functions defined in other units
extern "C" void fn_801EE518(void* pMgr, u32 arg);
extern "C" void fn_802016CC(void* pUnk);
extern "C" void fn_801F935C(void* pMgr);
extern "C" void fn_801E73B0(void* pMgr);
extern "C" void fn_801ECA7C(u32 arg);
extern "C" s32 fn_801F9390(void* pMgr, s32 arg);
extern "C" s32 fn_801F9410(void* pMgr);
extern "C" void fn_80212000(void* pA, s32 arg);
extern "C" void fn_801F9098(void* pMgr);
extern "C" s32 fn_801F9090(void* pMgr);
extern "C" void fn_80202C00(void* pUnk);
extern "C" s32 fn_801EE354(void* pMgr);
extern "C" s32 fn_80202BA8(void* pUnk);

struct Point3 {
    u32 x, y, z;
};

/**
 * @brief Event queued by the intro medal scene
 */
struct UnkIntroMedalEvent {
    s32 type;  // at 0x00
    s32 value; // at 0x04
};

/**
 * @brief Manager object seen through lbl_804BF730
 */
struct UnkIntroMedalMgr {
    u8 unk00[0x4C - 0x00];     // at 0x00
    s32 field_4C;              // at 0x4C
    f32 field_50;              // at 0x50
    u32 field_54;              // at 0x54
    u8 unk58[0x68 - 0x58];     // at 0x58
    void* field_68;            // at 0x68
    u8 unk6C[0x80 - 0x6C];     // at 0x6C
    void* field_80;            // at 0x80
};

/**
 * @brief Object reached through the manager's field at 0x80
 */
struct UnkIntroMedalObj {
    u8 unk00[0x10 - 0x00];       // at 0x00
    s32 field_10;                // at 0x10
    u8 unk14[0x250 - 0x14];      // at 0x14
    s32 field_250;               // at 0x250
};

/**
 * @brief Intro medal sequence
 * @details The scene allocates one (0x114 bytes) at 0x94 of its own object and queues the
 * actions the intro medal has to perform in its event list.
 */
struct UnkIntroMedalSequence {
    u32 unk00;                     // at 0x00
    u32 unk04;                     // at 0x04
    u32 unk08;                     // at 0x08
    s32 unk0C;                     // at 0x0C
    UnkIntroMedalEvent events[30]; // at 0x10
    UnkIntroMedalEvent* pEventEnd; // at 0x100
    u32 field_104;                 // at 0x104
    s32 field_108;                 // at 0x108
    s32 field_10C;                 // at 0x10C
    s32 field_110;                 // at 0x110
};

/**
 * @brief Tests whether an event is queued, queueing it when it is not
 */
static inline bool CheckEvent(UnkIntroMedalSequence* pObj, s32 type) {
    UnkIntroMedalEvent* pEntry = pObj->pEventEnd;
    UnkIntroMedalEvent* pIt = pEntry;
    while (--pIt >= pObj->events) {
        if (pIt->type == type) {
            return false;
        }
    }
    pObj->pEventEnd++;
    pEntry->type = type;
    return true;
}

/**
 * @brief Gets the value of a queued event, queueing it as enabled when absent
 */
static inline bool GetEventBool(UnkIntroMedalSequence* pObj, s32 type) {
    UnkIntroMedalEvent* pEntry = pObj->pEventEnd;
    UnkIntroMedalEvent* pIt = pEntry;
    while (--pIt >= pObj->events) {
        if (pIt->type == type) {
            return pIt->value > 0;
        }
    }
    pObj->pEventEnd++;
    pEntry->type = type;
    pEntry->value = 1;
    return true;
}

/**
 * @brief Writes the value of a queued event
 */
static inline void SetEventValue(UnkIntroMedalSequence* pObj, s32 type, s32 value) {
    UnkIntroMedalEvent* pEntry = pObj->pEventEnd;
    while (--pEntry >= pObj->events) {
        if (pEntry->type == type) {
            pEntry->value = value;
            return;
        }
    }
}

/**
 * @brief Handles the queued events of the intro medal scene
 */
extern "C" void fn_801FAF28(UnkIntroMedalSequence* pObj) {
    UnkIntroMedalMgr* pMgr = (UnkIntroMedalMgr*)lbl_804BF730;
    UnkIntroMedalObj* pUnk = (UnkIntroMedalObj*)pMgr->field_80;

    if (CheckEvent(pObj, 0x22C)) {
        fn_801EE518(pMgr, 0);
        pMgr->field_4C = 1;
        fn_802016CC(pUnk);
    }

    if (GetEventBool(pObj, 0x23A)) {
        bool notReady = !(lbl_804C20E8 == pMgr->field_50);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x23A, notReady);
    }

    if (CheckEvent(pObj, 0x23C)) {
        fn_801F935C(lbl_804BF740);
        fn_801E73B0(lbl_804BF708);
        fn_801ECA7C(0);
        void* pUnk2 = lbl_804BF760;
        fn_80212000(pUnk2, fn_801F9390(lbl_804BF740, -1));
        fn_801F9098(lbl_804BF740);
    }

    if (GetEventBool(pObj, 0x252)) {
        bool notReady = !fn_801F9090(lbl_804BF740);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x252, notReady);
    }

    if (CheckEvent(pObj, 0x254)) {
        fn_80202C00(pUnk);
        if (fn_801F9410(lbl_804BF740) == 1) {
            RPSysCursorDrawMgr::instance()->startDpdCheck();
            RPSysCursorDrawMgr::instance()->createActiveCursor();
        }
    }

    if (GetEventBool(pObj, 0x262)) {
        bool notDone = fn_801EE354(pMgr) == 0;
        if (!notDone) {
            SetEventValue(pObj, 0x262, 0);
        }
    }

    if (GetEventBool(pObj, 0x266)) {
        bool notReady = !fn_80202BA8(pUnk);
        if (notReady) {
            return;
        }
        SetEventValue(pObj, 0x266, notReady);
    }

    if (CheckEvent(pObj, 0x268)) {
        switch (pUnk->field_250) {
        case 0:
            RPSysSceneCreator::instance()->changeSceneAfterFade(-1, true);
            return;
        case 1:
            RPSysSceneCreator::instance()->changeSceneAfterFade(10, false);
            return;
        case 2:
            if (pObj->field_10C + 1 == pObj->field_108) {
                Point3 pt = *(Point3*)lbl_803C2FE8;
                *(u32*)&pObj->unk0C = 3;
                *(Point3*)&pObj->unk00 = pt;
                pObj->field_104 = 1;
                return;
            }
            RPSndAudioMgr::instance()->setAutoFadeOnRetry();
            pObj->field_110 = pObj->field_10C + 1;
            {
                RPSysSceneCreator* pCreator = RPSysSceneCreator::instance();
                pCreator->changeSceneAfterFade(
                    pCreator->getSceneID((RPSysSceneCreator::ESportID)pMgr->field_54),
                    false);
            }
            break;
        default:
            return;
        }
    }
}
