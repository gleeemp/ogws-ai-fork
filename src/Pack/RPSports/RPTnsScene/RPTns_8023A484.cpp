#include <Pack/RPSports/RPTnsScene/RPTns_8023A484.h>

#include <types.h>

// CodeWarrior runtime routine, as this unit calls it
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// Extern Functions
extern "C" void fn_80232A34(Unk803C494C* pObj); // Unk803C4668's constructor
extern "C" void fn_802390B0(Unk803C494C* pObj);
extern "C" u8 lbl_803C494C[]; // Virtual function table

/**
 * @brief Constructs one node of a node array
 *
 * The element constructor fn_8023A6B0 hands to __construct_new_array.
 */
extern "C" Unk8023A484Node* fn_8023A790(Unk8023A484Node* pNode) {
    pNode->mpValue = new Unk803C4990*;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;

    return pNode;
}

/**
 * @brief Constructs a list of nodes
 *
 * @param pList List
 * @param numNodes Number of nodes to allocate
 */
extern "C" Unk8023A484List* fn_8023A6B0(Unk8023A484List* pList, s32 numNodes) {
    pList->mHead.mpValue = new Unk803C4990*;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new Unk803C4990*;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    Unk8023A484Node* pNodeArray = (Unk8023A484Node*)__construct_new_array(
        ::operator new[](numNodes * sizeof(Unk8023A484Node) + 0x10),
        (void*)fn_8023A790, NULL, sizeof(Unk8023A484Node), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    Unk8023A484Node* pNode = pNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pList->mpLastNode);

    pNode->mpNext = NULL;
    pList->field_0x20 = 0;
    pList->field_0x24 = 0;

    return pList;
}

/**
 * @brief Clears both node lists and refills the second one
 *
 * Every entry of the pool goes into the second list, last one first.
 *
 * @param pObject Pool
 */
extern "C" void fn_8023A5B4(Unk803C4940* pObject) {
    Unk8023A484List* pList;
    Unk803C4990* pEntry;
    Unk8023A484Node* pFreeNode;
    s32 offset;
    s32 i;

    pObject->mpNodeList[0]->Reset();
    pObject->mpNodeList[1]->Reset();

    i = pObject->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        // TODO(fork): R4 kept: reading the entry with pObject->mpObject[i]
        // instead of this byte offset moves the scaled index out of r8 and the
        // function drops to 98.25% (35 of its 63 instructions), its only
        // difference; a pointer walk over the array drops it to 93.32%.
        pEntry = *(Unk803C4990**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = pEntry;
            pFreeNode->mpNext = pList->mHead.mpNext;
            pFreeNode->mpPrev = &pList->mHead;

            if (pList->mHead.mpNext != NULL) {
                pList->mHead.mpNext->mpPrev = pFreeNode;
            }

            pList->mHead.mpNext = pFreeNode;
        }

        i--;
        offset -= 4;
    } while (i >= 0);
}

/**
 * @brief Constructs the object and the pool it owns
 *
 * @param pSelf Object
 */
extern "C" Unk803C494C* fn_8023A484(Unk803C494C* pSelf) {
    fn_80232A34(pSelf);
    ((Unk803C494CData*)pSelf)->mpVtbl = (void**)lbl_803C494C;

    Unk803C4940* pMgr = new Unk803C4940;
    pSelf->mpMgr = pMgr;

    // The pool's last entry, up to the first one
    s32 i = 0x4FF;
    do {
        pSelf->mpMgr->mpObject[i]->mpOwner = pSelf;
    } while (--i >= 0);

    fn_802390B0(pSelf);
    return pSelf;
}
