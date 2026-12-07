#include <types.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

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
extern "C" TListNode* fn_8023D954(TListNode* pNode);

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
struct Unk8023D650 {
    void** ppVtbl;                 // offset 0x0, size 0x4
    void** mpObject;               // offset 0x4, size 0x4
    s32 mNumObject;                // offset 0x8, size 0x4
    TListNodeList* mpNodeList[2];  // offset 0xC, size 0x8
};

/**
 * @brief Constructs one node of a node array
 */
extern "C" TListNode* fn_8023D954(TListNode* pNode) {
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
extern "C" TListNodeList* fn_8023D874(TListNodeList* pList, s32 numNodes) {
    pList->mHead.mpValue = new u32;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->mpValue = new u32;
    pList->mpFreeNode = NULL;
    pList->field_0x1C = 0;

    TListNode* pNodeArray = (TListNode*)__construct_new_array(
        ::operator new[](numNodes * sizeof(TListNode) + 0x10),
        (void*)fn_8023D954, NULL, sizeof(TListNode), numNodes);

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
extern "C" void fn_8023D778(Unk8023D650* pObject) {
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

extern "C" void fn_80232A34(void* pObj);
extern "C" void* fn_8023E038(void* pObject);
extern "C" char lbl_803C4A4C[];

/**
 * @brief Fixed-size entry allocated by fn_8023D650
 */
struct Unk8023D650Item {
    u8 pad_00[0x24]; // at 0x0
};

/**
 * @brief Object owning the node lists, as constructed by fn_8023D650
 */
class Unk8023D650Inner : public RP_DEBUG_STUB_2 {
public:
    Unk8023D650Inner() {
        mNumObject = 10;
        mpObject = (void**)new void*[mNumObject];

        s32 i = mNumObject - 1;
        s32 offset = i * 4;
        do {
            void* pItem = new Unk8023D650Item;

            if (pItem != NULL) {
                pItem = fn_8023E038(pItem);
            }

            *(void**)((u8*)mpObject + offset) = pItem;
            i--;
            offset -= 4;
        } while (i >= 0);

        TListNodeList* pList = new TListNodeList;

        if (pList != NULL) {
            pList = fn_8023D874(pList, mNumObject);
        }

        mpNodeList[0] = pList;

        pList = new TListNodeList;

        if (pList != NULL) {
            pList = fn_8023D874(pList, mNumObject);
        }

        mpNodeList[1] = pList;

        fn_8023D778((Unk8023D650*)this);
    }

    virtual ~Unk8023D650Inner() {}

    void** mpObject;              // at 0x4
    s32 mNumObject;               // at 0x8
    TListNodeList* mpNodeList[2]; // at 0xC
};

/**
 * @brief Owner object of the list pair, as seen by fn_8023D650
 */
struct Unk8023D650Owner {
    void** ppVtbl;             // at 0x0
    u8 pad_04[4];              // at 0x4
    Unk8023D650Inner* mpInner; // at 0x8
};

/**
 * @brief Constructs the object and the two node lists it owns
 */
extern "C" Unk8023D650Owner* fn_8023D650(Unk8023D650Owner* pSelf) {
    fn_80232A34((Unk8023D650*)pSelf);
    pSelf->ppVtbl = (void**)lbl_803C4A4C;

    pSelf->mpInner = new Unk8023D650Inner;

    s32 i = 9;
    do {
        void* pItem = pSelf->mpInner->mpObject[i];

        *(void**)pItem = pSelf;
    } while (--i >= 0);

    return pSelf;
}
