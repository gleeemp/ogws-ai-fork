#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

#include <egg/math/eggVector.h>

#include <nw4r/lyt.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_803851F8[]; // Resource and pane names
extern char lbl_803C2110[];       // Virtual function table

/**
 * @brief Animation controller, as seen by this unit
 */
struct RPSysFrameCtrlView {
    u8 mPlayMode;    // offset 0x0, size 0x1
    u8 mFlags;       // offset 0x1, size 0x1
    s16 mIsEnabled;  // offset 0x2, size 0x2
    s16 mStartFrame; // offset 0x4, size 0x2
    s16 mEndFrame;   // offset 0x6, size 0x2
    s16 mLoopFrame;  // offset 0x8, size 0x2
    f32 mUpdateRate; // offset 0xC, size 0x4
    f32 mFrame;      // offset 0x10, size 0x4
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSysLytAnmObjView {
    u8 pad_00[0x4];           // offset 0x0, size 0x4
    RPSysFrameCtrlView mCtrl; // offset 0x4, size 0x14
};

/**
 * @brief Sub-object at 0x24 of the entry, holding the animation pointers
 */
struct UnkSub24 {
    u8 pad_00[0x48];  // offset 0x0, size 0x48
    RPSysLytAnmObj* mpAnmObj[5]; // offset 0x48, size 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80384FE0 {
    // total size: 0x10C
    void** ppVtbl;                // offset 0x0, size 0x4
    u8 pad_04[0x4];               // offset 0x4, size 0x4
    u8 field_0x08;                // offset 0x8, size 0x1
    u8 pad_09[0x3];               // offset 0x9, size 0x3
    s32 field_0x0C[6];            // offset 0xC, size 0x18
    s32 field_0x24[4];            // offset 0x24, size 0x10
    s32 field_0x34[4];            // offset 0x34, size 0x10
    RPSysLayout* mpLayout;        // offset 0x44, size 0x4
    RPSysLytAnmObj* mpAnmObj[49]; // offset 0x48, size 0xC4
};

// Declarations of functions defined in other units
extern "C" void fn_801C4074(Unk80384FE0* pEntry, u8 field);
extern "C" void fn_801DAD24(Unk80384FE0* pEntry, s32 idx, s32 value);
extern "C" void fn_801DB1D8(Unk80384FE0* pEntry, s32 idx, s32 sel);
extern "C" void fn_801DB35C(Unk80384FE0* pEntry);

/**
 * @brief Restarts one of the button animations on its pane
 *
 * @param pEntry Entry
 * @param idx Button index
 * @param sel Animation of the button to play
 */
extern "C" void fn_801DB1D8(Unk80384FE0* pEntry, s32 idx, s32 sel) {
    nw4r::lyt::Pane* pPane = NULL;
    RPSysLytAnmObj* pAnmObj;
    RPSysLytAnmObjView* pAnmObjView;
    s32 anmIdx[2];

    if (pEntry->field_0x08 != 0) {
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

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[anmIdx[1]], pPane, true);

    pAnmObj = pEntry->mpAnmObj[anmIdx[sel]];
    RPSysLayout::forceBindAnmObjToPane(pAnmObj, pPane, true);

    pAnmObjView = (RPSysLytAnmObjView*)pAnmObj;
    pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
    pAnmObjView->mCtrl.mFlags = 0;
    pAnmObjView->mCtrl.mIsEnabled = 1;
}

/**
 * @brief Binds the background and Rimocon scene animations to their panes
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DB35C(Unk80384FE0* pEntry) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObjView* pAnmObjView;

    // Player background
    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x3EA);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[22], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[22], pPane, true);

    // Rimocon background
    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x3F8);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[22], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[22], pPane, true);

    // Second scene
    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x407);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[23], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[23], pPane, true);

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[22];
    pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
    pAnmObjView->mCtrl.mFlags = 0;
    pAnmObjView->mCtrl.mIsEnabled = 1;
    pEntry->mpAnmObj[22]->stop();

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[23];
    pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
    pAnmObjView->mCtrl.mFlags = 0;
    pAnmObjView->mCtrl.mIsEnabled = 1;
    pEntry->mpAnmObj[23]->stop();
}

/**
 * @brief Gets the animation object of this entry that drives the Rimocon
 *
 * @param pEntry Entry
 */
extern "C" int fn_801DB49C(Unk80384FE0* pEntry) {
    RPSysLytAnmObjView* pAnmObjView;

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[22];

    switch (pAnmObjView->mCtrl.mIsEnabled) {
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
extern "C" void fn_801DB4BC(Unk80384FE0* pEntry, u8 open) {
    RPSysLytAnmObj* pInAnmObj;
    RPSysLytAnmObj* pOutAnmObj;
    RPSysLytAnmObjView* pAnmObjView;

    fn_801DB35C(pEntry);

    if (open != 0) {
        pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[22];
        pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
        pAnmObjView->mCtrl.mFlags = 0;
        pAnmObjView->mCtrl.mIsEnabled = 1;
        pEntry->mpAnmObj[22]->setRate(1.0f);

        pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[23];
        pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
        pAnmObjView->mCtrl.mFlags = 0;
        pAnmObjView->mCtrl.mIsEnabled = 1;
        pEntry->mpAnmObj[23]->setRate(1.0f);
    } else {
        pInAnmObj = pEntry->mpAnmObj[22];
        pInAnmObj->play((s16)(pInAnmObj->getFrameMax() - 1.0f));
        pEntry->mpAnmObj[22]->setRate(-1.0f);

        pOutAnmObj = pEntry->mpAnmObj[23];
        pOutAnmObj->play((s16)(pOutAnmObj->getFrameMax() - 1.0f));
        pEntry->mpAnmObj[23]->setRate(-1.0f);
    }
}

/**
 * @brief Opens or closes the Rimocon scene of this entry
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DB5E4(Unk80384FE0* pEntry) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObj* pAnmObj;
    RPSysLytAnmObjView* pAnmObjView;

    // TODO(vibe) The object at 0xC holds six per-player state values
    pEntry->field_0x0C[4] = 0;

    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x1E0);

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[6], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[12], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[32], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pEntry->mpAnmObj[32], pPane, true);

    pAnmObj = pEntry->mpAnmObj[32];
    pAnmObjView = (RPSysLytAnmObjView*)pAnmObj;

    if (pAnmObjView->mCtrl.mFrame > 0.0f) {
        pAnmObj->play(-1);
    } else {
        pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
        pAnmObjView->mCtrl.mFlags = 0;
        pAnmObjView->mCtrl.mIsEnabled = 1;
    }
}

/**
 * @brief Tests whether the animations around the Rimocon are all finished
 *
 * @param pEntry Entry
 */
extern "C" bool fn_801DB6CC(Unk80384FE0* pEntry) {
    RPSysLytAnmObjView* pAnmObjView;
    UnkSub24* pSub = (UnkSub24*)((u8*)pEntry + 0x24);

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[8];
    if (pAnmObjView->mCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObjView = (RPSysLytAnmObjView*)pSub->mpAnmObj[0];
    if (pAnmObjView->mCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObjView = (RPSysLytAnmObjView*)pSub->mpAnmObj[1];
    if (pAnmObjView->mCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObjView = (RPSysLytAnmObjView*)pSub->mpAnmObj[2];
    if (pAnmObjView->mCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObjView = (RPSysLytAnmObjView*)pSub->mpAnmObj[3];
    if (pAnmObjView->mCtrl.mIsEnabled == 1) {
        return false;
    }

    pAnmObjView = (RPSysLytAnmObjView*)pSub->mpAnmObj[4];
    if (pAnmObjView->mCtrl.mIsEnabled == 1) {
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
extern "C" nw4r::lyt::Pane* fn_801DB768(Unk80384FE0* pEntry, s32 idx) {
    nw4r::lyt::Pane* pPane = NULL;

    if (idx >= 0 && idx < 6) {
        if (pEntry->field_0x08 != 0) {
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
extern "C" bool fn_801DB854(Unk80384FE0* pEntry, s32 idx,
                            const EGG::Vector2f& rPos) {
    nw4r::lyt::Pane* pPane;

    if (idx >= 0 && idx < 6) {
        pPane = NULL;

        if (pEntry->field_0x08 != 0) {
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
extern "C" int fn_801DBBA4(Unk80384FE0* pEntry) {
    if (((RPSysLytAnmObjView*)pEntry->mpAnmObj[0])->mCtrl.mIsEnabled == 1 ||
        ((RPSysLytAnmObjView*)pEntry->mpAnmObj[1])->mCtrl.mIsEnabled == 1) {
        return 1;
    }

    return 0;
}

/**
 * @brief Binds the button animations of this entry to the Rimocon pane
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBBD4(Unk80384FE0* pEntry) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObjView* pAnmObjView;

    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x413);

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[1], pPane, false);

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[1];
    pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
    pAnmObjView->mCtrl.mFlags = 0;
    pAnmObjView->mCtrl.mIsEnabled = 1;
}

/**
 * @brief Sets one of the stored Rimocon states of this entry
 *
 * @param pEntry Entry
 * @param idx State index
 * @param value New state
 */
extern "C" void fn_801DBC84(Unk80384FE0* pEntry, s32 idx, s32 value) {
    pEntry->field_0x34[idx] = value;
}

/**
 * @brief Sets the messages of the Rimocon menu textboxes
 *
 * @param pEntry Entry
 * @param pMessage Message holder
 */
extern "C" void fn_801DBC94(Unk80384FE0* pEntry, RPSysMessage* pMessage) {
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
extern "C" void fn_801DBE64(Unk80384FE0* pEntry) {
    pEntry->mpLayout->draw();
}

/**
 * @brief Updates the Rimocon animations whose state changed and the layout
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBE6C(Unk80384FE0* pEntry) {
    s32 idx;
    u8* p;
    RPSysLytAnmObjView* pAnmObjView;

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[22];

    if (pAnmObjView->mCtrl.mIsEnabled != 1) {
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
extern "C" Unk80384FE0* fn_801DC224(Unk80384FE0* pEntry, u8 field) {
    s32 idx;

    fn_801C4074(pEntry, field);

    pEntry->field_0x08 = field;
    pEntry->ppVtbl = (void**)lbl_803C2110;

    for (idx = 0; idx < 6; idx++) {
        pEntry->field_0x0C[idx] = 3;
    }

    for (idx = 0; idx < 4; idx++) {
        pEntry->field_0x24[idx] = -1;
        pEntry->field_0x34[idx] = 0;
    }

    pEntry->mpLayout = NULL;

    for (idx = 0; idx < 49; idx++) {
        pEntry->mpAnmObj[idx] = NULL;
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
extern "C" void fn_801DB97C(Unk80384FE0* pEntry, s32 idx, s32 value) {
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObjView* pAnmObjView;
    s32 anmIdx[3];

    if (idx < 0) {
        return;
    }
    if (idx >= 6) {
        return;
    }

    if (pEntry->field_0x0C[idx] == value) {
        return;
    }
    pEntry->field_0x0C[idx] = value;

    pPane = NULL;

    if (pEntry->field_0x08 != 0) {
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

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[anmIdx[0]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[anmIdx[1]], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[anmIdx[2]], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pEntry->mpAnmObj[anmIdx[value]], pPane, true);

    if (value < 2) {
        pEntry->mpAnmObj[anmIdx[value]]->play(-1);

        if (value == 0) {
            ((RPSysLytAnmObjView*)pEntry->mpAnmObj[anmIdx[value]])
                ->mCtrl.mUpdateRate = -1.0f;
        } else if (value == 1) {
            ((RPSysLytAnmObjView*)pEntry->mpAnmObj[anmIdx[value]])
                ->mCtrl.mUpdateRate = 1.0f;
        }
    } else {
        pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[anmIdx[value]];
        pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
        pAnmObjView->mCtrl.mFlags = 0;
        pAnmObjView->mCtrl.mIsEnabled = 1;
    }
}

/**
 * @brief Resets the Rimocon entry to its initial state
 *
 * @param pEntry Entry
 */
extern "C" void fn_801DBF08(Unk80384FE0* pEntry) {
    s32 idx;
    nw4r::lyt::Pane* pPane;
    RPSysLytAnmObjView* pAnmObjView;

    for (idx = 0; idx < 6; idx++) {
        pEntry->field_0x0C[idx] = 3;
    }

    for (idx = 0; idx < 4; idx++) {
        pEntry->field_0x24[idx] = -1;
        pEntry->field_0x34[idx] = 0;
    }

    pEntry->mpLayout->unbindAllAnmObj();

    pEntry->mpLayout->findPane(lbl_803851F8 + 0x49C)->SetVisible(pEntry->field_0x08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4A7)->SetVisible(pEntry->field_0x08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4B2)->SetVisible(pEntry->field_0x08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4BD)->SetVisible(pEntry->field_0x08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4C8)->SetVisible(!pEntry->field_0x08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x4D3)->SetVisible(!pEntry->field_0x08);
    pEntry->mpLayout->findPane(lbl_803851F8 + 0x413)->SetVisible(!pEntry->field_0x08);

    pPane = pEntry->mpLayout->findPane(lbl_803851F8 + 0x413);

    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pEntry->mpAnmObj[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pEntry->mpAnmObj[0], pPane, true);

    pAnmObjView = (RPSysLytAnmObjView*)pEntry->mpAnmObj[0];
    pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
    pAnmObjView->mCtrl.mFlags = 0;
    pAnmObjView->mCtrl.mIsEnabled = 1;

    for (idx = 0; idx < 6; idx++) {
        fn_801DB97C(pEntry, idx, 0);
    }

    fn_801DB35C(pEntry);
}

extern "C" {
extern void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor,
                                                       void* pFile,
                                                       const char* pName);
extern void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern u8* spInstance__17RPSysProjectLocal;
}

/**
 * @brief Loads the rimocon entry layout and its animation objects
 */
extern "C" void fn_801DC110(Unk80384FE0* pEntry, void* pArchive) {
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile;

    if (*(s32*)(spInstance__17RPSysProjectLocal + 0xC) == 1) {
        pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
            pArchive, lbl_803851F8 + 0x4DE, NULL);
    } else {
        pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
            pArchive, lbl_803851F8 + 0x4F2, NULL);
    }

    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);

    pEntry->mpLayout = (RPSysLayout*)
        create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            NULL, pAccessor, lbl_803851F8 + 0x503);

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
        pEntry->mpAnmObj[i] =
            (RPSysLytAnmObj*)createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
                pEntry->mpLayout, NULL, pAccessor, names[i]);
    }
}
