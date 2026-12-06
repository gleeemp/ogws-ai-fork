#include <Pack/RPUtility.h>

#include <egg/core.h>

// Declarations of functions defined in this unit
extern "C" void fn_801BF6C4(RPUtlMapData* pThis);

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

    fn_801BF6C4((RPUtlMapData*)pData);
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

/**
 * @brief Fixes up the chunk's relative offsets into pointers
 *
 * @param pThis Map data
 */
// TODO(fork): 98.87% registers: every instruction and both zero tests match;
// the first loop's allocation is a rotation of retail's (chunk r30/r8, inner
// bound r31/r7, found r8/r12).
extern "C" void fn_801BF6C4(RPUtlMapData* pThis) {
    if (pThis->mpChunk->unk8 & 1) {
        return;
    }

    if (pThis->mpChunk->mNumEntries != 0) {
        pThis->mpChunk->mpEntries = (RPUtlMapDataEntry*)(
            (u8*)pThis->mpChunk + (u32)pThis->mpChunk->mpEntries);
    } else {
        pThis->mpChunk->mpEntries = NULL;
    }

    if (pThis->mpChunk->unk12 != 0) {
        pThis->mpChunk->mpSubs = (RPUtlMapDataSub*)(
            (u8*)pThis->mpChunk + (u32)pThis->mpChunk->mpSubs);
    } else {
        pThis->mpChunk->mpSubs = NULL;
    }

    if (pThis->mpChunk->unk14 != 0) {
        pThis->mpChunk->mpSubs2 = (RPUtlMapDataSub2*)(
            (u8*)pThis->mpChunk + (u32)pThis->mpChunk->mpSubs2);
    } else {
        pThis->mpChunk->mpSubs2 = NULL;
    }

    u16 num = pThis->mpChunk->mNumEntries;
    for (u16 i = 0; i < num; i++) {
        RPUtlMapDataEntry* pFound = NULL;
        u16 found = 0;

        for (u16 j = 0; j < pThis->mpChunk->mNumEntries; j++) {
            RPUtlMapDataEntry* pEntry = &pThis->mpChunk->mpEntries[j];
            u16 field4 = pThis->mField4;
            bool isMatch = false;

            if (pEntry->mField4 == 0 || pEntry->mField4 == field4) {
                isMatch = true;
            }

            if (isMatch) {
                if (found == i) {
                    pFound = pEntry;
                    break;
                }

                found++;
            }
        }

        if (pFound != NULL) {
            u32 subBase = (u32)pThis->mpChunk->mpSubs;

            if (pFound->unk44 == 0xFFFFFFFF) {
                pFound->unk44 = 0;
            } else {
                pFound->unk44 = subBase + (pFound->unk44 << 5);
            }
        }
    }

    u16 numSubs = pThis->mpChunk->unk12;
    u16 i = 0;
    if (numSubs != 0) {
        for (; i < numSubs; i++) {
            pThis->mpChunk->mpSubs[i].unk18 =
                    (u32)pThis->mpChunk->mpSubs2 + pThis->mpChunk->mpSubs[i].unk18 * 0x14;
        }
    }

    pThis->mpChunk->unk8 |= 1;
}
