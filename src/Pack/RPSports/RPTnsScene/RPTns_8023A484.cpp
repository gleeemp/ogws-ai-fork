#include <Pack/RPSports/RPTnsScene/RPTns_8023A484.h>

#include <types.h>

// CodeWarrior runtime routine, as this unit calls it
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// Extern Functions
extern "C" void fn_802390B0(Unk803C494C* pObj);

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
    pList->mpIterNode = NULL;
    pList->mpIterNext = NULL;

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
    pObject->Reset();
}

/**
 * @brief Constructor
 */
Unk803C494C::Unk803C494C() {
    Unk803C4940* pMgr = new Unk803C4940;
    mpMgr = pMgr;

    // The pool's last entry, up to the first one
    s32 i = 0x4FF;
    do {
        mpMgr->mpObject[i]->mpOwner = this;
    } while (--i >= 0);

    fn_802390B0(this);
}
