// Behaviour-equivalent tier: the batting count text's state machine - it
// sets up the count's text once the timer passes its threshold, then writes
// the count into the text box of the pane selected by its index.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>

extern "C" void fn_801C41F0(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" RPSysLytTextBox* fn_801C4528(void* pObj, s32 arg);
extern "C" s32 fn_8027402C(void* pObj);

extern void* lbl_804BF818;
extern f32 lbl_804C3E08;
extern f32 lbl_804C3E0C;
extern f32 lbl_804C3E10;

extern "C" s32 fn_8028A424(RPBsbCountTextObj* pObj) {
    switch (pObj->mUnk14) {
    case 0:
        fn_801C41F0(pObj->mpUnk24);
        pObj->mUnk18 = lbl_804C3E08;
        pObj->mUnk14 = pObj->mUnk14 + 1;
        break;
    case 1:
        if (pObj->mUnk18 >= lbl_804C3E0C) {
            RPBsbLytHolder* pB = pObj->mpUnk2C;
            s32 pA = pObj->mUnk1C;
            s32 idx = pObj->mUnk20;
            switch (idx) {
            case 0: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber(pA, buf, 0x20, false);
                fn_801C4528(pB, 0)->setText(buf, 0);
                break;
            }
            case 1: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber(pA, buf, 0x20, false);
                fn_801C4528(pB, 2)->setText(buf, 0);
                break;
            }
            }
            fn_801BFD20(pObj);
            pObj->mUnk14 = pObj->mUnk14 + 1;
        }
        break;
    case 2:
        break;
    }
    pObj->mUnk18 = pObj->mUnk18 + lbl_804C3E10;
    return 0;
}
