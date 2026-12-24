#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>

#include <types.h>

// CodeWarrior runtime routine, as this unit calls it
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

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
    pList->mpIterNode = NULL;
    pList->mpIterNext = NULL;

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
    pObject->Reset();
}

/**
 * @brief Constructor
 */
Unk803C4A4C::Unk803C4A4C() {
    mpManager = new Unk803C4A40;

    s32 i = 9;
    do {
        Unk8023D650Item* pItem = mpManager->mpObject[i];

        pItem->mpScene = this;
    } while (--i >= 0);
}
