// Behaviour-equivalent tier: builds the training result screen's layout from
// its archive, creates its eight animation objects and eleven panes, then the
// two list nodes that describe its text and animation sets and links them.
#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_80201A48.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>

#include <Pack/RPSystem/RPSysResourceManager.h>

#include <nw4r/lyt.h>

extern "C" {

// Data defined in this unit
extern char lbl_80389958[];
extern const char* lbl_803C3198[];
extern const char* lbl_803C31B8[11];

// Functions defined in other units
void* fn_801F17D4(void* pMem, void* pInfo);
void fn_801F1CB0(void* pList, void* pNode);
void fn_801F1CDC(void* pList, void* pArg);

/**
 * @brief Node linked into the list built by this function
 */
struct Unk80202F04Node {
    u8 pad_00[0x10];            // at 0x0
    Unk80202F04Node* field_0x10; // at 0x10
    Unk80202F04Node* field_0x14; // at 0x14
};

/**
 * @brief Arguments of the node constructor
 */
struct Unk80202F04NodeInfo {
    s32 field_00;                  // at 0x0
    RPSysLayout* pLayout;          // at 0x4
    RPSysLytResAccessor* pAccessor; // at 0x8
    const char* pPaneName;         // at 0xC
    const char* pBoundingName;     // at 0x10
    const char* pAnmNameA;         // at 0x14
    const char* pAnmNameB;         // at 0x18
    const char* pAnmNameC;         // at 0x1C
};

/**
 * @brief List at offset 0x2C, as far as this function sees it
 */
struct Unk80202F04List {
    void** mpVTable; // at 0x0
    void* mpHead;    // at 0x4
};

/**
 * @brief Object operated on by this function
 */
struct Unk80202F04View {
    u8 pad_00[0x2C];             // at 0x0
    Unk80202F04List mList;       // at 0x2C
    u8 pad_34[0x16C - 0x34];      // at 0x34
    RPSysMessage* pMessage;      // at 0x16C
    RPSysLayout* pLayout;        // at 0x170
    RPSysLytAnmObj* pAnmObjs[8]; // at 0x174
    nw4r::lyt::Pane* pPanes[11]; // at 0x194
};

/**
 * @brief Builds the layout, panes and list nodes of the training result screen
 *
 * @param pObj Object
 * @param pArchive Archive holding the layout resources
 * @param pMessage Message holder
 */
void fn_80202F04(Unk80202F04View* pObj, EGG::Archive* pArchive,
                 RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80389958 + 0x541, NULL);
    pAccessor->mountArchive(pFile, NULL);

    pObj->pLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_80389958 + 0x554);

    for (s32 i = 0; i < 8; i++) {
        pObj->pAnmObjs[i] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_803C3198[i]);
    }
    for (s32 i = 0; i < 11; i++) {
        pObj->pPanes[i] = pObj->pLayout->findPane(lbl_803C31B8[i]);
    }

    Unk80202F04NodeInfo info = {};
    info.pLayout = pObj->pLayout;
    info.pAccessor = pAccessor;
    info.pPaneName = lbl_80389958 + 0x16A;
    info.pBoundingName = lbl_80389958 + 0x56C;
    info.pAnmNameA = lbl_80389958 + 0xB1;
    info.pAnmNameC = lbl_80389958 + 0xD9;

    Unk80202F04Node* pNodeA = (Unk80202F04Node*)::operator new(0x44);
    if (pNodeA != NULL) {
        pNodeA = (Unk80202F04Node*)fn_801F17D4(pNodeA, &info);
    }

    info.field_00 = 1;
    info.pPaneName = lbl_80389958 + 0x176;
    info.pBoundingName = lbl_80389958 + 0x578;

    Unk80202F04Node* pNodeB = (Unk80202F04Node*)::operator new(0x44);
    if (pNodeB != NULL) {
        pNodeB = (Unk80202F04Node*)fn_801F17D4(pNodeB, &info);
    }

    pNodeA->field_0x10 = pNodeB;
    pNodeB->field_0x14 = pNodeA;
    fn_801F1CB0(&pObj->mList, pNodeB);
    fn_801F1CB0(&pObj->mList, pNodeA);
    fn_801F1CDC(&pObj->mList, pArchive);
}

} // extern "C"
