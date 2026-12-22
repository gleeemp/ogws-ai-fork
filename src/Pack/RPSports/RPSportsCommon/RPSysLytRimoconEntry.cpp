#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSysLytRimoconEntry.h>

#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <egg/math/eggVector.h>

#include <nw4r/lyt.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_803851F8[]; // Resource and pane names
extern char lbl_803C2110[];       // Virtual function table
extern char lbl_80384FE0[];       // Pane name tables

// Declarations of functions defined in other units
extern "C" void fn_801C4074(RPSysLytRimoconEntry* pEntry, u8 field);
extern "C" void fn_801DAD24(RPSysLytRimoconEntry* pEntry, s32 idx, s32 value);
extern "C" void fn_801DB1D8(RPSysLytRimoconEntry* pEntry, s32 idx, s32 sel);
extern "C" void fn_801DB35C(RPSysLytRimoconEntry* pEntry);

/**
 * @brief Restarts the four pane animations of one Rimocon button
 *
 * @param pEntry Entry
 * @param idx Button index
 * @param value Animation of the button to play
 */
// TODO(fork): 79.09% scheduling: pane-name tables are read through the
// rodata blob offsets; the compiler copies and the loop schedules differ.
// Ours saves one general register more than retail (_savegpr_17 against
// _savegpr_18) and passes a stack local where retail passes
// &lbl_80384FE0+0x178.
extern "C" void fn_801DAD24(RPSysLytRimoconEntry* pEntry, s32 idx, s32 value) {
    nw4r::lyt::Pane* pPane = NULL;
    nw4r::lyt::Pane* pPanes[4] = {NULL, NULL, NULL, NULL};
    RPSysLytAnmObj* pAnmObj;
    s32 anmIdx[2];

    s32 channel =
        EGG::CoreControllerMgr::instance()->getNthController(idx)
            ->getChannelID();
    if (channel < 0) {
        channel = 0;
    }

    if (pEntry->mUnk08 != 0) {
        const char* pNames[4] = {
            *(const char**)(lbl_80384FE0 + 0x178),
            *(const char**)(lbl_80384FE0 + 0x17C),
            *(const char**)(lbl_80384FE0 + 0x180),
            *(const char**)(lbl_80384FE0 + 0x184),
        };

        pPane = pEntry->mpLayout->findPane(pNames[idx]);

        const char* pNames2[16] = {
            *(const char**)(lbl_80384FE0 + 0x188),
            *(const char**)(lbl_80384FE0 + 0x18C),
            *(const char**)(lbl_80384FE0 + 0x190),
            *(const char**)(lbl_80384FE0 + 0x194),
            *(const char**)(lbl_80384FE0 + 0x198),
            *(const char**)(lbl_80384FE0 + 0x19C),
            *(const char**)(lbl_80384FE0 + 0x1A0),
            *(const char**)(lbl_80384FE0 + 0x1A4),
            *(const char**)(lbl_80384FE0 + 0x1A8),
            *(const char**)(lbl_80384FE0 + 0x1AC),
            *(const char**)(lbl_80384FE0 + 0x1B0),
            *(const char**)(lbl_80384FE0 + 0x1B4),
            *(const char**)(lbl_80384FE0 + 0x1B8),
            *(const char**)(lbl_80384FE0 + 0x1BC),
            *(const char**)(lbl_80384FE0 + 0x1C0),
            *(const char**)(lbl_80384FE0 + 0x1C4),
        };

        for (s32 i = 0; i < 4; i++) {
            pPanes[i] =
                pEntry->mpLayout->findPane(pNames2[idx * 4 + i]);
        }
    } else {
        const char* pNames[4] = {
            *(const char**)(lbl_80384FE0 + 0x1C8),
            *(const char**)(lbl_80384FE0 + 0x1CC),
            *(const char**)(lbl_80384FE0 + 0x1D0),
            *(const char**)(lbl_80384FE0 + 0x1D4),
        };

        if (pNames[idx] != NULL) {
            pPane = pEntry->mpLayout->findPane(pNames[idx]);
        }

        const char* pNames2[16] = {
            *(const char**)(lbl_80384FE0 + 0x1D8),
            *(const char**)(lbl_80384FE0 + 0x1DC),
            *(const char**)(lbl_80384FE0 + 0x1E0),
            *(const char**)(lbl_80384FE0 + 0x1E4),
            *(const char**)(lbl_80384FE0 + 0x1E8),
            *(const char**)(lbl_80384FE0 + 0x1EC),
            *(const char**)(lbl_80384FE0 + 0x1F0),
            *(const char**)(lbl_80384FE0 + 0x1F4),
            *(const char**)(lbl_80384FE0 + 0x1F8),
            *(const char**)(lbl_80384FE0 + 0x1FC),
            *(const char**)(lbl_80384FE0 + 0x200),
            *(const char**)(lbl_80384FE0 + 0x204),
            *(const char**)(lbl_80384FE0 + 0x208),
            *(const char**)(lbl_80384FE0 + 0x20C),
            *(const char**)(lbl_80384FE0 + 0x210),
            *(const char**)(lbl_80384FE0 + 0x214),
        };

        if (pNames2[idx * 4] != NULL) {
            for (s32 i = 0; i < 4; i++) {
                pPanes[i] =
                    pEntry->mpLayout->findPane(pNames2[idx * 4 + i]);
            }
        }
    }

    if (pPane != NULL) {
        anmIdx[0] = idx + 24;
        anmIdx[1] = idx + 28;

        RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[0]],
                                        pPane, true);
        RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[1]],
                                        pPane, true);
        RPSysLayout::forceBindAnmObjToPane(
            pEntry->mpAnmObjs[anmIdx[value]], pPane, true);

        pAnmObj = pEntry->mpAnmObjs[anmIdx[value]];
        pAnmObj->mFrameCtrl.restart();
    }

    if (pPanes[0] != NULL) {
        for (s32 i = 0; i < 4; i++) {
            RPSysLayout::unbindAnmObjToPane(
                pEntry->mpAnmObjs[idx * 4 + 33 + i], pPanes[i], true);
            RPSysLayout::forceBindAnmObjToPane(
                pEntry->mpAnmObjs[idx * 4 + 33 + i], pPanes[i], true);
        }

        if (value == 1) {
            pAnmObj = pEntry->mpAnmObjs[idx * 4 + 33 + channel];
            pAnmObj->mFrameCtrl.restart();
        } else {
            for (s32 i = 0; i < 4; i++) {
                pAnmObj = pEntry->mpAnmObjs[idx * 4 + 33 + i];
                pAnmObj->mFrameCtrl.restart();
                pEntry->mpAnmObjs[idx * 4 + 33 + i]->stop();
            }
        }
    }
}

/**
 * @brief Restarts one of the button animations on its pane
 *
 * @param pEntry Entry
 * @param idx Button index
 * @param sel Animation of the button to play
 */
extern "C" void fn_801DB1D8(RPSysLytRimoconEntry* pEntry, s32 idx, s32 sel) {
    nw4r::lyt::Pane* pPane = NULL;
    RPSysLytAnmObj* pAnmObj;
    s32 anmIdx[2];

    if (pEntry->mUnk08 != 0) {
        const char* pNames[4] = {
            lbl_803851F8 + 0x270, // P_rimo_00
            lbl_803851F8 + 0x27A, // P_rimo_01
            lbl_803851F8 + 0x284, // P_rimo_02
            lbl_803851F8 + 0x28E, // P_rimo_03
        };

        if (pNames[idx] != NULL) {
            pPane = pEntry->mpLayout->findPane(pNames[idx]);
        }
    } else {
        const char* pNames[4] = {
            lbl_803851F8 + 0x298, // P_rimo_04
            lbl_803851F8 + 0x2A2, // P_rimo_05
            NULL,
            NULL,
        };

        if (pNames[idx] != NULL) {
            pPane = pEntry->mpLayout->findPane(pNames[idx]);
        }
    }

    if (pPane == NULL) {
        return;
    }

    anmIdx[0] = idx + 14;
    anmIdx[1] = idx + 18;

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[1]], pPane, true);

    pAnmObj = pEntry->mpAnmObjs[anmIdx[sel]];
    RPSysLayout::forceBindAnmObjToPane(pAnmObj, pPane, true);

    pAnmObj->mFrameCtrl.restart();
}

/**
 * @brief Binds the background and Rimocon scene animations to their panes
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DB35C(RPSysLytRimoconEntry* pEntry) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObj* pAnmObj;

    // Player background
    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x3EA);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[22], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObjs[22], pPane, true);

    // Rimocon background
    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x3F8);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[22], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObjs[22], pPane, true);

    // Second scene
    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x407);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[23], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObjs[23], pPane, true);

    pAnmObj = pEntry->mpAnmObjs[22];
    pAnmObj->mFrameCtrl.restart();
    pEntry->mpAnmObjs[22]->stop();

    pAnmObj = pEntry->mpAnmObjs[23];
    pAnmObj->mFrameCtrl.restart();
    pEntry->mpAnmObjs[23]->stop();
}

/**
 * @brief Gets the animation object of this entry that drives the Rimocon
 *
 * @param pEntry Entry
 */
extern "C" int fn_801DB49C(RPSysLytRimoconEntry* pEntry) {
    RPSysLytAnmObj* pAnmObj;

    pAnmObj = pEntry->mpAnmObjs[22];

    switch (pAnmObj->mFrameCtrl.mIsEnabled) {
    default:
        return 0;
    case 1:
        return 1;
    }
}

/**
 * @brief Plays the animations that open or close the Rimocon
 *
 * @param pEntry Entry
 * @param open Whether the Rimocon is opened
 */
extern "C" void fn_801DB4BC(RPSysLytRimoconEntry* pEntry, u8 open) {
    RPSysLytAnmObj* pInAnmObj;
    RPSysLytAnmObj* pOutAnmObj;
    RPSysLytAnmObj* pAnmObj;

    fn_801DB35C(pEntry);

    if (open != 0) {
        pAnmObj = pEntry->mpAnmObjs[22];
        pAnmObj->mFrameCtrl.restart();
        pEntry->mpAnmObjs[22]->setRate(1.0f);

        pAnmObj = pEntry->mpAnmObjs[23];
        pAnmObj->mFrameCtrl.restart();
        pEntry->mpAnmObjs[23]->setRate(1.0f);
    } else {
        pInAnmObj = pEntry->mpAnmObjs[22];
        pInAnmObj->play((s16)(pInAnmObj->getFrameMax() - 1.0f));
        pEntry->mpAnmObjs[22]->setRate(-1.0f);

        pOutAnmObj = pEntry->mpAnmObjs[23];
        pOutAnmObj->play((s16)(pOutAnmObj->getFrameMax() - 1.0f));
        pEntry->mpAnmObjs[23]->setRate(-1.0f);
    }
}

/**
 * @brief Opens or closes the Rimocon scene of this entry
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DB5E4(RPSysLytRimoconEntry* pEntry) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObj* pAnmObj;

    pEntry->mUnk0C[4] = 0;

    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x1E0);

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[6], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[12], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[32], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pEntry->mpAnmObjs[32], pPane, true);

    pAnmObj = pEntry->mpAnmObjs[32];

    if (pAnmObj->mFrameCtrl.mFrame > 0.0f) {
        pAnmObj->play(-1);
    } else {
        pAnmObj->mFrameCtrl.restart();
    }
}

/**
 * @brief Tests whether the animations around the Rimocon are all finished
 *
 * @param pEntry Entry
 */
extern "C" bool fn_801DB6CC(RPSysLytRimoconEntry* pEntry) {
    RPSysLytAnmObj* pAnmObj;

    pAnmObj = pEntry->mpAnmObjs[8];
    if (pAnmObj->mFrameCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObj = pEntry->mpAnmObjs[9];
    if (pAnmObj->mFrameCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObj = pEntry->mpAnmObjs[10];
    if (pAnmObj->mFrameCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObj = pEntry->mpAnmObjs[11];
    if (pAnmObj->mFrameCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObj = pEntry->mpAnmObjs[12];
    if (pAnmObj->mFrameCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObj = pEntry->mpAnmObjs[13];
    if (pAnmObj->mFrameCtrl.mIsEnabled == 1) {
        return false;
    }

    return true;
}

/**
 * @brief Finds the pane of one of the Rimocon buttons
 *
 * @param pEntry Entry
 * @param idx Button index
 */
extern "C" nw4r::lyt::Pane* fn_801DB768(RPSysLytRimoconEntry* pEntry, s32 idx) {
    nw4r::lyt::Pane* pPane = NULL;

    if (idx >= 0 && idx < 6) {
        if (pEntry->mUnk08 != 0) {
            const char* pNames[6] = {
                lbl_803851F8 + 0x210, // B_button_00
                lbl_803851F8 + 0x21C, // B_button_01
                lbl_803851F8 + 0x228, // B_button_02
                lbl_803851F8 + 0x234, // B_button_03
                lbl_803851F8 + 0x240, // B_button_06
                lbl_803851F8 + 0x24C, // B_button_07
            };

            if (pNames[idx] != NULL) {
                pPane = pEntry->mpLayout->findPane(pNames[idx]);
            }
        } else {
            const char* pNames[6] = {
                lbl_803851F8 + 0x258, // B_button_04
                lbl_803851F8 + 0x264, // B_button_05
                NULL,
                NULL,
                lbl_803851F8 + 0x240, // B_button_06
                lbl_803851F8 + 0x24C, // B_button_07
            };

            if (pNames[idx] != NULL) {
                pPane = pEntry->mpLayout->findPane(pNames[idx]);
            }
        }
    }

    return pPane;
}

/**
 * @brief Tests whether a position is inside one of the Rimocon buttons
 *
 * @param pEntry Entry
 * @param idx Button index
 * @param rPos Position to test
 */
extern "C" bool fn_801DB854(RPSysLytRimoconEntry* pEntry, s32 idx,
                            const EGG::Vector2f& rPos) {
    nw4r::lyt::Pane* pPane;

    if (idx >= 0 && idx < 6) {
        pPane = NULL;

        if (pEntry->mUnk08 != 0) {
            const char* pNames[6] = {
                lbl_803851F8 + 0x210, // B_button_00
                lbl_803851F8 + 0x21C, // B_button_01
                lbl_803851F8 + 0x228, // B_button_02
                lbl_803851F8 + 0x234, // B_button_03
                lbl_803851F8 + 0x240, // B_button_06
                lbl_803851F8 + 0x24C, // B_button_07
            };

            if (pNames[idx] != NULL) {
                pPane = pEntry->mpLayout->findPane(pNames[idx]);
            }
        } else {
            const char* pNames[6] = {
                lbl_803851F8 + 0x258, // B_button_04
                lbl_803851F8 + 0x264, // B_button_05
                NULL,
                NULL,
                lbl_803851F8 + 0x240, // B_button_06
                lbl_803851F8 + 0x24C, // B_button_07
            };

            if (pNames[idx] != NULL) {
                pPane = pEntry->mpLayout->findPane(pNames[idx]);
            }
        }

        if (pPane != NULL) {
            return pEntry->mpLayout->isInsideBounding(
                RPSysLayout::castToBounding(pPane), rPos);
        }
    }

    return false;
}

/**
 * @brief Tests whether either of the Rimocon button animations is playing
 *
 * @param pEntry Entry
 */
extern "C" int fn_801DBBA4(RPSysLytRimoconEntry* pEntry) {
    if (pEntry->mpAnmObjs[0]->mFrameCtrl.mIsEnabled == 1 ||
        pEntry->mpAnmObjs[1]->mFrameCtrl.mIsEnabled == 1) {
        return 1;
    }

    return 0;
}

/**
 * @brief Binds the button animations of this entry to the Rimocon pane
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBBD4(RPSysLytRimoconEntry* pEntry) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObj* pAnmObj;

    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x413);

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObjs[1], pPane, false);

    pAnmObj = pEntry->mpAnmObjs[1];
    pAnmObj->mFrameCtrl.restart();
}

/**
 * @brief Sets one of the stored Rimocon states of this entry
 *
 * @param pEntry Entry
 * @param idx State index
 * @param value New state
 */
extern "C" void fn_801DBC84(RPSysLytRimoconEntry* pEntry, s32 idx, s32 value) {
    pEntry->mUnk34[idx] = value;
}

/**
 * @brief Sets the messages of the Rimocon menu textboxes
 *
 * @param pEntry Entry
 * @param pMessage Message holder
 */
extern "C" void fn_801DBC94(RPSysLytRimoconEntry* pEntry, RPSysMessage* pMessage) {
    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x422)->setMessage(
        pMessage, 0x1F4, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x432)->setMessage(
        pMessage, 0x1FE, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x43C)->setMessage(
        pMessage, 0x1FF, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x446)->setMessage(
        pMessage, 0x208, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x450)->setMessage(
        pMessage, 0x209, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x45A)->setMessage(
        pMessage, 0x20A, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x464)->setMessage(
        pMessage, 0x20B, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x46E)->setMessage(
        pMessage, 0x212, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x478)->setMessage(
        pMessage, 0x213, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x482)->setMessage(
        pMessage, 0x21C, 0, 0);

    pEntry->mpLayout->findTextBox(lbl_803851F8 + 0x48F)->setMessage(
        pMessage, 0x21D, 0, 0);
}

/**
 * @brief Draws the layout of this entry
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBE64(RPSysLytRimoconEntry* pEntry) {
    pEntry->mpLayout->draw();
}

/**
 * @brief Updates the Rimocon animations whose state changed and the layout
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBE6C(RPSysLytRimoconEntry* pEntry) {
    s32 idx;
    u8* p;
    RPSysLytAnmObj* pAnmObj;

    pAnmObj = pEntry->mpAnmObjs[22];

    if (pAnmObj->mFrameCtrl.mIsEnabled != 1) {
        // TODO(fork): R4 kept: mUnk24[idx]/mUnk34[idx] compiles to these instructions
        // with the running base and the index in swapped registers (98.21%), so only
        // this walk puts them where retail has them.
        p = (u8*)pEntry;

        for (idx = 0; idx < 4; idx++, p += 4) {
            if (*(s32*)(p + 0x24) != *(s32*)(p + 0x34)) {
                *(s32*)(p + 0x24) = *(s32*)(p + 0x34);

                fn_801DB1D8(pEntry, idx, *(s32*)(p + 0x34));
                fn_801DAD24(pEntry, idx, *(s32*)(p + 0x34));
            }
        }
    }

    pEntry->mpLayout->calc();
}

/**
 * @brief Constructs an entry
 *
 * @param pEntry Entry
 * @param field Object at 0x8, passed on to the base constructor
 */
extern "C" RPSysLytRimoconEntry* fn_801DC224(RPSysLytRimoconEntry* pEntry, u8 field) {
    s32 idx;

    fn_801C4074(pEntry, field);

    pEntry->mUnk08 = field;
    pEntry->mpVTable = lbl_803C2110;

    for (idx = 0; idx < 6; idx++) {
        pEntry->mUnk0C[idx] = 3;
    }

    for (idx = 0; idx < 4; idx++) {
        pEntry->mUnk24[idx] = -1;
        pEntry->mUnk34[idx] = 0;
    }

    pEntry->mpLayout = NULL;

    for (idx = 0; idx < 49; idx++) {
        pEntry->mpAnmObjs[idx] = NULL;
    }

    return pEntry;
}

/**
 * @brief Plays the button animation selected for one Rimocon button
 *
 * @param pEntry Entry
 * @param idx Button index
 * @param value Animation of the button to play
 */
extern "C" void fn_801DB97C(RPSysLytRimoconEntry* pEntry, s32 idx, s32 value) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObj* pAnmObj;
    s32 anmIdx[3];

    if (idx < 0) {
        return;
    }
    if (idx >= 6) {
        return;
    }

    if (pEntry->mUnk0C[idx] == value) {
        return;
    }
    pEntry->mUnk0C[idx] = value;

    pPane = NULL;

    if (pEntry->mUnk08 != 0) {
        const char* pNames[6] = {
            lbl_803851F8 + 0x1B0,
            lbl_803851F8 + 0x1BC,
            lbl_803851F8 + 0x1C8,
            lbl_803851F8 + 0x1D4,
            lbl_803851F8 + 0x1E0,
            lbl_803851F8 + 0x1EC,
        };

        pPane = pEntry->mpLayout->findPane(pNames[idx]);
    } else {
        const char* pNames[6] = {
            lbl_803851F8 + 0x1F8,
            lbl_803851F8 + 0x204,
            NULL,
            NULL,
            lbl_803851F8 + 0x1E0,
            lbl_803851F8 + 0x1EC,
        };

        if (pNames[idx] != NULL) {
            pPane = pEntry->mpLayout->findPane(pNames[idx]);
        }
    }

    if (pPane == NULL) {
        return;
    }

    anmIdx[0] = idx + 2;
    anmIdx[1] = idx + 2;
    anmIdx[2] = idx + 8;

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[1]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[2]], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pEntry->mpAnmObjs[anmIdx[value]], pPane, true);

    if (value < 2) {
        pEntry->mpAnmObjs[anmIdx[value]]->play(-1);

        if (value == 0) {
            pEntry->mpAnmObjs[anmIdx[value]]->mFrameCtrl.mUpdateRate = -1.0f;
        } else if (value == 1) {
            pEntry->mpAnmObjs[anmIdx[value]]->mFrameCtrl.mUpdateRate = 1.0f;
        }
    } else {
        pAnmObj = pEntry->mpAnmObjs[anmIdx[value]];
        pAnmObj->mFrameCtrl.restart();
    }
}

/**
 * @brief Resets the Rimocon entry to its initial state
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBF08(RPSysLytRimoconEntry* pEntry) {
    s32 idx;
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObj* pAnmObj;

    for (idx = 0; idx < 6; idx++) {
        pEntry->mUnk0C[idx] = 3;
    }

    for (idx = 0; idx < 4; idx++) {
        pEntry->mUnk24[idx] = -1;
        pEntry->mUnk34[idx] = 0;
    }

    pEntry->mpLayout->unbindAllAnmObj();

    pEntry->mpLayout->findPane(lbl_803851F8 + 0x49C)->SetVisible(pEntry->mUnk08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4A7)->SetVisible(pEntry->mUnk08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4B2)->SetVisible(pEntry->mUnk08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4BD)->SetVisible(pEntry->mUnk08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4C8)->SetVisible(!pEntry->mUnk08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4D3)->SetVisible(!pEntry->mUnk08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x413)->SetVisible(!pEntry->mUnk08);

    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x413);

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObjs[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObjs[0], pPane, true);

    pAnmObj = pEntry->mpAnmObjs[0];
    pAnmObj->mFrameCtrl.restart();

    for (idx = 0; idx < 6; idx++) {
        fn_801DB97C(pEntry, idx, 0);
    }

    fn_801DB35C(pEntry);
}

/**
 * @brief Loads the rimocon entry layout and its animation objects
 */
extern "C" void fn_801DC110(RPSysLytRimoconEntry* pEntry, EGG::Archive* pArchive) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create();
    void* pFile;

    // The Party Pack ships this screen with its own archive
    if (RP_GET_INSTANCE(RPSysProjectLocal)->getPack() ==
        RPSysSceneCreator::EPackID_PartyPack) {
        pFile = RPSysResourceManager::GetFileFromArchive(
            pArchive, lbl_803851F8 + 0x4DE);
    } else {
        pFile = RPSysResourceManager::GetFileFromArchive(
            pArchive, lbl_803851F8 + 0x4F2);
    }

    pAccessor->mountArchive(pFile);

    pEntry->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_803851F8 + 0x503);

    const char* names[] = {
    "rimoconEntry_00_inScene_00.brlan",
    "rimoconEntry_00_outScene_00.brlan",
    "rimoconEntry_00_activeButton_00.brlan",
    "rimoconEntry_00_activeButton_00.brlan",
    "rimoconEntry_00_activeButton_00.brlan",
    "rimoconEntry_00_activeButton_00.brlan",
    "rimoconEntry_00_activeButton_00.brlan",
    "rimoconEntry_00_activeButton_00.brlan",
    "rimoconEntry_00_pushButton_00.brlan",
    "rimoconEntry_00_pushButton_00.brlan",
    "rimoconEntry_00_pushButton_00.brlan",
    "rimoconEntry_00_pushButton_00.brlan",
    "rimoconEntry_00_pushButton_00.brlan",
    "rimoconEntry_00_pushButton_00.brlan",
    "rimoconEntry_00_offRimocon_00.brlan",
    "rimoconEntry_00_offRimocon_00.brlan",
    "rimoconEntry_00_offRimocon_00.brlan",
    "rimoconEntry_00_offRimocon_00.brlan",
    "rimoconEntry_00_onRimocon_00.brlan",
    "rimoconEntry_00_onRimocon_00.brlan",
    "rimoconEntry_00_onRimocon_00.brlan",
    "rimoconEntry_00_onRimocon_00.brlan",
    "rimoconEntry_00_inoutScene2_00.brlan",
    "rimoconEntry_00_inoutRimoOn_00.brlan",
    "rimoconEntry_00_loopRimoOff_00.brlan",
    "rimoconEntry_00_loopRimoOff_00.brlan",
    "rimoconEntry_00_loopRimoOff_00.brlan",
    "rimoconEntry_00_loopRimoOff_00.brlan",
    "rimoconEntry_00_off_onRimo_00.brlan",
    "rimoconEntry_00_off_onRimo_00.brlan",
    "rimoconEntry_00_off_onRimo_00.brlan",
    "rimoconEntry_00_off_onRimo_00.brlan",
    "rimoconEntry_00_onOffButton_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    "rimoconEntry_00_off_onLamp_00.brlan",
    };

    for (s32 i = 0; i < 0x31; i++) {
        pEntry->mpAnmObjs[i] =
            pEntry->mpLayout->createAnmObj(NULL, pAccessor, names[i]);
    }
}
