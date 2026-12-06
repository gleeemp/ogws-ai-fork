#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

// Forward declarations
struct Unk802BFC08;

// Extern Data
extern const char lbl_8038F4A0[];    // Resource names

/**
 * @brief Object operated on by this unit
 */
struct Unk802BFA10 {
    // total size: 0x34
    u8 pad_00[0x4];                 // at 0x0
    u8 field_0x04;                  // at 0x4
    u8 pad_05[0x7];                 // at 0x5
    RPSysLayout* pLayout;           // at 0xC
    s32 field_0x10;                 // at 0x10
    RPSysLytAnmObj* pAnm;           // at 0x14
    RPSysMessage* pMessage;         // at 0x18
    RPSysLytTextBox* pTxtGiveUp00;  // at 0x1C
    RPSysLytTextBox* pTxtGiveUp01;  // at 0x20
    RPSysLytTextBox* pTxtGiveUp02;  // at 0x24
    RPSysLytTextBox* pTxtScore00;   // at 0x28
    RPSysLytTextBox* pTxtScore01;   // at 0x2C
    RPSysLytTextBox* pTxtScore02;   // at 0x30
};

/**
 * @brief Object passed to this unit's functions
 */
struct Unk802BFC08 {
    u8 pad_00[0x74];  // at 0x0
    s32 field_0x74;   // at 0x74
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
    return pObj->field_0x10 == 0;
}

/**
 * @brief Updates the object's layout and text boxes
 *
 * @param pObj Object
 * @param pOther Object holding the value to display
 */
extern "C" void fn_802BFA28(Unk802BFA10* pObj, Unk802BFC08* pOther) {
    if ((pObj->field_0x10 == 0 || pObj->field_0x10 == 3) &&
        pObj->field_0x04 != 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pAnm);
        pObj->pAnm->restart();
        pObj->field_0x10 = 1;
    }

    if ((pObj->field_0x10 == 1 || pObj->field_0x10 == 2) &&
        pObj->field_0x04 == 0) {
        pObj->field_0x10 = 0;
    }

    if (pObj->field_0x10 == 1 && pObj->pAnm->isFinished()) {
        pObj->field_0x10 = 0;
        pObj->pLayout->unbindAllAnmObj();
    }

    wchar_t buf[0x20];
    RPSysStringUtility::GetStringHalfSizeNumber(pOther->field_0x74, buf, 0x20,
                                                true);

    pObj->pTxtGiveUp00->setMessage(pObj->pMessage, 0x5A78, 0, 0);
    pObj->pTxtGiveUp01->setMessage(pObj->pMessage, 0x5A78, 0, 0);
    pObj->pTxtGiveUp02->setMessage(pObj->pMessage, 0x5A78, 0, 0);

    pObj->pTxtScore00->setText(buf, 0);
    pObj->pTxtScore01->setText(buf, 0);
    pObj->pTxtScore02->setText(buf, 0);

    pObj->pLayout->calc();
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BFBC8(Unk802BFA10* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
}

/**
 * @brief Creates the object's layout and binds its text boxes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802BFC08(Unk802BFA10* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F4A0 + 0xCA);
    pObj->pAnm = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                             lbl_8038F4A0 + 0xDD);

    pObj->pTxtGiveUp00 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0xFA);
    pObj->pTxtGiveUp01 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x106);
    pObj->pTxtGiveUp02 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x112);
    pObj->pTxtScore00 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x11E);
    pObj->pTxtScore01 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x129);
    pObj->pTxtScore02 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x134);

    pObj->field_0x10 = 0;
}
