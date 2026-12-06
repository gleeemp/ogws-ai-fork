#ifndef RP_UTILITY_GAME_RESOURCE_MGR_H
#define RP_UTILITY_GAME_RESOURCE_MGR_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <egg/core.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Holds the archives that make up the current game
 */
class RPUtlGameResourceMgr : public RP_DEBUG_STUB_2 {
public:
    //! Number of archives held by this manager
    static const int ARCHIVE_MAX = 5;

public:
    /**
     * @brief Constructor
     */
    RPUtlGameResourceMgr() {
        EGG::Archive** pp = &mppArchives[ARCHIVE_MAX - 1];
        for (int i = ARCHIVE_MAX - 1; i >= 0; i--) {
            *pp-- = NULL;
        }
    }

    virtual ~RPUtlGameResourceMgr(); // at 0x8

    /**
     * @brief Gets the current instance of this manager
     */
    static RPUtlGameResourceMgr* instance() {
        return spInstance;
    }

    /**
     * @brief Gets one of this game's archives
     *
     * @param idx Archive index
     */
    EGG::Archive* getArchive(u32 idx) {
        return mppArchives[idx];
    }

    //! Creates the instance of this manager
    static void create();
    //! Destroys the instance of this manager
    static void destroy();

    void init(const char* pStageName);

    /**
     * @brief Gets the specified file from one of this game's archives
     *
     * @param pName File name
     * @param idx Archive index
     */
    void* getFile(const char* pName, u32 idx);

private:
    //! Archives that make up the current game
    EGG::Archive* mppArchives[ARCHIVE_MAX]; // at 0x4

    //! Current instance of this manager
    static RPUtlGameResourceMgr* spInstance;
};

//! @}

#endif
