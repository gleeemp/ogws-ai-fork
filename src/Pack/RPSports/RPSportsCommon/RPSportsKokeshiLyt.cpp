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
