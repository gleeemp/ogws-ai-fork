#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>

extern "C" void fn_80220A60(void* pObj, void* pArg, void* pArg2);
extern "C" void fn_80224778(void* pObj);

extern void* lbl_804BF768;

/**
 * @brief Takes the node holding pTarget out of the list, and says whether it was there
 *
 * @param pList List
 * @param pNode First node to look at
 * @param pTarget Value the node must hold
 */
static inline bool releaseNode(TListNodeList* pList, TListNode* pNode,
                               Unk8022C708Obj* pTarget) {
    while (pNode != NULL) {
        if ((Unk8022C708Obj*)*pNode->mpValue == pTarget) {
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
            return true;
        }
        pNode = pNode->mpNext;
    }

    return false;
}

/**
 * @brief Takes the value of the list's head node and frees the node
 *
 * @param pList List
 */
static inline Unk8022C708Obj* popListHead(TListNodeList* pList) {
    TListNode* pNode = pList->mHead.mpNext;

    if (pNode == NULL) {
        return NULL;
    }

    Unk8022C708Obj* pEntry = (Unk8022C708Obj*)*pNode->mpValue;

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

    return pEntry;
}

/**
 * @brief Puts a node holding pEntry at the head of the list
 *
 * @param pList List
 * @param pEntry Value of the node
 */
static inline void pushListEntry(TListNodeList* pList, Unk8022C708Obj* pEntry) {
    TListNode* pNode = pList->mpFreeNode;

    if (pNode != NULL) {
        pList->mpFreeNode = pNode->mpNext;
    }
    if (pNode != NULL) {
        *pNode->mpValue = (u32)pEntry;
        pNode->mpNext = pList->mHead.mpNext;
        pNode->mpPrev = &pList->mHead;
        if (pList->mHead.mpNext != NULL) {
            pList->mHead.mpNext->mpPrev = pNode;
        }
        pList->mHead.mpNext = pNode;
    }
}

/**
 * @brief Advances the list's cursor and returns the value it reaches
 *
 * @param pList List
 */
static inline Unk8022C708Obj* cursorNext(TListNodeList* pList) {
    TListNode* pNode = (TListNode*)pList->field_0x24;

    if (pNode == NULL) {
        return NULL;
    }

    pList->field_0x20 = (u32)pNode;
    pList->field_0x24 = (u32)pNode->mpNext;

    return (Unk8022C708Obj*)*pNode->mpValue;
}

/**
 * @brief Moves the head of the ready list back to the waiting list
 *
 * @param pArray Array of the two lists
 */
static inline Unk8022C708Obj* recycleListHead(Unk8022C708Array* pArray) {
    Unk8022C708Obj* pEntry = popListHead(pArray->mpListB);

    if (pEntry == NULL) {
        return NULL;
    }

    pushListEntry(pArray->mpListA, pEntry);

    return pEntry;
}

/**
 * @brief Takes the head object of the ready list, or picks and recycles one
 *
 * @param pThis Object owning the two lists
 */
extern "C" void* fn_8022C708(Unk8022C708* pThis) {
    Unk8022C708Obj* pObj = recycleListHead(pThis->mpArray);

    if (pObj == NULL) {
        Unk8022C708Obj* pEntry;

        pThis->mpArray->mpListA->field_0x20 = 0;
        pThis->mpArray->mpListA->field_0x24 =
            (u32)pThis->mpArray->mpListA->mHead.mpNext;

        while ((pEntry = cursorNext(pThis->mpArray->mpListA)) != NULL) {
            if (pObj == NULL ||
                (pEntry->mUnk1C4 == 4 && pEntry->mUnk1D8 < 0.1f &&
                 pEntry->mUnk10 < pObj->mUnk10)) {
                pObj = pEntry;
            }
        }

        if (pObj == NULL) {
            return NULL;
        }

        pObj->mUnk1B0 = 0;
        fn_80220A60(((Unk804BF768*)lbl_804BF768)->mpUnk18, pObj, NULL);

        if (releaseNode(pThis->mpArray->mpListA,
                        pThis->mpArray->mpListA->mHead.mpNext, pObj)) {
            pushListEntry(pThis->mpArray->mpListB, pObj);
        }

        pObj = recycleListHead(pThis->mpArray);
    }

    fn_80224778(pObj);
    pObj->mUnk1B0 = 1;

    return pObj;
}
