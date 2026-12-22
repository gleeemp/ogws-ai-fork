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
    u32 field_0x1C;       // offset 0x1C, size 0x4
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

// Extern Data (fn_8022A988)
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

/**
 * @brief Sub-object reached at +0x2C of the node's object
 *
 * fabricated: placeholder name; the two slots this unit calls are the only
 * ones declared.
 */
class Unk8022A988Sound {
public:
    char unk00[0x68]; // at 0x0

    virtual void v08(); // at 0x8
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38(s32 arg0, s32 arg1, f32 f1, f32 f2); // at 0x38
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual s32 v4C(s32 arg0, s32 arg1); // at 0x4C
};

// Structures of fn_8022AC7C (fabricated: the list node layout the unit's
// matched functions already use, named after this function)
struct Unk8022AC7CEntry {
    void* mpTarget; // at 0x0
};

struct Unk8022AC7CNode {
    Unk8022AC7CEntry* mpEntry; // at 0x0
    Unk8022AC7CNode* mpNext;   // at 0x4
    Unk8022AC7CNode* mpPrev;   // at 0x8
};

struct Unk8022AC7CList {
    u8 pad_00[0x8];           // at 0x0
    Unk8022AC7CNode mHead;    // at 0x8
    u8 pad_14[0x4];           // at 0x14
    Unk8022AC7CNode* mpFree;  // at 0x18
    u8 pad_1C[0x8];           // at 0x1C
    Unk8022AC7CNode* mpCursor; // at 0x24
};

struct Unk8022AC7CHolder {
    u8 pad_00[0xC];          // at 0x0
    Unk8022AC7CList* pQueue; // at 0xC
    Unk8022AC7CList* pList;  // at 0x10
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

/**
 * @brief Moves the entries of the list into the queue for an amount
 *
 * @param pObj Object
 * @param value Amount
 */
// TODO(fork): 99.57% registers: the holder and the unlinked node's next
// pointer hold each other's registers (r9/r5) against retail, and the cursor
// load takes r0 where retail takes r4; all 120 declaration orders, and the
// statement orders tried, leave them that way.
extern "C" void fn_8022AC7C(Unk8022A988* pObj, f32 value) {
    Unk8022AC7CList* pList;
    Unk8022AC7CNode* pNode;
    void* pTarget;
    Unk8022AC7CHolder* pHolder;
    s32 count;

    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    count = (s32)(value * 43.0f) + 5;

    while (--count >= 0) {
        pHolder = (Unk8022AC7CHolder*)pObj->pHolder;
        pList = pHolder->pList;
        pNode = pList->mHead.mpNext;

        if (pNode == NULL) {
            pTarget = NULL;
        } else {
            pTarget = pNode->mpEntry->mpTarget;
            if (pNode->mpNext != NULL) {
                pNode->mpNext->mpPrev = pNode->mpPrev;
            }
            if (pNode->mpPrev != NULL) {
                pNode->mpPrev->mpNext = pNode->mpNext;
            }
            if (pNode == pList->mpCursor) {
                pList->mpCursor = pList->mpCursor->mpNext;
            }
            pNode->mpNext = pList->mpFree;
            pList->mpFree = pNode;
        }

        if (pTarget != NULL) {
            Unk8022AC7CList* pQueue = pHolder->pQueue;
            Unk8022AC7CNode* q = pQueue->mpFree;

            if (q != NULL) {
                pQueue->mpFree = q->mpNext;
            }
            if (q != NULL) {
                q->mpEntry->mpTarget = pTarget;
                q->mpNext = pQueue->mHead.mpNext;
                q->mpPrev = &pQueue->mHead;
                if (pQueue->mHead.mpNext != NULL) {
                    pQueue->mHead.mpNext->mpPrev = q;
                }
                pQueue->mHead.mpNext = q;
            }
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
 * @brief Walks the list twice: starts each node's sound, then marks every node
 *
 * @param pObj Object
 */
// TODO(fork): 99.31% registers: the LCG's multiply temporary takes r4 where
// retail takes r5, and the two integer-to-double conversion slots are the other
// way round; the 0x38/0x4C slots are a fabricated vtable view of the sound
// object.
extern "C" void fn_8022A988(Unk8022A988* pObj) {
    Unk8022A988Node* pNode;

    Unk8022A988List* pList = pObj->pHolder->pList;
    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        Unk8022A988Sound* pSound =
            *(Unk8022A988Sound**)((u8*)*(void**)((u8*)pNode->pObj_0xC + 0x4) + 0x2C);

        s32 result = pSound->v4C(0, 0);

        u32 seed = lbl_804BF678;
        u32 x = lbl_804BF67C;

        seed = seed * 0x41C64E6D + 0x3039;
        lbl_804BF678 = seed;
        if ((x & 1) != 0) {
            x ^= 0x11020;
        }
        u32 y = x >> 1;
        lbl_804BF67C = y;
        s32 v = ((seed ^ y) >> 1) & 0x7FFF;

        pSound->v38(0, 1, 10.0f, (f32)result * ((f32)v / 32767.0f));
    }

    pList = pObj->pHolder->pList;
    pList->pCursor_0x20 = NULL;
    pList->pCursor_0x24 = pList->pHead;

    while ((pNode = cursorNext(pObj->pHolder->pList)) != NULL) {
        pNode->field_0x1C |= 1;
    }
}
