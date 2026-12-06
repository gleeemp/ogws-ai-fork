#include <types.h>

// CodeWarrior runtime routines, as this unit calls them
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

/**
 * @brief Node of the lists owned by this unit
 */
struct TListNode {
    u32* mpValue;      // offset 0x0, size 0x4
    TListNode* mpNext; // offset 0x4, size 0x4
    TListNode* mpPrev; // offset 0x8, size 0x4
};

// Forward declarations
extern "C" TListNode* fn_8023A790(TListNode* pNode);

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
struct Unk8023A484 {
    void** ppVtbl;                 // offset 0x0, size 0x4
    void** mpObject;               // offset 0x4, size 0x4
    s32 mNumObject;                // offset 0x8, size 0x4
    TListNodeList* mpNodeList[2];  // offset 0xC, size 0x8
};

/**
 * @brief Constructs one node of a node array
 */
extern "C" TListNode* fn_8023A790(TListNode* pNode) {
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
extern "C" TListNodeList* fn_8023A6B0(TListNodeList* pList, s32 numNodes) {
    pList->mHead.mpValue = new u32;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new u32;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TListNode* pNodeArray = (TListNode*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TListNode) + 0x10),
        (void*)fn_8023A790, NULL, sizeof(TListNode), numNodes);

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
extern "C" void fn_8023A5B4(Unk8023A484* pObject) {
    TListNodeList* pList;
    void* pObject2;
    TListNode* pFreeNode;
    s32 offset;
    s32 i;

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

    i = pObject->mNumObject - 1;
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

/**
 * @brief One of the 0xA4-byte objects managed by Unk8023A484
 */
struct Unk8023A484Entry {
    u8 pad_00[0x4]; // at 0x0
    void* field_04; // at 0x4
};

/**
 * @brief Outer object owning the manager
 */
struct Unk8023A484Self {
    void** ppVtbl;      // at 0x0
    u8 pad_04[0x4];     // at 0x4
    Unk8023A484* mpMgr; // at 0x8
};

extern u8 lbl_803C494C[];
extern u8 lbl_803C4940[];

extern "C" {
void fn_80232A34(void* pObj);
void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
Unk8023A484Entry* fn_8023B9E8(Unk8023A484Entry* pObj);
void fn_802390B0(void* pObj);
}

/**
 * @brief Constructs the manager, its node lists and the objects they hold
 *
 * @param pSelf Object
 */
extern "C" Unk8023A484Self* fn_8023A484(Unk8023A484Self* pSelf) {
    fn_80232A34(pSelf);
    pSelf->ppVtbl = (void**)lbl_803C494C;

    Unk8023A484* pMgr = (Unk8023A484*)::operator new(0x14);

    if (pMgr != NULL) {
        __ct__15RP_DEBUG_STUB_2Fv(pMgr);
        pMgr->ppVtbl = (void**)lbl_803C4940;
        pMgr->mNumObject = 0x500;
        pMgr->mpObject = (void**)::operator new[](0x1400);

        s32 i = pMgr->mNumObject - 1;
        do {
            Unk8023A484Entry* pEntry = (Unk8023A484Entry*)::operator new(0xA4);

            if (pEntry != NULL) {
                pEntry = fn_8023B9E8(pEntry);
            }

            pMgr->mpObject[i] = (void*)pEntry;
        } while (--i >= 0);

        TListNodeList* pList = (TListNodeList*)::operator new(0x28);

        if (pList != NULL) {
            pList = fn_8023A6B0(pList, pMgr->mNumObject);
        }

        pMgr->mpNodeList[0] = pList;

        pList = (TListNodeList*)::operator new(0x28);

        if (pList != NULL) {
            pList = fn_8023A6B0(pList, pMgr->mNumObject);
        }

        pMgr->mpNodeList[1] = pList;

        fn_8023A5B4(pMgr);
    }

    pSelf->mpMgr = pMgr;

    s32 i = 0x4FF;
    do {
        ((Unk8023A484Entry*)pSelf->mpMgr->mpObject[i])->field_04 = pSelf;
    } while (--i >= 0);

    fn_802390B0(pSelf);
    return pSelf;
}
