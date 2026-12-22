#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

// fabricated: name and body; the layout is the one fn_8022C5E8 reads.
struct Unk8022C5E8Holder {
    u8 pad_00[0x4];
    TListNode** mpEntries;  // at 0x4
    s32 mCount;             // at 0x8
    TListNodeList* mpList;  // at 0xC
    TListNodeList* mpQueue; // at 0x10
};

// fabricated: name and body; the layout is the one fn_8022C5E8 reads.
struct Unk8022C5E8Obj {
    u8 pad_00[0x4];
    s32 mCount;                  // at 0x4
    Unk8022C5E8Holder* mpHolder; // at 0x8
};

extern "C" void fn_80220A60(void* pObj, void* pArg, void* pArg2);
extern void* lbl_804BF768;

/**
 * @brief Hands pTarget back to the queue once its node is out of the list
 */
extern "C" void fn_8022C5E8(Unk8022C5E8Obj* pObj, Unk8022C708Obj* pTarget) {
    Unk8022C5E8Holder* pHolder;
    TListNodeList* pList;
    TListNode* pNode;
    TListNodeList* pQueue;
    TListNode* pFree;
    bool found = false;

    pTarget->mUnk1B0 = 0;
    fn_80220A60(((Unk804BF768*)lbl_804BF768)->mpUnk18, pTarget, NULL);

    pHolder = pObj->mpHolder;
    pList = pHolder->mpList;

    for (pNode = pList->mHead.mpNext; pNode != NULL; pNode = pNode->mpNext) {
        if (*pNode->mpValue == (u32)pTarget) {
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if ((TListNode*)pList->field_0x24 == pNode) {
                pList->field_0x24 = (u32)pNode->mpNext;
            }
            pNode->mpNext = pList->mpFreeNode;
            pList->mpFreeNode = pNode;
            found = true;
            break;
        }
    }

    if (found) {
        pQueue = pHolder->mpQueue;
        pFree = pQueue->mpFreeNode;

        if (pFree != NULL) {
            pQueue->mpFreeNode = pFree->mpNext;
            *pFree->mpValue = (u32)pTarget;
            pFree->mpNext = pQueue->mHead.mpNext;
            pFree->mpPrev = &pQueue->mHead;
            if (pQueue->mHead.mpNext != NULL) {
                pQueue->mHead.mpNext->mpPrev = pFree;
            }
            pQueue->mHead.mpNext = pFree;
        }
    }
}
