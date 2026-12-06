#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>

// Forward declarations
struct Unk802BFC08;

// Extern Data
extern const char lbl_8038F4A0[];    // Resource names

/**
 * @brief Object operated on by this unit
 */
struct Unk802BFA10 {
    // total size: 0x34
    u8 pad_00[0xC];                 // at 0x0
    RPSysLayout* pLayout;           // at 0xC
    u32 field_0x10;                 // at 0x10
    RPSysLytAnmObj* pAnm;           // at 0x14
    u32 field_0x18;                 // at 0x18
    RPSysLytTextBox* pTxtGiveUp00;  // at 0x1C
    RPSysLytTextBox* pTxtGiveUp01;  // at 0x20
    RPSysLytTextBox* pTxtGiveUp02;  // at 0x24
    RPSysLytTextBox* pTxtScore00;   // at 0x28
    RPSysLytTextBox* pTxtScore01;   // at 0x2C
    RPSysLytTextBox* pTxtScore02;   // at 0x30
};

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BFA20(Unk802BFA10* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no active animation
 *
 * @param pObj Object
 */
extern "C" u32 fn_802BFA10(Unk802BFA10* pObj) {
    return pObj->field_0x10 == NULL;
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BFBC8(Unk802BFA10* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = NULL;
}

/**
 * @brief Creates the object's layout and binds its text boxes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param unk Unknown value
 */
extern "C" void fn_802BFC08(Unk802BFA10* pObj,
                            RPSysLytResAccessor* pAccessor, u32 unk) {
    pObj->field_0x18 = unk;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F4A0 + 0xCA);
    pObj->pAnm = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                             lbl_8038F4A0 + 0xDD);

    pObj->pTxtGiveUp00 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0xFA);
    pObj->pTxtGiveUp01 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x106);
    pObj->pTxtGiveUp02 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x112);
    pObj->pTxtScore00 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x11E);
    pObj->pTxtScore01 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x129);
    pObj->pTxtScore02 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x134);

    pObj->field_0x10 = NULL;
}
