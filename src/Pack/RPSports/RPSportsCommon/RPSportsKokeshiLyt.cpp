#include <Pack/RPKernel.h>

extern "C" {
// Extern Functions
void fn_801FFC74(void* pArg);

// Extern Data
void* lbl_804BF730;
}

/**
 * @brief Object operated on by this unit
 */
struct Unk801CED10 {
    // total size: 0x118
    u8 pad_0x00[0x10];          // offset 0x0, size 0x10
    RPSysLayout* pLayout;       // offset 0x10, size 0x4
    u8 pad_0x14[0x114 - 0x14];  // offset 0x14, size 0x100
    u32 field_0x114;            // offset 0x114, size 0x4
};

/**
 * @brief Tests whether the layout entry of this object is unbound
 *
 * @param pObj Object
 */
extern "C" bool fn_801CED10(Unk801CED10* pObj) {
    return pObj->field_0x114 == 0;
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
extern "C" void fn_801CF7BC(Unk801CED10* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    fn_801FFC74(*(void**)((u8*)lbl_804BF730 + 0x7C));
    pObj->field_0x114 = 0;
}

/**
 * @brief Object holding the Kokeshi icon pointers
 */
struct Unk801CFBAC {
    u8 pad_0x00[0xF8];          // offset 0x0
    RPSysKokeshiIcon* arr[4];   // offset 0xF8
};

/**
 * @brief Creates the four Kokeshi icons of this object
 *
 * @param pObj Object
 */
extern "C" void fn_801CFBAC(Unk801CFBAC* pObj) {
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

        pObj->arr[i] = new RPSysKokeshiIcon(&info);
    }
}

/**
 * @brief Object operated on by the Kokeshi layout update functions
 */
struct Unk801CED20Obj {
    u8 pad_0x00[0x10];           // at 0x0
    RPSysLayout* pLayout;        // at 0x10
    u8 pad_0x14[0xF4];           // at 0x14
    bool saved_108[4];          // at 0x108
    bool saved_10C[4];          // at 0x10C
    s32 count;                  // at 0x110
    u32 state;                  // at 0x114
    u8 pad_0x118[0x04];          // at 0x118
    bool saved_11C[4];          // at 0x11C
};

/**
 * @brief Applies the saved visibility flags to the Kokeshi panes and draws them
 *
 * @param pObj Object
 */
extern "C" void fn_801CED20(Unk801CED20Obj* pObj) {
    for (s32 i = 0; i < pObj->count; i++) {
        u8* pElem = (u8*)pObj + i * 0x38;

        (*(nw4r::lyt::Pane**)(pElem + 0x48))->SetVisible(pObj->saved_10C[i]);
        (*(nw4r::lyt::Pane**)(pElem + 0x48))->Draw(*pObj->pLayout->getDrawInfo());
        (*(nw4r::lyt::Pane**)(pElem + 0x24))->SetVisible(true);
        (*(nw4r::lyt::Pane**)(pElem + 0x28))->SetVisible(true);
        (*(nw4r::lyt::Pane**)(pElem + 0x28))->Draw(*pObj->pLayout->getDrawInfo());
        (*(nw4r::lyt::Pane**)(pElem + 0x24))->Draw(*pObj->pLayout->getDrawInfo());
        (*(nw4r::lyt::Pane**)(pElem + 0x2C))->SetVisible(pObj->saved_108[i]);
        (*(nw4r::lyt::Pane**)(pElem + 0x2C))->Draw(*pObj->pLayout->getDrawInfo());
        (*(nw4r::lyt::Pane**)(pElem + 0x30))->SetVisible(pObj->saved_11C[i]);
        (*(nw4r::lyt::Pane**)(pElem + 0x30))->Draw(*pObj->pLayout->getDrawInfo());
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
extern "C" void fn_801CEE80(Unk801CED20Obj* pObj) {
    for (s32 i = 0; i < pObj->count; i++) {
        u8* pElem = (u8*)pObj + i * 0x38;

        pObj->saved_10C[i] = (*(nw4r::lyt::Pane**)(pElem + 0x48))->IsVisible();
        (*(nw4r::lyt::Pane**)(pElem + 0x48))->SetVisible(false);
        (*(nw4r::lyt::Pane**)(pElem + 0x24))->SetVisible(false);
        (*(nw4r::lyt::Pane**)(pElem + 0x28))->SetVisible(false);
        pObj->saved_108[i] = (*(nw4r::lyt::Pane**)(pElem + 0x2C))->IsVisible();
        (*(nw4r::lyt::Pane**)(pElem + 0x2C))->SetVisible(false);
        pObj->saved_11C[i] = (*(nw4r::lyt::Pane**)(pElem + 0x30))->IsVisible();
        (*(nw4r::lyt::Pane**)(pElem + 0x30))->SetVisible(false);
    }

    pObj->pLayout->draw();

    for (s32 i = 0; i < pObj->count; i++) {
        u8* pElem = (u8*)pObj + 0x18 + i * 0x38;
        GXColor color = {lbl_804C1CD8, lbl_804C1CD9, lbl_804C1CDA,
                         (*(nw4r::lyt::Pane**)(pElem + 0x8))->GetGlbAlpha()};

        RPSysLayout::drawKokeshiIcon(fn_801CEFC4(),
                                    *(nw4r::lyt::Pane**)(pElem + 0x8),
                                    *(RPSysKokeshiIcon**)(pElem + 0x1C),
                                    color);
    }
}

// Extern Functions
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

// Extern Data
extern "C" u8 lbl_80383C78[];
extern "C" const char* lbl_80383C58[];

/**
 * @brief Pane and animation group looked up per Kokeshi column
 */
struct Unk801CF808Entry {
    nw4r::lyt::Pane* pPane00;    // at 0x00
    RPSysLytWindow* pWindow04;   // at 0x04
    nw4r::lyt::Pane* pPane08;    // at 0x08
    RPSysLytTextBox* pText0C;    // at 0x0C
    RPSysLytTextBox* pText10;    // at 0x10
    nw4r::lyt::Pane* pPane14;    // at 0x14
    nw4r::lyt::Pane* pPane18;    // at 0x18
    u8 pad1C[0x4];              // at 0x1C
    RPSysLytAnmObj* pAnm20;      // at 0x20
    RPSysEffect* pEffect24;      // at 0x24
    RPSysLytTextBox* pText28;    // at 0x28
    RPSysLytTextBox* pText2C;    // at 0x2C
    nw4r::lyt::Pane* pPane30;    // at 0x30
    RPSysLytAnmObj* pAnm34;      // at 0x34
};

/**
 * @brief Object operated on by fn_801CF808
 */
struct Unk801CF808 {
    u8 pad00[0x8];              // at 0x0
    u32 field_08;               // at 0x8
    u32 pad0C;                  // at 0xC
    RPSysLayout* pLayout;       // at 0x10
    nw4r::lyt::Pane* pPane14;    // at 0x14
    Unk801CF808Entry entries[4]; // at 0x18
    RPSysKokeshiIcon* pIcons[4]; // at 0xF8
    u8 pad108[0x18];            // at 0x108
    RPSysLytAnmObj* pAnm120[3];  // at 0x120
    RPSysLytAnmObj* pAnm12C[3];  // at 0x12C
    nw4r::lyt::Pane* pPane138;   // at 0x138
    nw4r::lyt::Pane* pPane13C;   // at 0x13C
    nw4r::lyt::Pane* pPane140;   // at 0x140
};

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
extern "C" void fn_801CF808(Unk801CF808* pObj, RPSysLytResAccessor* pAccessor,
                           RPSysMessage* pMessage) {
    char name[0x40];

    pObj->pLayout =
        RPSysLayout::create(NULL, pAccessor, (const char*)(lbl_80383C78 + 0x5B));
    pObj->pPane14 = pObj->pLayout->findPane((const char*)(lbl_80383C78 + 0x74));

    for (s32 i = 0; i < 4; i++) {
        Unk801CF808Entry* pEntry = &pObj->entries[i];

        sprintf(name, (const char*)(lbl_80383C78 + 0x84), i);
        pEntry->pPane00 = pObj->pLayout->findPane(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0x95), i);
        pEntry->pWindow04 = pObj->pLayout->findWindow(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xA8), i);
        pEntry->pPane08 = pObj->pLayout->findPane(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xB4), i);
        pEntry->pText0C = pObj->pLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xC1), i);
        pEntry->pText10 = pObj->pLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xD0), i);
        pEntry->pPane14 = pObj->pLayout->findPane(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xDE), i);
        RPSysLytTextBox* pText1 = pObj->pLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0xEC), i);
        RPSysLytTextBox* pText2 = pObj->pLayout->findTextBox(name);

        pText1->setMessage(pMessage, 0x65A5, 0, 0);
        pText2->setMessage(pMessage, 0x65A5, 0, 0);

        sprintf(name, (const char*)(lbl_80383C78 + 0xFC), i);
        pEntry->pText28 = pObj->pLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0x10B), i);
        pEntry->pText2C = pObj->pLayout->findTextBox(name);

        sprintf(name, (const char*)(lbl_80383C78 + 0x11C), i);
        pEntry->pPane18 = pObj->pLayout->findPane(name);

        pEntry->pAnm20 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x12B));

        pObj->pIcons[i]->LoadResource();

        const char* pNames[4] = {lbl_80383C58[0], lbl_80383C58[1],
                                 lbl_80383C58[2], lbl_80383C58[3]};
        pEntry->pEffect24 = new RPSysEffect(pNames[i], pObj->field_08, 0);

        sprintf(name, (const char*)(lbl_80383C78 + 0x14C), i);
        pEntry->pPane30 = pObj->pLayout->findPane(name);

        pEntry->pAnm34 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x158));
    }

    pObj->pLayout->findTextBox((const char*)(lbl_80383C78 + 0x17E))
        ->setMessage(pMessage, 0x65A4, 0, 0);

    for (s32 i = 0; i < 3; i++) {
        pObj->pAnm120[i] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x189));
        pObj->pAnm12C[i] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, (const char*)(lbl_80383C78 + 0x1A8));
    }

    pObj->pPane138 = pObj->pLayout->findPane((const char*)(lbl_80383C78 + 0x1C8));
    pObj->pPane13C = pObj->pLayout->findPane((const char*)(lbl_80383C78 + 0x1D5));
    pObj->pPane140 = pObj->pLayout->findPane((const char*)(lbl_80383C78 + 0x74));
}
