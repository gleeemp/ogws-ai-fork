#include <types.h>

#include <decomp/decomp.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>

#include <cwchar>
#include <nw4r/lyt.h>
#include <nw4r/math/math_types.h>

extern "C" {
// Extern Functions
RPGrpScreen* fn_801CEFC4();

// Extern Data
extern u8 lbl_804C6948;
extern u8 lbl_804C6949;
extern u8 lbl_804C694A;
extern f32 lbl_803CAA30[2][2][4][2][2];
extern f32 lbl_803CAB30[4];
extern f32 lbl_804BE968[2];
extern f32 lbl_804BE970;
extern u8 lbl_804BF998;
extern s32 sTVMode__Q23EGG6Screen;
}

/**
 * @brief The bit each mark of a lane row is drawn at
 */
struct RPBowBitIndices {
    s32 mItems[10]; // at 0x0
};

/**
 * @brief The eleven numeral strings a lane row can show
 */
struct RPBowNumeralStrings {
    wchar_t* mpItems[11]; // at 0x0
};

/**
 * @brief The nine mark strings a lane row can show
 */
struct RPBowMarkStrings {
    wchar_t* mpItems[9]; // at 0x0
};

/**
 * @brief Labels the lane HUD cycles through
 *
 * The data at lbl_80393398: ten bit indices, then the eleven numeral strings
 * ("0" to "10"), then the nine mark strings. fn_80350278 copies each set to
 * its stack and picks one by index.
 */
struct RPBowNumeralTable {
    RPBowBitIndices mBitIndices;   // at 0x0
    RPBowNumeralStrings mNumerals; // at 0x28
    RPBowMarkStrings mMarks;       // at 0x54
};

extern "C" RPBowNumeralTable lbl_80393398;

/**
 * @brief One row of a lane layout: its layout, panes and text boxes
 *
 * Stride 0x40; eleven rows make one lane (0x2C0), and four lanes are drawn.
 */
struct RPBowLaneRow {
    RPSysLayout* mpLayout;          // at 0x0
    nw4r::lyt::Pane* mpPane;         // at 0x4
    nw4r::lyt::Pane* mpUnk8;         // at 0x8
    f32 mUnkC;                      // at 0xC
    f32 mUnk10;                     // at 0x10
    RPSysLytTextBox* mpTextBoxes[3]; // at 0x14
    RPSysLytTextBox* mpTextBox;      // at 0x20
    nw4r::lyt::Pane* mpPanes[3];     // at 0x24
    nw4r::lyt::Pane* mpUnkPanes[3];  // at 0x30
    u8 mAlpha;                      // at 0x3C
    u8 unk3D[0x40 - 0x3D];           // at 0x3D
};

/**
 * @brief Manager of the lanes of the bowling scene
 */
struct RPBowLaneManager {
    u8 unk00[0x4];                      // at 0x0
    u8 mUnk04;                          // at 0x4
    u8 unk05[0x10 - 0x5];                // at 0x5
    RPSysLayout* mpLayout;              // at 0x10
    RPBowLaneRow mRows[4][11];           // at 0x14
    nw4r::lyt::Pane* mpRowPanes[10];     // at 0xB14
    nw4r::lyt::Pane* mpUnkB3C;           // at 0xB3C
    RPSysLytTextBox* mpRowTextBoxes[10]; // at 0xB40
    RPSysLytTextBox* mpUnkB68;           // at 0xB68
    RPSysLytPicture* mpPictures[4];      // at 0xB6C
    RPSysMessage* mpMessage;             // at 0xB7C
    RPSysKokeshiIcon* mpIcons[4];        // at 0xB80
    nw4r::lyt::Pane* mpPanes[4];         // at 0xB90
    s32 mUnkBA0;                        // at 0xBA0
    s32 mSlotCount;                     // at 0xBA4
    s32 mRowCount;                      // at 0xBA8
    f32 mUnkBAC;                        // at 0xBAC
    f32 mUnkBB0;                        // at 0xBB0
    f32 mUnkBB4;                        // at 0xBB4
    nw4r::lyt::Pane* mpUnkBB8;           // at 0xBB8
    nw4r::lyt::Pane* mpUnkBBC;           // at 0xBBC
    f32 mUnkBC0;                        // at 0xBC0
    f32 mUnkBC4;                        // at 0xBC4
    f32 mUnkBC8;                        // at 0xBC8
    s32 mUnkBCC;                        // at 0xBCC
};

/**
 * @brief Draws the Kokeshi icons of the lane manager
 *
 * @param pMgr Lane manager to draw
 */
extern "C" void fn_803501D8(RPBowLaneManager* pMgr) {
    pMgr->mpLayout->draw();

    for (int i = 0; i < pMgr->mRowCount; i++) {
        GXColor color = {
            lbl_804C6948, lbl_804C6949, lbl_804C694A,
            *reinterpret_cast<u8*>(reinterpret_cast<u8*>(pMgr->mpPanes[i]) + 0xB5)};
        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pMgr->mpPanes[i],
                                     pMgr->mpIcons[i], color);
    }
}

/**
 * @brief Counts the set bits among the first @p count bits of @p pBits
 *
 * Thirty bits per word, as the lane mark bit sets store them.
 */
static DECOMP_INLINE s32 countMarkBits(const u32* pBits, s32 count) {
    s32 marked = 0;
    for (s32 i = 0; i < count; i++) {
        if (pBits[i / 30] & (1u << (i % 30))) {
            marked++;
        }
    }
    return marked;
}

/**
 * @brief Whether the bits of one player's marks form a run the row shows as marks
 *
 * The bit indices map the 30 mark bits onto the HUD's seven mark slots; a slot
 * that starts a run and is not followed by one, with another mark two or more
 * slots later, makes the row draw marks instead of a numeral.
 *
 * @param pPlayer Player marks to test
 */
static DECOMP_INLINE bool hasMarkRun(const RPBowPlayerMarks* pPlayer) {
    RPBowBitIndices bitIndices = lbl_80393398.mBitIndices;
    u32 mask = 0;
    for (s32 j = 0; j < pPlayer->mCount; j++) {
        if (pPlayer->mBits[j / 30] & (1u << (j % 30))) {
            mask |= 1u << bitIndices.mItems[j];
        }
    }
    for (s32 j = 0; j < 5; j++) {
        if ((mask & (1u << j)) && !(mask & (1u << (j + 1)))) {
            for (s32 k = j + 2; k < 7; k++) {
                if (mask & (1u << k)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// TODO(fork): 90.38% registers: what is left is the lane loop, where retail
// keeps six bases and counters (the manager, the row base, the marks base, the
// offset pointer, the lane and the slot) in stack slots and so has a 0x1A0
// frame against our 0x170, and the row position's VEC2, which retail stores to
// the stack and copies word-wise into the VEC3 SetTranslate builds while we
// store the components straight to the pane. Measured and no better: the VEC2
// as a named local assigned per branch (304 differing), one local shared by both
// branches (321), the row reached by subscript or reference (310/303), pState
// and pOffset const (fewer differing instructions, lower percent), both flags as
// BOOL (unchanged).
/**
 * @brief Updates the lane HUD of the bowling scene
 *
 * @param pMgr Lane manager
 * @param pState Scene state
 */
extern "C" void fn_80350278(RPBowLaneManager* pMgr, RPBowSceneState* pState) {
    s32 laneCount = pState->unk04;
    s32 wide = sTVMode__Q23EGG6Screen != 0;

    pMgr->mRowCount = laneCount;

    // Position of this lane count, style and mode, as an x/y pair
    f32* pTable = lbl_803CAA30[wide][pState->unk34][laneCount - 1][pState->unkC1C];
    nw4r::math::VEC2 pos;
    pos.x = pTable[0];
    pos.y = pTable[1];

    if (wide && pState->unkC5C != 0) {
        if (laneCount == 4) {
            pos.y = lbl_804BE970;
        }
        if (laneCount == 3) {
            pos.y = 0.0f;
        }
    }

    if (pState->unk34 == 0 && pState->unkC1C != 0 && pState->unk38 - 2 >= 7) {
        pos.x += lbl_804BE968[wide];
    }

    bool reverse = pState->unkC1C != 0 && pState->unk34 == 0;
    int frame = -pState->unkC34;

    pMgr->mpLayout->reverseAnmHDirection(reverse);

    if ((pMgr->mUnkBCC == 0 || pMgr->mUnkBCC == 3) && pMgr->mUnk04 != 0) {
        pMgr->mpLayout->startDynAnmIn(frame);
        for (s32 lane = 0; lane < 4; lane++) {
            for (s32 row = 0; row < 11; row++) {
                pMgr->mRows[lane][row].mpLayout->startDynAnmIn(frame);
                pMgr->mRows[lane][row].mpLayout->reverseAnmHDirection(reverse);
            }
        }
        pMgr->mUnkBCC = 1;
    }

    if ((pMgr->mUnkBCC == 1 || pMgr->mUnkBCC == 2) && pMgr->mUnk04 == 0) {
        pMgr->mpLayout->startDynAnmOut(frame);
        for (s32 lane = 0; lane < 4; lane++) {
            for (s32 row = 0; row < 11; row++) {
                pMgr->mRows[lane][row].mpLayout->startDynAnmOut(frame);
                pMgr->mRows[lane][row].mpLayout->reverseAnmHDirection(reverse);
            }
        }
        pMgr->mUnkBCC = 3;
    }

    if (pMgr->mUnkBCC == 1 && pMgr->mpLayout->isFinishedDynAnmIn()) {
        pMgr->mUnkBCC = 2;
    }
    if (pMgr->mUnkBCC == 3 && pMgr->mpLayout->isFinishedDynAnmOut()) {
        pMgr->mUnkBCC = 0;
    }

    RPBowNumeralStrings numerals = lbl_80393398.mNumerals;
    RPBowMarkStrings marks = lbl_80393398.mMarks;

    if (pState->unk34 != 0) {
        pMgr->mUnkBA0 = 0;
        pMgr->mSlotCount = 10;
        for (s32 i = 0; i < 10; i++) {
            pMgr->mpRowPanes[i]->SetVisible(true);
            pMgr->mpRowTextBoxes[i]->setText(numerals.mpItems[i + 1], 0);
        }
        pMgr->mpUnkB3C->SetVisible(false);
    } else {
        pMgr->mUnkBA0 = pState->unk38 - 2;
        if (pMgr->mUnkBA0 < 0) {
            pMgr->mUnkBA0 = 0;
        }
        if (pMgr->mUnkBA0 >= 7) {
            pMgr->mUnkBA0 = 7;
        }
        pMgr->mSlotCount = 3;
        for (s32 i = 0; i < 10; i++) {
            pMgr->mpRowPanes[i]->SetVisible(false);
        }
        pMgr->mpUnkB3C->SetVisible(false);
        for (s32 i = 0; i < 3; i++) {
            s32 row = i;
            if (pMgr->mUnkBA0 + row == 9) {
                row = 10;
            }
            pMgr->mpRowPanes[row]->SetVisible(true);
            pMgr->mpRowTextBoxes[row]->setText(
                numerals.mpItems[pMgr->mUnkBA0 + i + 1], 0);
        }
    }

    for (s32 i = 0; i < 4; i++) {
        if (i < pMgr->mRowCount) {
            pMgr->mpPictures[i]->SetVisible(true);
            pMgr->mpPictures[i]->applyPlayerColor(i);
        } else {
            pMgr->mpPictures[i]->SetVisible(false);
        }
    }

    pMgr->mpUnkBBC->SetTranslate(pos);
    pMgr->mpLayout->calc();

    // f32 offset pair of this TV mode
    f32* pOffset = &lbl_803CAB30[wide * 2];

    for (s32 lane = 0; lane < pMgr->mRowCount; lane++) {
        for (s32 slot = 0; slot < pMgr->mSlotCount; slot++) {
            s32 rowIndex = slot;
            if (pMgr->mSlotCount == 3 && pMgr->mUnkBA0 + rowIndex == 9) {
                rowIndex = 10;
            }

            RPBowLaneRow* pRow = &pMgr->mRows[lane][rowIndex];

            if (pState->unk34 == 0) {
                nw4r::math::VEC2 rowPos(pOffset[0] + pRow->mUnkC + pos.x,
                                        pOffset[1] + pRow->mUnk10 + pos.y);
                pRow->mpUnk8->SetTranslate(rowPos);
            } else {
                nw4r::math::VEC2 rowPos(pOffset[0] + pRow->mUnkC + pos.x,
                                        pMgr->mUnkBC0 + pRow->mUnk10 + pos.y);
                pRow->mpUnk8->SetTranslate(rowPos);
                pMgr->mUnkBC8 = pMgr->mUnkBC4 + pOffset[1];
            }

            RPBowLaneMarks* pLaneMarks = &pState->mMarks[lane][pMgr->mUnkBA0 + slot];

            s32 entryCount = 2;
            if (rowIndex >= 9) {
                entryCount = 3;
            }
            bool first = true;

            for (s32 i = 0; i < entryCount; i++) {
                RPBowPlayerMarks* pPlayer = &pLaneMarks->mPlayers[i];
                if (pLaneMarks->mFlags[i] != 0) {
                    s32 marked = countMarkBits(pPlayer->mBits, pPlayer->mCount);
                    if (marked == 0) {
                        if (first) {
                            if (pRow->mpUnkPanes[i] != NULL) {
                                pRow->mpUnkPanes[i]->SetVisible(false);
                            }
                            if (pRow->mpPanes[i] != NULL) {
                                pRow->mpPanes[i]->SetVisible(true);
                            }
                            pRow->mpTextBoxes[i]->SetVisible(false);
                        } else {
                            if (pRow->mpUnkPanes[i] != NULL) {
                                pRow->mpUnkPanes[i]->SetVisible(true);
                            }
                            if (pRow->mpPanes[i] != NULL) {
                                pRow->mpPanes[i]->SetVisible(false);
                            }
                            pRow->mpTextBoxes[i]->SetVisible(false);
                        }
                        first = true;
                        continue;
                    }

                    s32 diff;
                    if (first) {
                        diff = pPlayer->mCount -
                               countMarkBits(pPlayer->mBits, pPlayer->mCount);
                    } else {
                        diff = countMarkBits((pPlayer - 1)->mBits,
                                             (pPlayer - 1)->mCount) -
                               countMarkBits(pPlayer->mBits, pPlayer->mCount);
                    }

                    if (pRow->mpUnkPanes[i] != NULL) {
                        pRow->mpUnkPanes[i]->SetVisible(false);
                    }
                    if (pRow->mpPanes[i] != NULL) {
                        pRow->mpPanes[i]->SetVisible(false);
                    }
                    pRow->mpTextBoxes[i]->SetVisible(true);

                    if (diff == 0) {
                        if (first) {
                            pRow->mpTextBoxes[i]->setMessage(pMgr->mpMessage, 0x65A6, 0, 0);
                        } else {
                            pRow->mpTextBoxes[i]->setText(L"-", 0);
                        }
                    } else {
                        bool showMarks = false;
                        if (lbl_804BF998 != 0) {
                            showMarks = true;
                        } else if ((pPlayer->mBits[0] & 1) != 0) {
                            showMarks = false;
                        } else {
                            showMarks = hasMarkRun(pPlayer);
                        }
                        if (showMarks && first) {
                            pRow->mpTextBoxes[i]->setText(marks.mpItems[diff - 1], 0);
                        } else {
                            pRow->mpTextBoxes[i]->setText(numerals.mpItems[diff], 0);
                        }
                    }
                    first = !first;
                } else {
                    if (pRow->mpUnkPanes[i] != NULL) {
                        pRow->mpUnkPanes[i]->SetVisible(false);
                    }
                    if (pRow->mpPanes[i] != NULL) {
                        pRow->mpPanes[i]->SetVisible(false);
                    }
                    pRow->mpTextBoxes[i]->SetVisible(false);
                }
            }

            if (pLaneMarks->mHasSplit != 0) {
                wchar_t buf[0x20];
                std::swprintf(buf, 0x20, L"%d", pLaneMarks->mScore);
                pRow->mpTextBox->setText(buf, 0);
                pRow->mpTextBox->SetVisible(true);
            } else {
                pRow->mpTextBox->SetVisible(false);
            }
            pRow->mpLayout->calc();
        }
    }
}
