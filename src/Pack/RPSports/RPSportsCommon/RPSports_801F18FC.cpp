#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" void* __nw__FUl(u32 size);

/** @todo Unknown class constructed at fn_801C9C8C */
extern "C" void* fn_801C9C8C(void* pMem);

// Declarations of functions defined in other units
extern "C" void fn_801F1770(void* pNode);

// Declarations of data defined in this unit
extern char lbl_803C29A0[]; // Virtual function table

/**
 * @brief Object operated on by this unit
 */
struct Unk801F18FC;

/**
 * @brief Interface of the object held at offset 0x14
 */
class Unk801F18FCIface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
};

/**
 * @brief Node linked into the list operated on by this unit
 */
struct Unk801F18FCNode {
    // total size: 0x44
    u8 pad_00[0x20];         // offset 0x0, size 0x20
    Unk801F18FCNode* pNext;  // offset 0x20, size 0x4
    Unk801F18FCNode* pPrev;  // offset 0x24, size 0x4
    u8 pad_28[0x18];         // offset 0x28, size 0x18
    Unk801F18FC* pOwner;     // offset 0x40, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801F18FC {
    // total size: 0x20
    void** ppVtbl;                // offset 0x0, size 0x4
    Unk801F18FCNode* pHead;       // offset 0x4, size 0x4
    Unk801F18FCNode* pNode_0x8;   // offset 0x8, size 0x4
    u32 field_0xC;                // offset 0xC, size 0x4
    u32 field_0x10;               // offset 0x10, size 0x4
    Unk801F18FCIface* pIface;     // offset 0x14, size 0x4
    u32 field_0x18;               // offset 0x18, size 0x4
    u32 field_0x1C;               // offset 0x1C, size 0x4
};

/**
 * @brief Unused stub
 */
extern "C" void fn_801F1C28() {}

/**
 * @brief Prepends the specified node to the list
 *
 * @param pList List
 * @param pNode Node to prepend
 */
extern "C" void fn_801F1CB0(Unk801F18FC* pList, Unk801F18FCNode* pNode) {
    if (pList->pHead != NULL) {
        pList->pHead->pPrev = pNode;
        pNode->pNext = pList->pHead;
        pList->pHead = pNode;
    } else {
        pList->pHead = pNode;
    }

    pNode->pOwner = pList;
}

/**
 * @brief Calls the first virtual function of the object at offset 0x14
 *
 * @param pList List
 */
extern "C" void fn_801F1CDC(Unk801F18FC* pList) {
    pList->pIface->unk08();
}

/**
 * @brief Constructs the object
 *
 * @param pList Object
 */
extern "C" Unk801F18FC* fn_801F1CF0(Unk801F18FC* pList) {
    void* pMem;

    pList->pHead = NULL;
    pList->ppVtbl = (void**)lbl_803C29A0;
    pList->pNode_0x8 = NULL;

    pMem = __nw__FUl(0x258);
    if (pMem != NULL) {
        pMem = fn_801C9C8C(pMem);
    }

    pList->pIface = (Unk801F18FCIface*)pMem;

    return pList;
}

/**
 * @brief Releases every node of the list and resets its state
 *
 * @param pList List
 */
extern "C" void fn_801F1C2C(Unk801F18FC* pList) {
    Unk801F18FCNode* pNode;

    pList->pIface->unk0C();

    for (pNode = pList->pHead; pNode != NULL; pNode = pNode->pNext) {
        fn_801F1770(pNode);
    }

    pList->field_0xC = 0;
    pList->pNode_0x8 = pList->pHead;
    pList->field_0x10 = -1;
    pList->field_0x18 = 1;
    pList->field_0x1C = 1;
}
