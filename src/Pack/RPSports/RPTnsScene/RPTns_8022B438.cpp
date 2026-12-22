#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <types.h>

// CodeWarrior runtime routines, as this unit calls them
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// Declarations of functions defined in other units
extern "C" void fn_80232A34(void* pObj);
extern "C" void fn_8022BED4(Unk803C4358* pObj);

// Declarations of data defined in other units
extern "C" void* lbl_803C4314[];

// Forward declarations
extern "C" TListNode* fn_8022B790(TListNode* pNode);
extern "C" TListNodeList* fn_8022B6B0(TListNodeList* pList, s32 numNodes);
extern "C" void fn_8022B5B4(Unk803C4308* pPool);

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

    TListNodeList* pList = (TListNodeList*)::operator new(0x28);

    if (pList != NULL) {
        pList = fn_8022B6B0(pList, mNumObject);
    }

    mpNodeList[0] = pList;

    pList = (TListNodeList*)::operator new(0x28);

    if (pList != NULL) {
        pList = fn_8022B6B0(pList, mNumObject);
    }

    mpNodeList[1] = pList;
    fn_8022B5B4(this);
}

/**
 * @brief Constructs one node of a node array
 */
extern "C" TListNode* fn_8022B790(TListNode* pNode) {
    pNode->mpValue = new u32;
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
extern "C" TListNodeList* fn_8022B6B0(TListNodeList* pList, s32 numNodes) {
    pList->mHead.mpValue = new u32;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new u32;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TListNode* pNodeArray = (TListNode*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TListNode) + 0x10),
        (void*)fn_8022B790, NULL, sizeof(TListNode), numNodes);

    pList->mpNodeArray = pNodeArray;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpLastNode = pNodeArray + numNodes - 1;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pNodeArray;

    TListNode* pNode = pNodeArray;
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
 * @param pPool Pool
 */
extern "C" void fn_8022B5B4(Unk803C4308* pPool) {
    pPool->mpNodeList[0]->Reset();
    pPool->mpNodeList[1]->Reset();

    TListNodeList* pList;
    Unk803C4358* pEntry;
    TListNode* pFreeNode;
    s32 offset;
    s32 i = pPool->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pPool->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        // TODO(fork): R4 kept, indexing the array (mpObject[i]) loses retail's
        // separate byte-offset induction variable (98.25%).
        pEntry = *(Unk803C4358**)((u8*)pPool->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pEntry;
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
 * @brief Constructs the middle database and the pool of this object
 *
 * @param pSelf Object
 */
extern "C" Unk8022B438Outer* fn_8022B438(Unk8022B438Outer* pSelf) {
    fn_80232A34(pSelf);
    // TODO(fork): R13 kept, the outer class is still unnamed and its vtable's
    // fifteen slots are called by no function of this unit.
    pSelf->ppVtbl = lbl_803C4314;

    {
        RPSysMiddleDBGenInfo info;

        info.SetType(RFLMiddleDBType_HiddenNewer);
        info.SetSize(0x34);
        pSelf->mpMiddleDB = new RPSysMiddleDB(&info);
        pSelf->mpPool = new Unk803C4308(0x30);

        s32 i = 0;
        do {
            pSelf->mpPool->mpObject[i]->mpOwner = pSelf;
            fn_8022BED4(pSelf->mpPool->mpObject[i]);
            i++;
        } while (i < 0x30);
    }

    return pSelf;
}
