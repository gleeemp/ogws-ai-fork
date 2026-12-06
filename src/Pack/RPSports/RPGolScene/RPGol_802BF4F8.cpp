#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>

// Forward declarations
struct Unk802BF8A4;

// Extern Data
extern const char lbl_8038F4A0[];    // Resource names

/**
 * @brief Object operated on by this unit
 */
struct Unk802BF4F8 {
    // total size: 0x38
    u8 pad_00[0xC];                 // at 0x0
    RPSysLayout* pLayout;           // at 0xC
    u32 field_0x10;                 // at 0x10
    RPSysLytAnmObj* pAnmIn;         // at 0x14
    RPSysLytAnmObj* pAnmOut;        // at 0x18
    RPSysLytAnmObj* pAnmTryAgain;   // at 0x1C
    RPSysMessage* pMessage;         // at 0x20
    RPSysLytTextBox* pTxtLie00;     // at 0x24
    RPSysLytTextBox* pTxtLie01;     // at 0x28
    RPSysLytTextBox* pTxtPin00;     // at 0x2C
    RPSysLytTextBox* pTxtPin01;     // at 0x30
    nw4r::lyt::Pane* pPaneTryAgain; // at 0x34
};

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BF508(Unk802BF4F8* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no active animation
 *
 * @param pObj Object
 */
extern "C" u32 fn_802BF4F8(Unk802BF4F8* pObj) {
    return pObj->field_0x10 == NULL;
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BF864(Unk802BF4F8* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = NULL;
}

/**
 * @brief Creates the object's layout and binds its animations
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802BF8A4(Unk802BF4F8* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F4A0 + 0x0);
    pObj->pAnmIn = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                               lbl_8038F4A0 + 0x15);
    pObj->pAnmOut = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                lbl_8038F4A0 + 0x30);
    pObj->pAnmTryAgain = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                     lbl_8038F4A0 + 0x4C);

    pObj->pPaneTryAgain = pObj->pLayout->findPane(lbl_8038F4A0 + 0x6D);

    pObj->pTxtLie00 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x7C);
    pObj->pTxtLie01 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x85);
    pObj->pTxtPin00 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x8E);
    pObj->pTxtPin01 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x97);

    pObj->pLayout->findTextBox(lbl_8038F4A0 + 0xA0)
        ->setMessage(pMessage, 0x5AB4, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F4A0 + 0xAE)
        ->setMessage(pMessage, 0x5AB4, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F4A0 + 0xBC)
        ->setMessage(pMessage, 0x5AB4, 0, 0);

    pObj->field_0x10 = NULL;
}
