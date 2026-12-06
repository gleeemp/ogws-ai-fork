#include <Pack/RPSports/RPGolScene.h>
#include <Pack/RPSystem.h>

RP_SINGLETON_IMPL(RPGolResourceManager);

RPGolResourceManager::RPGolResourceManager() {
    for (int i = 0; i < EArchive_Max; i++) {
        mppArchives[i] = NULL;
    }
}

RPGolResourceManager::~RPGolResourceManager() {}

void RPGolResourceManager::getGameArchive(const char* pName) {
    RPGolResourceManager* pResMgr = instance();

    pResMgr->mppArchives[EArchive_GameCommon] =
        RPSysResourceManager::LoadGameCommonArchive();
    pResMgr->mppArchives[EArchive_GameStage] =
        RPSysResourceManager::LoadGameStageArchive(pName);
}

void* RPGolResourceManager::hasFile(const char* pName, EArchive archive) {
    return RPSysResourceManager::GetFileFromArchive(
        instance()->mppArchives[archive], pName);
}

bool RPGolResourceManager::checkFile(const char* pName, EArchive archive) {
    return (instance()->mppArchives[archive])->getFile(pName, NULL) != NULL;
}

RPGrpHandle RPGolResourceManager::createModel(const char* pName,
                                              EArchive archive) {
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();

    void* pFileData = RPSysResourceManager::GetFileFromArchive(
        (instance()->mppArchives[archive]), pName);
    return pResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFileData);
}
