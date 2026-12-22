// Behaviour-equivalent tier: the training scene's layout and animation
// setup, written from the disassembly; certified by equiv_test, not by bytes.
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
const char* lbl_8038BF58[];
const char* lbl_8038BF78[];
char lbl_8038C000[];
}

// fabricated: view of the game manager at lbl_804BF730; this function reads
// its two message resources at 0x60 and 0x64.
struct Unk80246254Mgr {
    char unk00[0x60 - 0x0];    // at 0x0
    RPSysMessage* mpMessage;   // at 0x60
    RPSysMessage* mpMessage2;  // at 0x64
};

extern "C" Unk80246254Mgr* lbl_804BF730;

// fabricated: view of the table entries this function links together; the
// unit header's Unk80244D28Target leaves the four links and three animation
// slots unnamed.
struct Unk80246254Target {
    Unk80246254Target* mpNext[4]; // at 0x0
    char unk10[0x1C - 0x10];      // at 0x10
    RPSysLytAnmObj* mpAnm0;       // at 0x1C
    RPSysLytAnmObj* mpAnm1;       // at 0x20
    RPSysLytAnmObj* mpAnm2;       // at 0x24
    char unk28[0x2C - 0x28];      // at 0x28
};

// fabricated: view of the scene object this function fills; the unit header's
// Unk80244D28 leaves the pane, textbox and link slots unnamed.
struct Unk80246254Obj {
    char unk00[0x8 - 0x0];         // at 0x0
    RPSysLayout* mpLayout;         // at 0x8
    nw4r::lyt::Pane* mpPane[8];    // at 0xC
    RPSysLytTextBox* mpTextBox[11]; // at 0x2C
    char unk58[0x5C - 0x58];       // at 0x58
    Unk80244D70* mpWidget[4];      // at 0x5C
    Unk80244D4C* mpIndicator[4];   // at 0x6C
    char unk7C[0x150 - 0x7C];      // at 0x7C
    Unk80246254Target mTarget[8];  // at 0x150
    char unk2B0[0x2D8 - 0x2B0];    // at 0x2B0
};

extern "C" void fn_80240090(void* pObj);

extern "C" void fn_80246254(Unk80246254Obj* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    EGG::Archive* pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);

    void* pFile =
        RPSysResourceManager::GetFileFromArchive(pArchive, lbl_8038C000 + 0x323, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C000 + 0x35E);

    s32 i;
    for (i = 7; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(lbl_8038BF58[i]);
    }

    for (i = 10; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(lbl_8038BF78[i]);
    }

    RPSysMessage* pMessage = lbl_804BF730->mpMessage;
    RPSysMessage* pMessage2 = lbl_804BF730->mpMessage2;
    pObj->mpTextBox[0]->setMessage(pMessage, 0x52D0, 0, 0);
    pObj->mpTextBox[1]->setMessage(pMessage, 0x52DA, 0, 0);
    pObj->mpTextBox[2]->setMessage(pMessage, 0x52DA, 0, 0);
    pObj->mpTextBox[4]->setMessage(pMessage, 0x52DB, 0, 0);
    pObj->mpTextBox[5]->setMessage(pMessage, 0x52DB, 0, 0);
    pObj->mpTextBox[7]->setMessage(pMessage, 0x52DC, 0, 0);
    pObj->mpTextBox[8]->setMessage(pMessage, 0x52DC, 0, 0);
    pObj->mpTextBox[3]->setMessage(pMessage, 0x52E4, 0, 0);
    pObj->mpTextBox[6]->setMessage(pMessage, 0x52E4, 0, 0);
    pObj->mpTextBox[9]->setMessage(pMessage, 0x52E4, 0, 0);
    pObj->mpTextBox[10]->setMessage(pMessage2, 0x1C2, 1, 0);

    pObj->mTarget[0].mpNext[0] = &pObj->mTarget[3];
    pObj->mTarget[0].mpNext[1] = &pObj->mTarget[3];
    pObj->mTarget[0].mpNext[2] = &pObj->mTarget[2];
    pObj->mTarget[0].mpNext[3] = &pObj->mTarget[4];
    pObj->mTarget[1].mpNext[0] = &pObj->mTarget[7];
    pObj->mTarget[1].mpNext[1] = &pObj->mTarget[2];
    pObj->mTarget[1].mpNext[2] = &pObj->mTarget[5];
    pObj->mTarget[1].mpNext[3] = &pObj->mTarget[3];
    pObj->mTarget[2].mpNext[0] = &pObj->mTarget[1];
    pObj->mTarget[2].mpNext[1] = &pObj->mTarget[7];
    pObj->mTarget[2].mpNext[2] = &pObj->mTarget[4];
    pObj->mTarget[2].mpNext[3] = &pObj->mTarget[0];
    pObj->mTarget[3].mpNext[0] = &pObj->mTarget[0];
    pObj->mTarget[3].mpNext[1] = &pObj->mTarget[0];
    pObj->mTarget[3].mpNext[2] = &pObj->mTarget[1];
    pObj->mTarget[3].mpNext[3] = &pObj->mTarget[5];
    pObj->mTarget[4].mpNext[0] = &pObj->mTarget[5];
    pObj->mTarget[4].mpNext[1] = &pObj->mTarget[6];
    pObj->mTarget[4].mpNext[2] = &pObj->mTarget[0];
    pObj->mTarget[4].mpNext[3] = &pObj->mTarget[2];
    pObj->mTarget[5].mpNext[0] = &pObj->mTarget[6];
    pObj->mTarget[5].mpNext[1] = &pObj->mTarget[4];
    pObj->mTarget[5].mpNext[2] = &pObj->mTarget[3];
    pObj->mTarget[5].mpNext[3] = &pObj->mTarget[1];
    pObj->mTarget[6].mpNext[0] = &pObj->mTarget[4];
    pObj->mTarget[6].mpNext[1] = &pObj->mTarget[5];
    pObj->mTarget[6].mpNext[2] = &pObj->mTarget[3];
    pObj->mTarget[6].mpNext[3] = &pObj->mTarget[1];
    pObj->mTarget[7].mpNext[0] = &pObj->mTarget[2];
    pObj->mTarget[7].mpNext[1] = &pObj->mTarget[1];
    pObj->mTarget[7].mpNext[2] = &pObj->mTarget[4];
    pObj->mTarget[7].mpNext[3] = &pObj->mTarget[4];

    for (i = 6; i >= 4; i--) {
        pObj->mTarget[i].mpAnm1 =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038C000 + 0x371);
        pObj->mTarget[i].mpAnm0 =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038C000 + 0x371);
        pObj->mTarget[i].mpAnm2 =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038C000 + 0x394);
    }
    pObj->mTarget[7].mpAnm1 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038C000 + 0x3B5);
    pObj->mTarget[7].mpAnm0 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038C000 + 0x3B5);
    pObj->mTarget[7].mpAnm2 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, lbl_8038C000 + 0x3D6);

    for (i = 3; i >= 0; i--) {
        fn_80240090(pObj->mpWidget[i]);
        fn_80240090(pObj->mpIndicator[i]);
    }
}
