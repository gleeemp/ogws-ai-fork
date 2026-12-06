#include <Pack/RPUtility.h>

#include <egg/core.h>

// Declarations of functions defined in this unit
extern "C" void fn_801BF6C4(void* pObj);

/**
 * @brief Creates map data for the specified chunk
 *
 * @param pChunk Chunk
 * @param field4 Field compared by find/count
 * @param pHeap Heap to allocate from
 */
extern "C" void* fn_801BF658(RPUtlMapData::Chunk* pChunk, u16 field4,
                            EGG::Heap* pHeap) {
    u8* pData = (u8*)new (pHeap) RPUtlMapData;

    if (pData != NULL) {
        *(RPUtlMapData::Chunk**)pData = pChunk;
        *(u16*)(pData + 4) = field4;
    }

    fn_801BF6C4(pData);
    return pData;
}

/**
 * @brief Gets the entry with the specified index
 *
 * @param idx Entry index
 */
RPUtlMapDataEntry* RPUtlMapData::find(u32 idx) {
    RPUtlMapDataEntry* pResult = NULL;
    u16 num = mpChunk->mNumEntries;
    u16 found = 0;

    for (u16 i = 0; i < num; i++) {
        RPUtlMapDataEntry* pEntry = &mpChunk->mpEntries[i];
        u16 field4 = mField4;
        bool isMatch = false;

        if (pEntry->mField4 == 0 || pEntry->mField4 == field4) {
            isMatch = true;
        }

        if (isMatch) {
            if (found == idx) {
                pResult = pEntry;
                break;
            }

            found++;
        }
    }

    return pResult;
}

/**
 * @brief Gets the number of entries in this map data
 */
u16 RPUtlMapData::count() {
    u16 num = 0;
    u16 i = 0;
    u16 chunkNum = mpChunk->mNumEntries;

    if (chunkNum != 0) {
        u16 field4 = mField4;
        while (i < chunkNum) {
            RPUtlMapDataEntry* pEntry = &mpChunk->mpEntries[i];
            bool isMatch = false;
            if (pEntry->mField4 == 0 || pEntry->mField4 == field4) {
                isMatch = true;
            }
            if (isMatch) {
                num = num + 1;
            }
            i++;
        }
    }

    return num;
}
