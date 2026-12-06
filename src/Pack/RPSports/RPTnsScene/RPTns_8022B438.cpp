#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <types.h>

// CodeWarrior runtime routines, as this unit calls them
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

// Declarations of functions defined in other units
extern "C" void fn_80232A34(void* pObj);
extern "C" void fn_8022BED4(void* pObj);
extern "C" void* fn_8022BFBC(void* pObj);

// Declarations of data defined in other units
extern "C" void* lbl_803C4308[];
extern "C" void* lbl_803C4314[];

/**
 * @brief Node of the lists owned by this unit
 */
struct TListNode {
    u32* mpValue;      // offset 0x0, size 0x4
    TListNode* mpNext; // offset 0x4, size 0x4
    TListNode* mpPrev; // offset 0x8, size 0x4
};

// Forward declarations
extern "C" TListNode* fn_8022B790(TListNode* pNode);

/**
 * @brief List of nodes, as seen by this unit
 */
struct TListNodeList {
    TListNode* mpNodeArray; // offset 0x0, size 0x4
    TListNode* mpLastNode;  // offset 0x4, size 0x4
    TListNode mHead;        // offset 0x8, size 0xC
    u32* mpValue;           // offset 0x14, size 0x4
    TListNode* mpFreeNode;  // offset 0x18, size 0x4
    u32 field_0x1C;         // offset 0x1C, size 0x4
    u32 field_0x20;         // offset 0x20, size 0x4
    u32 field_0x24;         // offset 0x24, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8022B438 {
    void** ppVtbl;                 // offset 0x0, size 0x4
    void** mpObject;               // offset 0x4, size 0x4
    s32 mNumObject;                // offset 0x8, size 0x4
    TListNodeList* mpNodeList[2];  // offset 0xC, size 0x8
};

// Forward declarations
extern "C" TListNodeList* fn_8022B6B0(TListNodeList* pList, s32 numNodes);
extern "C" void fn_8022B5B4(Unk8022B438* pObject);

/**
 * @brief Object constructed by this unit, as seen by the pool
 */
struct Unk8022B438Outer {
    void** ppVtbl;             // at 0x0
    u8 pad_04[0x4];
    Unk8022B438* mpPool;       // at 0x8
    RPSysMiddleDB* mpMiddleDB; // at 0xC
};

/**
 * @brief Node held by the pool, as seen by this unit
 */
struct Unk8022B438Entry {
    void** ppVtbl;             // at 0x0
    u8 pad_04[0x28];
    Unk8022B438Outer* mpOwner; // at 0x2C
};

/**
 * @brief Pool of nodes owned by Unk8022B438Outer
 */
class Unk8022B438Pool : public RP_DEBUG_STUB_2 {
public:
    /**
     * @brief Constructor
     *
     * @param count Number of nodes
     */
    Unk8022B438Pool(s32 count) {
        mNumObject = count;
        mpObject = (void**)::operator new[](count * 4);

        s32 i = mNumObject - 1;
        do {
            Unk8022B438Entry* pEntry = (Unk8022B438Entry*)::operator new(0x30);

            if (pEntry != NULL) {
                pEntry = (Unk8022B438Entry*)fn_8022BFBC(pEntry);
            }

            mpObject[i] = pEntry;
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
        fn_8022B5B4((Unk8022B438*)this);
    }

public:
    void** mpObject;              // at 0x4
    s32 mNumObject;               // at 0x8
    TListNodeList* mpNodeList[2]; // at 0xC
};

/**
 * @brief Constructs the middle database and the pool of this object
 *
 * @param pSelf Object
 */
extern "C" Unk8022B438Outer* fn_8022B438(Unk8022B438Outer* pSelf) {
    fn_80232A34(pSelf);
    pSelf->ppVtbl = lbl_803C4314;

    {
        RPSysMiddleDBGenInfo info;

        info.SetType(RFLMiddleDBType_HiddenNewer);
        info.SetSize(0x34);
        pSelf->mpMiddleDB = new RPSysMiddleDB(&info);
        pSelf->mpPool = (Unk8022B438*)new Unk8022B438Pool(0x30);

        s32 i = 0;
        do {
            Unk8022B438Entry* pEntry =
                (Unk8022B438Entry*)pSelf->mpPool->mpObject[i];

            pEntry->mpOwner = pSelf;
            fn_8022BED4(pSelf->mpPool->mpObject[i]);
            i++;
        } while (i < 0x30);
    }

    return pSelf;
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
 * @param pObject Object
 */
extern "C" void fn_8022B5B4(Unk8022B438* pObject) {
    {
        TListNodeList* pList = pObject->mpNodeList[0];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    {
        TListNodeList* pList = pObject->mpNodeList[1];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pList->mpNodeArray;

        TListNode* pNode = pList->mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = 0;
        pList->field_0x24 = 0;
    }

    TListNodeList* pList;
    void* pObject2;
    TListNode* pFreeNode;
    s32 offset;
    s32 i = pObject->mNumObject - 1;
    offset = i * 4;
    do {
        pList = pObject->mpNodeList[1];
        pFreeNode = pList->mpFreeNode;
        pObject2 = *(void**)((u8*)pObject->mpObject + offset);

        if (pFreeNode != NULL) {
            pList->mpFreeNode = pFreeNode->mpNext;
        }

        if (pFreeNode != NULL) {
            *pFreeNode->mpValue = (u32)pObject2;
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
