#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>

#include <types.h>

// CodeWarrior runtime routine, as this unit calls it
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// Extern Functions
extern "C" void fn_80232A34(Unk803C4A4C* pObj); // Unk803C4668's constructor
extern "C" u8 lbl_803C4A4C[];                   // Virtual function table

/**
 * @brief Constructs one node of a node array
 *
 * The element constructor fn_8023D874 hands to __construct_new_array.
 */
extern "C" Unk8023D650Node* fn_8023D954(Unk8023D650Node* pNode) {
    pNode->mpValue = new Unk8023D650Item*;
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
extern "C" Unk8023D650List* fn_8023D874(Unk8023D650List* pList,
                                        s32 numNodes) {
    pList->mHead.mpValue = new Unk8023D650Item*;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new Unk8023D650Item*;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    Unk8023D650Node* pNodeArray = (Unk8023D650Node*)__construct_new_array(
        ::operator new[](numNodes * sizeof(Unk8023D650Node) + 0x10),
        (void*)fn_8023D954, NULL, sizeof(Unk8023D650Node), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    Unk8023D650Node* pNode = pNodeArray;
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
 * Every object of the manager goes into the second list, last one first.
 *
 * @param pObject Object
 */
extern "C" void fn_8023D778(Unk803C4A40* pObject) {
    pObject->mpNodeList[0]->Reset();
    pObject->mpNodeList[1]->Reset();

    Unk8023D650List* pList;
    Unk8023D650Item* pItem;
    Unk8023D650Node* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        // TODO(fork): R4 kept: reading the object with pObject->mpObject[i]
        // instead of this byte offset moves the scaled index out of r8 and the
        // function drops to 97.94%, its only difference.
        pItem = *(Unk8023D650Item**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = pItem;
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
 * @brief Constructs the object and the manager it owns
 *
 * @param pSelf Object
 */
extern "C" Unk803C4A4C* fn_8023D650(Unk803C4A4C* pSelf) {
    fn_80232A34(pSelf);
    ((Unk803C4A4CData*)pSelf)->mpVtbl = (void**)lbl_803C4A4C;

    pSelf->mpManager = new Unk803C4A40;

    s32 i = 9;
    do {
        Unk8023D650Item* pItem = pSelf->mpManager->mpObject[i];

        pItem->mpScene = pSelf;
    } while (--i >= 0);

    return pSelf;
}
