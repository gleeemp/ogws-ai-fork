#include <Pack/RPUtility.h>

#include <Pack/RPSystem/RPSysResourceManager.h>

RPUtlGameResourceMgr* RPUtlGameResourceMgr::spInstance;

RPUtlGameResourceMgr::~RPUtlGameResourceMgr() {
    // Stubbed for release
}

/**
 * @brief Creates the instance of this manager
 */
void RPUtlGameResourceMgr::create() {
    spInstance = new RPUtlGameResourceMgr();
}

/**
 * @brief Destroys the instance of this manager
 */
void RPUtlGameResourceMgr::destroy() {
    delete spInstance;
    spInstance = NULL;
}

/**
 * @brief Loads this game's archives
 *
 * @param pStageName Name of the current stage's archive
 */
void RPUtlGameResourceMgr::init(const char* pStageName) {
    mppArchives[0] = RPSysResourceManager::LoadGameCommonArchive();
    mppArchives[1] = RPSysResourceManager::LoadGameLocalArchive();

    if (pStageName != NULL) {
        mppArchives[2] = RPSysResourceManager::LoadGameStageArchive(pStageName);
    }

    mppArchives[3] =
        RPSysResourceManager::instance()->GetStaticCommonArchive();
    mppArchives[4] =
        RPSysResourceManager::instance()->GetStaticLocalArchive();
}

/**
 * @brief Gets the specified file from one of this game's archives
 *
 * @param pName File name
 * @param idx Archive index
 */
void* RPUtlGameResourceMgr::getFile(const char* pName, u32 idx) {
    return RPSysResourceManager::GetFileFromArchive(mppArchives[idx], pName);
}
