#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80242FD8.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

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
        RPUtlGameResourceMgr::instance()->getArchive(1), "ballScore.arc", NULL);
    pAccessor->mountArchive(pFile, NULL);

    mpLayout = RPSysLayout::create(
        NULL, pAccessor,
        mIndex == 0 ? "ballScore_00.brlyt" : "ballScore_01.brlyt");

    //! Animation names, indexed by [animation * 2 + mode]
    const char* anmNames[6][2] = {
        {"ballScore_00_changeWPane_00.brlan", "ballScore_01_changeWPane_00.brlan"},
        {"ballScore_00_changeWPane_01.brlan", "ballScore_01_changeWPane_01.brlan"},
        {"ballScore_00_changeWPane_02.brlan", "ballScore_01_changeWPane_02.brlan"},
        {"ballScore_00_in_00.brlan", "ballScore_01_in_00.brlan"},
        {"ballScore_00_in_00.brlan", "ballScore_01_in_00.brlan"},
        {"ballScore_00_in_00.brlan", "ballScore_01_in_00.brlan"},
    };

    for (s32 i = 5; i >= 0; i--) {
        mpAnmObj[i] =
            mpLayout->createAnmObj(NULL, pAccessor, anmNames[i][mIndex]);
    }

    //! Pane names
    const char* paneNames[7] = {
        "W_window_00",  "P_ballOff_00", "P_ballOff_01", "P_ballOff_02",
        "P_ballOn_00",  "P_ballOn_01",  "P_ballOn_02",
    };

    for (s32 i = 6; i >= 0; i--) {
        mpPane[i] = mpLayout->findPane(paneNames[i]);
    }
}
