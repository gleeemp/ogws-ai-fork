// Behaviour-equivalent tier: the player-select menu's update step - the
// confirm/cancel state machine, the cursor sound effects and the selection
// bookkeeping of the current slot.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysLayout.h>

#include <nw4r/math.h>

#include <egg/core/eggController.h>
#include <egg/math/eggVector.h>

//! Animation object, as seen by this unit
struct RPSportsAnmEntry {
    u8 unk_00[0x30]; // at 0x0
    u32 field_30;    // at 0x30
};

//! Sub-object with a virtual table, as seen by this unit
struct RPSportsSelectSub {
    void* mpVTable; // at 0x0
};

//! Sub-object with bit flags at 0xB7
struct RPSportsFlags {
    u8 unk_00[0xB7]; // at 0x0
    u8 field_B7;     // at 0xB7
};

//! Player-select menu object, at the offsets this function uses
struct RPSportsSelectObj {
    u8 unk00[0x4];                 // at 0x0
    s32 field_004;                 // at 0x4
    u8 unk08[0x6C - 0x8];           // at 0x8
    s32 field_06C;                 // at 0x6C
    void* field_070;               // at 0x70
    RPSportsAnmEntry* anmObjs[13];  // at 0x74
    u8 unkA8[0xF4 - 0xA8];          // at 0xA8
    s32 field_F4;                  // at 0xF4
    s32 field_F8;                  // at 0xF8
    s32 field_FC;                  // at 0xFC
    s32 field_100;                 // at 0x100
    u8 field_104;                  // at 0x104
    u8 field_105;                  // at 0x105
    u8 unk106[0x108 - 0x106];       // at 0x106
    s32 field_108;                 // at 0x108
    u8 unk10C[0x114 - 0x10C];       // at 0x10C
    RPSportsFlags* field_114;       // at 0x114
    EGG::Vector2f field_118;        // at 0x118
    u8 unk120[0x128 - 0x120];       // at 0x120
    RPSysLayout* pLayout;          // at 0x128
    void* field_12C;               // at 0x12C
    u8 unk130[0x134 - 0x130];       // at 0x130
    RPSportsSelectSub sub_134;     // at 0x134
    u8 unk138[0x38C - 0x138];       // at 0x138
    RPSportsSelectSub sub_38C;     // at 0x38C
    u8 unk390[0x5E4 - 0x390];       // at 0x390
    u8 flagBytes[12];              // at 0x5E4
    s32 field_5F0;                 // at 0x5F0
    s32 field_5F4;                 // at 0x5F4
    s32 field_5F8;                 // at 0x5F8
    nw4r::math::VEC2 field_5FC;     // at 0x5FC
    u8 unk604[0x60C - 0x604];       // at 0x604
    u8 field_60C;                  // at 0x60C
};

extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" const char lbl_80386A18[];
extern "C" f32 lbl_804C1F04;

extern "C" void fn_801C8330(nw4r::math::VEC2* pOut, void* pCursor);
extern "C" void fn_801C9778(void* pObj, s32 arg);
extern "C" void fn_801CB0B8(void* pObj, s32 arg);
extern "C" void fn_801CBA0C(void* pAnmObj, RPSysLayout* pLayout);
extern "C" s32 fn_801CE040(void* pMgr, s32 index);
extern "C" void fn_801CE31C(void* pMgr, s32 index, s32 mode, RPSysLayout* pLayout);
extern "C" s32 fn_801D0120(s32 playerNo);
extern "C" s32 fn_801D71E0(void* p);
extern "C" void fn_801D7210(void* p, s32 value);
extern "C" void fn_801D7220(void* p, s32 a, s32 b);
extern "C" s32 fn_801D72EC(void* p, const nw4r::math::VEC2* pPos);
extern "C" s32 fn_801D7374(void* p);
extern "C" void fn_801E5234(RPSportsSelectObj* pObj, s32 value,
                            const nw4r::math::VEC2* pPos);
extern "C" s32 fn_801E54D0(RPSportsSelectObj* pObj, s32 index);
extern "C" s32 fn_801E559C(RPSportsSelectObj* pObj, s32 index);
extern "C" s32 fn_801E5880(RPSportsSelectObj* pObj,
                           const nw4r::math::VEC2* pPos);
extern "C" void fn_801E61BC(RPSportsSelectObj* pObj, s32 index);

/**
 * @brief Updates the player-select menu
 *
 * @param pObj Object
 */
extern "C" void fn_801E63B8(RPSportsSelectObj* pObj) {
    s32 index;

    if (pObj->field_06C == 6) {
        if (--pObj->field_F4 >= 0) {
            return;
        }
        pObj->field_004 = 3;
        pObj->field_114->field_B7 &= 0xFE;
        fn_801C9778(&pObj->sub_134, 0);
        return;
    }

    if (pObj->field_06C == 5) {
        if (--pObj->field_F4 >= 0) {
            return;
        }
        pObj->field_06C = 0;
        if (pObj->field_5F0 == 5 || pObj->field_5F0 == 1) {
            index = pObj->field_100 % 2;
            s32 part = fn_801E54D0(pObj, pObj->field_100 / 2 + 1);
            index += part * 2;
            if (part == 6) {
                index = part * 2;
            }
        } else {
            index = 0xC;
        }
        fn_801E61BC(pObj, index);
        pObj->field_FC = index;
        pObj->field_100 = index;
        if (index != -1) {
            pObj->field_F8 = index;
        }
        nw4r::math::VEC2 pos = pObj->field_118;
        if (fn_801E5880(pObj, &pos) != -1) {
            pObj->field_105 = 0;
        }
        return;
    }

    if (pObj->field_06C == 4) {
        if (--pObj->field_F4 >= 0) {
            return;
        }
        pObj->field_06C = 0;
        nw4r::math::VEC2 pos = pObj->field_118;
        index = fn_801E5880(pObj, &pos);
        if (index == pObj->field_100) {
            pObj->field_100 = -1;
            fn_801E61BC(pObj, index);
        } else {
            pObj->field_105 = 1;
            fn_801E61BC(pObj, index);
        }
        pObj->field_100 = index;
        return;
    }

    if (pObj->field_06C == 2) {
        if (fn_801D71E0(pObj->field_12C) != 0) {
            pObj->field_004 = 2;
        }
        return;
    }

    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    if ((pController->getCoreStatus()->getTrigger() &
         (EGG::cCORE_BUTTON_MINUS | EGG::cCORE_BUTTON_B)) != 0 &&
        fn_801D7374(pObj->field_12C) != 0) {
        fn_801E61BC(pObj, -1);
        fn_801C9778(&pObj->sub_134, 0);
        fn_801CB0B8(&pObj->sub_38C, 0);
        pObj->field_06C = 2;
        fn_801D7210(pObj->field_12C, fn_801D0120(pObj->field_5F4));
        return;
    }

    fn_801C9778(&pObj->sub_134, 0);
    fn_801CB0B8(&pObj->sub_38C, 0);

    pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    if ((pController->getCoreStatus()->getTrigger() & EGG::cCORE_BUTTON_A) == 0 ||
        pObj->field_100 == -1) {
        goto noPress;
    }

    if (pObj->field_100 == 12) {
        const char* pName = lbl_80386A18 + 0x3F0;

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pos, lbl_804C1F04, fn_801D0120(pObj->field_5F4));
        } else {
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pObj->field_5FC, lbl_804C1F04,
                fn_801D0120(pObj->field_5F4));
        }

        pName = lbl_80386A18 + 0x40B;

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pos, lbl_804C1F04, fn_801D0120(pObj->field_5F4));
        } else {
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pObj->field_5FC, lbl_804C1F04,
                fn_801D0120(pObj->field_5F4));
        }

        pObj->field_06C = 6;
    } else {
        const char* pName = lbl_80386A18 + 0x426;

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pos, lbl_804C1F04, fn_801D0120(pObj->field_5F4));
        } else {
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pObj->field_5FC, lbl_804C1F04,
                fn_801D0120(pObj->field_5F4));
        }

        pName = lbl_80386A18 + 0x441;

        if (pObj->field_105 == 1) {
            nw4r::math::VEC2 pos;
            fn_801C8330(&pos, &pObj->sub_134);
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pos, lbl_804C1F04, fn_801D0120(pObj->field_5F4));
        } else {
            spInstance__13RPSndAudioMgr->startPointCursorSe(
                pName, pObj->field_5FC, lbl_804C1F04,
                fn_801D0120(pObj->field_5F4));
        }

        if (pObj->field_105 == 0) {
            pObj->field_06C = 4;
        } else {
            pObj->field_06C = 5;
        }

        index = pObj->field_100;
        s32 other = index;
        if (index % 2 == 1) {
            other = index - 1;
        } else {
            other = index + 1;
        }
        pObj->flagBytes[index] = 1;
        pObj->flagBytes[other] = 0;
        pObj->anmObjs[index]->field_30 = 2;
        pObj->anmObjs[other]->field_30 = 6;
        fn_801CBA0C(pObj->anmObjs[other], pObj->pLayout);
        fn_801CE31C(pObj->field_070, index, 1, pObj->pLayout);
    }

    index = pObj->field_100;
    s32 mode;
    if (index >= 12) {
        mode = 3;
    } else if (pObj->flagBytes[index] == 1) {
        mode = 3;
    } else {
        mode = 7;
    }
    fn_801CE31C(pObj->field_070, index, mode, pObj->pLayout);
    pObj->field_F4 = fn_801CE040(pObj->field_070, index);
    return;

noPress:
    pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->field_5F4);
    {
        nw4r::math::VEC2 pos = pObj->field_118;
        index = fn_801E5880(pObj, &pos);
    }
    if (index != -1) {
        pObj->field_60C = 1;
        if (index != 12) {
            fn_801CB0B8(&pObj->sub_38C, 1);
        }
        if (index != pObj->field_100 || pObj->field_105 == 1) {
            static_cast<RPSysCoreController*>(
                EGG::CoreControllerMgr::instance()->getNthController(
                    pObj->field_5F4))
                ->rumble(RPSysCoreController::ERumblePattern_Cursor);
            nw4r::math::VEC2 pos = pObj->field_5FC;
            fn_801E5234(pObj, index, &pos);
        }
        pObj->field_105 = 0;
        fn_801E61BC(pObj, index);
        pObj->field_108 = 2;
        goto done;
    }

    if (fn_801D72EC(pObj->field_12C, &pObj->field_118) != 0) {
        pObj->field_60C = 1;
        pObj->field_105 = 0;
        fn_801E61BC(pObj, index);
        pController = EGG::CoreControllerMgr::instance()->getNthController(
            pObj->field_5F4);
        if ((pController->getCoreStatus()->getTrigger() &
             EGG::cCORE_BUTTON_A) != 0 &&
            fn_801D7374(pObj->field_12C) != 0) {
            pObj->field_06C = 2;
            fn_801D7210(pObj->field_12C, fn_801D0120(pObj->field_5F4));
            goto done;
        }
        if (pObj->field_108 == 2) {
            pObj->field_108 = 0;
            static_cast<RPSysCoreController*>(
                EGG::CoreControllerMgr::instance()->getNthController(
                    pObj->field_5F4))
                ->rumble(RPSysCoreController::ERumblePattern_Cursor);
            fn_801D7220(pObj->field_12C, 1, -1);
            nw4r::math::VEC2 pos = pObj->field_5FC;
            fn_801E5234(pObj, 0, &pos);
        }
        goto done;
    }

    pObj->field_108 = 2;
    fn_801D7220(pObj->field_12C, 0, -1);
    index = fn_801E559C(pObj, index);
    if (pObj->field_105 == 1) {
        fn_801C9778(&pObj->sub_134, 1);
        if (index != 12) {
            fn_801CB0B8(&pObj->sub_38C, 1);
        }
    }
    fn_801E61BC(pObj, index);
    if (index != pObj->field_100 && index != -1) {
        nw4r::math::VEC2 pos;
        fn_801C8330(&pos, &pObj->sub_134);
        fn_801E5234(pObj, index, &pos);
    }

done:
    pObj->field_100 = index;
    if (index != -1) {
        pObj->field_F8 = index;
    }
}
