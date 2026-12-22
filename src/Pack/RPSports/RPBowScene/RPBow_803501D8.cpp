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
extern f32 lbl_803CAA30[];
extern f32 lbl_803CAB30[];
extern f32 lbl_804BE968[];
extern f32 lbl_804BE970;
extern u8 lbl_804BF998;
extern s32 sTVMode__Q23EGG6Screen;
}

/**
 * @brief Labels the lane HUD cycles through
 *
 * The data at lbl_80393398: ten bit indices, then the eleven numeral strings
 * ("0" to "10"), then the nine mark strings. fn_80350278 copies the strings to
 * its stack and picks one by index.
 */
struct RPBowNumeralTable {
    s32 mBitIndices[10];     // at 0x0
    wchar_t* mpNumerals[11]; // at 0x28
    wchar_t* mpMarks[9];     // at 0x54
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

// TODO(fork): 66.54% registers: the logic follows the assembly, but the frame
// is 0x140 against 0x1A0 and the mark loop's temporaries are allocated
// differently, so the operand order and spills differ throughout.
/**
 * @brief Updates the lane HUD of the bowling scene
 *
 * @param pMgr Lane manager
 * @param pState Scene state
 */
extern "C" void fn_80350278(RPBowLaneManager* pMgr, RPBowSceneState* pState) {
    s32 laneCount = pState->unk04;
    u8 mode = pState->unkC1C;
    u8 style = pState->unk34;
    s32 wide = sTVMode__Q23EGG6Screen != 0;

    pMgr->mRowCount = laneCount;

    // Table entry of this lane count, style and mode, as a 2D offset
    s32 tableIndex = wide * 32 + style * 16 + (laneCount - 1) * 4 + mode * 2;
    f32 x = lbl_803CAA30[tableIndex];
    f32 y = lbl_803CAA30[tableIndex + 1];

    if (wide && pState->unkC5C != 0) {
        if (laneCount == 4) {
            y = lbl_804BE970;
        }
        if (laneCount == 3) {
            y = 0.0f;
        }
    }

    if (style == 0 && mode != 0 && pState->unk38 - 2 >= 7) {
        x += lbl_804BE968[wide];
    }

    s32 reverse = (mode != 0 && style == 0) ? 1 : 0;
    s16 frame = -pState->unkC34;

    pMgr->mpLayout->reverseAnmHDirection(reverse != 0);

    if ((pMgr->mUnkBCC == 0 || pMgr->mUnkBCC == 3) && pMgr->mUnk04 != 0) {
        pMgr->mpLayout->startDynAnmIn(frame);
        for (s32 lane = 0; lane < 4; lane++) {
            for (s32 row = 0; row < 11; row++) {
                RPBowLaneRow* pRow = &pMgr->mRows[lane][row];
                pRow->mpLayout->startDynAnmIn(frame);
                pRow->mpLayout->reverseAnmHDirection(reverse != 0);
            }
        }
        pMgr->mUnkBCC = 1;
    }

    if ((pMgr->mUnkBCC == 1 || pMgr->mUnkBCC == 2) && pMgr->mUnk04 == 0) {
        pMgr->mpLayout->startDynAnmOut(frame);
        for (s32 lane = 0; lane < 4; lane++) {
            for (s32 row = 0; row < 11; row++) {
                RPBowLaneRow* pRow = &pMgr->mRows[lane][row];
                pRow->mpLayout->startDynAnmOut(frame);
                pRow->mpLayout->reverseAnmHDirection(reverse != 0);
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

    wchar_t* pNumerals[11];
    wchar_t* pMarks[9];
    for (s32 i = 0; i < 11; i++) {
        pNumerals[i] = lbl_80393398.mpNumerals[i];
    }
    for (s32 i = 0; i < 9; i++) {
        pMarks[i] = lbl_80393398.mpMarks[i];
    }

    if (style != 0) {
        pMgr->mUnkBA0 = 0;
        pMgr->mSlotCount = 10;
        for (s32 i = 0; i < 10; i++) {
            pMgr->mpRowPanes[i]->SetVisible(true);
            pMgr->mpRowTextBoxes[i]->setText(pNumerals[i + 1], 0);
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
                pNumerals[pMgr->mUnkBA0 + i + 1], 0);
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

    pMgr->mpUnkBBC->SetTranslate(nw4r::math::VEC3(x, y, 0.0f));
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
            RPBowLaneMarks* pLaneMarks = &pState->mMarks[lane][pMgr->mUnkBA0 + slot];

            if (style == 0) {
                pRow->mpUnk8->SetTranslate(nw4r::math::VEC3(
                    pOffset[0] + pRow->mUnkC + x, pOffset[1] + pRow->mUnk10 + y,
                    0.0f));
            } else {
                pRow->mpUnk8->SetTranslate(nw4r::math::VEC3(
                    pOffset[0] + pRow->mUnkC + x,
                    pMgr->mUnkBC0 + pRow->mUnk10 + y, 0.0f));
                pMgr->mUnkBC8 = pMgr->mUnkBC4 + pOffset[1];
            }

            s32 entryCount = 2;
            if (rowIndex >= 9) {
                entryCount = 3;
            }
            bool first = true;

            for (s32 i = 0; i < entryCount; i++) {
                RPBowPlayerMarks* pPlayer = &pLaneMarks->mPlayers[i];
                RPSysLytTextBox* pTextBox = pRow->mpTextBoxes[i];
                nw4r::lyt::Pane* pPane = pRow->mpPanes[i];
                nw4r::lyt::Pane* pUnkPane = pRow->mpUnkPanes[i];

                if (pLaneMarks->mFlags[i] == 0) {
                    if (pUnkPane != NULL) {
                        pUnkPane->SetVisible(false);
                    }
                    if (pPane != NULL) {
                        pPane->SetVisible(false);
                    }
                    pTextBox->SetVisible(false);
                    continue;
                }

                s32 marked = countMarkBits(pPlayer->mBits, pPlayer->mCount);
                if (marked == 0) {
                    if (first) {
                        if (pUnkPane != NULL) {
                            pUnkPane->SetVisible(false);
                        }
                        if (pPane != NULL) {
                            pPane->SetVisible(true);
                        }
                        pTextBox->SetVisible(false);
                    } else {
                        if (pUnkPane != NULL) {
                            pUnkPane->SetVisible(true);
                        }
                        if (pPane != NULL) {
                            pPane->SetVisible(false);
                        }
                        pTextBox->SetVisible(false);
                    }
                    first = true;
                    continue;
                }

                s32 diff;
                if (first) {
                    diff = pPlayer->mCount -
                           countMarkBits(pPlayer->mBits, pPlayer->mCount);
                } else {
                    RPBowPlayerMarks* pPrev = &pLaneMarks->mPlayers[i - 1];
                    diff = countMarkBits(pPrev->mBits, pPrev->mCount) -
                           countMarkBits(pPlayer->mBits, pPlayer->mCount);
                }

                if (pUnkPane != NULL) {
                    pUnkPane->SetVisible(false);
                }
                if (pPane != NULL) {
                    pPane->SetVisible(false);
                }
                pTextBox->SetVisible(true);

                if (diff == 0) {
                    if (first) {
                        pTextBox->setMessage(pMgr->mpMessage, 0x65A6, 0, 0);
                    } else {
                        pTextBox->setText(L"-", 0);
                    }
                } else {
                    bool showMarks = false;
                    if (lbl_804BF998 != 0) {
                        showMarks = true;
                    } else if ((pPlayer->mBits[0] & 1) == 0) {
                        u32 mask = 0;
                        for (s32 j = 0; j < pPlayer->mCount; j++) {
                            if (pPlayer->mBits[j / 30] & (1u << (j % 30))) {
                                mask |= 1u << lbl_80393398.mBitIndices[j];
                            }
                        }
                        for (s32 j = 0; j < 5 && !showMarks; j++) {
                            if ((mask & (1u << j)) &&
                                !(mask & (1u << (j + 1)))) {
                                for (s32 k = j + 2; k < 7; k++) {
                                    if (mask & (1u << k)) {
                                        showMarks = true;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (showMarks && first) {
                        pTextBox->setText(pMarks[diff - 1], 0);
                    } else {
                        pTextBox->setText(pNumerals[diff], 0);
                    }
                }
                first = !first;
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
