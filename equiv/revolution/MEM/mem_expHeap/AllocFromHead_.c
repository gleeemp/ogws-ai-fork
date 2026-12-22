// Behaviour-equivalent tier: the smallest free block that fits `size`, from the head, then allocated from its front.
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

void* AllocFromHead_(MEMiHeapHead* heap, u32 size, s32 align) {
    MEMiExpHeapHead* exp;
    MEMiExpHeapMBlock* it;
    MEMiExpHeapMBlock* bestBlk;
    u32 bestBlkSize;
    void* bestBlkMemPtr;
    BOOL isFastAlloc;
    void* start;
    void* alignStart;
    u32 padding;

    exp = GetExpHeapHeadPtrFromHeapHead_(heap);
    isFastAlloc = GetAllocMode_(exp) == MEM_EXP_HEAP_ALLOC_FAST;
    bestBlk = NULL;
    bestBlkSize = 0xFFFFFFFF;
    bestBlkMemPtr = NULL;

    for (it = exp->freeMBlocks.head; it != NULL; it = it->next) {
        start = GetMemPtrForMBlock_(it);
        alignStart = ROUND_UP_PTR(GetUIntPtr(start), align);
        padding = GetOffsetFromPtr(start, alignStart);

        if (it->size >= size + padding && bestBlkSize > it->size) {
            bestBlk = it;
            bestBlkSize = it->size;
            bestBlkMemPtr = alignStart;

            if (isFastAlloc || bestBlkSize == size) {
                break;
            }
        }
    }

    if (bestBlk == NULL) {
        return NULL;
    }

    return AllocUsedBlockFromFreeBlock_(exp, bestBlk, bestBlkMemPtr, size, 0);
}
