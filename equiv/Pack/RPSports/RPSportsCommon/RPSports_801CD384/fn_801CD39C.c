// Behaviour-equivalent tier: the sports record scene's player list update.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt.h>

// Data in the retail binary
extern "C" s32 lbl_804BF6E8;
extern "C" void* lbl_804BF740;
extern "C" s32 lbl_80383AC0[];
extern "C" wchar_t lbl_804BDC38[];

// Functions defined in other units
extern "C" void* fn_801F9390(void* pObj, s32 index);
extern "C" u16 fn_801F7E54(void* pObj);
extern "C" f32 fn_801F8360(void* pObj, s32 index);
extern "C" s8 fn_801F7DE4(void* pObj, s32 course);
extern "C" u16 fn_801F8118(void* pObj);
extern "C" void* fn_801F8534(void* pObj);

/**
 * @brief Mode object pointed to by lbl_804BF708
 */
struct Unk801CD39CMode {
    u8 pad_00[0xAC]; // at 0x0
    s32 mCourse;     // at 0xAC
};

extern "C" Unk801CD39CMode* lbl_804BF708;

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
    u8 pad_00[0x4];                // at 0x0
    u8 field_0x04;                 // at 0x4
    u8 pad_05[0xC - 0x5];          // at 0x5
    RPSysLayout* pLayout;          // at 0xC
    RPSysLytAnmObj* pInAnm;        // at 0x10
    RPSysLytAnmObj* pOutAnm;       // at 0x14
    Unk801CD384Entry mEntries[4];  // at 0x18
    RPSysMessage* pMessage;        // at 0xE8
    nw4r::lyt::Pane* pLineL;       // at 0xEC
    nw4r::lyt::Pane* pLineS;       // at 0xF0
    s32 field_0xF4;                // at 0xF4
};

/**
 * @brief Data the layout update reads from the game
 */
struct Unk801CD39CArg {
    s32 field_0x00;    // at 0x0
    s32 field_0x04;    // at 0x4 Player count
    u8 pad_08[0x1C - 0x8]; // at 0x8
    u8 field_0x1C;     // at 0x1C
    u8 pad_1D[0x20 - 0x1D]; // at 0x1D
    s32 field_0x20[4]; // at 0x20 Player values
};

/**
 * @brief Updates the player select layout
 *
 * @param pObj Layout object
 * @param pArg Player data
 */
extern "C" void fn_801CD39C(Unk801CD384* pObj, Unk801CD39CArg* pArg) {
    if ((pObj->field_0xF4 == 0 || pObj->field_0xF4 == 3) &&
        pObj->field_0x04 != 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pInAnm);
        pObj->pInAnm->restart();
        pObj->field_0xF4 = 1;
    }

    if ((pObj->field_0xF4 == 1 || pObj->field_0xF4 == 2) &&
        pObj->field_0x04 == 0) {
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

    bool flag = lbl_804BF6E8 != 0 && pArg->field_0x1C == 0;

    s32 table[4];
    for (s32 k = 0; k < 4; k++) {
        table[k] = lbl_80383AC0[k];
    }

    if (flag) {
        for (s32 tries = 0; tries < 0x100; tries++) {
            bool swapped = false;

            for (s32 j = 0; j < pArg->field_0x04 - 1; j++) {
                s32 next = table[j + 1];
                s32 cur = table[j];

                if (lbl_804BF6E8 == 1 &&
                    pArg->field_0x20[cur] > pArg->field_0x20[next]) {
                    table[j] = next;
                    table[j + 1] = cur;
                    swapped = true;
                }
            }

            if (!swapped) {
                break;
            }
        }
    }

    wchar_t bufA[0x20];
    wchar_t bufB[0x20];

    for (s32 i = 0; i < pArg->field_0x04; i++) {
        s32 index = table[i];
        Unk801CD384Entry* pEntry =
            &pObj->mEntries[pArg->field_0x04 - i - 1];

        void* pPlayer = fn_801F9390(lbl_804BF740, index);

        if (lbl_804BF6E8 == 0) {
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7E54(pPlayer), bufA, 0x20, false);
            RPSysStringUtility::GetStringHalfSizeNumber(
                static_cast<s32>(fn_801F8360(pPlayer, 0)), bufB, 0x20, false);
        } else if (flag) {
            RPSysStringUtility::GetStringHalfSizeNumber(
                pArg->field_0x20[index], bufA, 0x20, true);
            RPSysStringUtility::GetStringHalfSizeNumber(0, bufB, 0x20, false);
        } else {
            RPSysStringUtility::GetStringHalfSizeNumber(
                fn_801F7DE4(pPlayer, lbl_804BF708->mCourse), bufA, 0x20,
                true);
            RPSysStringUtility::GetStringHalfSizeNumber(
                static_cast<s32>(fn_801F8360(pPlayer, 0)), bufB, 0x20, false);
        }

        bool isUnrecorded = false;
        if (lbl_804BF6E8 == 0 && fn_801F8118(pPlayer) == 0) {
            isUnrecorded = true;
        }
        if (lbl_804BF6E8 == 1 &&
            fn_801F7DE4(pPlayer, lbl_804BF708->mCourse) == 0x63) {
            isUnrecorded = true;
        }

        pEntry->mpBgPanes[5]->SetVisible(true);

        if (isUnrecorded && !flag) {
            pEntry->mpNameTexts[1]->setText(lbl_804BDC38, 0);
        } else {
            pEntry->mpNameTexts[1]->setText(bufA, 0);
        }

        pEntry->mpNameTexts[2]->setText(bufB, 0);
        pEntry->mpBasePictures[0]->applyPlayerColor(index);
        pEntry->mpBasePictures[1]->applyPlayerColor(index);
        pEntry->mpNameTexts[0]->setMessage(pObj->pMessage, 0x5A47, 0, 1,
                                           fn_801F8534(pPlayer));

        if (!flag) {
            pEntry->mpScoreTexts[0]->setMessage(pObj->pMessage, 0x5A4A, 0, 0);
            pEntry->mpScoreTexts[1]->setMessage(pObj->pMessage, 0x5A48, 0, 0);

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
            pEntry->mpScoreTexts[1]->setMessage(pObj->pMessage, 0x5A4C, 0, 0);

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

    pObj->mEntries[pArg->field_0x04 - 1].mpBgPanes[0]->SetVisible(true);
    pObj->pLayout->calc();
}
