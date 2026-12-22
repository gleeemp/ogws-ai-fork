#include <Pack/RPSports/RPSportsCommon.h>
#include <string.h>

/**
 * @brief Constructor
 *
 * @param pHeap Heap to use for allocations
 */
RPSportsAppMiiManager::RPSportsAppMiiManager(EGG::Heap* pHeap)
    : RPSysAppMiiManager(60, pHeap) {}

/**
 * @brief Destructor
 */
RPSportsAppMiiManager::~RPSportsAppMiiManager() {}

/**
 * @brief Loads the Mii data resources
 */
void RPSportsAppMiiManager::LoadResource() {
    EGG::Archive* pArchive =
        RP_GET_INSTANCE(RPSysResourceManager)->GetStaticCommonArchive();
    u16 i;

    for (i = 0; i < mNumData; i++) {
        char digits[4];
        char name[0x48];

        digits[0] = '0';
        if (i / 10 == 0) {
            digits[1] = '0';
        } else {
            digits[1] = (i % 100) / 10 + '0';
        }
        digits[2] = i % 10 + '0';
        digits[3] = '\0';

        strcpy(name, "CPUMii/cpu_mii_");
        strcat(name, digits);
        strcat(name, ".rcd");

        mppCharData[i] = (RFLCharData*)RPSysResourceManager::GetFileFromArchive(
            pArchive, name);
    }
}
