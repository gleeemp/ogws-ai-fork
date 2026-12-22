// Behaviour-equivalent tier: returns the idx-th chunk entry whose filter byte is
// unset or equal to this map data's own, or NULL when there are fewer of them.
#include <Pack/RPUtility.h>

extern "C" RPUtlMapDataEntry* find__12RPUtlMapDataFUl(RPUtlMapData* pThis,
                                                       u32 idx) {
    RPUtlMapDataEntry* pResult = NULL;
    u16 chunkNum = pThis->mpChunk->mNumEntries;
    u16 found = 0;

    for (u16 i = 0; i < chunkNum; i++) {
        RPUtlMapDataEntry* pEntry = &pThis->mpChunk->mpEntries[i];

        if (pEntry->mField4 == 0 || pEntry->mField4 == pThis->mField4) {
            if (found == idx) {
                pResult = pEntry;
                break;
            }

            found++;
        }
    }

    return pResult;
}
