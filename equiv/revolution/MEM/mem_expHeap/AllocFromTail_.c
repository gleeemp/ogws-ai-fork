// Behaviour-equivalent tier (plan 96, milestone 2): the free block that best fits `size`, from the tail.
#include <revolution/MEM.h>

#include <macros.h>

void* AllocUsedBlockFromFreeBlock_(MEMiExpHeapHead* exp,
                                   MEMiExpHeapMBlock* mblock, void* memPtr,
                                   u32 size, u16 allocDir);

static MEMiExpHeapHead* GetExpHeapHeadPtrFromHeapHead_(const MEMiHeapHead* heap) {
    return AddU32ToPtr(heap, sizeof(MEMiHeapHead));
}

static u16 GetAllocMode_(const MEMiExpHeapHead* exp) {
    return exp->allocMode;
}

static void* GetMemPtrForMBlock_(MEMiExpHeapMBlock* mblock) {
    return AddU32ToPtr(mblock, sizeof(MEMiExpHeapMBlock));
}

void* AllocFromTail_(MEMiHeapHead* heap, u32 size, s32 align) {
    MEMiExpHeapHead* exp;
    MEMiExpHeapMBlock* it;
    MEMiExpHeapMBlock* bestBlk;
    u32 bestBlkSize;
    void* bestBlkMemPtr;
    BOOL isFastAlloc;

    exp = GetExpHeapHeadPtrFromHeapHead_(heap);
    isFastAlloc = GetAllocMode_(exp) == MEM_EXP_HEAP_ALLOC_FAST;
    bestBlk = NULL;
    bestBlkSize = 0xFFFFFFFF;
    bestBlkMemPtr = NULL;

    for (it = exp->freeMBlocks.tail; it != NULL; it = it->prev) {
        void* start = GetMemPtrForMBlock_(it);
        void* end = ROUND_DOWN_PTR(
            SubU32ToPtr(AddU32ToPtr(start, it->size), size), align);

        if (ComparePtr(end, start) >= 0 && bestBlkSize > it->size) {
            bestBlk = it;
            bestBlkSize = it->size;
            bestBlkMemPtr = end;

            if (isFastAlloc || bestBlkSize == size) {
                break;
            }
        }
    }

    return bestBlk != NULL ? AllocUsedBlockFromFreeBlock_(
                                 exp, bestBlk, bestBlkMemPtr, size, 1)
                           : NULL;
}
