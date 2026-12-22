#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// Declarations of functions defined in other units
extern "C" void* fn_801F17D4(void* pMem, void* pInfo);
extern "C" void fn_801F1CB0(void* pList, void* pNode);
extern "C" void fn_801F1CDC(void* pList, void* pArg);

// Declarations of data defined in other units
extern "C" const char* lbl_80389638[];
extern "C" const char lbl_8038969C[];

/**
 * @brief Training result layout and its panes
 */
struct TrainingResultLayout { // fabricated: this layout object has no header yet
    RPSysLayout* mpLayout;          // at 0x00
    RPSysLytAnmObj* mpAnmObjs[1];   // at 0x04
    nw4r::lyt::Pane* mpPanes[3];    // at 0x08
    RPSysLytPicture* mpPics[2];     // at 0x14
    RPSysLytWindow* mpWins[1];      // at 0x1C
    RPSysLytTextBox* mpTexts[5];    // at 0x20
};

/**
 * @brief Creates the layout, animations and panes of the training result screen
 *
 * Defined in this unit's matching source; declared here for the call.
 */
extern "C" void fn_80200BC0(TrainingResultLayout* pObj,
                           RPSysLytResAccessor* pAccessor, RPSysMessage* pMessage);

/**
 * @brief Menu manager holding the training result state
 */
struct TrainingMenuMgr { // fabricated: only the fields read here are known
    u8 pad_00[0x48]; // at 0x0
    s32 field_0x48;  // at 0x48
    u8 pad_4C[0x8];  // at 0x4C
    s32 field_0x54;  // at 0x54
};

// Declarations of data defined in other units
extern "C" TrainingMenuMgr* lbl_804BF730;

/**
 * @brief Node created for each training result list
 */
struct TrainingResultNode { // fabricated: constructed by fn_801F17D4
    u8 pad_00[0x10];                // at 0x0
    TrainingResultNode* field_0x10; // at 0x10
    TrainingResultNode* field_0x14; // at 0x14
};

/**
 * @brief Arguments of the node constructor
 */
struct TrainingResultNodeInfo { // fabricated: read by fn_801F17D4
    s32 field_0x00;                 // at 0x0
    RPSysLayout* pLayout;           // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;          // at 0xC
    const char* pBoundingName;      // at 0x10
    const char* pAnmNameA;          // at 0x14
    const char* pAnmNameB;          // at 0x18
    const char* pAnmNameC;          // at 0x1C
};

/**
 * @brief Training result object
 */
struct TrainingResult { // fabricated: this object has no header yet
    u8 pad_00[0x20];                      // at 0x0
    RPSysMessage* pMessage;               // at 0x20
    RPSysLayout* pLayout;                 // at 0x24
    RPSysLytAnmObj* pAnmObjs[5];          // at 0x28
    nw4r::lyt::Pane* pPanes[9];           // at 0x3C
    RPSysLytTextBox* pTextBoxes[3];       // at 0x60
    u8 pad_6C[0x4];                       // at 0x6C
    TrainingResultLayout* pSubLayouts[4]; // at 0x70
};

/**
 * @brief Builds the layout, panes and list of the training result screen
 *
 * @param pObj Object
 * @param pArchive Archive holding the layout files
 * @param pMessage Message holder
 */
extern "C" void fn_80200D38(TrainingResult* pObj, EGG::Archive* pArchive,
                           RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    const char* const* ppName = lbl_80389638;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_8038969C + 0x1D4, NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038969C + 0x1E7);

    const char* pAnmNames[5] = {ppName[0], ppName[1], ppName[2], ppName[3],
                                ppName[4]};
    for (s32 i = 4; i >= 0; i--) {
        pObj->pAnmObjs[i] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    const char* pPaneNames[9] = {
        ppName[5], ppName[6], ppName[7], ppName[8], ppName[9], ppName[10],
        ppName[11], ppName[12], ppName[13]};
    for (s32 i = 8; i >= 0; i--) {
        pObj->pPanes[i] = pObj->pLayout->findPane(pPaneNames[i]);
    }

    const char* pTextBoxNames[3] = {ppName[14], ppName[15], ppName[16]};
    for (s32 i = 2; i >= 0; i--) {
        pObj->pTextBoxes[i] = pObj->pLayout->findTextBox(pTextBoxNames[i]);
    }

    TrainingMenuMgr* pMgr = lbl_804BF730;
    s32 mode = pMgr->field_0x54;
    s32 state = pMgr->field_0x48;
    s32 id = 0x74A4;
    switch (mode) {
    case 1:
        switch (state) {
        case 0:
            id = 0x74A4;
            break;
        case 1:
            id = 0x74A5;
            break;
        case 2:
            id = 0x74A6;
            break;
        }
        break;
    case 0:
        switch (state) {
        case 0:
            id = 0x74A7;
            break;
        case 1:
            id = 0x74A9;
            break;
        case 2:
            id = 0x74A8;
            break;
        }
        break;
    case 4:
        switch (state) {
        case 0:
            id = 0x74AA;
            break;
        case 1:
            id = 0x74AC;
            break;
        case 2:
            id = 0x74AB;
            break;
        }
        break;
    case 2:
        switch (state) {
        case 0:
            id = 0x74AD;
            break;
        case 1:
            id = 0x74AE;
            break;
        case 2:
            id = 0x74AF;
            break;
        }
        break;
    case 3:
        switch (state) {
        case 0:
            id = 0x74B2;
            break;
        case 1:
            id = 0x74B1;
            break;
        case 2:
            id = 0x74B0;
            break;
        }
        break;
    }

    pObj->pTextBoxes[0]->setMessage(pMessage, id, 0, 0);
    pObj->pTextBoxes[1]->setMessage(pMessage, 0x74B8, 0, 0);
    pObj->pTextBoxes[2]->setMessage(pMessage, 0x74B9, 0, 0);

    for (s32 i = 3; i >= 0; i--) {
        fn_80200BC0(pObj->pSubLayouts[i], pAccessor, pObj->pMessage);
    }

    TrainingResultNodeInfo info = {};
    info.pLayout = pObj->pLayout;
    info.pAccessor = pAccessor;
    info.pPaneName = lbl_8038969C + 0x1FF;
    info.pBoundingName = lbl_8038969C + 0x20B;
    info.pAnmNameA = lbl_8038969C + 0x217;
    info.pAnmNameC = lbl_8038969C + 0x23F;

    TrainingResultNode* pNodeA = (TrainingResultNode*)::operator new(0x44);
    if (pNodeA != NULL) {
        pNodeA = (TrainingResultNode*)fn_801F17D4(pNodeA, &info);
    }

    info.field_0x00 = 1;
    info.pPaneName = lbl_8038969C + 0x265;
    info.pBoundingName = lbl_8038969C + 0x271;

    TrainingResultNode* pNodeB = (TrainingResultNode*)::operator new(0x44);
    if (pNodeB != NULL) {
        pNodeB = (TrainingResultNode*)fn_801F17D4(pNodeB, &info);
    }

    pNodeA->field_0x10 = pNodeB;
    pNodeB->field_0x14 = pNodeA;
    fn_801F1CB0(pObj, pNodeB);
    fn_801F1CB0(pObj, pNodeA);
    fn_801F1CDC(pObj, pArchive);
}
