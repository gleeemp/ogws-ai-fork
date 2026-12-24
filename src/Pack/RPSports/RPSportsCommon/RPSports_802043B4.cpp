#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <egg/core/eggController.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C3470.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C34B8.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <Pack/RPUtility/RPUtlLytFrameCursor.h>

// Extern Functions
extern "C" void* fn_801CE528(void* pObj);
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void fn_801CB57C(void* pObj, s32 index, void* pAnm);
extern "C" void fn_801CB56C(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB574(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);
extern "C" void fn_801CE228(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020EF88(void* pObj, void* pArg0, void* pArg1,
                            void* pArg2);

// Extern Data

extern const char* lbl_804BDD40[2];
extern const char* lbl_804BDD48;
extern const char* lbl_804BDD4C;

const char* lbl_803C3408[][3] = {
    {"P_button_01", "B_button_01", "???????"},
    {"N_lGraphAll_00", "B_lGraphBase_00", "??????????"},
    {"T_measure_00", "?????????", "??????????"},
    {"N_spAgeResult_00", "??????????", "?????????"}
};
const char* lbl_803C3438[] = {"N_lGraph1_00", "N_lGraph2_00", "N_lGraph3_00", "T_measure_00", "N_result_00", "N_button_01", "T_spAge_00", "T_spAge_01", "T_spAge_02", "N_spAgeResult_00", "N_resultAge_00"};
const char* lbl_803C3464[] = {"spFTest_00_activeButton_00.brlan", "spFTest_00_activeNgButton_00.brlan", "spFTest_00_pushButton_00.brlan"};


/**
 * @brief Layout sub-object held at 0x10..0x2C
 */
struct Unk802043B4Sub {
    u8 pad_00[0x30]; // at 0x0
    s32 field30;     // at 0x30
    u8 pad_34[0xB4 - 0x34]; // at 0x34
    u8 flagB4;       // at 0xB4
    u8 flagB5;       // at 0xB5
    u8 flagB6;       // at 0xB6
    u8 pad_B7;       // at 0xB7
    s32 fieldB8;     // at 0xB8
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802043B4 {
    s32 field0;                   // at 0x0
    s32 field4;                   // at 0x4
    s32 field8;                   // at 0x8
    s32 fieldC;                   // at 0xC
    Unk802043B4Sub* pObj10;       // at 0x10
    Unk802043B4Sub* pAnm14[2];    // at 0x14
    u8 pad_1C[0x8];               // at 0x1C
    Unk802043B4Sub* pObj24;       // at 0x24
    Unk802043B4Sub* pAnm28[2];    // at 0x28
    u8 pad_30[0x4];               // at 0x30
    nw4r::lyt::Pane* pPane34;     // at 0x34
    nw4r::lyt::Pane* pPane38;     // at 0x38
    nw4r::lyt::Pane* pPane3C;     // at 0x3C
    nw4r::lyt::Pane* pPane40;     // at 0x40
    nw4r::lyt::Pane* pPane44;     // at 0x44
    nw4r::lyt::Pane* pPane48;     // at 0x48
    u8 pad_4C[0xC];               // at 0x4C
    nw4r::lyt::Pane* pPane58;     // at 0x58
    nw4r::lyt::Pane* pPane5C;     // at 0x5C
    s32 field60;                  // at 0x60
    s32 field64;                  // at 0x64
    s32 field68;                  // at 0x68
    s32 field6C;                  // at 0x6C
    s32 field70;                  // at 0x70
    u8 field74;                   // at 0x74
    u8 field75;                   // at 0x75
    u8 field76;                   // at 0x76
    u8 pad_77;                    // at 0x77
    s32 field78;                  // at 0x78
    s32 field7C;                  // at 0x7C
    nw4r::math::VEC2 field80;      // at 0x80
    nw4r::math::VEC2 field88;      // at 0x88
    s32 field90;                  // at 0x90
    RPSysLayout* pLayout94;      // at 0x94
    RPSysLayout* pLayout98;      // at 0x98
    u8 pad_9C[0xA8 - 0x9C];       // at 0x9C
    RPUtlLytFrameCursor cursor;   // at 0xA8
    RPSysLytResAccessor* pAcc300; // at 0x300
    u8 pad_304[0x4];              // at 0x304
    RPSysMessage* pMessage308;    // at 0x308
    RPSysSystemWinMgr* pWinMgr30C; // at 0x30C
    void* pObj310;               // at 0x310
    void* pObj314;               // at 0x314
    void* pObj318;               // at 0x318
    s32 field31C[3];             // at 0x31C
    s32 field328[3];             // at 0x328
    s32 field334;                // at 0x334
    void* pButton338;            // at 0x338
    void* pObj33C;               // at 0x33C
};

/**
 * @brief Creates the layout animation objects used by the scene
 *
 * @param pObj Object
 * @param pLayout Layout the animations belong to
 */
extern "C" void fn_802045B8(Unk802043B4* pObj, RPSysLayout* pLayout) {
    void* p;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->pObj10 = (Unk802043B4Sub*)p;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->pAnm14[0] = (Unk802043B4Sub*)p;

    fn_801CB57C(pObj->pAnm14[0], 2,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_803C3464[0]));
    fn_801CB57C(pObj->pAnm14[0], 1,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_803C3464[0]));
    fn_801CB57C(pObj->pAnm14[0], 3,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_803C3464[2]));
    fn_801CB57C(pObj->pAnm14[0], 0,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_803C3464[1]));

    pObj->pAnm14[0]->flagB6 = 1;
    pObj->pAnm14[0]->flagB5 = 0;
    pObj->pAnm14[0]->flagB4 = 0;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->pAnm14[1] = (Unk802043B4Sub*)p;

    fn_801CB57C(pObj->pAnm14[1], 2,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD40[0]));
    fn_801CB57C(pObj->pAnm14[1], 1,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD40[0]));
    fn_801CB57C(pObj->pAnm14[1], 3,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD40[1]));

    pObj->pAnm14[1]->flagB5 = 0;
    pObj->pAnm14[1]->flagB4 = 0;
    pObj->pAnm14[1]->flagB6 = 1;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->pObj24 = (Unk802043B4Sub*)p;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->pAnm28[0] = (Unk802043B4Sub*)p;

    fn_801CB57C(pObj->pAnm28[0], 2,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD48));
    fn_801CB57C(pObj->pAnm28[0], 1,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD48));

    pObj->pAnm28[0]->flagB5 = 0;
    pObj->pAnm28[0]->flagB4 = 0;
    pObj->pAnm28[0]->fieldB8 = 0x1E;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->pAnm28[1] = (Unk802043B4Sub*)p;

    fn_801CB57C(pObj->pAnm28[1], 2,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD4C));
    fn_801CB57C(pObj->pAnm28[1], 1,
                pLayout->createAnmObj(NULL, pObj->pAcc300, lbl_804BDD4C));

    pObj->pAnm28[1]->fieldB8 = 0xF;
    pObj->pAnm28[1]->flagB5 = 0;
    pObj->pAnm28[1]->flagB4 = 0;
}

/**
 * @brief Binds the scene's panes to its animation and layout objects
 *
 * @param pObj Object
 * @param pLayout Layout the panes belong to
 */
extern "C" void fn_802043B4(Unk802043B4* pObj, RPSysLayout* pLayout) {
    pObj->fieldC = 0;

    for (int i = 0; i < 2; i++) {
        pObj->pAnm14[i]->flagB4 = 0;
        pObj->pAnm14[i]->flagB5 = 0;
        fn_801CB574(pObj->pAnm14[i],
                    pLayout->findPane(lbl_803C3408[i][0]));
        fn_801CB56C(pObj->pAnm14[i],
                    pLayout->findPane(lbl_803C3408[i][1]));
        fn_801CE404(pObj->pObj10, i, pObj->pAnm14[i]);
    }

    for (int i = 0; i < 2; i++) {
        fn_801CB574(pObj->pAnm28[i],
                    pLayout->findPane(lbl_803C3408[2 + i][0]));
        fn_801CE404(pObj->pObj24, i, pObj->pAnm28[i]);
    }

    fn_801CE228(pObj->pObj24, pObj->pLayout94);

    pObj->pPane34 = pLayout->findPane(lbl_803C3438[0]);
    pObj->pPane34->SetVisible(true);

    pObj->pPane38 = pLayout->findPane(lbl_803C3438[1]);
    pObj->pPane38->SetVisible(false);

    pObj->pPane3C = pLayout->findPane(lbl_803C3438[2]);
    pObj->pPane3C->SetVisible(false);

    fn_8020EF88(pObj->pObj318, pObj->pPane34, pObj->pPane38, pObj->pPane3C);

    pObj->pPane40 = pLayout->findPane(lbl_803C3438[3]);
    pObj->pPane40->SetVisible(false);

    pObj->pPane44 = pLayout->findPane(lbl_803C3438[4]);
    pObj->pPane44->SetVisible(false);

    pObj->pPane48 = pLayout->findPane(lbl_803C3438[5]);
    pObj->pPane48->SetVisible(true);

    pObj->pPane58 = pLayout->findPane(lbl_803C3438[9]);
    pObj->pPane58->SetVisible(false);

    pObj->pPane5C = pObj->pLayout98->findPane(lbl_803C3438[10]);
    pObj->pPane5C->SetVisible(false);
}


struct Unk8020489C;
struct Unk8020572C;
struct Unk8020572CVec2;
struct Unk8020576C;

extern "C" u8 fn_8020576C(Unk8020576C* pObj);
extern "C" s32 fn_8020572C(Unk8020572C* pObj, const Unk8020572CVec2* pVec);
extern "C" s32 fn_8020566C(Unk8020489C* pObj, s32 cur);

// Extern Functions (fn_8020489C)
extern "C" s32 fn_801D0120(s32 playerNo);
extern "C" const char lbl_80389EE0[];
extern "C" s32 fn_8020BAA4(void* pObj);
extern "C" void fn_8020EEA4(void* pObj);
extern "C" void fn_802095D8(void* pArg0, void* pArg1);
extern "C" void fn_802098D4(void* pArg0, void* pArg1, s32 flag);
extern "C" s32 fn_80209890(void* pArg);
extern "C" bool fn_802095C8();
extern "C" void fn_802041D0(void* pObj, nw4r::math::VEC2 pos);
extern "C" void fn_801C8330(void* pOut, void* pIn);
extern "C" void fn_801C9778(void* pCursor, s32 mode);
extern "C" void fn_801C8A08(void* pCursor, u32 arg);
extern "C" void fn_801D0D24(void* pButton);
extern "C" void fn_801D0D44(void* pButton);
extern "C" void fn_801D0D5C(void* pButton, u32 playerNo);
extern "C" s32 fn_801D0D90(void* pButton);
extern "C" s32 fn_801D0DB4(void* pButton, void* pPos);
extern "C" s32 fn_801CE134(void* pObj, s32 key);
extern "C" s32 fn_801CE040(void* pObj, s32 key);
extern "C" void fn_801CE228(void* pObj, RPSysLayout* pLayout);
extern "C" s32 fn_801CE31C(void* pTable, s32 index, s32 mode, void* pLayout);
extern "C" void fn_801CDD90(void* pCounter, s32 level);

/**
 * @brief Updates the physical test menu: state machine, cursor and window
 *
 * @param pObj Menu object
 */
// TODO(fork): 98.61% registers: the audio manager's singleton is kept in r31
// where retail keeps it in r29 (retail's pName is r31), the state-3 block's
// field6C value shares sel's register instead of taking its own, and the six
// cursor-position slots of the button-A sound run 0x18 above retail's 0x30..0x08.
extern "C" void fn_8020489C(Unk802043B4* pObj) {
    nw4r::math::VEC2 cursorPos;
    s32 sel;
    s32 prev;
    s32 anm;
    u32 trig;
    const char* pName;

    pObj->field74 = fn_8020576C((Unk8020576C*)pObj);

    if (pObj->field4 != 2) {
        return;
    }

    if (pObj->fieldC == 0xB) {
        if (--pObj->field60 < 0) {
            pObj->field4 = 3;
        }
    } else if (pObj->fieldC == 6) {
        if (pObj->field60 < 0) {
            pObj->pWinMgr30C->setSystemWindow(
                RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x1B58, pObj->pMessage308,
                0);
            pObj->pWinMgr30C->setCursors();
            pObj->fieldC = 7;
        } else {
            pObj->field60--;
        }
    } else if (pObj->fieldC == 7) {
        switch (pObj->pWinMgr30C->getResult()) {
        case RPSysSystemWinMgr::RESULT_YES:
            pObj->fieldC = 0xA;
            fn_802095D8(pObj->field31C, pObj->field328);
            break;
        case RPSysSystemWinMgr::RESULT_NO:
            pObj->fieldC = 8;
            pObj->pWinMgr30C->setSystemWindow(
                RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x1B5E, pObj->pMessage308,
                0);
            pObj->pWinMgr30C->setCursors();
            break;
        }
    } else if (pObj->fieldC == 8) {
        if (pObj->pWinMgr30C->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
            pObj->fieldC = 0xA;
            fn_802098D4(pObj->field31C, pObj->field328, 0);
            fn_802095D8(pObj->field31C, pObj->field328);
        }
    } else if (pObj->fieldC == 2) {
        if (fn_801D0D90(pObj->pButton338)) {
            pObj->field4 = 1;
        }
    } else if (pObj->fieldC == 9) {
        switch (pObj->pWinMgr30C->getResult()) {
        case RPSysSystemWinMgr::RESULT_CONTINUE:
            pObj->fieldC = 1;
            break;
        }
    } else if (pObj->fieldC == 4) {
        if (pObj->field60 < 0) {
            pObj->pWinMgr30C->setSystemWindow(
                RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x1B76, pObj->pMessage308,
                0);
            pObj->pWinMgr30C->setCursors();
            pObj->fieldC = 5;
        } else {
            pObj->field60--;
        }
    } else if (pObj->fieldC == 5) {
        switch (pObj->pWinMgr30C->getResult()) {
        case RPSysSystemWinMgr::RESULT_CONTINUE:
            pObj->fieldC = 3;
            pObj->field60 = -1;
            break;
        }
    } else if (pObj->fieldC == 3) {
        if (pObj->field60 < 0) {
            pObj->fieldC = 1;
            pObj->field74 = 0;
            pObj->field75 = 1;
            pObj->field70 = -1;
            pObj->field6C = 0;
            pObj->field8 = 2;
            pObj->field76 = 0;

            if (!fn_8020BAA4(pObj->pObj318)) {
                pObj->field6C = 1;
            }

            fn_8020576C((Unk8020576C*)pObj);

            {
                nw4r::math::VEC2 pos = pObj->field80;
                sel = fn_8020572C((Unk8020572C*)pObj, (Unk8020572CVec2*)&pos);
            }

            if (sel == -1) {
                if (fn_801D0DB4(pObj->pButton338, &pObj->field80) == 0) {
                    sel = pObj->field6C;
                    if (pObj->field70 != sel) {
                        if (pObj->field70 != -1 &&
                            (fn_8020BAA4(pObj->pObj318) || pObj->field70 == 1)) {
                            fn_801CE31C(pObj->pObj10, pObj->field70, 2,
                                        pObj->pLayout94);
                        }
                        if (sel != -1) {
                            if (fn_8020BAA4(pObj->pObj318) || sel == 1) {
                                fn_801CE31C(pObj->pObj10, sel, 1,
                                            pObj->pLayout94);
                            }
                            anm = fn_801CE134(pObj->pObj10, sel);
                            pObj->field7C = anm;
                            if (anm != 0) {
                                fn_801C8A08(&pObj->cursor, anm);
                            }
                        }
                    }
                }
            } else {
                if (pObj->field70 != sel) {
                    if (pObj->field70 != -1 &&
                        (fn_8020BAA4(pObj->pObj318) || pObj->field70 == 1)) {
                        fn_801CE31C(pObj->pObj10, pObj->field70, 2,
                                    pObj->pLayout94);
                    }
                    if (sel != -1) {
                        if (fn_8020BAA4(pObj->pObj318) || sel == 1) {
                            fn_801CE31C(pObj->pObj10, sel, 1, pObj->pLayout94);
                        }
                        anm = fn_801CE134(pObj->pObj10, sel);
                        pObj->field7C = anm;
                        if (anm != 0) {
                            fn_801C8A08(&pObj->cursor, anm);
                        }
                    }
                }
                fn_801C9778(&pObj->cursor, 0);
            }

            pObj->field70 = sel;
            if (sel != -1) {
                pObj->field64 = sel;
            }
            fn_801CDD90(pObj->pObj33C, 0);
        } else {
            pObj->field60--;
        }
    } else if (pObj->fieldC == 0xA) {
        if (fn_802095C8()) {
            RPSysSceneCreator::instance()->changeSceneAfterFade(0xC, false);
        }
    } else {
        fn_801C9778(&pObj->cursor, 0);

        RPSysCoreController* pController =
            RPSysCoreController::getActiveController();
        trig = pController->getCoreStatus()->getTrigger();

        if (trig & (EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS)) {
            if (!fn_8020BAA4(pObj->pObj318)) {
                pObj->pAnm14[0]->field30 = 0;
            }
            fn_801CE228(pObj->pObj10, pObj->pLayout94);
            fn_801C9778(&pObj->cursor, 0);
            pObj->fieldC = 2;
            fn_801D0D24(pObj->pButton338);

            if (RPSndAudioMgr::instance()->getStreamHandle()->IsAttachedSound()) {
                RPSndAudioMgr::instance()->getStreamHandle()->Stop(0x1E);
            }
            return;
        }

        if (trig & EGG::cCORE_BUTTON_A) {
            if (pObj->field70 != -1) {
                if (pObj->field70 == 0) {
                    if (!fn_8020BAA4(pObj->pObj318)) {
                        pName = lbl_80389EE0 + 0x204;
                        if (pObj->field75 == 1) {
                            nw4r::math::VEC2 cursorPos;
                            fn_801C8330(&cursorPos, &pObj->cursor);
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, cursorPos, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        } else {
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, pObj->field88, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        }
                        pName = lbl_80389EE0 + 0x224;
                        if (pObj->field75 == 1) {
                            nw4r::math::VEC2 cursorPos;
                            fn_801C8330(&cursorPos, &pObj->cursor);
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, cursorPos, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        } else {
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, pObj->field88, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        }

                        pObj->fieldC = 9;
                        pObj->pWinMgr30C->setSystemWindow(
                            RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT, 0x1B62,
                            pObj->pMessage308, 0);
                        pObj->pWinMgr30C->setCursors();
                    } else {
                        pName = lbl_80389EE0 + 0x244;
                        if (pObj->field75 == 1) {
                            nw4r::math::VEC2 cursorPos;
                            fn_801C8330(&cursorPos, &pObj->cursor);
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, cursorPos, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        } else {
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, pObj->field88, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        }
                        pName = lbl_80389EE0 + 0x25F;
                        if (pObj->field75 == 1) {
                            nw4r::math::VEC2 cursorPos;
                            fn_801C8330(&cursorPos, &pObj->cursor);
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, cursorPos, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        } else {
                            RPSndAudioMgr::instance()->startPointCursorSe(
                                pName, pObj->field88, 0.5f,
                                fn_801D0120(RPSysCoreController::getActiveController()
                                                ->mPlayerNo));
                        }

                        sel = pObj->field70;
                        fn_801CE31C(pObj->pObj10, sel, 3, pObj->pLayout94);
                        pObj->field60 = fn_801CE040(pObj->pObj10, sel);
                        fn_802098D4(pObj->field31C, pObj->field328, 1);
                        if (fn_80209890(pObj->field31C) != 0) {
                            pObj->fieldC = 6;
                        } else {
                            pObj->fieldC = 0xA;
                            fn_802095D8(pObj->field31C, pObj->field328);
                        }
                    }
                    return;
                }

                pName = lbl_80389EE0 + 0x27A;
                if (pObj->field75 == 1) {
                    nw4r::math::VEC2 cursorPos;
                    fn_801C8330(&cursorPos, &pObj->cursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, cursorPos, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pObj->field88, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                }
                pName = lbl_80389EE0 + 0x295;
                if (pObj->field75 == 1) {
                    nw4r::math::VEC2 cursorPos;
                    fn_801C8330(&cursorPos, &pObj->cursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, cursorPos, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pObj->field88, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                }

                sel = pObj->field70;
                if (fn_8020BAA4(pObj->pObj318) || sel == 1) {
                    fn_801CE31C(pObj->pObj10, sel, 1, pObj->pLayout94);
                    fn_801CE31C(pObj->pObj10, sel, 3, pObj->pLayout94);
                    pObj->field60 = fn_801CE040(pObj->pObj10, sel);
                }
                fn_8020EEA4(pObj->pObj318);
            }
        }

        {
            nw4r::math::VEC2 pos = pObj->field80;
            sel = fn_8020572C((Unk8020572C*)pObj, (Unk8020572CVec2*)&pos);
        }

        if (sel != -1) {
            if (sel != pObj->field70 || pObj->field75 == 1) {
                RPSysCoreController::getActiveController()->rumble(
                    RPSysCoreController::ERumblePattern_Cursor);
                fn_802041D0(pObj, pObj->field88);
            }
            pObj->field75 = 0;
            pObj->field8 = 2;
            fn_801D0D44(pObj->pButton338);

            if (pObj->field70 != sel) {
                if (pObj->field70 != -1 &&
                    (fn_8020BAA4(pObj->pObj318) || pObj->field70 == 1)) {
                    fn_801CE31C(pObj->pObj10, pObj->field70, 2, pObj->pLayout94);
                }
                if (sel != -1) {
                    if (fn_8020BAA4(pObj->pObj318) || sel == 1) {
                        fn_801CE31C(pObj->pObj10, sel, 1, pObj->pLayout94);
                    }
                    anm = fn_801CE134(pObj->pObj10, sel);
                    pObj->field7C = anm;
                    if (anm != 0) {
                        fn_801C8A08(&pObj->cursor, anm);
                    }
                }
            }
        } else {
            if (fn_801D0DB4(pObj->pButton338, &pObj->field80) != 0) {
                prev = pObj->field70;
                pObj->field75 = 0;

                if (prev != sel) {
                    if (prev != -1 &&
                        (fn_8020BAA4(pObj->pObj318) || prev == 1)) {
                        fn_801CE31C(pObj->pObj10, prev, 2, pObj->pLayout94);
                    }
                    if (sel != -1) {
                        if (fn_8020BAA4(pObj->pObj318) || sel == 1) {
                            fn_801CE31C(pObj->pObj10, sel, 1,
                                        pObj->pLayout94);
                        }
                        anm = fn_801CE134(pObj->pObj10, sel);
                        pObj->field7C = anm;
                        if (anm != 0) {
                            fn_801C8A08(&pObj->cursor, anm);
                        }
                    }
                }

                if (RPSysCoreController::getActiveController()
                        ->getCoreStatus()
                        ->getTrigger() &
                    EGG::cCORE_BUTTON_A) {
                    pObj->fieldC = 2;
                    fn_801D0D24(pObj->pButton338);
                    if (RPSndAudioMgr::instance()
                            ->getStreamHandle()
                            ->IsAttachedSound()) {
                        RPSndAudioMgr::instance()->getStreamHandle()->Stop(0x1E);
                    }
                } else if (pObj->field8 == 2) {
                    pObj->field8 = 0;
                    fn_801D0D5C(pObj->pButton338,
                                RPSysCoreController::getActiveController()
                                    ->mPlayerNo);
                }
            } else {
                pObj->field8 = 2;
                fn_801D0D44(pObj->pButton338);
                sel = fn_8020566C((Unk8020489C*)pObj, sel);
                if (pObj->field75 == 1) {
                    fn_801C9778(&pObj->cursor, 1);
                }

                if (pObj->field70 != sel) {
                    if (pObj->field70 != -1 &&
                        (fn_8020BAA4(pObj->pObj318) || pObj->field70 == 1)) {
                        fn_801CE31C(pObj->pObj10, pObj->field70, 2,
                                    pObj->pLayout94);
                    }
                    if (sel != -1) {
                        if (fn_8020BAA4(pObj->pObj318) || sel == 1) {
                            fn_801CE31C(pObj->pObj10, sel, 1,
                                        pObj->pLayout94);
                        }
                        anm = fn_801CE134(pObj->pObj10, sel);
                        pObj->field7C = anm;
                        if (anm != 0) {
                            fn_801C8A08(&pObj->cursor, anm);
                        }
                    }
                }

                if (sel != pObj->field70 && sel != -1) {
                    fn_801C8330(&cursorPos, &pObj->cursor);
                    fn_802041D0(pObj, cursorPos);
                }
            }
        }

        pObj->field70 = sel;
        if (sel != -1) {
            pObj->field64 = sel;
        }
    }
}




/**
 * @brief Object operated on by this unit
 */
struct Unk8020489C {
    u8 pad_0x00[0x4];  // offset 0x0, size 0x4
    s32 state;         // offset 0x4, size 0x4
    u8 pad_0x08[0x5C];  // offset 0x8, size 0x5C
    s32 field_0x64;    // offset 0x64, size 0x4
    s32 field_0x68;    // offset 0x68, size 0x4
    s32 field_0x6C;    // offset 0x6C, size 0x4
    s32 field_0x70;    // offset 0x70, size 0x4
    u8 field_0x74;     // offset 0x74, size 0x1
    u8 field_0x75;     // offset 0x75, size 0x1
};

/**
 * @brief Tests whether the object is in the result state
 *
 * @param pObj Object
 */
extern "C" bool fn_80205504(Unk8020489C* pObj) {
    return (pObj->state - 3) == 0;
}

/**
 * @brief Tests whether the object is in the play state
 *
 * @param pObj Object
 */
extern "C" bool fn_80205518(Unk8020489C* pObj) {
    return (pObj->state - 1) == 0;
}

/**
 * @brief 2D vector
 */
struct Unk8020572CVec2 {
    f32 x; // offset 0x0, size 0x4
    f32 y; // offset 0x4, size 0x4
};

/**
 * @brief Object with a layout and cursor target
 */
struct Unk8020572C {
    u8 pad_0x00[0x10];  // offset 0x0, size 0x10
    void* pLayout;     // offset 0x10, size 0x4
    u8 pad_0x14[0x94 - 0x14];
    s32 field_0x94; // offset 0x94, size 0x4
};

extern "C" s32 fn_801CE28C(void* pObj, Unk8020572CVec2 vec, s32 arg);

/**
 * @brief Sets the cursor target position
 *
 * @param pObj Object
 * @param pVec Cursor position
 * @return Index of the entry under the cursor, or -1
 */
extern "C" s32 fn_8020572C(Unk8020572C* pObj, const Unk8020572CVec2* pVec) {
    return fn_801CE28C(pObj->pLayout, *pVec, pObj->field_0x94);
}

/**
 * @brief Object whose cursor position is refreshed by fn_8020576C
 */
struct Unk8020576C {
    u8 pad_0x00[0x80];         // offset 0x0, size 0x80
    nw4r::math::VEC2 pos;      // offset 0x80, size 0x8
    f32 field_0x88;           // offset 0x88, size 0x4
    f32 field_0x8C;           // offset 0x8C, size 0x4
};

extern "C" void fn_801D017C(Vec2* pDst, const Vec2* pSrc);

/**
 * @brief Refreshes the cursor position of the player select screen
 *
 * @param pObj Object
 * @return Whether the pointer is on screen
 */
extern "C" u8 fn_8020576C(Unk8020576C* pObj) {
    EGG::CoreStatus status =
        *((EGG::CoreController*)RPSysCoreController::getActiveController())->getCoreStatus();

    pObj->pos.x = -5000.0f;
    pObj->pos.y = -5000.0f;

    if (status.dpd_valid_fg > 0) {
        const EGG::Vector2f& rCursor =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->pos.x = rCursor.x;
        pObj->pos.y = rCursor.y;

        nw4r::math::VEC2 pos = pObj->pos;
        Vec2 out;

        fn_801D017C(&out, (const Vec2*)&pos);
        pObj->field_0x88 = out.x;
        pObj->field_0x8C = out.y;

        return 1;
    }

    return 0;
}

/**
 * @brief Moves the cursor of the result screen with the controller
 *
 * @param pObj Object
 * @param cur Current cursor position
 * @return New cursor position
 */
extern "C" s32 fn_8020566C(Unk8020489C* pObj, s32 cur) {
    EGG::CoreStatus* pStatus;
    u32 hold;
    s32 v;

    if (pObj->field_0x75 == 1) {
        pStatus = ((EGG::CoreController*)RPSysCoreController::getActiveController())->getCoreStatus();
        hold = pStatus->getTrigger();
        v = pObj->field_0x6C;

        if ((hold & (EGG::cCORE_FSSTICK_UP | EGG::cCORE_BUTTON_UP)) && v == 0) {
            v++;
        } else if ((hold & (EGG::cCORE_FSSTICK_DOWN | EGG::cCORE_BUTTON_DOWN)) && v == 1) {
            v--;
        }

        v %= 2;
        pObj->field_0x6C = v;
        return v;
    }

    pStatus = ((EGG::CoreController*)RPSysCoreController::getActiveController())->getCoreStatus();
    hold = pStatus->getTrigger();

    if ((hold & (EGG::cCORE_FSSTICK_UP | EGG::cCORE_BUTTON_UP)) ||
        (hold & (EGG::cCORE_FSSTICK_DOWN | EGG::cCORE_BUTTON_DOWN)) ||
        (hold & (EGG::cCORE_FSSTICK_LEFT | EGG::cCORE_BUTTON_LEFT)) ||
        (hold & (EGG::cCORE_FSSTICK_RIGHT | EGG::cCORE_BUTTON_RIGHT))) {
        pObj->field_0x75 = 1;
        pObj->field_0x6C = pObj->field_0x64;
        return pObj->field_0x64;
    }

    return cur;
}

/**
 * @brief Virtual interface of the cursor sub-object at 0xA8
 */
class Unk8020582CVtbl {
public:
    virtual void v0(); // vtable +0x8
    virtual void v1(); // vtable +0xC
};

/**
 * @brief Virtual interface of the object at 0x338
 */
class Unk8020582C338Vtbl {
public:
    virtual void v0(); // vtable +0x8
    virtual void v1(); // vtable +0xC
    virtual void v2(); // vtable +0x10
};

/**
 * @brief Player entry at 0xA0 with a position and a display state
 */
struct Unk8020552CItem {
    u8 pad_00[0x5]; // offset 0x0
    u8 m05;         // offset 0x5
    u16 m06;        // offset 0x6
    s16 m08;        // offset 0x8
    s16 m0A;        // offset 0xA
    u8 pad_0C[0x14 - 0xC]; // offset 0xC
    f32 m14;        // offset 0x14
};

/**
 * @brief Object at 0x310 holding a text buffer at 0x68
 */
struct Unk8020582C310 {
    u8 pad_00[0x68];      // offset 0x0, size 0x68
    wchar_t field_0x68[1]; // offset 0x68
};

/**
 * @brief Text setter object at 0x314
 */
struct Unk8020582CText {
    u8 pad_00[0x90];  // offset 0x0, size 0x90
    void* field_0x90; // offset 0x90, size 0x4
    s32 field_0x94;   // offset 0x94, size 0x4
};

/**
 * @brief Manager object at 0x318
 */
struct Unk8020582CMgr {
    u8 pad_00[0x1970]; // offset 0x0
    s32 field_0x1970;  // offset 0x1970, size 0x4
    s32 field_0x1974;  // offset 0x1974, size 0x4
    s32 field_0x1978;  // offset 0x1978, size 0x4
};

/**
 * @brief Object at 0x14 with a state word at 0x30
 */
struct Unk8020582C14 {
    u8 pad_00[0x30]; // offset 0x0
    s32 field_0x30;  // offset 0x30, size 0x4
};

/**
 * @brief Object operated on by fn_8020582C
 */
struct Unk8020582C {
    u8 pad_00[0x4];             // offset 0x0
    s32 field_0x04;             // offset 0x4
    u8 pad_08[0xC - 0x8];       // offset 0x8
    s32 field_0x0C;             // offset 0xC
    void* field_0x10;           // offset 0x10
    Unk8020582C14* field_0x14;  // offset 0x14
    u8 pad_18[0x4C - 0x18];     // offset 0x18
    nw4r::lyt::Pane* field_0x4C; // offset 0x4C
    nw4r::lyt::Pane* field_0x50; // offset 0x50
    nw4r::lyt::Pane* field_0x54; // offset 0x54
    u8 pad_58[0x60 - 0x58];     // offset 0x58
    s32 field_0x60;            // offset 0x60
    s32 field_0x64;            // offset 0x64
    u8 pad_68[0x6C - 0x68];     // offset 0x68
    s32 field_0x6C;            // offset 0x6C
    s32 field_0x70;            // offset 0x70
    u8 field_0x74;             // offset 0x74
    u8 field_0x75;             // offset 0x75
    u8 field_0x76;             // offset 0x76
    u8 pad_77;                 // offset 0x77
    s32 field_0x78;            // offset 0x78
    s32 field_0x7C;            // offset 0x7C
    u8 pad_80[0x90 - 0x80];     // offset 0x80
    s32 field_0x90;            // offset 0x90
    RPSysLayout* pLayout;      // offset 0x94
    s32 field_0x98;            // offset 0x98
    u8 pad_9C[0xA0 - 0x9C];     // offset 0x9C
    Unk8020552CItem* field_0xA0; // offset 0xA0
    Unk8020552CItem* field_0xA4; // offset 0xA4
    Unk8020582CVtbl cursor;    // offset 0xA8
    u8 pad_AC[0x30C - 0xAC];    // offset 0xAC
    u32 field_0x30C;           // offset 0x30C
    Unk8020582C310* field_0x310; // offset 0x310
    Unk8020582CText* field_0x314; // offset 0x314
    Unk8020582CMgr* field_0x318;  // offset 0x318
    u8 pad_31C[0x334 - 0x31C];   // offset 0x31C
    s32 field_0x334;            // offset 0x334
    Unk8020582C338Vtbl* field_0x338; // offset 0x338
    void* field_0x33C;         // offset 0x33C
};

extern "C" void fn_8020F030(void* pObj, void* pLayout);
extern "C" void fn_8020B6DC(void* pObj);
extern "C" void fn_8020B6CC(void* pObj, const wchar_t* pText);
extern "C" void fn_8020EB6C(void* pObj, s32 arg);
extern "C" s32 fn_8020BAA4(void* pObj);
extern "C" void fn_801C9778(void* pObj, s32 arg);
extern "C" void fn_801D0D78(void* pObj);
extern "C" bool fn_8020E918(void* pObj);
extern "C" const char* lbl_803C3438[];

extern "C" bool fn_80209094();
extern "C" void fn_801D0D44(void* pButton);
extern "C" s32 fn_801CE31C(void* pTable, s32 index, s32 mode, void* pLayout);
extern "C" void fn_801CDDFC(void* pCounter, s32 value);
extern "C" void fn_801CDD90(void* pCounter, s32 level);

/**
 * @brief Sets the scene state and rebuilds the player-select widgets
 *
 * @param pObj Object
 */
extern "C" void fn_8020552C(Unk8020582C* pObj) {
    pObj->field_0x0C = 3;
    if (fn_80209094()) {
        pObj->field_0x0C = 4;
    }
    pObj->field_0x04 = 2;

    Unk8020552CItem* pItem = pObj->field_0xA0;

    pObj->field_0x60 = pItem->m0A - pItem->m08;
    pItem->m14 = pItem->m08;
    pItem->m05 = 0;
    pItem->m06 = 1;

    pItem = pObj->field_0xA4;
    pItem->m14 = pItem->m08;
    pItem->m05 = 0;
    pItem->m06 = 1;

    if (fn_8020BAA4(pObj->field_0x318) == 0) {
        fn_801CE31C(pObj->field_0x10, 0, 0, pObj->pLayout);
    }

    fn_801D0D44(pObj->field_0x338);
    pObj->field_0x338->v2();
    pObj->field_0x338->v2();
    pObj->field_0x338->v2();

    fn_801CDDFC(pObj->field_0x33C, pObj->field_0x60 + 2);
    fn_801CDD90(pObj->field_0x33C, 2);
}


/**
 * @brief Starts the sports scene: resets the state, the cursor and the layout
 *
 * @param pObj Object
 * @param arg Scene argument
 */
extern "C" void fn_8020582C(Unk8020582C* pObj, s32 arg) {
    Unk8020582CMgr* pMgr;
    Unk8020582CText* pText;
    nw4r::lyt::Pane* pPane;

    pObj->field_0x6C = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x64 = 0;
    pObj->field_0x78 = 0;
    fn_802043B4((Unk802043B4*)pObj, pObj->pLayout);
    pObj->field_0x75 = 0;
    pObj->field_0x74 = 1;
    pObj->cursor.v1();
    pObj->field_0x7C = 0;
    pObj->field_0x04 = 2;
    pObj->field_0x76 = 0;
    pObj->field_0x30C = (u32)RPSysSystemWinMgr::instance();
    fn_8020F030(pObj->field_0x318, pObj->pLayout);

    s32 unk334;
    s32 text = (s32)pObj->field_0x314;
    unk334 = pObj->field_0x334;

    pMgr = pObj->field_0x318;
    pMgr->field_0x1974 = arg;
    pMgr->field_0x1970 = unk334;
    pMgr->field_0x1978 = text;

    pObj->field_0x90 = arg;

    s32 unk98 = pObj->field_0x98;

    pText = pObj->field_0x314;
    pText->field_0x90 = pObj->pLayout;
    pText->field_0x94 = unk98;

    fn_8020B6DC(pObj->field_0x314);
    fn_8020B6CC(pObj->field_0x314, pObj->field_0x310->field_0x68);
    fn_8020EB6C(pObj->field_0x318, 0);
    if (fn_8020BAA4(pObj->field_0x318) == 0) {
        pObj->field_0x14->field_0x30 = 0;
    }
    fn_801CE228(pObj->field_0x10, pObj->pLayout);
    fn_801C9778(&pObj->cursor, 0);
    pObj->field_0x338->v1();
    fn_801D0D78(pObj->field_0x338);
    if (fn_8020E918(pObj->field_0x318) != 0) {
        pPane = pObj->pLayout->findPane(lbl_803C3438[6]);
        pObj->field_0x4C = pPane;
        pPane->SetVisible(false);
        pPane = pObj->pLayout->findPane(lbl_803C3438[7]);
        pObj->field_0x50 = pPane;
        pPane->SetVisible(false);
        pPane = pObj->pLayout->findPane(lbl_803C3438[8]);
        pObj->field_0x54 = pPane;
        pPane->SetVisible(false);
    }
}


// Extern Functions

/** @todo Unknown class constructed at fn_8020B900 */
extern "C" void* fn_8020B900(void* pMem);

/** @todo Unknown class constructed at fn_8020F530 */
extern "C" void* fn_8020F530(void* pMem, s32 arg);

/**
 * @brief Constructs the 0x30-byte button controller of one controller
 *
 * @param pMem Memory the button is constructed in
 * @param player Controller index
 */
extern "C" void* fn_801D13BC(void* pMem, s32 player);

/** @todo Unknown class constructed at fn_801CE024 */
extern "C" void* fn_801CE024(void* pMem);

// Extern Data
extern "C" const char lbl_80389EE0[];
extern "C" const char* lbl_804BDD50;
extern "C" const char* lbl_804BDD38;

// Extern Functions
extern "C" void fn_8020B89C(void* pObj, void* pArg);

/**
 * @brief Updates the menu's layout and its cursor position
 *
 * @param pObj Menu object
 */
extern "C" void fn_80205C7C(Unk803C34B8* pObj) {
    pObj->mpLayout->calc();

    RPSysCoreController* pController = RPSysCoreController::getActiveController();
    EGG::CoreStatus status = *pController->getCoreStatus();

    bool hasCursor;

    if (status.getDPDValidFlag() > 0) {
        const EGG::Vector2f& rCursor =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();

        pObj->mUnk58 = rCursor.x;
        pObj->mUnk5C = rCursor.y;
        hasCursor = true;
    } else {
        hasCursor = false;
    }

    pObj->mUnk4C = hasCursor;
}

/**
 * @brief Draws the menu's layout
 *
 * @param pObj Menu object
 */
extern "C" void fn_80205C74(Unk803C34B8* pObj) {
    pObj->mpLayout->draw();
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80205C70(Unk803C34B8*) {}

/**
 * @brief Creates the layout resource accessor and the objects the menu owns
 *
 * @param pObj Menu object
 */
extern "C" void fn_80205B84(Unk803C3470* pObj) {
    pObj->mpAccessor = RPSysLytResAccessor::create();

    void* pMem = ::operator new(0x98);
    if (pMem != NULL) {
        pMem = fn_8020B900(pMem);
    }
    pObj->mpUnk314 = pMem;

    pMem = ::operator new(0x19F8);
    if (pMem != NULL) {
        pMem = fn_8020F530(pMem, 0);
    }
    pObj->mpUnk318 = pMem;

    pMem = ::operator new(0x30);
    if (pMem != NULL) {
        pMem = fn_801D13BC(pMem, 1);
    }
    pObj->mpButton = static_cast<UnkButton*>(pMem);

    pMem = ::operator new(0x18);
    if (pMem != NULL) {
        pMem = fn_801CE024(pMem);
    }
    pObj->mpUnk33C = pMem;

    {
        RPSysKokeshiGenInfo info;
        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo(0);
        info.SetIconView(RPSysKokeshiManager::IconView_CloseUp);
        info.SetIconWidth(0x60);
        info.SetIconHeight(0x60);

        pObj->mpIcon = new RPSysKokeshiIcon(&info);
    }
}

/**
 * @brief Loads the menu's layouts and animations from the scene's archives
 *
 * @param pObj Menu object
 * @param pCommon Common archive
 * @param pLocal Local archive
 * @param pStaticLocal Static local archive
 */
extern "C" void fn_802059D4(Unk803C3470* pObj, EGG::Archive* pCommon,
                            EGG::Archive* pLocal, EGG::Archive* pStaticLocal) {
    pObj->mpCommonFile =
        RPSysResourceManager::GetFileFromArchive(pCommon, lbl_804BDD50);
    pObj->mpAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(pLocal, lbl_80389EE0 + 0x2B0));

    pObj->mpLayout94 =
        RPSysLayout::create(NULL, pObj->mpAccessor, lbl_80389EE0 + 0x2BC);
    pObj->mpLayout98 =
        RPSysLayout::create(NULL, pObj->mpAccessor, lbl_80389EE0 + 0x2CD);

    pObj->mpAnmA0 = pObj->mpLayout94->createAnmObj(
        NULL, pObj->mpAccessor, lbl_80389EE0 + 0x2DE);
    pObj->mpAnmA0->mFrameCtrl.setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mpLayout94->bindAnmObjToPane(pObj->mpAnmA0, lbl_80389EE0 + 0xE1,
                                      true);

    pObj->mAnmFrameRange =
        pObj->mpAnmA0->getFrameCtrl().mEndFrame - pObj->mpAnmA0->getFrameCtrl().mStartFrame;
    pObj->mpAnmA4 = pObj->mpLayout98->createAnmObj(
        NULL, pObj->mpAccessor, lbl_80389EE0 + 0x2F5);
    pObj->mpAnmA4->mFrameCtrl.setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mpLayout98->bindAnmObjToPane(pObj->mpAnmA4, lbl_80389EE0 + 0xE1,
                                      true);

    fn_802045B8((Unk802043B4*)pObj, pObj->mpLayout94);
    pObj->mCursor.create(pStaticLocal);
    fn_8020B89C(pObj->mpUnk314, pStaticLocal);

    void* pMsg = RPSysResourceManager::GetMessageResource(lbl_80389EE0 + 0x30C);
    pObj->mpMessage = new RPSysMessage(pMsg, NULL);
    pObj->mpButton->create(pLocal);
    pObj->mpLayout94->calc();
    pObj->mpPane30 = pObj->mpLayout94->findPane(lbl_804BDD38);
    pObj->mpIcon->LoadResource(NULL);
}
