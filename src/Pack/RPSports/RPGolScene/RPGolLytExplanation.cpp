#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

// Forward declarations
struct Unk802C6D14;

// Extern Data
extern const char lbl_8038F9D0[];    // Resource names

/**
 * @brief Per-shot animation set created by this unit
 */
struct Unk802C6D14 {
    // total size: 0x1C
    nw4r::lyt::Pane* pPaneText;   // at 0x0
    nw4r::lyt::Pane* pPaneRoot;   // at 0x4
    RPSysLytAnmObj* pAnm[4];      // at 0x8
    s32 field_0x18;              // at 0x18
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802C6974 {
    // total size: 0x58
    u8 pad_00[0x4];                     // at 0x0
    u8 field_0x04;                      // at 0x4
    u8 pad_05[0x7];                     // at 0x5
    RPSysLayout* pLayout;               // at 0xC
    s32 field_0x10;                     // at 0x10
    RPSysLytAnmObj* pAnmLoopIn;         // at 0x14
    RPSysLytAnmObj* pAnmLoopOut;        // at 0x18
    nw4r::lyt::Pane* pPaneExpDelete;    // at 0x1C
    Unk802C6D14 entries[2];             // at 0x20
};

/**
 * @brief Interface view of the object driving the explanation
 */
struct Unk802C69A0 {
    // total size: 0xCC
    u8 pad_00[0x40];   // at 0x0
    u8 field_0x40;     // at 0x40
    u8 pad_41[0x87];   // at 0x41
    s32 field_0xC8;    // at 0xC8
};

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C6984(Unk802C6974* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no active animation
 *
 * @param pObj Object
 */
extern "C" u32 fn_802C6974(Unk802C6974* pObj) {
    return pObj->field_0x10 == NULL;
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C6C90(Unk802C6974* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = NULL;
    pObj->entries[0].field_0x18 = -1;
    pObj->entries[1].field_0x18 = -1;
}

/**
 * @brief Creates the object's layout and binds its animations and panes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 */
extern "C" void fn_802C6CDC(Unk802C6974* pObj,
                            RPSysLytResAccessor* pAccessor) {
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F9D0 + 0x0);

    for (int i = 0; i < 2; i++) {
        pObj->entries[i].pAnm[0] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F9D0 + 0x18);
        pObj->entries[i].pAnm[1] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F9D0 + 0x36);
        pObj->entries[i].pAnm[2] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F9D0 + 0x55);
        pObj->entries[i].pAnm[3] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F9D0 + 0x79);
    }

    pObj->entries[0].pPaneText = pObj->pLayout->findPane(lbl_8038F9D0 + 0x9C);
    pObj->entries[1].pPaneText = pObj->pLayout->findPane(lbl_8038F9D0 + 0xA5);
    pObj->entries[0].pPaneRoot = pObj->pLayout->findPane(lbl_8038F9D0 + 0xAE);
    pObj->entries[1].pPaneRoot = pObj->pLayout->findPane(lbl_8038F9D0 + 0xB7);

    pObj->pAnmLoopIn = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                   lbl_8038F9D0 + 0x18);
    pObj->pAnmLoopOut = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                    lbl_8038F9D0 + 0x36);

    pObj->pPaneExpDelete = pObj->pLayout->findPane(lbl_8038F9D0 + 0xC0);

    pObj->field_0x10 = NULL;
}
