#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// Data defined in this unit

// Functions defined in this unit
extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag);
extern "C" void fn_801DDF9C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);
extern "C" void fn_801DE31C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a);
extern "C" void fn_801DE958(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);
extern "C" void fn_801DC4F0(RPSysLytPlayerSelect* pThis, s32 arg);

// Functions defined in other units
extern "C" void fn_801D7220(void* pObj, s32 a, s32 b);
extern "C" s32 fn_801D7374(void* pObj);
extern "C" void fn_801D7210(void* pObj, u32 value);
extern "C" void fn_801DBC94(void* pObj, s32 value);
extern "C" void fn_801DC37C(RPSysLytPlayerSelect* pThis, s32 value);
extern "C" void* fn_801DC224(void* pObj, u8 field);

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
extern "C" void fn_801DC784(RPSysLytPlayerSelect* pThis, u8 a, u8 b);
extern "C" void fn_801DD0D0(RPSysLytPlayerSelect* pThis, u8* pA, u8* pB);
extern "C" void fn_801DD40C(RPSysLytPlayerSelect* pThis);
extern "C" void fn_801DD56C(RPSysLytPlayerSelect* pThis);

extern "C" const char lbl_803857F8[];
extern "C" s32 lbl_80385718[2][6][4];
extern "C" RPSysSystemWinMgr* lbl_804BF5A0;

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
extern "C" char* lbl_80385B10[];

// Data defined in this unit, used by fn_801DC4F0
extern "C" u32 lbl_803857E8[4];

// Functions defined in other units, called by fn_801DC4F0
extern "C" void* spActiveController__19RPSysCoreController;
extern "C" void disableConnection__19RPSysCoreController();

/**
 * @brief Pane the player-select cursor drives, as fn_801DC4F0 sees it
 *
 * fabricated: name and body; the fields are the ones the function reads.
 */
struct Unk801DC4F0Pane {
    u8 pad00[0x90]; // at 0x0
    f32 mUnk90;     // at 0x90
    u8 pad94[0xA0 - 0x94]; // at 0x94
    f32 mUnkA0;     // at 0xA0
};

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

// TODO(fork): 99.86% registers: the instruction stream is identical; only the
// pane local's callee-saved register differs from the target's.
extern "C" void fn_801DF520(RPSysLytPlayerSelect* pThis) {
    s32 i;
    nw4r::lyt::Pane* pPane;

    pThis->mpLayout->unbindAllAnmObj();

    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x555);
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

    const char* names[3] = {"W_baseLine_01", "W_baseLine_02",
                            "W_baseLine_03"};
    for (int i = 0; i < 3; i++) {
        pThis->mpLayout->findWindow(names[i])->applyPlayerColor(player, false);
    }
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

// TODO(fork): 93.15% registers: only the dead loop-index updates (li r6, 0xE and addi r6, r6, 5) and
// the last check's if-conversion are left.
extern "C" s32 fn_801DEEAC(RPSysLytPlayerSelect* pThis) {
    RPSysLytAnmObj** pAnm = (RPSysLytAnmObj**)((u8*)pThis + 0x38);
    for (s32 i = 0xE; i < 0x18; i += 5) {
        if (pAnm[18]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[19]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[20]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[21]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[22]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[23]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        pAnm += 6;
    }
    if (pThis->mAnmObjs[34]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[35]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[36]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[40]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[41]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[42]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    return 1;
}

// TODO(fork): 94.19% registers: the loop base takes r6 where retail has r5, the dead index updates
// are gone, and the last check is if-converted.
extern "C" s32 fn_801DED6C(RPSysLytPlayerSelect* pThis) {
    RPSysLytAnmObj** pAnm = (RPSysLytAnmObj**)((u8*)pThis + 0x8);
    s32 i = 2;
    while (i < 12) {
        if (pAnm[18]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[19]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[20]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[21]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[22]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        if (pAnm[23]->mFrameCtrl.mIsEnabled == 1) {
            return 0;
        }
        pAnm += 6;
        i += 5;
    }
    if (pThis->mAnmObjs[31]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[32]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[33]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[37]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[38]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
    }
    if (pThis->mAnmObjs[39]->mFrameCtrl.mIsEnabled == 1) {
        return 0;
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

// TODO(fork): 97.39% registers: one instruction short of the target's 158 -- the
// 12-name table copy wants its base add fused into the first load.
extern "C" void fn_801DE31C(RPSysLytPlayerSelect* pThis, s32 idx,
                            s32 state) {
    if (pThis->mSlots[idx] == state) {
        return;
    }

    char* names[12] = {lbl_80385AE0[0], lbl_80385AE0[1], lbl_80385AE0[2],
                       lbl_80385AE0[3], lbl_80385AE0[4], lbl_80385AE0[5],
                       lbl_80385AE0[6], lbl_80385AE0[7], lbl_80385AE0[8],
                       lbl_80385AE0[9], lbl_80385AE0[10], lbl_80385AE0[11]};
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
    s32 state;

    if (b == 0) {
        if (pThis->mSlots[idx] == a) {
            return;
        }
        if (a + 3 == pThis->mSlots[idx]) {
            return;
        }
    }

    state = a;
    flag1 = 0;
    flag2 = 0;

    if (b != 0 && a == 2) {
        flag1 = 1;
        state = 3;
    } else if (b != 0 && a == 0) {
        flag1 = 1;
        state = 0;
    } else if (a == 0 && pThis->mSlots[idx] == 2) {
        flag1 = 1;
        state = 3;
    } else if (a == 1 && pThis->mSlots[idx] == 2) {
        flag2 = 1;
        state = 4;
    } else if (a == 1 && pThis->mSlots[idx] == 5) {
        state = a + 3;
        flag2 = 1;
    } else if (pThis->mSlots[idx] >= 3) {
        state = a + 3;
    }

    pThis->mSlots[idx] = state;

    char* names[3] = {lbl_80385B10[0], lbl_80385B10[1], lbl_80385B10[2]};
    pPane = pThis->mpLayout->findPane(names[idx]);

    s32 anmIdx[6] = {idx + 0x1F, idx + 0x1F, idx + 0x22,
                     idx + 0x25, idx + 0x25, idx + 0x28};
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[1]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[2]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[3]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[4]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[anmIdx[5]], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[anmIdx[state]], pPane, true);

    if (state != 2 && state != 5) {
        pThis->mAnmObjs[anmIdx[state]]->play(-1);
        if (state == 0 || state == 3) {
            pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mUpdateRate = -1.0f;
        } else if (state == 1 || state == 4) {
            pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mUpdateRate = 1.0f;
        }
    } else {
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mFrame =
            pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mStartFrame;
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mFlags = 0;
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mIsEnabled = 1;
    }

    if (flag1 != 0) {
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mFrame =
            pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mStartFrame;
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mFlags = 0;
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mIsEnabled = 1;
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mUpdateRate = -1.0f;
    } else if (flag2 != 0) {
        pThis->mAnmObjs[anmIdx[state]]->play(
            (s16)(pThis->mAnmObjs[anmIdx[state]]->getFrameMax() - 1.0f));
        pThis->mAnmObjs[anmIdx[state]]->mFrameCtrl.mUpdateRate = 1.0f;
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

// TODO(fork): 99.29% registers: the two constant stores swap r0/r6; retail
// materializes -1 into r6 and 0 into r0.
extern "C" RPSysLytPlayerSelect* fn_801DDE3C(RPSysLytPlayerSelect* pThis,
                                              void* p1C,
                                              Unk801E7EB4Node* p20) {
    bool visible;
    s32 sceneID;

    pThis->mUnk18 = 0;
    pThis->mState = -1;
    pThis->mpUnk1C = p1C;
    pThis->mpUnk20 = p20;

    if (RPSysProjectLocal::instance()->getPack() == 0) {
        sceneID = RPSysQueuedScene::instance()->getNextSceneID();
        visible = sceneID != 3 && sceneID != 7;
    } else {
        visible = false;
    }
    pThis->mVisible = visible;

    void* pObj = ::operator new(0x10C);
    if (pObj != NULL) {
        pObj = fn_801DC224(pObj, pThis->mVisible != 0);
    }
    pThis->mpUnk24 = (Unk801E7EB4Node*)pObj;
    return pThis;
}

extern "C" void fn_801DDE24(RPSysLytPlayerSelect* pThis, void* pArg,
                             s32 value) {
    pThis->mUnk18 = value;
    pThis->mpUnk24->unk08(pArg);
}

extern "C" void fn_801DDD8C(RPSysLytPlayerSelect* pThis) {
    pThis->mState = 0;
    pThis->mUnk08 = 1;
    pThis->mUnk0C = 1;
    pThis->mUnk10 = 0;
    pThis->mUnk14 = 6;
    fn_801D7220(pThis->mpUnk1C, 0, -1);
    fn_801DC37C(pThis, 0x191);
    pThis->mpUnk20->unk0C();
    pThis->mpUnk24->unk0C();
    fn_801DBC94(pThis->mpUnk24, pThis->mUnk18);
}

// TODO(fork): 98.52% registers: the two sound-name checks read their bytes
// off lbl_803857F8 directly (0xdc(r4)); retail keeps the name pointer in a
// register (addi r5, r4, 0xd5) and reads 0x7(r5).
extern "C" void fn_801DD798(RPSysLytPlayerSelect* pThis, s32 arg) {
    if (pThis->mState != 8 && pThis->mState != 9 && pThis->mState != 10 &&
        pThis->mState != 11) {
        s32 count = 0;
        pThis->mUnk08 = pThis->mUnk0C;
        for (s32 i = 0; i < 4; i++) {
            if (((RPSysCoreController*)EGG::CoreControllerMgr::instance()
                     ->getNthController(i))
                    ->isCoreBaseDevice()) {
                fn_801DBC84(pThis->mpUnk24, i, 1);
                count++;
            } else {
                fn_801DBC84(pThis->mpUnk24, i, 0);
            }
        }
        pThis->mUnk0C = count;
    }

    if (pThis->mState == 0) {
        if (fn_801DBBA4(pThis->mpUnk24) == 0 && arg != 0) {
            u8 b;
            u8 a = 1;
            b = 0;
            fn_801DD0D0(pThis, &a, &b);
            if (a != 0 && b == 0) {
                fn_801C9778(pThis->mpUnk20, 1);
            }
            pThis->mState = 1;
        }
    } else if (arg != 0) {
        if (pThis->mState == 1) {
            u8 b;
            u8 a = 1;
            b = 0;
            fn_801DD0D0(pThis, &a, &b);
            fn_801DC784(pThis, a, b);
        } else if (pThis->mState == 2) {
            if (fn_801DB6CC(pThis->mpUnk24) != 0) {
                fn_801D70D8(pThis->mpUnk1C);
                fn_801DB4BC(pThis->mpUnk24, 1);
                RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                const char* pName = lbl_803857F8 + 0xD5;
                if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' &&
                      pName[8] == 'G' && pName[9] == 'M')) {
                    ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928);
                }
                pThis->mState = 3;
            }
        } else if (pThis->mState == 3) {
            if (fn_801DB49C(pThis->mpUnk24) == 0) {
                EGG::Vector2f pos =
                    RPSysCursorDrawMgr::instance()->getActiveCursorPos();
                for (s32 i = 0; i < 5; i++) {
                    fn_801DB97C(pThis->mpUnk24, i, 0);
                }
                pThis->mUnk10 = 5;
                fn_801DB97C(pThis->mpUnk24, 5, 1);
                fn_801C9778(pThis->mpUnk20,
                            fn_801DB854(pThis->mpUnk24, pThis->mUnk10, &pos) == 0);
                RPSysCoreController::enableConnection();
                pThis->mState = 4;
            }
        } else if (pThis->mState == 4) {
            fn_801DD56C(pThis);
        } else if (pThis->mState == 5) {
            if (fn_801DB6CC(pThis->mpUnk24) != 0) {
                fn_801D715C(pThis->mpUnk1C);
                fn_801DB4BC(pThis->mpUnk24, 0);
                RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                const char* pName = lbl_803857F8 + 0xA4;
                if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' &&
                      pName[8] == 'G' && pName[9] == 'M')) {
                    ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928);
                }
                pThis->mState = 6;
            }
        } else if (pThis->mState == 6) {
            fn_801DD40C(pThis);
        } else if (pThis->mState == 7) {
            if (lbl_804BF5A0->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
                pThis->mState = 1;
            }
        } else if (pThis->mState == 8) {
            if (lbl_804BF5A0->getResult() == RPSysSystemWinMgr::RESULT_CONTINUE) {
                fn_801C9778(pThis->mpUnk20, 0);
                fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 2);
                {
                    s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
                    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                    const char* pName = lbl_803857F8 + 0x36;
                    u32 id = pMgr->changeNameToIdRP(pName);
                    if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                        pMgr->setRemote(speaker);
                    }
                }
                {
                    s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
                    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
                    const char* pName = lbl_803857F8 + 0x51;
                    u32 id = pMgr->changeNameToIdRP(pName);
                    if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                        pMgr->setRemote(speaker);
                    }
                }
                pThis->mState = 9;
            }
        } else if (pThis->mState == 9) {
            if (fn_801DB6CC(pThis->mpUnk24) != 0) {
                fn_801DBBD4(pThis->mpUnk24);
                fn_801DC37C(pThis, 0x190);
                pThis->mState = 10;
            }
        } else if (pThis->mState == 10) {
            if (fn_801DBBA4(pThis->mpUnk24) == 0) {
                pThis->mState = 11;
            }
        } else if (pThis->mState == 11) {
        } else if (pThis->mState == 12) {
            if (fn_801D71E0(pThis->mpUnk1C) != 0) {
                pThis->mState = 13;
            }
        }
    }

    {
        // True while too few controllers are connected for this scene
        bool tooFewPlayers;
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
            if (sceneID == 3 || sceneID == 7) {
                tooFewPlayers = pThis->mUnk0C < 2;
            } else {
                tooFewPlayers = pThis->mUnk0C < 4;
            }
        } else {
            tooFewPlayers = pThis->mUnk0C < 2;
        }
        if (!tooFewPlayers) {
            fn_801DB5E4(pThis->mpUnk24);
        }
    }
    pThis->mpUnk24->calc();
    fn_801C8A08(pThis->mpUnk20, fn_801DB768(pThis->mpUnk24, pThis->mUnk10));
}

extern "C" void fn_801DD76C(RPSysLytPlayerSelect* pThis) {
    if (pThis->mState < 0) {
        return;
    }
    if (pThis->mState == 11) {
        return;
    }
    pThis->mpUnk24->draw();
}

extern "C" void fn_801DD740(RPSysLytPlayerSelect* pThis) {
    if (pThis->mState < 0) {
        return;
    }
    if (pThis->mState == 11) {
        return;
    }
    pThis->mpUnk20->draw();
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

extern "C" void fn_801DD0D0(RPSysLytPlayerSelect* pThis, u8* pA, u8* pB) {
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

// fabricated: split out so the two window paths share one condition
static inline bool IsTooFewPlayers(RPSysLytPlayerSelect* pThis) {
    if (RPSysProjectLocal::instance()->getPack() == 0) {
        s32 sceneID = RPSysQueuedScene::instance()->getNextSceneID();
        if (sceneID == 0xE || sceneID == 4 || sceneID == 0xA) {
            return pThis->mUnk0C == 0;
        }
    }
    return pThis->mUnk10 + 1 > pThis->mUnk0C;
}

// TODO(fork): 99.14% registers: the instruction stream is the same but the
// FPR colouring of the cursor panes and some callee-saved GPRs differ.
/**
 * @brief Handles the player-select input and its sounds
 */
extern "C" void fn_801DC784(RPSysLytPlayerSelect* pThis, u8 a, u8 b) {
    u32 masks[4] = {0x00010008, 0x00080002, 0x00020004, 0x00040001};

    RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
    s32 next;
    u32 speaker;
    RPSndAudioMgr* pMgr;
    const char* pName;
    u32 id;

    for (s32 i = 0; i < 4; i++) {
        if ((pCtrl->mCursorHold & masks[i]) == 0) {
            continue;
        }
        if (fn_801C9764(pThis->mpUnk20) != 0) {
            next = lbl_80385718[pThis->mVisible][pThis->mUnk10][i];
            if (pThis->mUnk10 != next) {
                nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)(u32)fn_801DB768(
                    pThis->mpUnk24, pThis->mUnk10);
                f32 paneY = pPane->GetGlobalMtx()._13;
                f32 paneX = pPane->GetGlobalMtx()._03;
                nw4r::math::VEC2 vec;
                vec.y = paneY /
                        (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)
                                    [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
                vec.x = paneX /
                        (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)
                                    [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
                if (next == 4) {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        lbl_803857F8, vec, 0.5f, 0);
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        lbl_803857F8 + 0x1B, vec, 0.5f, 0);
                }
            }
            pThis->mUnk10 = next;
            return;
        }
        if (a == 0) {
            return;
        }
        fn_801C9778(pThis->mpUnk20, 1);
        bool enabled;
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
        } else {
            enabled = true;
        }
        if (enabled) {
            fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 1);
        }
        {
            bool isCancel = (pThis->mUnk10 == 4) ? true : false;
            nw4r::lyt::Pane* pPane = (nw4r::lyt::Pane*)(u32)fn_801DB768(
                pThis->mpUnk24, pThis->mUnk10);
            f32 paneY = pPane->GetGlobalMtx()._13;
            f32 paneX = pPane->GetGlobalMtx()._03;
            nw4r::math::VEC2 vec;
            vec.y = paneY /
                    (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)
                                [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
            vec.x = paneX /
                    (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)
                                [sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
            if (isCancel) {
                RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8,
                                                              vec, 0.5f, 0);
            } else {
                RPSndAudioMgr::instance()->startPointCursorSe(
                    lbl_803857F8 + 0x1B, vec, 0.5f, 0);
            }
        }
        return;
    }

    u32 trigger = pCtrl->getCoreStatus()->getTrigger();
    if ((trigger & (EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS)) != 0) {
        if (fn_801D7374(pThis->mpUnk1C) != 0) {
            for (s32 j = 0; j < 6; j++) {
                fn_801DB97C(pThis->mpUnk24, j, 0);
            }
            u32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
            fn_801D7210(pThis->mpUnk1C, speaker);
            fn_801C9778(pThis->mpUnk20, 0);
            pThis->mState = 0xC;
        }
        return;
    }
    if ((trigger & EGG::cCORE_BUTTON_A) == 0) {
        return;
    }
    if (fn_801C9764(pThis->mpUnk20) == 0) {
        if (a != 0) {
            return;
        }
    }
    if (b != 0) {
        if (fn_801D7374(pThis->mpUnk1C) == 0) {
            return;
        }
        u32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        fn_801D7210(pThis->mpUnk1C, speaker);
        pThis->mState = 0xC;
        return;
    }
    if (pThis->mUnk10 == 4) {
        bool enabled;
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
        } else {
            enabled = true;
        }
        if (enabled) {
            fn_801C9778(pThis->mpUnk20, 0);
            fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 2);
            speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
            pMgr = RPSndAudioMgr::instance();
            pName = lbl_803857F8 + 0x36;
            id = pMgr->changeNameToIdRP(pName);
            if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                pMgr->setRemote(speaker);
            }
            speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
            pMgr = RPSndAudioMgr::instance();
            pName = lbl_803857F8 + 0x51;
            id = pMgr->changeNameToIdRP(pName);
            if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
                pMgr->setRemote(speaker);
            }
            pThis->mState = 2;
            return;
        }
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x6C;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x88;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        return;
    } else if (pThis->mUnk10 < 4) {
        bool tooFew = IsTooFewPlayers(pThis);
        if (tooFew) {
            RPSysSystemWinMgr* pWinMgr = RPSysSystemWinMgr::instance();
            wchar_t buffer[8];
            RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk10 + 1,
                                                        buffer, 8, false);
            pWinMgr->setSystemWindow(RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                                     0xC8, NULL, 1, buffer);
            pWinMgr->setCursors();
            pThis->mState = 7;
            return;
        }
        if (RPSysProjectLocal::instance()->getPack() == 0) {
            tooFew = pThis->mUnk10 + 1 > pThis->mUnk0C;
        } else {
            tooFew = false;
        }
        if (tooFew) {
            RPSysSystemWinMgr* pWinMgr = RPSysSystemWinMgr::instance();
            wchar_t bufA[8];
            wchar_t bufB[8];
            RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk10 + 1,
                                                        bufA, 8, false);
            RPSysStringUtility::GetStringHalfSizeNumber(pThis->mUnk0C, bufB, 8,
                                                        false);
            pWinMgr->setSystemWindow(
                RPSysSystemWinMgr::E_WINDOW_TYPE_TEXT,
                (u16)(0xD2 + (pThis->mUnk0C > 1)), NULL, 2, bufB, bufA);
            pWinMgr->setCursors();
            pThis->mState = 8;
            return;
        }
        fn_801C9778(pThis->mpUnk20, 0);
        fn_801DB97C(pThis->mpUnk24, pThis->mUnk10, 2);
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x36;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        pMgr = RPSndAudioMgr::instance();
        pName = lbl_803857F8 + 0x51;
        id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
        pThis->mState = 9;
        return;
    }
}

// TODO(fork): 97.64% registers: the integers the two scales convert are
// right, but retail keeps the 2^52 constant in f4 and this body in f3 (and
// shifts A0/h/w by one), so the FPR colouring of the block still differs.
extern "C" void fn_801DC4F0(RPSysLytPlayerSelect* pThis, s32 arg) {
    u32 masks[4] = {0x00010008, 0x00080002, 0x00020004, 0x00040001};

    RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
    for (s32 i = 0; i < 4; i++) {
        if ((*(u32*)((u8*)spActiveController__19RPSysCoreController + 0x90C) &
             masks[i]) == 0) {
            continue;
        }
        if (arg != 0) {
            return;
        }
        if (fn_801C9764(pThis->mpUnk20) != 0) {
            return;
        }
        fn_801C9778(pThis->mpUnk20, 1);
        Unk801DC4F0Pane* pPane =
            (Unk801DC4F0Pane*)(u32)fn_801DB768(pThis->mpUnk24, pThis->mUnk10);

        // The pane's own coordinate, scaled into the cursor's 0..1 space
        f32 paneY = pPane->mUnkA0;
        f32 paneX = pPane->mUnk90;
        nw4r::math::VEC2 vec;
        vec.y = paneY /
                (f32)(u32)(((&sTVModeHeights__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        vec.x = paneX /
                (f32)(u32)(((&sTVModeWidths__Q23EGG6Screen)[sTVMode__Q23EGG6Screen] >> 1) & 0xFFFF);
        RPSndAudioMgr::instance()->startPointCursorSe(lbl_803857F8 + 0x1B, vec,
                                                      0.5f, 0);
        return;
    }

    if ((*(u32*)((u8*)spActiveController__19RPSysCoreController + 0x18) &
         0x800) == 0) {
        return;
    }
    if (arg == 0) {
        if (fn_801C9764(pThis->mpUnk20) == 0) {
            return;
        }
    }
    fn_801C9778(pThis->mpUnk20, 0);
    fn_801DB97C(pThis->mpUnk24, 5, 2);
    disableConnection__19RPSysCoreController();

    {
        s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0x36;
        u32 id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
    }
    {
        s32 speaker = RPSysPlayerMgr::instance()->getSpeakerFlag(-1);
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        const char* pName = lbl_803857F8 + 0x51;
        u32 id = pMgr->changeNameToIdRP(pName);
        if (((RPSndAudioMgrVt*)pMgr)->V43((u8*)pMgr + 0x928, id)) {
            pMgr->setRemote(speaker);
        }
    }

    pThis->mState = 5;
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
