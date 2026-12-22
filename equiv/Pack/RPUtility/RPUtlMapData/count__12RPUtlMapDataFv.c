// Behaviour-equivalent tier: counts the chunk's entries whose filter byte is
// unset or equal to this map data's own, keeping the count in a u16.
#include <Pack/RPUtility.h>

extern "C" u16 count__12RPUtlMapDataFv(RPUtlMapData* pThis) {
    u16 num = 0;
    u16 i = 0;
    u16 chunkNum = pThis->mpChunk->mNumEntries;

    if (chunkNum != 0) {
        u16 field4 = pThis->mField4;
        while (i < chunkNum) {
            RPUtlMapDataEntry* pEntry = &pThis->mpChunk->mpEntries[i];
            bool isMatch = false;
            if (pEntry->mField4 == 0 || pEntry->mField4 == field4) {
                isMatch = true;
            }
            if (isMatch) {
                num++;
            }
            i++;
        }
    }

    return num;
}
