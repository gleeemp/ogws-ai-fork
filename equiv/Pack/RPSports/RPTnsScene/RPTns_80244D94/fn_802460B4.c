// Behaviour-equivalent tier: the player widget's layout setup, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytWindow.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <nw4r/lyt.h>

// Data defined in other units
extern "C" {
const char* lbl_8038BFA4[];
const char* lbl_8038BFB8[];
char lbl_8038C000[];
}

extern "C" {
extern const char* const lbl_804C2EA0;
extern const char* const lbl_804C2EA4;
}

// fabricated: view of the player widget this function fills; the unit header's
// Unk80244D70 leaves the middle pane slots unnamed, while this body stores all
// nine from 0x24.
struct Unk802460B4Widget {
    char unk00[0xC - 0x0];         // at 0x0
    RPSysLayout* mpLayout;         // at 0xC
    RPSysLytAnmObj* mpAnm[5];      // at 0x10
    nw4r::lyt::Pane* mpPane[9];    // at 0x24
    RPSysLytTextBox* mpTextBox[2]; // at 0x48
    char unk50[0x58 - 0x50];       // at 0x50
    RPSysLytWindow* mpWindow;      // at 0x58
};

extern "C" void fn_802460B4(Unk802460B4Widget* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    EGG::Archive* pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);

    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_8038C000 + 0x323, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C000 + 0x341);

    s32 i;
    for (i = 4; i >= 0; i--) {
        pObj->mpAnm[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038BFA4[i]);
    }

    for (i = 8; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(lbl_8038BFB8[i]);
    }

    const char* pTextNames[2] = {lbl_804C2EA0, lbl_804C2EA4};
    for (i = 1; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    }

    pObj->mpWindow = pObj->mpLayout->findWindow(lbl_8038C000 + 0x354);
}
