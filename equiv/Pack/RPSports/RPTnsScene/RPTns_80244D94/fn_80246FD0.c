// Behaviour-equivalent tier: the value widget's flag state machine and number
// display, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

extern "C" void fn_80246FD0(Unk80244D98* pObj) {
    if (pObj->mFlags & 1) {
        if (!(pObj->mFlags & 2)) {
            pObj->mFlags = (pObj->mFlags | 2) & ~4;
            pObj->mpLayout->startDynAnmIn(0);
        } else if (pObj->mpLayout->isFinishedDynAnmIn()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    } else {
        bool bPlaying = false;
        bool bActive = (pObj->mFlags & 2) != 0;
        if (!bActive) {
            if (pObj->mFlags & 4) {
                bPlaying = true;
            }
        }

        if (bPlaying) {
            return;
        }

        if (bActive) {
            pObj->mFlags &= ~6;
            pObj->mpLayout->startDynAnmOut(0);
        } else if (pObj->mpLayout->isFinishedDynAnmOut()) {
            pObj->mFlags |= 4;
        } else {
            pObj->mFlags &= ~4;
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pObj->mNumber, pObj->mBuf,
                                                0x80, false);
    pObj->mpTextBox[0]->setText(pObj->mBuf, 0);
    pObj->mpTextBox[1]->setText(pObj->mBuf, 0);

    s32 singular = RPSysStringUtility::IsSingular(pObj->mNumber);
    pObj->mpTextBox[2]->SetVisible(singular);
    pObj->mpTextBox[3]->SetVisible(singular);
    pObj->mpTextBox[4]->SetVisible(!singular);
    pObj->mpTextBox[5]->SetVisible(!singular);

    pObj->mpLayout->calc();
}
