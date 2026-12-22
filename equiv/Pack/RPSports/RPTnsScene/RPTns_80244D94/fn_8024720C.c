// Behaviour-equivalent tier: the value widget's layout setup, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Data defined in other units
extern "C" {
const char* lbl_8038C3F8[];
char lbl_8038C410[];
}

extern "C" {
extern const char* const lbl_804C2F08;
extern const char* const lbl_804C2F0C;
}

extern "C" Unk80244BF768* lbl_804BF768;

extern "C" void fn_8024720C(Unk80244D98* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    EGG::Archive* pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);

    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_8038C410 + 0x65, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C410 + 0x70);

    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_804C2F08);
    pObj->mpPane = pObj->mpLayout->findPane(lbl_804C2F0C);

    s32 i;
    const char* pTextNames[6];
    const char* const* ppTextName = lbl_8038C3F8;
    for (i = 0; i < 6; i++) {
        pTextNames[i] = *ppTextName++;
    }

    i = 5;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    } while (--i >= 0);

    RPSysMessage* pMessage = lbl_804BF768->mpMessage;
    pObj->mpTextBox[2]->setMessage(pMessage, 0x533E, 0, 0);
    pObj->mpTextBox[3]->setMessage(pMessage, 0x533E, 0, 0);
    pObj->mpTextBox[4]->setMessage(pMessage, 0x533E, 1, 0);
    pObj->mpTextBox[5]->setMessage(pMessage, 0x533E, 1, 0);
}
