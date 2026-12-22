// Behaviour-equivalent tier: the player-select layout's setup - the layout
// and its animation objects, the pane lookups, the two message boxes, and
// the four entries' archive hook.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

extern "C" void fn_801C4034(void* pArchive, const char* pName,
                            RPSysLytResAccessor* pAccessor);
extern "C" char lbl_80387168[];
extern "C" Unk801E7EB4Obj* lbl_804BF710;

extern "C" void fn_801E8ED0(Unk801E7EB4Layout* pObj, EGG::Archive* pArchive) {
    fn_801C4034(pArchive, lbl_80387168 + 0x184, pObj->mpUnk04);

    pObj->mpLayout =
        RPSysLayout::create(NULL, pObj->mpUnk04, lbl_80387168 + 0x195);

    const char* inOut[2] = {lbl_80387168, lbl_80387168 + 0x21};
    const char* activePush[2] = {lbl_80387168 + 0x43, lbl_80387168 + 0x69};

    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnk24[i] =
            pObj->mpLayout->createAnmObj(NULL, pObj->mpUnk04, inOut[i]);
    }

    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            pObj->mpUnk2C[i][j] =
                pObj->mpLayout->createAnmObj(NULL, pObj->mpUnk04, activePush[i]);
        }
    }

    char buf[0x20];
    for (s32 i = 0; i < 2; i++) {
        snprintf(buf, sizeof(buf), lbl_80387168 + 0x1AB, i);
        pObj->mpUnk3C[i] = pObj->mpLayout->findPane(buf);
    }

    for (s32 i = 0; i < 2; i++) {
        snprintf(buf, sizeof(buf), lbl_80387168 + 0x1B9, i);
        pObj->mpPanes[i] = pObj->mpLayout->findPane(buf);
    }

    RPSysMessage* pMessage = lbl_804BF710->mpUnk74;
    pObj->mpLayout->findTextBox(lbl_80387168 + 0x1C7)
        ->setMessage(pMessage, 0x28A, 0, 0);
    pObj->mpLayout->findTextBox(lbl_80387168 + 0x1D3)
        ->setMessage(pMessage, 0x28B, 0, 0);

    for (s32 i = 0; i < 4; i++) {
        pObj->mpEntries[i]->unk08(pArchive);
    }
}
