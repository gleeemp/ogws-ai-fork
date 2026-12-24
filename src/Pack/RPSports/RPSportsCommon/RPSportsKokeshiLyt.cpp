#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsKokeshiLyt.h>

// Forward declarations
struct Unk804BF730;

extern "C" {
// Extern Functions
void fn_801FFC74(void* pArg);

// Extern Data
Unk804BF730* lbl_804BF730;
}

/**
 * @brief Manager pointed to by lbl_804BF730, as seen by this unit
 * TODO(fork): placeholder; the manager has no header yet.
 */
struct Unk804BF730 {
    u8 unk00[0x7C]; // at 0x0
    void* unk7C;    // at 0x7C
};

/**
 * @brief Tests whether this layout is in its idle state
 *
 * @param pObj Object
 */
extern "C" bool fn_801CED10(RPSportsKokeshiLyt* pObj) {
    return pObj->mState == 0;
}

/**
 * @brief Gets the screen currently being rendered to
 */
extern "C" RPGrpScreen* fn_801CEFC4() DECOMP_DONT_INLINE;
extern "C" RPGrpScreen* fn_801CEFC4() {
    return RPGrpRenderer::GetCurrentScreen();
}

/**
 * @brief Parameters passed to the Kokeshi layout update
 */
struct UnkKokeshiLytArg {
    s32 unk00;            // at 0x0
    s32 mCount;           // at 0x4
    s32 mScore[4];        // at 0x8
    bool mVisible[4];     // at 0x18
};

/**
 * @brief Global game state (lbl_804BF708), as seen by this unit
 */
struct UnkKokeshiLytGame {
    char unk00[0xAC]; // at 0x0
    s32 mCourse;      // at 0xAC
};

// Extern Functions
extern "C" void fn_801FF988(void* pArg);
extern "C" void fn_801FF958(void* pArg, s32 value);
extern "C" bool fn_801FF9A0(void* pArg);
extern "C" bool fn_801FF9B0(void* pArg);
extern "C" void fn_801FF9D0(void* pArg, nw4r::lyt::Pane* pPane, f32 a, f32 b,
                            bool flag);
extern "C" void* fn_801F9390(void* pMgr, s32 index);
extern "C" u16 fn_801F8118(void* pObj);
extern "C" s8 fn_801F7AB0(void* pObj, s32 arg);

// Extern Data
extern "C" s32 lbl_804BF6E8;
extern "C" UnkKokeshiLytGame* lbl_804BF708;
extern "C" void* lbl_804BF740;
extern "C" s32 lbl_80383C68[];
extern "C" u8 lbl_80383C78[];
extern "C" f32 lbl_803C1CB0[2][4];
extern "C" u32 sTVMode__Q23EGG6Screen;

/**
 * @brief Updates the Kokeshi layout state and its text boxes
 *
 * @param pObj Object
 * @param pArg Update parameters
 */
// TODO(fork): 98.74% registers: same instruction count, frame and stack slots as
// retail. What is left is the callee-saved colours (retail keeps changed and
// count in r22 and r28, this body in r24 and r23) and the last loop's two cursor
// increments, which retail emits entry first and this body table first.
// All 508 mnemonics and their operands agree; 103 lines differ only in register
// numbers. bool against BOOL for the change flag, count declared up front,
// &mEntries[0] for the cursor and the inverted frame test all leave it at 103.
//
extern "C" void fn_801CEFCC(RPSportsKokeshiLyt* pObj, UnkKokeshiLytArg* pArg) {
    s32 playFrame = (lbl_804BF6E8 == 0) ? 8 : 0;
    bool changed = false;

    if (pObj->mState == 0 && pObj->unk04 != 0) {
        pObj->mState = 1;
        pObj->mpLayout->unbindAllAnmObj();

        for (s32 i = 0; i < 4; i++) {
            RPSportsKokeshiLytEntry* pEntry = &pObj->mEntries[i];

            RPSysLayout::bindAnmObjToPane(pEntry->mpAnm20, pEntry->mpPane14,
                                          true);
            pEntry->mpAnm20->restart();

            RPSysLayout::bindAnmObjToPane(pEntry->mpAnm34, pEntry->mpPane30,
                                          true);
            pEntry->mpAnm34->restart();
        }

        for (s32 i = 0; i < 3; i++) {
            RPSysLayout::bindAnmObjToPane(pObj->mpAnm120[i],
                                          pObj->mpPane138[i], true);
            pObj->mpAnm120[i]->play(playFrame);
        }

        void* pPart = lbl_804BF730->unk7C;
        fn_801FF9D0(pPart,
                    pObj->mpLayout->findPane(
                        (const char*)(lbl_80383C78 + 0x4E)),
                    0.0f, 0.0f, true);
    }

    if (pObj->mState == 1 && pObj->mpAnm120[0]->isFinished()) {
        pObj->mState = 2;
        changed = true;
    }

    if (pObj->mState == 2) {
        fn_801FF988(lbl_804BF730->unk7C);
        fn_801FF958(lbl_804BF730->unk7C, pArg->unk00);
        if (fn_801FF9B0(lbl_804BF730->unk7C)) {
            for (s32 i = 0; i < 3; i++) {
                pObj->mpLayout->unbindAnmObj(pObj->mpAnm120[i]);
                RPSysLayout::bindAnmObjToPane(pObj->mpAnm12C[i],
                                              pObj->mpPane138[i], true);
                pObj->mpAnm12C[i]->play(playFrame);
            }
            RPSportsKokeshiLytEntry* pFade = pObj->mEntries;
            for (s32 i = 0; i < 4; i++) {
                pFade[i].mpEffect24->fade();
            }
            pObj->mState = 3;
        }
    }

    if (pObj->mState == 3) {
        if (fn_801FF9A0(lbl_804BF730->unk7C)) {
            if (lbl_804BF6E8 == 0 || pObj->mpAnm12C[0]->isFinished()) {
                pObj->mState = 0;
            }
        }
    }

    s32 count = pArg->mCount;
    RPSportsKokeshiLytEntry* pEntries = pObj->mEntries;

    for (s32 i = 0; i < 4; i++) {
        if (i < count) {
            pEntries[i].mpPane00->SetVisible(true);
        } else {
            pEntries[i].mpPane00->SetVisible(false);
        }
    }

    bool multi = (count != 1);
    pObj->mEntries[0].mpPane18->SetVisible(multi);
    pObj->mEntries[1].mpPane18->SetVisible(multi);
    pObj->mEntries[2].mpPane18->SetVisible(multi);
    pObj->mEntries[3].mpPane18->SetVisible(multi);

    s32 table[4];
    s32* pSrc = lbl_80383C68;
    for (s32 k = 0; k < 4; k++) {
        table[k] = *pSrc++;
    }

    for (s32 tries = 0; tries < 0x100; tries++) {
        bool swapped = false;

        for (s32 j = 0; j < count - 1; j++) {
            if ((lbl_804BF6E8 == 1 &&
                 pArg->mScore[table[j]] > pArg->mScore[table[j + 1]]) ||
                (lbl_804BF6E8 == 0 &&
                 pArg->mScore[table[j]] < pArg->mScore[table[j + 1]])) {
                s32 swap = table[j];
                table[j] = table[j + 1];
                table[j + 1] = swap;
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }

    wchar_t text[0x20];
    bool visible[4];
    s32 rank = 0;

    for (s32 i = 0; i < count; i++) {
        s32 index = table[i];
        RPSportsKokeshiLytEntry* pEntry = &pEntries[i];

        RPSysStringUtility::GetStringHalfSizeNumber(
            pArg->mScore[index], text, 0x20, lbl_804BF6E8 == 1);
        pEntry->mpText0C->setText(text, 0);
        pEntry->mpText10->setText(text, 0);

        RPSysStringUtility::GetStringHalfSizeNumber(rank + 1, text, 0x20, 0);
        pEntry->mpText28->setText(text, 0);
        pEntry->mpText2C->setText(text, 0);

        if (count != 1 && rank == 0) {
            pEntry->mpPane30->SetVisible(true);
        } else {
            pEntry->mpPane30->SetVisible(false);
        }

        if (i < count - 1 &&
            pArg->mScore[table[i]] != pArg->mScore[table[i + 1]]) {
            rank = i + 1;
        }

        visible[i] = pArg->mVisible[index];
        if (visible[i]) {
            void* pValue = fn_801F9390(lbl_804BF740, index);
            if (lbl_804BF6E8 == 0 && (fn_801F8118(pValue) & 0xFFFF) == 0) {
                visible[i] = false;
            }
            if (lbl_804BF6E8 == 1 &&
                fn_801F7AB0(pValue, lbl_804BF708->mCourse) == 0x63) {
                visible[i] = false;
            }
        }

        pEntry->mpPane14->SetVisible(visible[i]);
        pEntry->mpWindow04->applyPlayerColor(index, true);
        pEntry->mpIcon1C = pObj->mpIcons[index];
    }

    s32 last = count - 1;
    f32 y = pObj->mpPane14->GetTranslate().y;
    f32 x = lbl_803C1CB0[sTVMode__Q23EGG6Screen ? 1 : 0][last];
    pObj->mpPane14->SetTranslate(nw4r::math::VEC2(x, y));
    pObj->mpLayout->calc();

    for (s32 i = 0; i < count; i++) {
        if (!visible[i]) {
            continue;
        }

        s32 index = table[i];

        if (changed) {
            RPSportsKokeshiLytEntry* pKokeshi = &pObj->mEntries[index];

            pKokeshi->mpEffect24->forceKill();
            pKokeshi->mpEffect24->create();

            nw4r::math::MTX34 mtx = pEntries[i].mpWindow04->mGlbMtx;
            nw4r::math::VEC3 pos(mtx._03, mtx._13, mtx._23);
            pKokeshi->mpEffect24->setPos(pos);
        }
        pObj->mEntries[index].mpEffect24->update();
    }

    pObj->mCount = count;
}

/**
 * @brief Resets the layout of this object
 *
 * @param pObj Object
 */
extern "C" void fn_801CF7BC(RPSportsKokeshiLyt* pObj) {
    pObj->mpLayout->reset();
    pObj->mpLayout->unbindAllAnmObj();
    fn_801FFC74(lbl_804BF730->unk7C);
    pObj->mState = 0;
}

/**
 * @brief Creates the four Kokeshi icons of this object
 *
 * @param pObj Object
 */
extern "C" void fn_801CFBAC(RPSportsKokeshiLyt* pObj) {
    for (s32 i = 0; i < 4; i++) {
        RPSysKokeshiGenInfo info;
        GXColor color = {0, 0, 0, 0};

        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo((u8)i);
        info.SetIconWidth(0x50);
        info.SetIconHeight(0x50);
        info.SetIconBGType((RFLIconBGType)1);
        info.SetIconBGColor(color);
        info.SetIconMipMap(true);

        pObj->mpIcons[i] = new RPSysKokeshiIcon(&info);
    }
}

/**
 * @brief Applies the saved visibility flags to the Kokeshi panes and draws them
 *
 * @param pObj Object
 */
extern "C" void fn_801CED20(RPSportsKokeshiLyt* pObj) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        pObj->mEntries[i].mpPane30->SetVisible(pObj->mSaved10C[i]);
        pObj->mEntries[i].mpPane30->Draw(*pObj->mpLayout->getDrawInfo());
        pObj->mEntries[i].mpText0C->SetVisible(true);
        pObj->mEntries[i].mpText10->SetVisible(true);
        pObj->mEntries[i].mpText10->Draw(*pObj->mpLayout->getDrawInfo());
        pObj->mEntries[i].mpText0C->Draw(*pObj->mpLayout->getDrawInfo());
        pObj->mEntries[i].mpPane14->SetVisible(pObj->mSaved108[i]);
        pObj->mEntries[i].mpPane14->Draw(*pObj->mpLayout->getDrawInfo());
        pObj->mEntries[i].mpPane18->SetVisible(pObj->mSaved11C[i]);
        pObj->mEntries[i].mpPane18->Draw(*pObj->mpLayout->getDrawInfo());
    }
}

// Extern Data
extern "C" u8 lbl_804C1CD8;
extern "C" u8 lbl_804C1CD9;
extern "C" u8 lbl_804C1CDA;

/**
 * @brief Saves the Kokeshi pane visibility flags, hides the panes and draws the
 * Kokeshi icons
 *
 * @param pObj Object
 */
extern "C" void fn_801CEE80(RPSportsKokeshiLyt* pObj) {
    for (s32 i = 0; i < pObj->mCount; i++) {
        pObj->mSaved10C[i] = pObj->mEntries[i].mpPane30->IsVisible();
        pObj->mEntries[i].mpPane30->SetVisible(false);
        pObj->mEntries[i].mpText0C->SetVisible(false);
        pObj->mEntries[i].mpText10->SetVisible(false);
        pObj->mSaved108[i] = pObj->mEntries[i].mpPane14->IsVisible();
        pObj->mEntries[i].mpPane14->SetVisible(false);
        pObj->mSaved11C[i] = pObj->mEntries[i].mpPane18->IsVisible();
        pObj->mEntries[i].mpPane18->SetVisible(false);
    }

    pObj->mpLayout->draw();

    for (s32 i = 0; i < pObj->mCount; i++) {
        RPSportsKokeshiLytEntry* pEntry = &pObj->mEntries[i];
        GXColor color = {lbl_804C1CD8, lbl_804C1CD9, lbl_804C1CDA,
                         pEntry->mpPane08->GetGlbAlpha()};

        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pEntry->mpPane08,
                                    pEntry->mpIcon1C, color);
    }
}

// Extern Functions
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

// Extern Data
extern "C" u8 lbl_80383C78[];
extern "C" const char* lbl_80383C58[];

/**
 * @brief Creates the layout, its panes, animations and effects
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder
 */
// TODO(fork): 98.39% registers: same instruction count, frame and stack slots as
// retail, only the callee-saved colours differ: retail keeps i, the name table,
// the pObj cursor and the entry cursor in r22..r25 and the two message text
// boxes in r27/r26, this body has them three registers apart the other way
// round. 24 declaration orders of those locals do not move it; the table copy
// through ppNames beats the four direct indices.
// All 233 mnemonics and their operands agree; 67 lines differ only in register
// numbers. Hoisting i and the two text boxes to the top of the function, and
// one inline holding the two setMessage calls, leave it at 67.
// Refuted since, each still 67: an inline taking the sprintf-then-find pair,
// the two text boxes as `T* const`, the name table read through a getter or
// declared at the loop head, and a named entry walker instead of the index.
extern "C" void fn_801CF808(RPSportsKokeshiLyt* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    char name[0x40];

    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, (const char*)(lbl_80383C78 + 0x5B));
    pObj->mpPane14 = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x74));

    for (s32 i = 0; i < 4; i++) {
        RPSportsKokeshiLytEntry* pEntry = &pObj->mEntries[i];

        sprintf(name, (const char*)(lbl_80383C78 + 0x84), i);
        pEntry->mpPane00 = pObj->mpLayout->findPane(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0x95), i);
        pEntry->mpWindow04 = pObj->mpLayout->findWindow(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xA8), i);
        pEntry->mpPane08 = pObj->mpLayout->findPane(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xB4), i);
        pEntry->mpText0C = pObj->mpLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xC1), i);
        pEntry->mpText10 = pObj->mpLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xD0), i);
        pEntry->mpPane14 = pObj->mpLayout->findPane(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xDE), i);
        RPSysLytTextBox* pText1 = pObj->mpLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xEC), i);
        RPSysLytTextBox* pText2 = pObj->mpLayout->findTextBox(name);

        pText1->setMessage(pMessage, 0x65A5, 0, 0);
        pText2->setMessage(pMessage, 0x65A5, 0, 0);

        sprintf(name, (const char*)(lbl_80383C78 + 0xFC), i);
        pEntry->mpText28 = pObj->mpLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0x10B), i);
        pEntry->mpText2C = pObj->mpLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0x11C), i);
        pEntry->mpPane18 = pObj->mpLayout->findPane(name);

        pEntry->mpAnm20 = pObj->mpLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x12B));

        pObj->mpIcons[i]->LoadResource();

        const char* const* ppNames = lbl_80383C58;
        const char* pNames[4] = {ppNames[0], ppNames[1], ppNames[2],
                                 ppNames[3]};
        pEntry->mpEffect24 = new RPSysEffect(pNames[i], pObj->unk08, 0);

        sprintf(name, (const char*)(lbl_80383C78 + 0x14C), i);
        pEntry->mpPane30 = pObj->mpLayout->findPane(name);

        pEntry->mpAnm34 = pObj->mpLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x158));
    }

    pObj->mpLayout->findTextBox((const char*)(lbl_80383C78 + 0x17E))
        ->setMessage(pMessage, 0x65A4, 0, 0);

    for (s32 i = 0; i < 3; i++) {
        pObj->mpAnm120[i] = pObj->mpLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x189));
        pObj->mpAnm12C[i] = pObj->mpLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x1A8));
    }

    pObj->mpPane138[0] = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x1C8));
    pObj->mpPane138[1] = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x1D5));
    pObj->mpPane138[2] = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x74));
}
