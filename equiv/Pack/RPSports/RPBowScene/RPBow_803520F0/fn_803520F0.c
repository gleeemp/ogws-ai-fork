#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>

/**
 * @brief Unit-private view of a layout-owning object with one animation and two text boxes,
 * as the layout update functions of this unit see it
 */
struct LytObj {
    char unk00[0x4 - 0x0];       // at 0x0
    u8 mIsOpen;                  // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    RPSysLayout* mpLayout;       // at 0xC
    s32 mState;                  // at 0x10
    RPSysLytAnmObj* mpAnm;       // at 0x14
    RPSysLytTextBox* mpTextBox1; // at 0x18
    RPSysLytTextBox* mpTextBox2; // at 0x1C
    RPSysMessage* mpMessage;     // at 0x20
};

/**
 * @brief Second argument of the update functions that read field 0xC58
 */
struct UpdateArg {
    char unk00[0xC58 - 0x0]; // at 0x0
    s32 field_0xC58;         // at 0xC58
};

extern "C" void fn_803520F0(LytObj* pObj, UpdateArg* pArg) {
    RPSysLytAnmObj* pAnm;

    if (pArg->field_0xC58 < 2) {
        return;
    }

    if (pObj->mState == 0 && pObj->mIsOpen) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnm);
        pAnm = pObj->mpAnm;
        pAnm->restart();
        pObj->mState = 1;
    }
    if (pObj->mState == 1 && pObj->mpAnm->isFinished()) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mState = 0;
    }

    pObj->mpTextBox1->setMessage(pObj->mpMessage, 0x659B, pArg->field_0xC58 - 2, 0, 0.0);
    pObj->mpTextBox2->setMessage(pObj->mpMessage, 0x659B, pArg->field_0xC58 - 2, 0, 0.0);
    pObj->mpLayout->calc();
}
