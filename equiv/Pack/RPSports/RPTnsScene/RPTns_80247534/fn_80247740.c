// Behaviour-equivalent tier: the scene's layout setup, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <nw4r/lyt.h>

// Data defined in other units
extern "C" {
const char* lbl_8038C498[];
const char* lbl_8038C4A8[];
char lbl_8038C4B8[];
}

extern "C" {
extern const char* const lbl_804C2F18;
extern const char* const lbl_804C2F1C;
}

// Object operated on by this unit (only the fields this body reaches)
struct Unk80247534 {
    char unk00[0x8 - 0x0];         // at 0x0
    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnmObj[3];   // at 0xC
    nw4r::lyt::Pane* mpPane[2];    // at 0x18
    RPSysLytTextBox* mpTextBox[4]; // at 0x20
    u32 mState;                    // at 0x30
    s32 mNumber;                   // at 0x34
    wchar_t mText[0x80];           // at 0x38
};

struct TnsSceneView {
    char unk00[0x34 - 0x0];  // at 0x0
    RPSysMessage* mpMessage; // at 0x34
};

struct TnsSystemView {
    char unk00[0x8 - 0x0]; // at 0x0
    s32 mState;            // at 0x8
};

extern "C" TnsSceneView* lbl_804BF768;
extern "C" TnsSystemView* lbl_804BF770;

extern "C" void fn_80247740(Unk80247534* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    EGG::Archive* pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);

    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_8038C4B8 + 0x8C, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C4B8 + 0x97);

    s32 i = 0;
    const char* pAnmNames[3];
    const char* const* ppAnmName = lbl_8038C498;
    for (i = 0; i < 3; i++) {
        pAnmNames[i] = *ppAnmName++;
    }

    i = 2;
    do {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    } while (--i >= 0);

    const char* pPaneNames[2] = {lbl_804C2F18, lbl_804C2F1C};
    i = 1;
    do {
        pObj->mpPane[i] = pObj->mpLayout->findPane(pPaneNames[i]);
    } while (--i >= 0);

    const char* pTextNames[4];
    const char* const* ppTextName = lbl_8038C4A8;
    for (i = 0; i < 4; i++) {
        pTextNames[i] = *ppTextName++;
    }

    i = 3;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    } while (--i >= 0);

    RPSysMessage* pMessage = lbl_804BF768->mpMessage;
    switch (lbl_804BF770->mState) {
    case 1:
    case 2:
        pObj->mpTextBox[2]->setMessage(pMessage, 0x5410, 0, 0);
        pObj->mpTextBox[3]->setMessage(pMessage, 0x5410, 0, 0);
        break;

    case 3:
        pObj->mpTextBox[2]->setMessage(pMessage, 0x5406, 0, 0);
        pObj->mpTextBox[3]->setMessage(pMessage, 0x5406, 0, 0);
        break;
    }
}
