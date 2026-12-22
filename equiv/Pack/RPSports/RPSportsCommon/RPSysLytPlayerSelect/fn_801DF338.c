#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

extern "C" const char lbl_80385B28[];
extern "C" const char* lbl_80385B1C[];

extern "C" void fn_801DF338(RPSysLytPlayerSelect* pThis, RPSysMessage* pMsg,
                             s32 player, bool isCpu) {
    RPSysLytTextBox* pTextBox =
        pThis->mpLayout->findTextBox(lbl_80385B28 + 0x59E);
    if (isCpu) {
        pTextBox->setMessage(pMsg, 0x258, 1, 0);
    } else {
        wchar_t buffer[8];
        RPSysStringUtility::GetStringHalfSizeNumber(player + 1, buffer, 8,
                                                    false);
        pTextBox->setMessage(pMsg, 0x258, 0, 1, buffer);
    }

    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x4F9);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[45], pPane, true);
    pThis->mAnmObjs[45]->restart();

    for (int i = 0; i < 3; i++) {
        pThis->mpLayout->findWindow(lbl_80385B1C[i])
            ->applyPlayerColor(player, false);
    }
}
