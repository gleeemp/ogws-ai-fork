// Behaviour-equivalent tier: the player marker's layout setup, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Data defined in other units
extern "C" {
char lbl_8038C000[];
}

extern "C" {
extern const char* const lbl_804C2EA8;
extern const char* const lbl_804C2EAC;
extern const char* const lbl_804C2EB0;
extern const char* const lbl_804C2EB4;
}

extern "C" void fn_80245FC0(Unk80244D4C* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    EGG::Archive* pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);

    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_8038C000 + 0x323, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C000 + 0x32E);

    const char* pAnmNames[2] = {lbl_804C2EA8, lbl_804C2EAC};
    s32 i;
    for (i = 1; i >= 0; i--) {
        (&pObj->mpAnm0)[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    const char* pPaneNames[2] = {lbl_804C2EB0, lbl_804C2EB4};
    for (i = 1; i >= 0; i--) {
        (&pObj->mpPane0)[i] = pObj->mpLayout->findPane(pPaneNames[i]);
    }
}
