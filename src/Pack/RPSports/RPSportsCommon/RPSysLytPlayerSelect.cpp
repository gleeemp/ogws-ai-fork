#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

#include <Pack/RPParty/RPPartyCommon/RPMenuFrame.h>
#include <Pack/RPParty/RPPartyCommon/RPCPadCursor.h>
#include <Pack/RPParty/RPPartyCommon/RPRimoconEntryLyt.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <egg/gfxe/eggScreen.h>

// Data defined in this unit

// Functions defined in this unit
extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag);
extern "C" void fn_801DDF9C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);
extern "C" void fn_801DE31C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a);
extern "C" void fn_801DE958(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);
extern "C" void fn_801DC4F0(RPSysLytPlayerSelect* pThis, bool onButton);

// Functions defined in other units
extern "C" void fn_801D7220(void* pObj, s32 a, s32 b);
extern "C" s32 fn_801D7374(void* pObj);
extern "C" void fn_801D7210(void* pObj, u32 value);
extern "C" void fn_801DBC94(void* pObj, s32 value);
extern "C" void fn_801DC37C(RPSysLytPlayerSelect* pThis, s32 value);

// Functions defined in other units, called by fn_801DD798
extern "C" void fn_801C8A08(void* pObj, s32 value);
extern "C" void fn_801C9778(void* pObj, s32 value);
extern "C" void fn_801D70D8(void* pObj);
extern "C" void fn_801D715C(void* pObj);
extern "C" s32 fn_801D71E0(void* pObj);
extern "C" s32 fn_801DB49C(void* pObj);
extern "C" void fn_801DB4BC(void* pObj, s32 value);
extern "C" void fn_801DB5E4(void* pObj);
extern "C" s32 fn_801DB6CC(void* pObj);
extern "C" s32 fn_801DB768(void* pObj, s32 idx);
extern "C" s32 fn_801DB854(void* pObj, s32 idx, const void* pPos);
extern "C" void fn_801DB97C(void* pObj, s32 idx, s32 value);
extern "C" s32 fn_801DBBA4(void* pObj);
extern "C" void fn_801DBBD4(void* pObj);
extern "C" void fn_801DBC84(void* pObj, s32 idx, s32 value);

// Functions defined in this unit, called by fn_801DD798
extern "C" void fn_801DC784(RPSysLytPlayerSelect* pThis, bool cursorFree,
                            bool onBack);
extern "C" void fn_801DD0D0(RPSysLytPlayerSelect* pThis, bool* pCursorFree,
                            bool* pOnBack);
extern "C" void fn_801DD40C(RPSysLytPlayerSelect* pThis);
extern "C" void fn_801DD56C(RPSysLytPlayerSelect* pThis);

extern "C" const char lbl_803857F8[];
extern "C" s32 lbl_80385718[2][6][4];

extern "C" s32 fn_801C9764(void* pObj);
extern "C" s32 fn_801D72EC(void* pObj, const void* pPos);
extern "C" u16 sTVModeWidths__Q23EGG6Screen;
extern "C" u16 sTVModeHeights__Q23EGG6Screen;
extern "C" s32 sTVMode__Q23EGG6Screen;

extern "C" const char lbl_80385B28[];

extern "C" void fn_801C4074(void* pObj);
extern "C" u32 lbl_803C2130[];


extern "C" const char* lbl_804C1E68;
extern "C" const char* lbl_804C1E6C;


extern "C" void fn_801D6BA8(void* p, s32 a, s32 b, s32 c, s32 d, s32 e,
                           s32 f, ...);

extern "C" const char* lbl_804C1E60;
extern "C" const char* lbl_804C1E64;

extern "C" char* lbl_80385AE0[];

extern "C" void* fn_801DF848(RPSysLytPlayerSelect* pThis) {
    fn_801C4074(pThis);
    pThis->mpVTable = lbl_803C2130;
    for (int i = 0; i < 15; i++) {
        pThis->mSlots[i] = 6;
    }
    pThis->mpLayout = NULL;
    for (int i = 0; i < 46; i++) {
        pThis->mAnmObjs[i] = NULL;
    }
    return pThis;
}

extern "C" void fn_801DF770(RPSysLytPlayerSelect* pThis, EGG::Archive* pArchive) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80385B28 + 0x5AD, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pThis->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_80385B28 + 0x5BE);

    const char* names[46] = {
        "playerSelect_00_inFrame_00.brlan",
        "playerSelect_00_outFrame_00.brlan",
        "playerSelect_00_activeArrow_00.brlan",
        "playerSelect_00_activeArrow_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_pushArrow_00.brlan",
        "playerSelect_00_pushArrow_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_moveArrow_00.brlan",
        "playerSelect_00_moveArrow_00.brlan",
        "playerSelect_00_inoutArrow_00.brlan",
        "playerSelect_00_inoutArrow_00.brlan",
        "playerSelect_00_slidePlayer_00.brlan",
        "playerSelect_00_activeButton_00.brlan",
        "playerSelect_00_activeButton_00.brlan",
        "playerSelect_00_activeButton_00.brlan",
        "playerSelect_00_pushButton_00.brlan",
        "playerSelect_00_pushButton_00.brlan",
        "playerSelect_00_pushButton_00.brlan",
        "playerSelect_00_activeButton_01.brlan",
        "playerSelect_00_activeButton_01.brlan",
        "playerSelect_00_activeButton_01.brlan",
        "playerSelect_00_pushButton_01.brlan",
        "playerSelect_00_pushButton_01.brlan",
        "playerSelect_00_pushButton_01.brlan",
        "playerSelect_00_inoutText_00.brlan",
        "playerSelect_00_moveText_00.brlan",
        "playerSelect_00_loopMark_00.brlan"};
    for (int i = 0; i < 46; i++) {
        pThis->mAnmObjs[i] =
            pThis->mpLayout->createAnmObj(NULL, pAccessor, names[i]);
    }
}

/**
 * @brief Finds a pane of the player select layout
 *
 * @param pThis Player select layout
 * @param pName Pane name
 * @return The pane, or NULL
 */
static inline nw4r::lyt::Pane* FindPane(const RPSysLytPlayerSelect* pThis,
                                        const char* pName) {
    return pThis->mpLayout->findPane(pName);
}

extern "C" void fn_801DF520(RPSysLytPlayerSelect* pThis) {
    s32 i;
    nw4r::lyt::Pane* pPane;

    pThis->mpLayout->unbindAllAnmObj();

    pPane = FindPane(pThis, lbl_80385B28 + 0x555);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[0], pPane, true);
    pThis->mAnmObjs[0]->restart();

    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x53B);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[30], pPane, true);
    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x548);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[30], pPane, true);
    pThis->mAnmObjs[30]->restart();
    pThis->mAnmObjs[30]->stop();

    for (i = 0; i < 15; i++) {
        pThis->mSlots[i] = -1;
        if (i >= 3) {
            fn_801DE31C(pThis, i, 0);
        } else {
            fn_801DDF9C(pThis, i, 0, 0);
        }
    }

    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x523);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[26], pPane, false);
    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x52F);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[27], pPane, false);

    pThis->mAnmObjs[26]->restart();
    pThis->mAnmObjs[27]->restart();

    pThis->mAnmObjs[26]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
    pThis->mAnmObjs[27]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);

    fn_801DE958(pThis, 0, 0, 1);
    fn_801DE958(pThis, 1, 0, 1);
    fn_801DDEE0(pThis, 0);
}

extern "C" void fn_801DF518(RPSysLytPlayerSelect* pThis) {
    pThis->mpLayout->calc();
}

extern "C" void fn_801DF4E0(RPSysLytPlayerSelect* pThis) {
    fn_801DDEE0(pThis, 2);
    pThis->mpLayout->draw();
}

extern "C" void fn_801DF49C(RPSysLytPlayerSelect* pThis) {
    fn_801DDEE0(pThis, 1);
    pThis->mpLayout->draw();
    fn_801DDEE0(pThis, 0);
}

// fabricated: the base-line colour loop, as its own helper
static inline void ApplyBaseLineColor(RPSysLytPlayerSelect* pLyt, u32 player) {
    const char* lineNames[3] = {"W_baseLine_01", "W_baseLine_02",
                                "W_baseLine_03"};
    for (s32 i = 0; i < 3; i++) {
        pLyt->mpLayout->findWindow(lineNames[i])->applyPlayerColor(player, false);
    }
}

extern "C" void fn_801DF338(RPSysLytPlayerSelect* pThis, RPSysMessage* pMsg,
                             s32 player, bool isCpu) {
    RPSysLytTextBox* pTextBox =
        pThis->mpLayout->findTextBox(lbl_80385B28 + 0x59E);
    if (isCpu) {
        pTextBox->setMessage(pMsg, 0x258, 1, 0);
    } else {
        wchar_t buffer[8];
        RPSysStringUtility::GetStringHalfSizeNumber(player + 1, buffer, 8,
                                                    false);
        pTextBox->setMessage(pMsg, 0x258, 0, 1, buffer);
    }

    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x4F9);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[45], pPane, true);
    pThis->mAnmObjs[45]->restart();

    ApplyBaseLineColor(pThis, player);
}

extern "C" void fn_801DF264(RPSysLytPlayerSelect* pThis, RPSysMessage* pMsg) {
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x56D)
        ->setMessage(pMsg, 0x262, 0, 0);
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x579)
        ->setMessage(pMsg, 0x263, 0, 0);
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x585)
        ->setMessage(pMsg, 0x264, 0, 0);
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x591)
        ->setMessage(pMsg, 0x265, 0, 0);
}

extern "C" void fn_801DF1B4(RPSysLytPlayerSelect* pThis) {
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x555);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[1], pPane, false);

    pThis->mAnmObjs[1]->restart();
}

extern "C" bool fn_801DF184(RPSysLytPlayerSelect* pThis) {
    if (pThis->mAnmObjs[0]->mFrameCtrl.mIsEnabled == 1 || pThis->mAnmObjs[1]->mFrameCtrl.mIsEnabled == 1) {
        return true;
    }
    return false;
}

extern "C" bool fn_801DF0B4(RPSysLytPlayerSelect* pThis, s32 idx,
                             const EGG::Vector2f* pPoint) {
    const char* names[15] = {
        "B_button_00", "B_button_01", "B_button_02", "B_arrowR_00",
        "B_arrowL_00", "B_face_00",   "B_face_01",   "B_face_02",
        "B_face_03",   "B_face_04",   "B_face_05",   "B_face_06",
        "B_face_07",   "B_face_08",   "B_face_09"};
    RPSysLytBounding* pBounding =
        RPSysLayout::castToBounding(pThis->mpLayout->findPane(names[idx]));
    return pThis->mpLayout->isInsideBounding(pBounding, *pPoint);
}

extern "C" void fn_801DF0A4(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b) {
    if (idx >= 3) {
        fn_801DE31C(pThis, idx, a);
    } else {
        fn_801DDF9C(pThis, idx, a, b);
    }
}

extern "C" nw4r::lyt::Pane* fn_801DEFF0(RPSysLytPlayerSelect* pThis,
                                          s32 idx) {
    const char* names[15] = {
        "B_button_00", "B_button_01", "B_button_02", "B_arrowR_00",
        "B_arrowL_00", "B_face_00",   "B_face_01",   "B_face_02",
        "B_face_03",   "B_face_04",   "B_face_05",   "B_face_06",
        "B_face_07",   "B_face_08",   "B_face_09"};
    return pThis->mpLayout->findPane(names[idx]);
}

extern "C" s32 fn_801DEEAC(RPSysLytPlayerSelect* pThis) {
    for (s32 i = 14; i < 26; i++) {
        if (pThis->mAnmObjs[i]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
    }
    for (s32 i = 34; i < 37; i++) {
        if (pThis->mAnmObjs[i]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
    }
    for (s32 i = 40; i < 43; i++) {
        if (pThis->mAnmObjs[i]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
    }
    return 1;
}

extern "C" s32 fn_801DED6C(RPSysLytPlayerSelect* pThis) {
    for (s32 i = 2; i < 14; i++) {
        if (pThis->mAnmObjs[i]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
    }
    for (s32 i = 31; i < 34; i++) {
        if (pThis->mAnmObjs[i]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
    }
    for (s32 i = 37; i < 40; i++) {
        if (pThis->mAnmObjs[i]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
    }
    return 1;
}

extern "C" void fn_801DECB8(RPSysLytPlayerSelect* pThis, bool forward) {
    if (forward) {
        pThis->mAnmObjs[30]->restart();
        pThis->mAnmObjs[30]->stop();
    } else {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[30];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pThis->mAnmObjs[30]->stop();
    }
}

extern "C" void fn_801DEC00(RPSysLytPlayerSelect* pThis, bool forward) {
    if (forward) {
        pThis->mAnmObjs[30]->restart();
        pThis->mAnmObjs[30]->setRate(1.0f);
    } else {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[30];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pThis->mAnmObjs[30]->setRate(-1.0f);
    }
}

extern "C" s32 fn_801DEBE8(RPSysLytPlayerSelect* pThis) {
    return pThis->mAnmObjs[30]->mFrameCtrl.mIsEnabled == 1;
}

extern "C" void fn_801DE958(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b) {
    s32 inv = 0x1D - idx;
    RPSysLytAnmObj* pAnm;

    if (b == 0) {
        if (a != 0) {
            f32 frame = pThis->mAnmObjs[inv]->getFrame();
            if (frame > pThis->mAnmObjs[inv]->getFrameMax() - 2.0f) {
                goto body;
            }
        }
        if (a != 0) {
            return;
        }
        if (pThis->mAnmObjs[inv]->getFrame() < 1.0f) {
            goto body;
        }
        return;
    }
body:
    const char* names[2] = {lbl_804C1E60, lbl_804C1E64};
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(names[idx]);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[3 - idx], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[15 - idx], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[inv], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[inv], pPane, true);

    if (b != 0) {
        if (a != 0) {
            pThis->mAnmObjs[inv]->restart();
            pThis->mAnmObjs[inv]->setRate(-1.0f);
            pThis->mAnmObjs[0x1B - idx]->play(-1);
        } else {
            pAnm = pThis->mAnmObjs[inv];
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            pThis->mAnmObjs[inv]->setRate(1.0f);
        }
    } else {
        if (a != 0) {
            pAnm = pThis->mAnmObjs[inv];
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            pThis->mAnmObjs[inv]->setRate(-1.0f);
            pThis->mAnmObjs[0x1B - idx]->play(-1);
        } else {
            pThis->mAnmObjs[inv]->restart();
            pThis->mAnmObjs[inv]->setRate(1.0f);
        }
    }
    pThis->mSlots[4 - idx] = 0;
}

extern "C" void fn_801DE840(RPSysLytPlayerSelect* pThis, bool forward) {
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x560);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[43], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[44], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[43], pPane, true);
    if (forward) {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[43];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pThis->mAnmObjs[43]->setRate(-1.0f);
    } else {
        pThis->mAnmObjs[43]->restart();
        pThis->mAnmObjs[43]->setRate(1.0f);
    }
    pThis->mAnmObjs[44]->stop();
}

extern "C" void fn_801DE790(RPSysLytPlayerSelect* pThis) {
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x560);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[43], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[44], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[44], pPane, true);
    pThis->mAnmObjs[44]->restart();
}

extern "C" bool fn_801DE760(RPSysLytPlayerSelect* pThis) {
    if (pThis->mAnmObjs[43]->mFrameCtrl.mIsEnabled == 1 ||
        pThis->mAnmObjs[44]->mFrameCtrl.mIsEnabled == 1) {
        return true;
    }
    return false;
}

extern "C" nw4r::lyt::Pane* fn_801DE704(RPSysLytPlayerSelect* pThis,
                                          s32 idx) {
    const char* names[20] = {
        "N_face_00", "N_face_01", "N_face_02", "N_face_03", "N_face_04",
        "N_face_05", "N_face_06", "N_face_07", "N_face_08", "N_face_09",
        "N_face_10", "N_face_11", "N_face_12", "N_face_13", "N_face_14",
        "N_face_15", "N_face_16", "N_face_17", "N_face_18", "N_face_19"};
    return pThis->mpLayout->findPane(names[idx]);
}

extern "C" nw4r::lyt::Pane* fn_801DE6A8(RPSysLytPlayerSelect* pThis,
                                          s32 idx) {
    const char* names[20] = {
        "N_3Dmodel_00", "N_3Dmodel_01", "N_3Dmodel_02", "N_3Dmodel_03",
        "N_3Dmodel_04", "N_3Dmodel_05", "N_3Dmodel_06", "N_3Dmodel_07",
        "N_3Dmodel_08", "N_3Dmodel_09", "N_3Dmodel_10", "N_3Dmodel_11",
        "N_3Dmodel_12", "N_3Dmodel_13", "N_3Dmodel_14", "N_3Dmodel_15",
        "N_3Dmodel_16", "N_3Dmodel_17", "N_3Dmodel_18", "N_3Dmodel_19"};
    return pThis->mpLayout->findPane(names[idx]);
}

extern "C" void fn_801DE594(EGG::Vector2f* pOut, RPSysLytPlayerSelect* pThis,
                            s32 idx) {
    const char* names[10] = {
        "N_face_00", "N_face_01", "N_face_02", "N_face_03", "N_face_04",
        "N_face_05", "N_face_06", "N_face_07", "N_face_08", "N_face_09"};
    s32 n = idx - 5;
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(names[n]);
    nw4r::math::MTX34 mtx = pPane->mGlbMtx;
    pOut->y = mtx._13;
    pOut->x = mtx._03;
}

extern "C" void fn_801DE31C(RPSysLytPlayerSelect* pThis, s32 idx,
                            s32 state) {
    if (pThis->mSlots[idx] == state) {
        return;
    }

    const char* names[12] = {"P_arrowR_00", "P_arrowL_00", "N_face_00",
                             "N_face_01",   "N_face_02",   "N_face_03",
                             "N_face_04",   "N_face_05",   "N_face_06",
                             "N_face_07",   "N_face_08",   "N_face_09"};
    s32 nameIdx = idx - 3;
    s32 anmIdx[3] = {nameIdx + 2, nameIdx + 2, nameIdx + 0xE};
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(names[nameIdx]);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[1]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[2]], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[anmIdx[state]], pPane,
                                       true);

    if (state < 2) {
        if (pThis->mSlots[idx] == 2) {
            pThis->mAnmObjs[anmIdx[state]]->restart();
        } else {
            pThis->mAnmObjs[anmIdx[state]]->play(-1);
        }

        if (state == 0) {
            pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mUpdateRate =
                (-1.0f);
            if (idx == 3) {
                pThis->mAnmObjs[26]->play(-1);
            } else if (idx == 4) {
                pThis->mAnmObjs[27]->play(-1);
            }
        } else if (state == 1) {
            pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mUpdateRate =
                1.0f;
            if (idx == 3) {
                pThis->mAnmObjs[26]->stop();
            } else if (idx == 4) {
                pThis->mAnmObjs[27]->stop();
            }
        }
    } else {
        pThis->mAnmObjs[anmIdx[state]]->restart();
    }

    pThis->mSlots[idx] = state;
}

extern "C" void fn_801DDF9C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a, s32 b) {
    s32 flag1;
    s32 flag2;
    nw4r::lyt::Pane* pPane;

    if (b == 0) {
        if (pThis->mSlots[idx] == a) {
            return;
        }
        if (a + 3 == pThis->mSlots[idx]) {
            return;
        }
    }

    flag1 = 0;
    flag2 = 0;

    if (b != 0 && a == 2) {
        flag1 = 1;
        a = 3;
    } else if (b != 0 && a == 0) {
        flag1 = 1;
        a = 0;
    } else if (a == 0 && pThis->mSlots[idx] == 2) {
        flag1 = 1;
        a = 3;
    } else if (a == 1 && pThis->mSlots[idx] == 2) {
        flag2 = 1;
        a = 4;
    } else if (a == 1 && pThis->mSlots[idx] == 5) {
        a = a + 3;
        flag2 = 1;
    } else if (pThis->mSlots[idx] >= 3) {
        a = a + 3;
    }

    pThis->mSlots[idx] = a;

    const char* names[3] = {"P_button_00", "P_button_01", "P_button_02"};
    s32 anmIdx[6] = {idx + 0x1F, idx + 0x1F, idx + 0x22,
                     idx + 0x25, idx + 0x25, idx + 0x28};
    pPane = pThis->mpLayout->findPane(names[idx]);

    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[1]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[2]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[3]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[4]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[5]], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[anmIdx[a]], pPane, true);

    if (a != 2 && a != 5) {
        pThis->mAnmObjs[anmIdx[a]]->play(-1);
        if (a == 0 || a == 3) {
            pThis->mAnmObjs[anmIdx[a]]->mFrameCtrl.mUpdateRate = -1.0f;
        } else if (a == 1 || a == 4) {
            pThis->mAnmObjs[anmIdx[a]]->mFrameCtrl.mUpdateRate = 1.0f;
        }
    } else {
        pThis->mAnmObjs[anmIdx[a]]->restart();
    }

    if (flag1 != 0) {
        pThis->mAnmObjs[anmIdx[a]]->restart();
        pThis->mAnmObjs[anmIdx[a]]->mFrameCtrl.mUpdateRate = -1.0f;
    } else if (flag2 != 0) {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[anmIdx[a]];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pThis->mAnmObjs[anmIdx[a]]->mFrameCtrl.mUpdateRate = 1.0f;
    }
}

extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag) {
    bool visible = true;
    const char* names[2] = {lbl_804C1E68, lbl_804C1E6C};
    if (flag == 1) {
        visible = false;
    }
    for (int i = 0; i < 2; i++) {
        if (flag) {
            visible ^= 1;
        }
        nw4r::lyt::Group* pGroup = pThis->mpLayout->findGroup(names[i]);
        if (pGroup != NULL) {
            NW4R_UT_LINKLIST_FOREACH(it, pGroup->GetPaneList(), {
                nw4r::lyt::Pane* pPane = it->mTarget;
                pPane->SetVisible(visible);
            });
        }
    }
}

// Inline helpers of the player-count selection, ported from the reference unit
// (its members mapped to this class by offset).

static inline bool IsPlayerNumBelowMin(const RPSysLytPlayerSelect* pSelect) {
    if (RPSysProjectLocal::instance()->getPack() == 0) {
        if (RPSysQueuedScene::instance()->getNextSceneID() == 3 ||
            RPSysQueuedScene::instance()->getNextSceneID() == 7) {
            return pSelect->mUnk0C < 2;
        } else {
            return pSelect->mUnk0C < 4;
        }
    } else {
        return pSelect->mUnk0C < 2;
    }
}

static inline bool IsButtonEnabled(const RPSysLytPlayerSelect* pSelect,
                                   s32 button) {
    if (button == 4) {
        return IsPlayerNumBelowMin(pSelect);
    }
    return true;
}

enum {
    SE_DECIDE,
    SE_NG,
    SE_WIN_CLOSE,
    SE_SEARCH,
    SE_WIN_OPEN,
};

// The speaker flag goes through an inline: a direct getSpeakerFlag argument
// swaps the flag and sound-id registers of the inlined startSystemSeWithRemote
static inline u32 SpeakerFlag() {
    return RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
}

// fabricated: local form of the name overload of startSystemSeWithRemote. The
// header's const-qualified by-value parameters swap the flag and sound-id
// registers of the inlined blocks; this form colours like retail's.
static inline bool StartSystemSeWithRemote(RPSndAudioMgr* pMgr, const char* pName,
                                           u32 playerFlag) {
    u32 flag = playerFlag;
    const char* pSeName = pName;
    bool success = pMgr->startSound(pMgr->getSystemSeHandle(),
                                    pMgr->changeNameToIdRP(pSeName));
    if (success) {
        pMgr->setRemote(flag);
    }
    return success;
}

static inline void PlaySe(s32 se) {
    switch (se) {
    case SE_DECIDE:
        StartSystemSeWithRemote(RPSndAudioMgr::instance(),
                                lbl_803857F8 + 0x36, SpeakerFlag());
        StartSystemSeWithRemote(RPSndAudioMgr::instance(),
                                lbl_803857F8 + 0x51, SpeakerFlag());
        break;
    case SE_NG:
        StartSystemSeWithRemote(RPSndAudioMgr::instance(),
                                lbl_803857F8 + 0x6C, SpeakerFlag());
        StartSystemSeWithRemote(RPSndAudioMgr::instance(),
                                lbl_803857F8 + 0x88, SpeakerFlag());
        break;
    case SE_WIN_CLOSE: {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0xA4;
        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            pMgr->startSound(pMgr->getSystemSeHandle(), pName);
        }
        break;
    }
    case SE_SEARCH: {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0xBE;
        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            pMgr->startSound(pMgr->getSystemSeHandle(), pName);
        }
        break;
    }
    case SE_WIN_OPEN: {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0xD5;
        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            pMgr->startSound(pMgr->getSystemSeHandle(), pName);
        }
        break;
    }
    }
}

static inline void PlayButtonSe(const nw4r::lyt::Pane* pPane, bool second) {
    nw4r::math::VEC2 pos(
        pPane->GetGlobalMtx()._03 / (f32)(u16)(EGG::Screen::GetSizeXMax() / 2),
        pPane->GetGlobalMtx()._13 / (f32)(u16)(EGG::Screen::GetSizeYMax() / 2));
    if (second) {
        RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8, pos, 0.5f,
                                                      0);
    } else {
        RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8 + 0x1B, pos,
                                                      0.5f, 0);
    }
}

// Counts the connected remotes and passes their states to the layout
static inline s32 NumSelect_CountRemotes(RPRimoconEntryLyt*& rpLayout) {
    s32 num = 0;
    for (s32 i = 0; i < 4; i++) {
        if (RP_GET_CORE_CTRL(i)->isCoreBaseDevice()) {
            rpLayout->SetRemoteState(i, 1);
            num++;
        } else {
            rpLayout->SetRemoteState(i, 0);
        }
    }
    return num;
}

static inline void UpdatePlayerNum(RPSysLytPlayerSelect* pSelect) {
    pSelect->mUnk08 = pSelect->mUnk0C;
    s32 num = NumSelect_CountRemotes(pSelect->mpUnk24);
    pSelect->mUnk0C = num;
}

// Switches from the player count buttons to the remote entry
static inline void StartEntry(RPSysLytPlayerSelect* pSelect) {
    if (pSelect->mpUnk24->IsSceneAnimPlaying()) {
        return;
    }

    EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    for (s32 i = 0; i < 5; i++) {
        pSelect->mpUnk24->SetButtonState(i, 0);
    }
    pSelect->mUnk10 = 5;
    pSelect->mpUnk24->SetButtonState(5, 1);
    pSelect->mpUnk20->SetActive(
        !pSelect->mpUnk24->IsPointOnButton(pSelect->mUnk10, pos));
    RPSysCoreController::enableConnection();
    pSelect->mState = 4;
}

// Waits for the "fewer remotes than players" window to close, then decides
static inline void CalcFewerConfirm(RPSysLytPlayerSelect* pSelect) {
    if (RPSysSystemWinMgr::instance()->getResult() ==
        RPSysSystemWinMgr::RESULT_CONTINUE) {
        pSelect->mpUnk20->SetActive(0);
        pSelect->mpUnk24->SetButtonState(pSelect->mUnk10, 2);
        PlaySe(SE_DECIDE);
        pSelect->mState = 9;
    }
}

extern "C" RPSysLytPlayerSelect* fn_801DDE3C(RPSysLytPlayerSelect* pThis,
                                              RPMenuFrame* pFrame,
                                              RPCPadCursor* pCursor) {
    pThis->mState = -1;
    pThis->mUnk18 = NULL;
    pThis->mpUnk1C = pFrame;
    pThis->mpUnk20 = pCursor;

    u8 entryMode;
    if (RPSysProjectLocal::instance()->getPack() == 0 &&
        RPSysQueuedScene::instance()->getNextSceneID() != 3 &&
        RPSysQueuedScene::instance()->getNextSceneID() != 7) {
        entryMode = true;
    } else {
        entryMode = false;
    }
    pThis->mVisible = entryMode;

    pThis->mpUnk24 = new RPRimoconEntryLyt(pThis->mVisible);
    return pThis;
}

extern "C" void fn_801DDE24(RPSysLytPlayerSelect* pThis, void* pArg,
                             s32 value) {
    pThis->mUnk18 = value;
    pThis->mpUnk24->Load((EGG::Archive*)pArg);
}

extern "C" void fn_801DDD8C(RPSysLytPlayerSelect* pThis) {
    pThis->mState = 0;
    pThis->mUnk08 = 1;
    pThis->mUnk0C = 1;
    pThis->mUnk10 = 0;
    pThis->mUnk14 = 6;
    fn_801D7220(pThis->mpUnk1C, 0, -1);
    fn_801DC37C(pThis, 0x191);
    pThis->mpUnk20->Reset();
    pThis->mpUnk24->Reset();
    fn_801DBC94(pThis->mpUnk24, pThis->mUnk18);
}

extern "C" void fn_801DD798(RPSysLytPlayerSelect* pThis, bool active) {
    s32 phase = pThis->mState;
    if (phase != 8 && phase != 9 && phase != 10 && phase != 11) {
        UpdatePlayerNum(pThis);
    }

    if (pThis->mState == 0) {
        if (!pThis->mpUnk24->IsEntryAnimPlaying() && active) {
            bool onBack;
            bool cursorFree;
            cursorFree = true;
            onBack = false;
            fn_801DD0D0(pThis, &cursorFree, &onBack);
            if (cursorFree && !onBack) {
                pThis->mpUnk20->SetActive(1);
            }
            pThis->mState = 1;
        }
    } else if (active) {
        if (pThis->mState == 1) {
            bool onBack;
            bool cursorFree;
            cursorFree = true;
            onBack = false;
            fn_801DD0D0(pThis, &cursorFree, &onBack);
            fn_801DC784(pThis, cursorFree, onBack);
        } else if (pThis->mState == 2) {
            if (pThis->mpUnk24->AreButtonAnimsDone()) {
                pThis->mpUnk1C->HideBackButton();
                pThis->mpUnk24->PlaySceneAnim(1);
                PlaySe(SE_WIN_OPEN);
                pThis->mState = 3;
            }
        } else if (pThis->mState == 3) {
            StartEntry(pThis);
        } else if (pThis->mState == 4) {
            fn_801DD56C(pThis);
        } else if (pThis->mState == 5) {
            if (pThis->mpUnk24->AreButtonAnimsDone()) {
                pThis->mpUnk1C->ShowBackButton();
                pThis->mpUnk24->PlaySceneAnim(0);
                PlaySe(SE_WIN_CLOSE);
                pThis->mState = 6;
            }
        } else if (pThis->mState == 6) {
            fn_801DD40C(pThis);
        } else if (pThis->mState == 7) {
            if (RPSysSystemWinMgr::instance()->getResult() ==
                RPSysSystemWinMgr::RESULT_CONTINUE) {
                pThis->mState = 1;
            }
        } else if (pThis->mState == 8) {
            CalcFewerConfirm(pThis);
        } else if (pThis->mState == 9) {
            if (pThis->mpUnk24->AreButtonAnimsDone()) {
                pThis->mpUnk24->PlayEntryOutAnim();
                fn_801DC37C(pThis, 400);
                pThis->mState = 10;
            }
        } else if (pThis->mState == 10) {
            if (!pThis->mpUnk24->IsEntryAnimPlaying()) {
                pThis->mState = 11;
            }
        } else if (pThis->mState == 11) {
        } else if (pThis->mState == 12) {
            if (pThis->mpUnk1C->IsBackPushDone()) {
                pThis->mState = 13;
            }
        }
    }

    if (!IsButtonEnabled(pThis, 4)) {
        pThis->mpUnk24->ResetButton6Anim();
    }

    pThis->mpUnk24->Calculate();
    pThis->mpUnk20->SetTarget(
        pThis->mpUnk24->GetButtonPane(pThis->mUnk10));
}

extern "C" void fn_801DD76C(RPSysLytPlayerSelect* pThis) {
    if (pThis->mState < 0) {
        return;
    }
    if (pThis->mState == 11) {
        return;
    }
    pThis->mpUnk24->Draw();
}

extern "C" void fn_801DD740(RPSysLytPlayerSelect* pThis) {
    if (pThis->mState < 0) {
        return;
    }
    if (pThis->mState == 11) {
        return;
    }
    pThis->mpUnk20->Draw();
}

extern "C" void fn_801DD56C(RPSysLytPlayerSelect* pThis) {
    EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    s32 selected = -1;

    if (fn_801DB854(pThis->mpUnk24, 5, &pos) != 0) {
        selected = 5;
        fn_801DB97C(pThis->mpUnk24, 5, 1);
        fn_801C9778(pThis->mpUnk20, 0);
    } else if (fn_801C9764(pThis->mpUnk20) != 0) {
        fn_801DB97C(pThis->mpUnk24, 5, 1);
    } else {
        fn_801DB97C(pThis->mpUnk24, 5, 0);
    }

    if (selected >= 0 && pThis->mUnk14 != selected) {
        RPSysCoreController::getActiveController()->rumble(
            RPSysCoreController::ERumblePattern_Cursor);

        nw4r::math::VEC2 vec;
        vec.x = pos.x / (f32)(u32)(
                          ((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        vec.y = pos.y / (f32)(u32)(
                          ((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8 + 0x1B, vec,
                                                     0.5f, 0);
    }
    pThis->mUnk14 = selected;

    if (pThis->mUnk0C > pThis->mUnk08) {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0xBE;
        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            pMgr->startSound(pMgr->getSystemSeHandle(), pName);
        }
    }

    fn_801DC4F0(pThis, selected >= 0);
}

/**
 * @brief Tests whether the selected entry can be chosen
 */
static inline bool IsSelectable(const RPSysLytPlayerSelect* pThis) {
    if (pThis->mUnk10 == 4) {
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
            if (sceneID == 3 || sceneID == 7) {
                return pThis->mUnk0C < 2;
            }
            return pThis->mUnk0C < 4;
        }
        return pThis->mUnk0C < 2;
    }
    return true;
}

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

    if (IsSelectable(pThis)) {
        s32 index = pThis->mUnk10;
        fn_801DB97C(pThis->mpUnk24, index, 1);
    }
    pThis->mState = 1;
}

extern "C" void fn_801DD0D0(RPSysLytPlayerSelect* pThis, bool* pA, bool* pB) {
    EGG::Vector2f pos = RPSysCursorDrawMgr::instance()->getActiveCursorPos();
    s32 selected = -1;

    for (s32 i = 0; i < 5; i++) {
        if (fn_801DB854(pThis->mpUnk24, i, &pos) != 0 && *pA != 0) {
            *pA = 0;
            selected = i;
            pThis->mUnk10 = i;
            bool enabled;
            if (i == 4) {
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
            } else {
                enabled = true;
            }
            if (enabled) {
                fn_801DB97C(pThis->mpUnk24, i, 1);
            }
        } else if (i == pThis->mUnk10 && fn_801C9764(pThis->mpUnk20) != 0) {
            bool enabled;
            if (i == 4) {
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
            } else {
                enabled = true;
            }
            if (enabled) {
                fn_801DB97C(pThis->mpUnk24, i, 1);
            }
        } else {
            fn_801DB97C(pThis->mpUnk24, i, 0);
        }
    }

    if (fn_801D72EC(pThis->mpUnk1C, &pos) != 0) {
        *pA = 0;
        selected = 6;
        *pB = 1;
        fn_801D7220(pThis->mpUnk1C, 1, -1);
    } else {
        fn_801D7220(pThis->mpUnk1C, 0, -1);
    }
    if (*pA == 0) {
        fn_801C9778(pThis->mpUnk20, 0);
    }
    if (selected >= 0 && selected != pThis->mUnk14) {
        RPSysCoreController::getActiveController()->rumble(
            RPSysCoreController::ERumblePattern_Cursor);

        nw4r::math::VEC2 vec;
        vec.x = pos.x / (f32)(u32)(
                          ((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        vec.y = pos.y / (f32)(u32)(
                          ((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        if (selected == 4) {
            RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8, vec, 0.5f, 0);
        } else {
            RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8 + 0x1B, vec,
                                                         0.5f, 0);
        }
    }
    pThis->mUnk14 = selected;
}

/**
 * @brief Handles the player-select input and its sounds
 */
extern "C" void fn_801DC784(RPSysLytPlayerSelect* pThis, bool cursorFree,
                            bool onBack) {
    const u32 buttons[4] = {0x10008, 0x80002, 0x20004, 0x40001};

    RPSysCoreController* pController = RPSysCoreController::getActiveController();

    for (s32 i = 0; i < 4; i++) {
        u32 hold = pController->getCursorHold();
        if (hold & buttons[i]) {
            if (pThis->mpUnk20->IsActive()) {
                s32 next = lbl_80385718[pThis->mVisible][pThis->mUnk10][i];
                if (pThis->mUnk10 != next) {
                    PlayButtonSe(pThis->mpUnk24->GetButtonPane(pThis->mUnk10),
                                 next == 4);
                }
                pThis->mUnk10 = next;
            } else if (cursorFree) {
                pThis->mpUnk20->SetActive(1);
                if (IsButtonEnabled(pThis, pThis->mUnk10)) {
                    pThis->mpUnk24->SetButtonState(pThis->mUnk10, 1);
                }
                PlayButtonSe(pThis->mpUnk24->GetButtonPane(pThis->mUnk10),
                             pThis->mUnk10 == 4 ? true : false);
            }
            return;
        }
    }

    if (pController->downTrigger(0x1400)) {
        if (pThis->mpUnk1C->IsBackButtonIdle()) {
            for (s32 i = 0; i < 6; i++) {
                pThis->mpUnk24->SetButtonState(i, 0);
            }
            pThis->mpUnk1C->PushBackButton(SpeakerFlag());
            pThis->mpUnk20->SetActive(0);
            pThis->mState = 12;
        }
    } else if (pController->downTrigger(0x800)) {
        if (!pThis->mpUnk20->IsActive() && cursorFree) {
            return;
        }

        if (onBack) {
            if (pThis->mpUnk1C->IsBackButtonIdle()) {
                pThis->mpUnk1C->PushBackButton(SpeakerFlag());
                pThis->mState = 12;
            }
        } else if (pThis->mUnk10 == 4) {
            if (IsButtonEnabled(pThis, pThis->mUnk10)) {
                pThis->mpUnk20->SetActive(0);
                pThis->mpUnk24->SetButtonState(pThis->mUnk10, 2);
                PlaySe(SE_DECIDE);
                pThis->mState = 2;
            } else {
                PlaySe(SE_NG);
            }
        } else if (pThis->mUnk10 < 4) {
            bool lacking;
            if (RPSysProjectLocal::instance()->getPack() == 0 &&
                (RPSysQueuedScene::instance()->getNextSceneID() == 14 ||
                 RPSysQueuedScene::instance()->getNextSceneID() == 4 ||
                 RPSysQueuedScene::instance()->getNextSceneID() == 10)) {
                lacking = pThis->mUnk0C == 0;
            } else {
                lacking = pThis->mUnk0C < pThis->mUnk10 + 1;
            }

            if (lacking) {
                RPSysSystemWinMgr* pWinMgr = RPSysSystemWinMgr::instance();
                wchar_t num[8];
                RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk10 + 1,
                                                            num, 8, false);
                pWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                         200, NULL, 1, num);
                pWinMgr->setCursors();
                pThis->mState = 7;
            } else {
                bool fewer;
                if (RPSysProjectLocal::instance()->getPack() == 0) {
                    fewer = pThis->mUnk0C < pThis->mUnk10 + 1;
                } else {
                    fewer = false;
                }

                if (fewer) {
                    RPSysSystemWinMgr* pWinMgr =
                        RPSysSystemWinMgr::instance();
                    wchar_t selected[8];
                    wchar_t connected[8];
                    RPSysStringUtility::GetStringHalfSizeNumber(
                        pThis->mUnk10 + 1, selected, 8, false);
                    RPSysStringUtility::GetStringHalfSizeNumber(
                        pThis->mUnk0C, connected, 8, false);
                    pWinMgr->setSystemWindow(
                        RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                        (u16)(210 + (pThis->mUnk0C > 1)), NULL, 2, connected,
                        selected);
                    pWinMgr->setCursors();
                    pThis->mState = 8;
                } else {
                    pThis->mpUnk20->SetActive(0);
                    pThis->mpUnk24->SetButtonState(pThis->mUnk10, 2);
                    PlaySe(SE_DECIDE);
                    pThis->mState = 9;
                }
            }
        }
    }
}

extern "C" void fn_801DC4F0(RPSysLytPlayerSelect* pThis, bool onButton) {
    const u32 buttons[4] = {0x10008, 0x80002, 0x20004, 0x40001};

    RPSysCoreController* pController = RPSysCoreController::getActiveController();

    for (s32 i = 0; i < 4; i++) {
        u32 hold = pController->getCursorHold();
        if (hold & buttons[i]) {
            if (!onButton && !pThis->mpUnk20->IsActive()) {
                pThis->mpUnk20->SetActive(1);
                PlayButtonSe(pThis->mpUnk24->GetButtonPane(pThis->mUnk10),
                             false);
            }
            return;
        }
    }

    if (pController->downTrigger(0x800) &&
        (onButton || pThis->mpUnk20->IsActive())) {
        pThis->mpUnk20->SetActive(0);
        pThis->mpUnk24->SetButtonState(5, 2);
        RPSysCoreController::disableConnection();
        PlaySe(SE_DECIDE);
        pThis->mState = 5;
    }
}

extern "C" void fn_801DC37C(RPSysLytPlayerSelect* pThis, s32 arg) {
    if (RPSysProjectLocal::instance()->getPack() == 0) {
        s32 id = RPSysQueuedScene::instance()->getNextSceneID();

        if (id == 6) {
            fn_801D6BA8(pThis->mpUnk1C, 0x192, 0, pThis->mUnk18, 0x192, 0, 0);
        } else if (id == 3) {
            fn_801D6BA8(pThis->mpUnk1C, 0x193, 0, pThis->mUnk18, 0x193, 0, 0);
        } else if (id == 4) {
            fn_801D6BA8(pThis->mpUnk1C, 0x194, 0, pThis->mUnk18, 0x194, 0, 0);
        } else if (id == 0xE) {
            fn_801D6BA8(pThis->mpUnk1C, 0x195, 0, pThis->mUnk18, 0x195, 0, 0);
        } else if (id == 7) {
            fn_801D6BA8(pThis->mpUnk1C, 0x196, 0, pThis->mUnk18, 0x196, 0, 0);
        } else if (id == 0xA) {
            fn_801D6BA8(pThis->mpUnk1C, 0x197, 0, pThis->mUnk18, 0x197, 0, 0);
        } else if (id == 0xB) {
            fn_801D6BA8(pThis->mpUnk1C, 0x198, 0, pThis->mUnk18, 0x198, 0, 0);
        }
    } else {
        fn_801D6BA8(pThis->mpUnk1C, arg, 0, pThis->mUnk18, arg, 0, 0);
    }
}

// Data definitions for this unit. Only symbols not referenced by any code
// function are defined here; referenced data stays extern and resolves from
// the retail object (the unit is NonMatching in configure.py).

// .rodata: button hold masks (same values as the inline `buttons[4]` tables)
const u32 lbl_803857D8[4] = {0x00010008, 0x00080002, 0x00020004, 0x00040001};
const u32 lbl_803857E8[4] = {0x00010008, 0x00080002, 0x00020004, 0x00040001};

// .sdata2: float/double pool constants
const f32 lbl_804C1E50[2] = {0.5f, 0.0f};
const f64 lbl_804C1E58[1] = {4503599627370496.0};
const f64 lbl_804C1E70[1] = {4503601774854144.0};
const f32 lbl_804C1E78[1] = {-1.0f};
const f32 lbl_804C1E7C[1] = {1.0f};
const f32 lbl_804C1E80[2] = {2.0f, 0.0f};
