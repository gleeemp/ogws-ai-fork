#include <Pack/RPSports/RPSportsCommon.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void __dt__18RPSysAppMiiManagerFv(RPSysAppMiiManager* pMgr,
                                             int freeFlag);

/**
 * @brief Destroys and optionally frees the specified Mii manager
 *
 * @param pMgr Mii manager to destroy
 * @param freeFlag Whether the manager should be freed
 * @return Destroyed manager
 */
extern "C" RPSysAppMiiManager* fn_801CE75C(RPSysAppMiiManager* pMgr,
                                           int freeFlag) {
    if (pMgr != NULL) {
        __dt__18RPSysAppMiiManagerFv(pMgr, 0);

        if (freeFlag > 0) {
            ::operator delete(pMgr);
        }
    }

    return pMgr;
}

// Declarations of functions and data defined in other units
extern "C" void __ct__18RPSysAppMiiManagerFUsPQ23EGG4Heap(RPSysAppMiiManager* pMgr,
                                                          u16 arg, EGG::Heap* pHeap);
extern "C" char lbl_803C1C60[];

/**
 * @brief Constructs the Mii manager
 *
 * @param pMgr Mii manager to construct
 * @param pHeap Heap to allocate from
 * @return Constructed manager
 */
extern "C" RPSysAppMiiManager* fn_801CE7B4(RPSysAppMiiManager* pMgr,
                                           EGG::Heap* pHeap) {
    __ct__18RPSysAppMiiManagerFUsPQ23EGG4Heap(pMgr, 0x3C, pHeap);
    *(void**)((u8*)pMgr + 8) = lbl_803C1C60;
    return pMgr;
}

// Declarations of functions and data defined in other units
extern "C" u8* spInstance__20RPSysResourceManager;
extern "C" char lbl_80383BD8[];
extern "C" u32* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    u8* pArchive, const char* pName, u32* pOut);

/**
 * @brief Loads the archive file named after every index of this manager
 *
 * @param pMgr Mii manager
 */
extern "C" void fn_801CE630(u8* pMgr) {
    u8* pArchive = *(u8**)(spInstance__20RPSysResourceManager + 0x2C);
    u16 i;

    for (i = 0; i < *(u16*)pMgr; i++) {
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

        strcpy(name, lbl_80383BD8);
        strcat(name, digits);
        strcat(name, lbl_80383BD8 + 0x10);

        *(u32*)(*(u8**)(pMgr + 0xC) + i * 4) = (u32)GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
            pArchive, name, NULL);
    }
}
