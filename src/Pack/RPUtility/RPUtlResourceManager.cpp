#include <Pack/RPUtility.h>
#include <Pack/RPSystem.h>

/**
 * @brief Archive type
 */
enum EArchive {
    EArchive_GameCommon,  //!< Common assets for the current scene
    EArchive_GameLocal,   //!< Local assets for the current scene
    EArchive_GameStage,   //!< Stage assets for the current scene
    EArchive_StaticCommon,//!< Static common assets
    EArchive_StaticLocal, //!< Static local assets

    EArchive_Max
};

/**
 * @brief Singleton instance of this unit
 */
class UnkResourceManager {
public:
    UnkResourceManager() {
        for (int i = 0; i < EArchive_Max; i++) {
            mppArchives[i] = NULL;
        }

        mppArchives[EArchive_StaticCommon] =
            RPSysResourceManager::instance()->GetStaticCommonArchive();
        mppArchives[EArchive_StaticLocal] =
            RPSysResourceManager::instance()->GetStaticLocalArchive();
    }
    virtual ~UnkResourceManager(); // at 0x8

    EGG::Archive* mppArchives[EArchive_Max]; // at 0x4
};

// Declarations of data defined in this unit
UnkResourceManager* lbl_804BF698;

/**
 * @brief Creates the singleton instance of this unit
 */
extern "C" void fn_801C1710() {
    lbl_804BF698 = new UnkResourceManager;
}

/**
 * @brief Destroys the singleton instance of this unit
 */
extern "C" void fn_801C16CC() {
    delete lbl_804BF698;
    lbl_804BF698 = NULL;
}

/**
 * @brief Destroys the resource manager
 */
UnkResourceManager::~UnkResourceManager() {}

/**
 * @brief Loads the common archive of the current scene
 *
 * @param pObj Resource manager
 */
extern "C" void fn_801C1654(UnkResourceManager* pObj) {
    pObj->mppArchives[EArchive_GameCommon] =
        RPSysResourceManager::LoadGameCommonArchive();
}

/**
 * @brief Loads the local archive of the current scene
 *
 * @param pObj Resource manager
 */
extern "C" void fn_801C161C(UnkResourceManager* pObj) {
    pObj->mppArchives[EArchive_GameLocal] =
        RPSysResourceManager::LoadGameLocalArchive();
}

/**
 * @brief Loads the stage archive of the specified scene
 *
 * @param pObj Resource manager
 * @param pName Scene name
 */
extern "C" void fn_801C15E8(UnkResourceManager* pObj, const char* pName) {
    pObj->mppArchives[EArchive_GameStage] =
        RPSysResourceManager::LoadGameStageArchive(pName);
}

/**
 * @brief Gets the specified file from the specified archive
 *
 * @param pObj Resource manager
 * @param pName File name
 * @param archive Archive type
 */
extern "C" void* fn_801C15D4(UnkResourceManager* pObj, const char* pName,
                             EArchive archive) {
    return RPSysResourceManager::GetFileFromArchive(pObj->mppArchives[archive],
                                                    pName);
}

/**
 * @brief Gets the specified archive
 *
 * @param pObj Resource manager
 * @param archive Archive type
 */
extern "C" void* fn_801C15C4(UnkResourceManager* pObj, EArchive archive) {
    return pObj->mppArchives[archive];
}
