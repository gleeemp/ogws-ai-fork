#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

//! Number of players whose panes this layout holds
static const int PLAYER_COUNT = 4;

/**
 * @brief Panes looked up per player of this layout
 */
struct Unk801CD384Entry {
    nw4r::lyt::Pane* mpBgPanes[6]; // at 0x0
    RPSysLytTextBox* mpNameTexts[3]; // at 0x18
    RPSysLytPicture* mpBasePictures[2]; // at 0x24
    RPSysLytTextBox* mpScoreTexts[2]; // at 0x2C
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801CD384 {
    // total size: 0xF8
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    u8 field_0x4;                  // offset 0x4, size 0x1
    u8 pad_05[0x7];                // offset 0x5, size 0x7
    RPSysLayout* pLayout;          // offset 0xC, size 0x4
    RPSysLytAnmObj* pInAnm;        // offset 0x10, size 0x4
    RPSysLytAnmObj* pOutAnm;       // offset 0x14, size 0x4
    Unk801CD384Entry mEntries[4];  // offset 0x18, size 0xD0
    u32 field_0xE8;                // offset 0xE8, size 0x4
    nw4r::lyt::Pane* pLineL;       // offset 0xEC, size 0x4
    nw4r::lyt::Pane* pLineS;       // offset 0xF0, size 0x4
    s32 field_0xF4;                // offset 0xF4, size 0x4
};

/**
 * @brief Tests whether the layout pointer slot is unused
 *
 * @param pObj Unknown object
 */
extern "C" bool fn_801CD384(Unk801CD384* pObj) {
    return pObj->field_0xF4 == 0;
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CD394(Unk801CD384* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Data the layout update reads from the game
 */
struct Unk801CD39CArg {
    s32 field_0;    // at 0x0
    s32 field_4;    // at 0x4 Player count
    u8 pad_8[0x14]; // at 0x8
    u8 field_1C;    // at 0x1C
    u8 pad_1D[3];   // at 0x1D
    s32 field_20[4]; // at 0x20 Player values
};

extern "C" s32 lbl_804BF6E8;
//! Object the layout reads the player's record id from
struct Unk804BF708 {
    u8 unk00[0xAC]; // at 0x0
    s32 field_AC;   // at 0xAC
};

extern "C" Unk804BF708* lbl_804BF708;
extern "C" void* lbl_804BF740;
extern "C" const wchar_t lbl_804BDC38[4];
extern "C" s32 lbl_80383AC0[];

extern "C" s32 fn_801F9390(void* pObj, s32 index);
extern "C" s32 fn_801F7E54(void* pObj);
extern "C" f32 fn_801F8360(void* pObj, s32 index);
extern "C" s32 fn_801F7DE4(void* pObj, s32 arg);
extern "C" s32 fn_801F8118(void* pObj);
extern "C" s32 fn_801F8534(void* pObj);

/**
 * @brief Updates the player select layout
 *
 * @param pObj Layout object
 * @param pArg Player data
 */
// TODO(fork): 99.47% registers: all 453 instructions agree and the 47 that
// differ are the same opcode and operands, only renumbered. Two pairs are
// swapped: the sort mode sits in r6 where retail has r8, and the rank of the
// lower entry in r8 where retail has r6; the walk over the rank table and the
// entry pointer keep r30/r31 where retail has r31/r30. The mode is a load
// temporary (coloured before the named locals), so naming it, moving the pair
// into the inner scope and the entry helper each measured worse or equal.
extern "C" void fn_801CD39C(Unk801CD384* pObj, Unk801CD39CArg* pArg) {
    if ((pObj->field_0xF4 == 0 || pObj->field_0xF4 == 3) &&
        pObj->field_0x4 != 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pInAnm);
        pObj->pInAnm->restart();
        pObj->field_0xF4 = 1;
    }

    if ((pObj->field_0xF4 == 1 || pObj->field_0xF4 == 2) &&
        pObj->field_0x4 == 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pOutAnm);
        pObj->pOutAnm->restart();
        pObj->field_0xF4 = 3;
    }

    if (pObj->field_0xF4 == 1 && pObj->pInAnm->isFinished()) {
        pObj->field_0xF4 = 2;
    }

    if (pObj->field_0xF4 == 3 && pObj->pOutAnm->isFinished()) {
        pObj->field_0xF4 = 0;
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->mEntries[i].mpBgPanes[0]->SetVisible(false);
        pObj->mEntries[i].mpBgPanes[5]->SetVisible(false);
    }

    BOOL flag;
    if (lbl_804BF6E8 == 0 || pArg->field_1C != 0) {
        flag = FALSE;
    } else {
        flag = TRUE;
    }

    s32 table[4];
    s32* pSrc = lbl_80383AC0;
    for (s32 k = 0; k < 4; k++) {
        table[k] = *pSrc++;
    }

    s32 b, a;

    if (flag) {
        for (s32 tries = 0; tries < 0x100; tries++) {
            bool swapped = false;

            for (s32 j = 0; j < pArg->field_4 - 1; j++) {
                if (lbl_804BF6E8 == 1) {
                    b = table[j + 1];
                    a = table[j];

                    if (pArg->field_20[a] > pArg->field_20[b]) {
                        table[j] = b;
                        table[j + 1] = a;
                        swapped = true;
                    }
                }
            }

            if (!swapped) {
                break;
            }
        }
    }

    wchar_t bufA[0x20];
    wchar_t bufB[0x20];

    for (s32 i = 0; i < pArg->field_4; i++) {
        s32 index = table[i];
        s32 row = pArg->field_4 - i - 1;

        void* pCtl = (void*)fn_801F9390(lbl_804BF740, index);

        if (lbl_804BF6E8 == 0) {
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7E54(pCtl) & 0xFFFF, bufA, 0x20, false);
            RPSysStringUtility::GetStringHalfSizeNumber(
                (s32)fn_801F8360(pCtl, 0), bufB, 0x20, false);
        } else if (flag) {
            RPSysStringUtility::GetStringHalfSizeNumber(pArg->field_20[index],
                                                        bufA, 0x20, true);
            RPSysStringUtility::GetStringHalfSizeNumber(0, bufB, 0x20, false);
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(
                (s8)fn_801F7DE4(pCtl, lbl_804BF708->field_AC), bufA,
                0x20, true);
            RPSysStringUtility::GetStringHalfSizeNumber(
                (s32)fn_801F8360(pCtl, 0), bufB, 0x20, false);
        }

        bool pad = false;

        if (lbl_804BF6E8 == 0 && (fn_801F8118(pCtl) & 0xFFFF) == 0) {
            pad = true;
        }
        if (lbl_804BF6E8 == 1 &&
            (s8)fn_801F7DE4(pCtl, lbl_804BF708->field_AC) == 0x63) {
            pad = true;
        }

        Unk801CD384Entry* pEntry = &pObj->mEntries[row];

        pEntry->mpBgPanes[5]->SetVisible(true);

        if (pad && !flag) {
            pEntry->mpNameTexts[1]->setText(lbl_804BDC38, 0);
        } else {
            pEntry->mpNameTexts[1]->setText(bufA, 0);
        }

        pEntry->mpNameTexts[2]->setText(bufB, 0);
        pEntry->mpBasePictures[0]->applyPlayerColor(index);
        pEntry->mpBasePictures[1]->applyPlayerColor(index);
        pEntry->mpNameTexts[0]->setMessage((RPSysMessage*)pObj->field_0xE8,
                                          0x5A47, 0, 1, fn_801F8534(pCtl));

        if (!flag) {
            pEntry->mpScoreTexts[0]->setMessage((RPSysMessage*)pObj->field_0xE8,
                                               0x5A4A, 0, 0);
            pEntry->mpScoreTexts[1]->setMessage((RPSysMessage*)pObj->field_0xE8,
                                               0x5A48, 0, 0);

            pEntry->mpNameTexts[2]->SetVisible(true);
            pEntry->mpScoreTexts[0]->SetVisible(true);
            pEntry->mpBasePictures[0]->SetVisible(true);
            pEntry->mpBasePictures[1]->SetVisible(false);
            pEntry->mpBgPanes[1]->SetVisible(true);
            pEntry->mpBgPanes[2]->SetVisible(false);
            pEntry->mpBgPanes[3]->SetVisible(true);
            pEntry->mpBgPanes[4]->SetVisible(false);
            pObj->pLineL->SetVisible(true);
            pObj->pLineS->SetVisible(false);
        } else {
            pEntry->mpScoreTexts[1]->setMessage((RPSysMessage*)pObj->field_0xE8,
                                               0x5A4C, 0, 0);

            pEntry->mpNameTexts[2]->SetVisible(false);
            pEntry->mpScoreTexts[0]->SetVisible(false);
            pEntry->mpBasePictures[0]->SetVisible(false);
            pEntry->mpBasePictures[1]->SetVisible(true);
            pEntry->mpBgPanes[1]->SetVisible(false);
            pEntry->mpBgPanes[2]->SetVisible(true);
            pEntry->mpBgPanes[3]->SetVisible(false);
            pEntry->mpBgPanes[4]->SetVisible(true);
            pObj->pLineL->SetVisible(false);
            pObj->pLineS->SetVisible(true);
        }
    }

    s32 last = pArg->field_4 - 1;
    pObj->mEntries[last].mpBgPanes[0]->SetVisible(true);
    pObj->pLayout->calc();
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801CDAB0(Unk801CD384* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0xF4 = 0;
}

/**
 * @brief Creates the layout, its panes and its animations
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param arg Third creation parameter
 */
extern "C" void fn_801CDAF0(Unk801CD384* pObj,
                            RPSysLytResAccessor* pAccessor, u32 arg) {
    pObj->field_0xE8 = arg;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "pIRecord_00.brlyt");
    pObj->pInAnm =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "pIRecord_00_in_00.brlan");
    pObj->pOutAnm =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "pIRecord_00_out_00.brlan");

    char name[64];

    for (int i = 0; i < PLAYER_COUNT; i++) {
        sprintf(name, "N_p%dBg_00", i + 1);
        pObj->mEntries[i].mpBgPanes[0] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dBgL_00", i + 1);
        pObj->mEntries[i].mpBgPanes[1] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dBgS_00", i + 1);
        pObj->mEntries[i].mpBgPanes[2] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dTLineL_00", i + 1);
        pObj->mEntries[i].mpBgPanes[3] = pObj->pLayout->findPane(name);

        sprintf(name, "P_p%dTLineS_00", i + 1);
        pObj->mEntries[i].mpBgPanes[4] = pObj->pLayout->findPane(name);

        sprintf(name, "N_p%d_00", i + 1);
        pObj->mEntries[i].mpBgPanes[5] = pObj->pLayout->findPane(name);

        sprintf(name, "T_p%dName_00", i + 1);
        pObj->mEntries[i].mpNameTexts[0] = pObj->pLayout->findTextBox(name);

        sprintf(name, "T_p%dNBest_00", i + 1);
        pObj->mEntries[i].mpNameTexts[1] = pObj->pLayout->findTextBox(name);

        sprintf(name, "T_p%dNSkill_00", i + 1);
        pObj->mEntries[i].mpNameTexts[2] = pObj->pLayout->findTextBox(name);

        sprintf(name, "P_p%dBaseL_00", i + 1);
        pObj->mEntries[i].mpBasePictures[0] = pObj->pLayout->findPicture(name);

        sprintf(name, "P_p%dBaseS_00", i + 1);
        pObj->mEntries[i].mpBasePictures[1] = pObj->pLayout->findPicture(name);

        sprintf(name, "T_p%dSkill_00", i + 1);
        pObj->mEntries[i].mpScoreTexts[0] = pObj->pLayout->findTextBox(name);

        sprintf(name, "T_p%dBest_00", i + 1);
        pObj->mEntries[i].mpScoreTexts[1] = pObj->pLayout->findTextBox(name);
    }

    pObj->pLineL = pObj->pLayout->findPane("P_bLineL_00");
    pObj->pLineS = pObj->pLayout->findPane("P_bLineS_00");
}
