#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <types.h>

// CodeWarrior runtime routines, as this unit calls them
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// Declarations of functions defined in other units
extern "C" void fn_8022BED4(Unk803C4358* pObj);

// Node lists of the pool
typedef RPTnsNodeList<Unk803C4358> TNodeList;
typedef TNodeList::Node TNode;

// Forward declarations
extern "C" TNode* fn_8022B790(TNode* pNode);
extern "C" TNodeList* fn_8022B6B0(TNodeList* pList, s32 numNodes);
extern "C" void fn_8022B5B4(Unk803C4308* pPool) DECOMP_DONT_INLINE;

/**
 * @brief Constructor
 *
 * @param count Number of nodes
 */
inline Unk803C4308::Unk803C4308(s32 count) {
    mNumObject = count;
    mpObject = new Unk803C4358*[count];

    s32 i = mNumObject - 1;
    do {
        mpObject[i] = new Unk803C4358();
    } while (--i >= 0);

    TNodeList* pList = (TNodeList*)::operator new(0x28);

    if (pList != NULL) {
        pList = fn_8022B6B0(pList, mNumObject);
    }

    mpActiveList = pList;

    pList = (TNodeList*)::operator new(0x28);

    if (pList != NULL) {
        pList = fn_8022B6B0(pList, mNumObject);
    }

    mpFreeList = pList;
    fn_8022B5B4(this);
}

/**
 * @brief Constructs one node of a node array
 */
extern "C" TNode* fn_8022B790(TNode* pNode) {
    pNode->mpValue = new Unk803C4358*;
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
extern "C" TNodeList* fn_8022B6B0(TNodeList* pList, s32 numNodes) {
    pList->mHead.mpValue = new Unk803C4358*;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new Unk803C4358*;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TNode* pNodeArray = (TNode*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TNode) + 0x10),
        (void*)fn_8022B790, NULL, sizeof(TNode), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    TNode* pNode = pNodeArray;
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
 * @param pPool Pool
 */
extern "C" void fn_8022B5B4(Unk803C4308* pPool) {
    pPool->Reset();
}

/**
 * @brief Constructor, builds the middle database and the pool
 */
Unk803C4314::Unk803C4314() {
    {
        RPSysMiddleDBGenInfo info;

        info.SetType(RFLMiddleDBType_HiddenNewer);
        info.SetSize(0x34);
        mpMiddleDB = new RPSysMiddleDB(&info);
        mpPool = new Unk803C4308(0x30);

        s32 i = 0;
        do {
            mpPool->mpObject[i]->mpOwner = this;
            fn_8022BED4(mpPool->mpObject[i]);
            i++;
        } while (i < 0x30);
    }
}
