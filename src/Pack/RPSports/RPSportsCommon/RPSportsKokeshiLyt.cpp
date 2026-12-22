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
// TODO(fork): 98.21% registers: the instruction stream matches retail instruction for instruction, but we save one
// GPR more (stmw r20, 0x60 against stmw r21, 0x64). The extra live value is the @ha half of lbl_80383C58: the
// compiler folds the @l into the first element load of pNames and keeps the half in a register across the loop, so
// the two text box locals are coloured at the bottom of the pool instead of retail's r27/r26.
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

        const char* pNames[4] = {lbl_80383C58[0], lbl_80383C58[1],
                                 lbl_80383C58[2], lbl_80383C58[3]};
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

    pObj->mpPane138 = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x1C8));
    pObj->mpPane13C = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x1D5));
    pObj->mpPane140 = pObj->mpLayout->findPane((const char*)(lbl_80383C78 + 0x74));
}
