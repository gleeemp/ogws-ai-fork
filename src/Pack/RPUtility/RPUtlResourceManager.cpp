#include <Pack/RPUtility.h>
#include <Pack/RPSystem.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C1860[4];
extern "C" void* lbl_804BF698;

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
struct UnkResourceManager {
    void** mpVtbl;                   // at 0x0
    EGG::Archive* mppArchives[EArchive_Max]; // at 0x4
};

/**
 * @brief View of the singleton instance with its virtual interface
 */
class UnkResourceManagerObj {
public:
    virtual void vfn_0x8(int flag) = 0; // at 0x8
};

/**
 * @brief Gets the specified archive
 *
 * @param pObj Resource manager
 * @param archive Archive type
 */
extern "C" void* fn_801C15C4(UnkResourceManager* pObj, EArchive archive) {
    return pObj->mppArchives[archive];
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
 * @brief Loads the local archive of the current scene
 *
 * @param pObj Resource manager
 */
extern "C" void fn_801C161C(UnkResourceManager* pObj) {
    pObj->mppArchives[EArchive_GameLocal] =
        RPSysResourceManager::LoadGameLocalArchive();
}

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
 * @brief Destroys and optionally frees the specified resource manager
 *
 * @param pObj Resource manager to destroy
 * @param freeFlag Whether the resource manager should be freed
 * @return Destroyed resource manager
 */
extern "C" void* fn_801C168C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the singleton instance of this unit
 */
extern "C" void fn_801C16CC() {
    UnkResourceManagerObj* pObj = (UnkResourceManagerObj*)lbl_804BF698;

    if (pObj != NULL) {
        pObj->vfn_0x8(1);
    }

    lbl_804BF698 = NULL;
}

/**
 * @brief Creates the singleton instance of this unit
 */
extern "C" void fn_801C1710() {
    UnkResourceManager* pObj = new UnkResourceManager;

    if (pObj != NULL) {
        pObj->mpVtbl = (void**)lbl_803C1860;

        for (int i = 0; i < EArchive_Max; i++) {
            pObj->mppArchives[i] = NULL;
        }

        pObj->mppArchives[EArchive_StaticCommon] =
            RPSysResourceManager::instance()->GetStaticCommonArchive();
        pObj->mppArchives[EArchive_StaticLocal] =
            RPSysResourceManager::instance()->GetStaticLocalArchive();
    }

    lbl_804BF698 = pObj;
}
