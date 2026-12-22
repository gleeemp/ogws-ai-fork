#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80242FD8.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Extern Data
//! @brief Animation names, indexed by [animation * 2 + mode]
struct AnmNameTable {
    const char* pNames[6][2];
};
extern AnmNameTable lbl_8038BC18;
//! @brief Pane names
struct PaneNameTable {
    const char* pNames[7];
};
extern PaneNameTable lbl_8038BC48;
//! @brief Layout resource name table
extern char lbl_8038BC64[];

/**
 * @brief Destructor
 */
Unk803C4CB4::~Unk803C4CB4() {}

/**
 * @brief Destructor
 */
Unk803C4C90::~Unk803C4C90() {}

/**
 * @brief Creates the layout of this scene and finds its panes
 */
void Unk803C4CB4::v0() {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), lbl_8038BC64 + 0x155,
        NULL);
    pAccessor->mountArchive(pFile, NULL);

    mpLayout = RPSysLayout::create(
        NULL, pAccessor,
        mIndex == 0 ? lbl_8038BC64 + 0x163 : lbl_8038BC64 + 0x176);

    AnmNameTable anmNames = lbl_8038BC18;

    for (s32 i = 5; i >= 0; i--) {
        mpAnmObj[i] = mpLayout->createAnmObj(NULL, pAccessor,
                                            anmNames.pNames[i][mIndex]);
    }

    PaneNameTable paneNames = lbl_8038BC48;

    for (s32 i = 6; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames.pNames[i]);
    }
}
