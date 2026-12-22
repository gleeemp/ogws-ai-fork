#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsbPIBbl.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>

extern "C" void* fn_801C4528(void* pObj, s32 idx);
extern "C" void* fn_801C4538(void* pObj, s32 idx);
extern "C" void fn_801C4308(void* pPane, const char* pName);
extern "C" void fn_801C45A0(void* pObj);

extern "C" const char* lbl_8038DDF0[8];
extern "C" const char lbl_8038DE10[];
extern "C" Unk80201A48Mgr* lbl_804BF730;

/**
 * @brief Flag byte at 0xB7 of a pane or text box; bit 0 is cleared
 */
struct RPBsbPIBblFlagged {
    u8 pad_00[0xB7]; // at 0x0
    u8 mFlagsB7;     // at 0xB7
};

/**
 * @brief Rebuilds the text boxes of the layout
 */
extern "C" void fn_8028B880(RPBsbPIBblLyt* pObj) {
    pObj->mState = 0;
    pObj->mpLayout->unbindAllAnmObj();

    fn_801C4308(fn_801C4538(pObj, 0), (const char*)lbl_8038DE10 + 0xC4);
    fn_801C4308(fn_801C4538(pObj, 1), (const char*)lbl_8038DE10 + 0xED);

    ((RPBsbPIBblFlagged*)fn_801C4528(pObj, 3))->mFlagsB7 &= ~1;
    ((RPBsbPIBblFlagged*)fn_801C4528(pObj, 4))->mFlagsB7 &= ~1;

    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 4; j++) {
            wchar_t buf[0x20];
            RPSysStringUtility::GetStringHalfSizeNumber(0, buf, 0x20, false);
            RPSysLytTextBox* pBox = pObj->mpLayout->findTextBox(lbl_8038DDF0[i * 4 + j]);
            ((RPBsbPIBblFlagged*)pBox)->mFlagsB7 &= ~1;
            pBox->setText(buf, 0);
        }
    }

    RPSysLytTextBox* pBox = pObj->mpLayout->findTextBox((const char*)lbl_8038DE10 + 0x104);
    pBox->setMessage(lbl_804BF730->mpMessage, 0x56E0, 0, 0);
    fn_801C45A0(pObj);
}
