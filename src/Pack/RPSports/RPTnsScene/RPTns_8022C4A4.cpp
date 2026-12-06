#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// CodeWarrior runtime routines, as this unit calls them
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

// Forward declarations
struct Unk8022C4A4Loop;

// Declarations of functions defined in other units
extern "C" void fn_80217328(void* pObj);
extern "C" void* fn_8021BD48(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void fn_80219CD8(void* pObj);
extern "C" void fn_80220A60(void* pObj);
extern "C" s32 fn_8021C4BC(void* pObj);
extern "C" void fn_8021C9D4(void* pObj, s32 arg);
extern "C" void fn_80222D6C(void* pObj);
extern "C" void fn_80222E48(void* pObj);
extern "C" void fn_80222E98(void* pObj);
extern "C" void fn_802231CC(void* pObj);
extern "C" void fn_80223598(void* pObj);
extern "C" void fn_80224174(void* pObj);
extern "C" void fn_80224188(void* pObj);
extern "C" void fn_80224364(void* pObj);
extern "C" void fn_80224520(void* pObj);
extern "C" void fn_80224774(void* pObj);
extern "C" void fn_80224874(void* pObj);
extern "C" void fn_8022C4C8(Unk8022C4A4Loop* pObj);
extern "C" void fn_8022D590(void* pObj, int arg);
extern "C" void fn_80224778(void* pObj);

// Declarations of data defined in other units
extern "C" float lbl_804A6068[3];
extern void* lbl_803C4438[];
extern void* lbl_804BF768;

// Floats initialized by fn_8022E310
static const float kE310A = 1.0f;
static const float kE310B = 2.0f;
static const float kE310C = 3.0f;
static const float kE310D = 4.0f;

/**
 * @brief Node of the lists owned by this unit
 */
struct TListNode {
    u32* mpValue;      // offset 0x0, size 0x4
    TListNode* mpNext; // offset 0x4, size 0x4
    TListNode* mpPrev; // offset 0x8, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
class Unk8022C4A4 : public RP_DEBUG_STUB_2 {
public:
    virtual void v0(); // at 0x0C
};

/**
 * @brief Head of the chain walked by fn_8022C5C0
 */
struct Unk8022C5C0Head {
    u8 pad_00[0x8];
    struct Unk8022C5C0Mid* mpMid; // offset 0x8, size 0x4
};

/**
 * @brief Middle of the chain walked by fn_8022C5C0
 */
struct Unk8022C5C0Mid {
    u8 pad_00[0xC];
    struct Unk8022C5C0Entry* mpEntry; // offset 0xC, size 0x4
};

/**
 * @brief Entry of the chain walked by fn_8022C5C0
 */
struct Unk8022C5C0Entry {
    u8 pad_00[0xC];
    struct Unk8022C5C0Value* mpValue; // offset 0xC, size 0x4
};

/**
 * @brief Value returned by fn_8022C5C0
 */
struct Unk8022C5C0Value {
    struct Unk8022C5C0Value* mpValue; // offset 0x0, size 0x4
};

/**
 * @brief Object inspected by fn_8022D924
 */
struct Unk8022D924State {
    u8 pad_00[0xBC];
    s32 mState; // offset 0xBC, size 0x4
};

/**
 * @brief List walked by this unit, including its cursor
 */
struct Unk8022C4A4List {
    u8 pad_00[0xC];
    void* mpHead;     // offset 0xC, size 0x4
    u8 pad_10[0x10];
    void* mpCursor20; // offset 0x20, size 0x4
    void* mpCursor24; // offset 0x24, size 0x4
};

/**
 * @brief Array and list held by this unit
 */
struct Unk8022C4A4Array {
    u8 pad_00[0x4];
    void** mpEntries;            // offset 0x4, size 0x4
    u8 pad_08[0x4];
    Unk8022C4A4List* mpList;      // offset 0xC, size 0x4
};

/**
 * @brief Object operated on by the loop functions of this unit
 */
struct Unk8022C4A4Loop {
    u8 pad_00[0x4];
    s32 mCount;                 // offset 0x4, size 0x4
    Unk8022C4A4Array* mpArray;   // offset 0x8, size 0x4
};

/**
 * @brief Object operated on by fn_8022D924
 */
struct Unk8022D924 {
    u8 pad_00[0x4];
    struct Unk8022D924State* mpState; // offset 0x4, size 0x4
    u8 pad_08[0x8];
    s32 mCount; // offset 0x10, size 0x4
};

/**
 * @brief Initializes the floats of this unit
 */
extern "C" void fn_8022C4A4() {
    lbl_804A6068[0] = 1.0f;
    lbl_804A6068[1] = 2.0f;
    lbl_804A6068[2] = 3.0f;
}

/**
 * @brief Reads a value out of the chain of this unit
 */
extern "C" void* fn_8022C5C0(Unk8022C5C0Head* pObj) {
    Unk8022C5C0Value* pValue = pObj->mpMid->mpEntry->mpValue;

    if (pValue != NULL) {
        return pValue->mpValue->mpValue;
    }

    return NULL;
}

/**
 * @brief Creates the model record of this unit
 *
 * @param frames Number of frames
 * @param pModel Owner model
 */
extern "C" void fn_8022D028(void* pObj, u16 frames, RPGrpModel* pModel) {
    RPGrpModelRecord* pRecord = new RPGrpModelRecord(frames, pModel);
    *(RPGrpModelRecord**)((u8*)pObj + 0x24) = pRecord;
    pRecord->Clear();
}

/**
 * @brief Updates the state object of this unit
 */
extern "C" void fn_8022D790(void* pObj) {
    void* pOther;
    void* pState = *(void**)((u8*)pObj + 0x4);
    pOther = *(void**)((u8*)pState + 0xC8);

    if (pOther == NULL) {
        fn_8022D590(pObj, 0);
    } else if (*(s32*)((u8*)pObj + 0x10) > 0) {
        if (*(float*)((u8*)pOther + 0x1BC) < 0.0f &&
            *(float*)((u8*)pOther + 0xC) < *(float*)((u8*)pObj + 0x18)) {
            fn_8021C9D4(pState, 2);
            *(s32*)((u8*)pObj + 0x10) = 0;
        }
    }
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8022E310(void* pObj) {
    fn_80219CD8(pObj);

    *(void**)pObj = lbl_803C4438;

    *(float*)((u8*)pObj + 0x34) = kE310B;
    *(float*)((u8*)pObj + 0x38) = kE310A;
    *(float*)((u8*)pObj + 0x3C) = kE310B;
    *(float*)((u8*)pObj + 0x40) = kE310A;
    *(float*)((u8*)pObj + 0x48) = kE310B;
    *(float*)((u8*)pObj + 0x4C) = kE310C;
    *(float*)((u8*)pObj + 0x50) = kE310B;
    *(float*)((u8*)pObj + 0x54) = kE310A;
    *(float*)((u8*)pObj + 0x5C) = kE310A;
    *(float*)((u8*)pObj + 0x60) = kE310A;
    *(float*)((u8*)pObj + 0x64) = kE310D;
    *(float*)((u8*)pObj + 0x68) = kE310A;
    *(float*)((u8*)pObj + 0x70) = kE310C;
    *(float*)((u8*)pObj + 0x74) = kE310A;
    *(float*)((u8*)pObj + 0x78) = kE310B;
    *(float*)((u8*)pObj + 0x7C) = kE310D;

    return pObj;
}

/**
 * @brief Constructs one node of a node array
 */
extern "C" TListNode* fn_8022D49C(TListNode* pNode) {
    pNode->mpValue = new u32;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;

    return pNode;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8022D4E0(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8022D538(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Counts down and calls the state handler when it reaches zero
 */
extern "C" void fn_8022D924(Unk8022D924* pObj) {
    if (pObj->mpState->mState == 1) {
        if (--pObj->mCount == 0) {
            fn_8022D590(pObj, 1);
        }
    }
}

/**
 * @brief Calls the base handler unless the object is in a special state
 */
extern "C" void fn_8022E93C(void* pObj) {
    void* pState;

    if (fn_8021CAD4(*(void**)((u8*)pObj + 0x4)) != 0) {
        pState = fn_8021BD48(*(void**)((u8*)pObj + 0x4));
        if (pState != NULL && *(s32*)((u8*)pState + 0x1C4) == 2) {
            return;
        }
    }

    fn_80217328(pObj);
}

/**
 * @brief Calls the first virtual function of the object
 */
extern "C" void fn_8022E100(Unk8022C4A4* pObj) {
    pObj->v0();
}

/**
 * @brief Advances the cursor of the list and returns the next node
 *
 * @param pList List
 */
static inline void* cursorNext(Unk8022C4A4List* pList) {
    void* pLink = pList->mpCursor24;

    if (pLink == NULL) {
        return NULL;
    }

    pList->mpCursor20 = pLink;
    pList->mpCursor24 = *(void**)((u8*)pLink + 0x4);

    return *(void**)*(void**)pLink;
}

/**
 * @brief Calls the nodes of the list of this unit
 */
extern "C" void fn_8022CA70(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80223598(pNode);
    }
}

/**
 * @brief Calls the nodes of the list of this unit
 */
extern "C" void fn_8022CC68(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80224520(pNode);
    }

    fn_8022C4C8(pObj);
}

/**
 * @brief Calls the nodes of the list of this unit
 */
extern "C" void fn_8022CCF0(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80224774(pNode);
    }
}

/**
 * @brief Calls the nodes of the list, then each array entry, of this unit
 */
extern "C" void fn_8022CBB0(Unk8022C4A4Loop* pObj) {
    void* pNode;
    Unk8022C4A4List* pList = pObj->mpArray->mpList;
    s32 i;

    pList->mpCursor20 = NULL;
    pList->mpCursor24 = pList->mpHead;

    while ((pNode = cursorNext(pObj->mpArray->mpList)) != NULL) {
        fn_80224364(pNode);
    }

    i = pObj->mCount - 1;
    do {
        fn_80224188(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Calls each array entry of this unit from the last one
 */
extern "C" void fn_8022CAF0(Unk8022C4A4Loop* pObj) {
    s32 i = pObj->mCount - 1;

    do {
        fn_802231CC(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Calls each array entry of this unit from the last one
 */
extern "C" void fn_8022CB50(Unk8022C4A4Loop* pObj) {
    s32 i = pObj->mCount - 1;

    do {
        fn_80224174(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Calls each array entry of this unit from the last one
 */
extern "C" void fn_8022D08C(Unk8022C4A4Loop* pObj) {
    s32 i = pObj->mCount - 1;

    do {
        fn_80224874(pObj->mpArray->mpEntries[i]);
    } while (--i >= 0);
}

/**
 * @brief Constructor
 */


/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8022E39C(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_8022E8E4(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief List of nodes, including its cursor
 */
struct TListNodeList {
    TListNode* mpNodeArray; // at 0x0
    TListNode* mpLastNode;  // at 0x4
    TListNode mHead;        // at 0x8
    u32* mpValue;           // at 0x14
    TListNode* mpFreeNode;  // at 0x18
    u32 field_0x1C;         // at 0x1C
    u32 field_0x20;         // at 0x20
    u32 field_0x24;         // at 0x24
};

/**
 * @brief Holder of the two node lists and the array they serve
 */
struct Unk8022C5E8Holder {
    u8 pad_00[0x4];
    TListNode** mpEntries;    // at 0x4
    s32 mCount;               // at 0x8
    TListNodeList* mpList;    // at 0xC
    TListNodeList* mpQueue;   // at 0x10
};

/**
 * @brief Object operated on by fn_8022CD70
 */
struct Unk8022C5E8Obj {
    u8 pad_00[0x4];
    s32 mCount;                  // at 0x4
    Unk8022C5E8Holder* mpHolder; // at 0x8
};

// TODO(fork): 98.51% registers: pHolder r7 (retail r5), pNode r5 (r6), pEntry r9 (r7), offset r5 (r9)
/**
 * @brief Refills the queue of the object from its array and releases the entries
 */
extern "C" void fn_8022CD70(Unk8022C5E8Obj* pObj) {
    Unk8022C5E8Holder* pHolder = pObj->mpHolder;
    TListNodeList* pPool;
    TListNode* pNode;
    TListNode* q;
    TListNode* pEntry;
    s32 i;

    pPool = pHolder->mpList;
    pPool->mHead.mpNext = NULL;
    pPool->mHead.mpPrev = NULL;
    pPool->field_0x1C = 0;
    pPool->mpFreeNode = pPool->mpNodeArray;
    pNode = pPool->mpNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pPool->mpLastNode);
    pNode->mpNext = NULL;
    pPool->field_0x20 = 0;
    pPool->field_0x24 = 0;

    pPool = pHolder->mpQueue;
    pPool->mHead.mpNext = NULL;
    pPool->mHead.mpPrev = NULL;
    pPool->field_0x1C = 0;
    pPool->mpFreeNode = pPool->mpNodeArray;
    pNode = pPool->mpNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pPool->mpLastNode);
    pNode->mpNext = NULL;
    pPool->field_0x20 = 0;
    pPool->field_0x24 = 0;

    i = pHolder->mCount - 1;
    do {
        pPool = pHolder->mpQueue;
        q = pPool->mpFreeNode;
        pEntry = pHolder->mpEntries[i];
        if (q != NULL) {
            pPool->mpFreeNode = q->mpNext;
        }
        if (q != NULL) {
            *q->mpValue = (u32)pEntry;
            q->mpNext = pPool->mHead.mpNext;
            q->mpPrev = &pPool->mHead;
            if (pPool->mHead.mpNext != NULL) {
                pPool->mHead.mpNext->mpPrev = q;
            }
            pPool->mHead.mpNext = q;
        }
    } while (--i >= 0);

    i = pObj->mCount - 1;
    do {
        fn_80224778(pObj->mpHolder->mpEntries[i]);
    } while (--i >= 0);
}

// TODO(fork): 98.51% registers: pHolder r7 (retail r5), pNode r5 (r6), pEntry r9 (r7), offset r5 (r9)
/**
 * @brief Refills the queue of the object from its array and releases the entries
 */
extern "C" void fn_8022CECC(Unk8022C5E8Obj* pObj) {
    Unk8022C5E8Holder* pHolder = pObj->mpHolder;
    TListNodeList* pPool;
    TListNode* pNode;
    TListNode* q;
    TListNode* pEntry;
    s32 i;

    pPool = pHolder->mpList;
    pPool->mHead.mpNext = NULL;
    pPool->mHead.mpPrev = NULL;
    pPool->field_0x1C = 0;
    pPool->mpFreeNode = pPool->mpNodeArray;
    pNode = pPool->mpNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pPool->mpLastNode);
    pNode->mpNext = NULL;
    pPool->field_0x20 = 0;
    pPool->field_0x24 = 0;

    pPool = pHolder->mpQueue;
    pPool->mHead.mpNext = NULL;
    pPool->mHead.mpPrev = NULL;
    pPool->field_0x1C = 0;
    pPool->mpFreeNode = pPool->mpNodeArray;
    pNode = pPool->mpNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pPool->mpLastNode);
    pNode->mpNext = NULL;
    pPool->field_0x20 = 0;
    pPool->field_0x24 = 0;

    i = pHolder->mCount - 1;
    do {
        pPool = pHolder->mpQueue;
        q = pPool->mpFreeNode;
        pEntry = pHolder->mpEntries[i];
        if (q != NULL) {
            pPool->mpFreeNode = q->mpNext;
        }
        if (q != NULL) {
            *q->mpValue = (u32)pEntry;
            q->mpNext = pPool->mHead.mpNext;
            q->mpPrev = &pPool->mHead;
            if (pPool->mHead.mpNext != NULL) {
                pPool->mHead.mpNext->mpPrev = q;
            }
            pPool->mHead.mpNext = q;
        }
    } while (--i >= 0);

    i = pObj->mCount - 1;
    do {
        fn_80224778(pObj->mpHolder->mpEntries[i]);
    } while (--i >= 0);
}
