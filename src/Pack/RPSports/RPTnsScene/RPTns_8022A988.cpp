#include <Pack/RPSports/RPTnsScene.h>

// Declarations of functions defined in other units
extern "C" void fn_801BE340(void* pObj);
extern "C" void fn_8022BC38(void* pNode);
extern "C" void fn_8022BCFC(void* pObj);

/**
 * @brief Object operated on by this unit
 */
struct Unk8022A988;

/**
 * @brief Node of the list walked by this unit
 */
struct Unk8022A988Node {
    // total size: 0x1C
    u8 pad_00[0x8];       // offset 0x0, size 0x8
    void* pObj_0x8;       // offset 0x8, size 0x4
    void* pObj_0xC;       // offset 0xC, size 0x4
    u8 pad_10[0x8];       // offset 0x10, size 0x8
    u32 field_0x18;       // offset 0x18, size 0x4
};

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8022A988List {
    // total size: 0x28
    u8 pad_00[0xC];          // offset 0x0, size 0xC
    void* pHead;             // offset 0xC, size 0x4
    u8 pad_10[0x10];         // offset 0x10, size 0x10
    void* pCursor_0x20;      // offset 0x20, size 0x4
    void* pCursor_0x24;      // offset 0x24, size 0x4
};

/**
 * @brief Object holding the list and the array of this unit
 */
struct Unk8022A988Holder {
    // total size: 0x10
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    void** ppArray;                // offset 0x4, size 0x4
    u8 pad_08[0x4];                // offset 0x8, size 0x4
    Unk8022A988List* pList;        // offset 0xC, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8022A988 {
    // total size: 0x10
    u8 pad_00[0x8];                // offset 0x0, size 0x8
    Unk8022A988Holder* pHolder;    // offset 0x8, size 0x4
};

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline Unk8022A988Node* cursorNext(Unk8022A988List* pList) {
    void* pLink = pList->pCursor_0x24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCursor_0x20 = pLink;
    pList->pCursor_0x24 = *(void**)((u8*)pLink + 0x4);

    return *(Unk8022A988Node**)*(void**)pLink;
}

/**
 * @brief Releases the objects held by the list of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8022AB5C(Unk8022A988* pObj) {
    Unk8022A988Node* pNode;
    Unk8022A988List* pList = pObj->pHolder->pList;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        if (pNode->field_0x18 != 0) {
            fn_801BE340(pNode->pObj_0xC);
            fn_801BE340(pNode->pObj_0x8);
        }
    }
}

/**
 * @brief Calls the nodes of the list of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8022ABFC(Unk8022A988* pObj) {
    Unk8022A988Node* pNode;
    Unk8022A988List* pList = pObj->pHolder->pList;

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        fn_8022BC38(pNode);
    }
}

/**
 * @brief Calls the array entries of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8022B3DC(Unk8022A988* pObj) {
    s32 i;

    for (i = 0x2F; i >= 0; i--) {
        fn_8022BCFC(pObj->pHolder->ppArray[i]);
    }
}
