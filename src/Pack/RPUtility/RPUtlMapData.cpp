#include <Pack/RPUtility.h>

#include <egg/core.h>

static inline RPUtlMapDataEntry* RPUtlMapData_GetEntry(RPUtlMapData::Chunk* pData, u16 i) {
    return &pData->mpEntries[i];
}

static inline bool RPUtlMapData_IsMatch(u8 type, s32 filter) {
    bool match = false;
    if (type == 0 || type == filter) {
        match = true;
    }
    return match;
}

// Declarations of functions defined in this unit
extern "C" void fn_801BF6C4(RPUtlMapData* pThis);

/**
 * @brief Fixes up the chunk's relative offsets into pointers
 *
 * @param pThis Map data
 */
extern "C" void fn_801BF6C4(RPUtlMapData* pThis) {
    if (pThis->mpChunk->unk8 & 1) {
        return;
    }

    {
        RPUtlMapData::Chunk* pData = pThis->mpChunk;
        if (pData->mNumEntries != 0) {
            pData->mpEntries = (RPUtlMapDataEntry*)(
                (u32)pData + (u32)pData->mpEntries);
        } else {
            pData->mpEntries = NULL;
        }
    }
    {
        RPUtlMapData::Chunk* pData = pThis->mpChunk;
        if (pData->unk12 != 0) {
            pData->mpSubs = (RPUtlMapDataSub*)(
                (u32)pData + (u32)pData->mpSubs);
        } else {
            pData->mpSubs = NULL;
        }
    }
    {
        RPUtlMapData::Chunk* pData = pThis->mpChunk;
        if (pData->unk14 != 0) {
            pData->mpSubs2 = (RPUtlMapDataSub2*)(
                (u32)pData + (u32)pData->mpSubs2);
        } else {
            pData->mpSubs2 = NULL;
        }
    }

    u16 numEntries[1] = {pThis->mpChunk->mNumEntries};
    for (u16 i = 0; i < numEntries[0]; i++) {
        RPUtlMapDataEntry* pEntry = pThis->find(i);

        if (pEntry != NULL) {
            RPUtlMapDataSub* pSubs = pThis->mpChunk->mpSubs;
            u32 sub = (u32)pEntry->unk44;
            if (sub == 0xFFFFFFFF) {
                pEntry->unk44 = 0;
            } else {
                pEntry->unk44 = (u32)&pSubs[sub];
            }
        }
    }

    RPUtlMapData::Chunk* pData = pThis->mpChunk;
    u16 numSubs = pData->unk12;
    u16 i = 0;
    if (numSubs != 0) {
        for (; i < numSubs; i++) {
            RPUtlMapDataSub* pSub = &pThis->mpChunk->mpSubs[i];
            pSub->unk18 = (u32)&pThis->mpChunk->mpSubs2[(u32)pSub->unk18];
        }
        pData = pThis->mpChunk;
    }

    pData->unk8 |= 1;
}

/**
 * @brief Creates map data for the specified chunk
 *
 * @param pChunk Chunk
 * @param field4 Field compared by find/count
 * @param pHeap Heap to allocate from
 */
extern "C" void* fn_801BF658(RPUtlMapData::Chunk* pChunk, u16 field4,
                            EGG::Heap* pHeap) {
    RPUtlMapData* pData = new (pHeap) RPUtlMapData;

    if (pData != NULL) {
        pData->mpChunk = pChunk;
        pData->mField4 = field4;
    }

    fn_801BF6C4(pData);
    return pData;
}

/**
 * @brief Gets the number of entries in this map data
 */
u16 RPUtlMapData::count() {
    RPUtlMapData::Chunk* pData = mpChunk;
    u16 n = pData->mNumEntries;
    u16 num = 0;

    for (u16 i = 0; i < n; i++) {
        if (RPUtlMapData_IsMatch(RPUtlMapData_GetEntry(pData, i)->mField4, mField4)) {
            num++;
        }
    }

    return num;
}

/**
 * @brief Gets the entry with the specified index
 *
 * @param idx Entry index
 */
RPUtlMapDataEntry* RPUtlMapData::find(u32 idx) {
    RPUtlMapData::Chunk* pData = mpChunk;
    RPUtlMapDataEntry* pFound = NULL;
    u16 num = 0;

    for (u16 i = 0; i < pData->mNumEntries; i++) {
        RPUtlMapDataEntry* pEntry = RPUtlMapData_GetEntry(pData, i);
        if (RPUtlMapData_IsMatch(pEntry->mField4, mField4)) {
            if (num == idx) {
                pFound = pEntry;
                break;
            }
            num++;
        }
    }

    return pFound;
}
