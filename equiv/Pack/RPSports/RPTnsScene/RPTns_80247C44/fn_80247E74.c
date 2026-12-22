#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80247C44.h>

/**
 * @brief Names of the panes the text layout animates
 */
struct PaneNames {
    const char* pNames[3];
};

extern "C" {
// Data left in the retail binary, not yet reproduced from source
extern const PaneNames lbl_8038C568;    // Pane names
extern const char lbl_8038C574[];       // Archive and layout names
extern const char* const lbl_804C2F28;  // Animation name
extern const char* const lbl_804C2F2C;  // Animation name
extern const char* const lbl_804C2F30;  // Text box name
extern const char* const lbl_804C2F34;  // Text box name
}

/**
 * @brief Creates the layout of the object, its animations, panes and text boxes
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_80247E74(Unk803C4DE8* pObj) {
    const char* pAnmNames[2];
    PaneNames paneNames;
    const char* pTextNames[2];
    EGG::Archive* pArchive;
    RPSysLytResAccessor* pAccessor;
    s32 i;

    pAccessor = RPSysLytResAccessor::create(NULL);

    pArchive = RPUtlGameResourceMgr::instance()->getArchive(1);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(pArchive,
                                                 lbl_8038C574 + 0x73),
        NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C574 + 0x7E);

    pAnmNames[0] = lbl_804C2F28;
    pAnmNames[1] = lbl_804C2F2C;

    for (i = 1; i >= 0; i--) {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    paneNames = lbl_8038C568;

    for (i = 2; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(paneNames.pNames[i]);
    }

    pTextNames[0] = lbl_804C2F30;
    pTextNames[1] = lbl_804C2F34;

    for (i = 1; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    }
}
