#include <Pack/RPSports/RPTnsScene.h>

// Behaviour-equivalent tier: the unit's queue transfer. Clamps the amount to
// the retail range, then moves a count of entries from the list's head into the
// queue's free-node pool, each entry's target going to a queue node when it is
// non-null. Types as the unit's matched functions use them.

extern "C" const f32 lbl_804C2894;
extern "C" const f32 lbl_804C2898;
extern "C" const f32 lbl_804C289C;

struct Unk8022AC7CEntry {
    void* mpTarget; // at 0x0
};

struct Unk8022AC7CNode {
    Unk8022AC7CEntry* mpEntry; // at 0x0
    Unk8022AC7CNode* mpNext;   // at 0x4
    Unk8022AC7CNode* mpPrev;   // at 0x8
};

struct Unk8022AC7CList {
    u8 pad_00[0x8];            // at 0x0
    Unk8022AC7CNode mHead;     // at 0x8
    u8 pad_14[0x4];            // at 0x14
    Unk8022AC7CNode* mpFree;   // at 0x18
    u8 pad_1C[0x8];            // at 0x1C
    Unk8022AC7CNode* mpCursor; // at 0x24
};

struct Unk8022AC7CHolder {
    u8 pad_00[0xC];          // at 0x0
    Unk8022AC7CList* pQueue; // at 0xC
    Unk8022AC7CList* pList;  // at 0x10
};

struct Unk8022AC7CObj {
    u8 pad_00[0x8];                // at 0x0
    Unk8022AC7CHolder* pHolder;    // at 0x8
};

extern "C" void fn_8022AC7C(void* pObjV, f32 value) {
    Unk8022AC7CObj* pObj = (Unk8022AC7CObj*)pObjV;
    Unk8022AC7CList* pList;
    Unk8022AC7CNode* pNode;
    void* pTarget;
    Unk8022AC7CHolder* pHolder;
    s32 count;

    if (value > lbl_804C2894) {
        value = lbl_804C2894;
    } else if (value < lbl_804C2898) {
        value = lbl_804C2898;
    }

    count = (s32)(value * lbl_804C289C) + 5;

    while (--count >= 0) {
        pHolder = pObj->pHolder;
        pList = pHolder->pList;
        pNode = pList->mHead.mpNext;

        if (pNode == NULL) {
            pTarget = NULL;
        } else {
            pTarget = pNode->mpEntry->mpTarget;
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pList->mpCursor) {
                pList->mpCursor = pNode->mpNext;
            }
            pNode->mpNext = pList->mpFree;
            pList->mpFree = pNode;
        }

        if (pTarget != NULL) {
            Unk8022AC7CList* pQueue = pHolder->pQueue;
            Unk8022AC7CNode* q = pQueue->mpFree;

            if (q != NULL) {
                pQueue->mpFree = q->mpNext;
            }
            if (q != NULL) {
                q->mpEntry->mpTarget = pTarget;
                q->mpNext = pQueue->mHead.mpNext;
                q->mpPrev = &pQueue->mHead;
                if (pQueue->mHead.mpNext != NULL) {
                    pQueue->mHead.mpNext->mpPrev = q;
                }
                pQueue->mHead.mpNext = q;
            }
        }
    }
}
