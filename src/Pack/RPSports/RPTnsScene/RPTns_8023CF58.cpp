#include <Pack/RPSports/RPTnsScene.h>

// Declarations of functions defined in other units
extern "C" void fn_8023DFD4(void* pObj);

/**
 * @brief Table of animation objects held by the object of this unit
 */
struct Unk8023D5F4Table {
    u8 pad_00[0x4];   // at 0x0
    void** ppEntries; // at 0x4, ten entries
};

/**
 * @brief Object whose ten animations this unit restarts
 */
struct Unk8023D5F4 {
    u8 pad_00[0x8];            // at 0x0
    Unk8023D5F4Table* pTable;  // at 0x8
};

/**
 * @brief Restarts the ten animations of the object, last one first
 *
 * @param pObj Object
 */
extern "C" void fn_8023D5F4(Unk8023D5F4* pObj) {
    for (s32 i = 9; i >= 0; i--) {
        fn_8023DFD4(pObj->pTable->ppEntries[i]);
    }
}

/**
 * @brief Node of the list walked by this unit
 */
struct Unk8023CF58Node {
    u8 pad_00[0x8]; // at 0x0
    s32 field_08;   // at 0x8
    u8 pad_0C[0x14]; // at 0xC
    u8* field_20;   // at 0x20
};

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8023CF58List {
    u8 pad_00[0xC];     // at 0x0
    void* pHead;        // at 0xC
    u8 pad_10[0x10];    // at 0x10
    void* pCursor_0x20; // at 0x20
    void* pCursor_0x24; // at 0x24
};

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline Unk8023CF58Node* cursorNext(Unk8023CF58List* pList) {
    void* pLink = pList->pCursor_0x24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->pCursor_0x20 = pLink;
    pList->pCursor_0x24 = *(void**)((u8*)pLink + 0x4);

    return *(Unk8023CF58Node**)*(void**)pLink;
}

extern "C" void fn_8023E738(void* pObj);

/**
 * @brief Updates the animations of every active entry of the list
 *
 * @param pObj Object
 */
extern "C" void fn_8023CF58(u8* pObj) {
    Unk8023CF58Node* pNode;
    Unk8023CF58List* pList = *(Unk8023CF58List**)(*(u8**)(pObj + 0x8) + 0xC);

    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(*(Unk8023CF58List**)(*(u8**)(pObj + 0x8) + 0xC))) !=
           NULL) {
        if (pNode->field_08 == 2) {
            u8* pOwner = pNode->field_20;
            u8* pEntry =
                *(u8**)(pOwner + 0x48) + (*(s32*)(pOwner + 0x4C) - 1) * 0x4C;

            do {
                fn_8023E738(pEntry);
                pEntry -= 0x4C;
            } while (pEntry >= *(u8**)(pOwner + 0x48));
        }
    }
}
