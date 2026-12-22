// Behaviour-equivalent tier: the sports common screens' text boxes are looked up and filled, as the unit's own C writes it.
#include <Pack/RPSports/RPSportsCommon/RPSports_8020B340.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>

extern "C" {
// Extern Data
extern u32 lbl_8038A7A8[];
extern u32 lbl_8038A8B8[];
}

extern "C" u32 lbl_803C3528[];

/**
 * @brief Finds the text boxes of both layouts by name and fills them with their first messages
 *
 * @param pObj Object whose text boxes are filled
 */
extern "C" void fn_8020B6DC(Unk8020B340* pObj) {
    u32* pName = lbl_803C3528;
    u32* pMsg = lbl_8038A7A8;

    // The first eight boxes take a message pair each
    for (int i = 0; i < 8; i++) {
        pObj->mpTextBoxes[i] = pObj->mpLayout->findTextBox((const char*)pName[i]);
        pObj->mpTextBoxes[i]->setMessage(pObj->mpMessage, pMsg[0], pMsg[1], 0);
        pMsg += 2;
    }

    // Boxes 8 to 14 are cleared with the text stored past the name table
    for (int i = 8; i < 15; i++) {
        pObj->mpTextBoxes[i] = pObj->mpLayout->findTextBox((const char*)pName[i]);
        pObj->mpTextBoxes[i]->setText((const wchar_t*)pName[i + 18], 0);
    }

    wchar_t buf[10] = {0};

    for (int i = 0; i < 5; i++) {
        pObj->mpTextBoxes[15 + i] = pObj->mpLayout->findTextBox((const char*)pName[16 + i]);
        pObj->mpTextBoxes[15 + i]->setText(buf, 0);
    }

    for (int i = 0; i < 5; i++) {
        pObj->mpTextBoxes[20 + i] = pObj->mpLayout->findTextBox((const char*)pName[21 + i]);
        pObj->mpTextBoxes[20 + i]->setText(buf, 0);
    }

    // The last ten boxes belong to the second layout
    u32* pMsg2 = lbl_8038A8B8;
    for (int i = 0; i < 10; i++) {
        pObj->mpTextBoxes[25 + i] = pObj->mpUnk94->findTextBox((const char*)pName[34 + i]);
        pObj->mpTextBoxes[25 + i]->setMessage(pObj->mpMessage, pMsg2[0], pMsg2[1], 0);
        pMsg2 += 2;
    }
}
