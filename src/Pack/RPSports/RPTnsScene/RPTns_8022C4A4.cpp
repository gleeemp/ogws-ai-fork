#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// TODO(fork): R13 kept in fn_8022E39C alone: it is the deleting destructor of
// the class whose vtable is lbl_803C4438, and that vtable has ten more slots
// this unit does not name, so the class cannot be declared whole yet.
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
 * @brief Creates the model record of one slot
 *
 * @param pSlot Slot
 * @param frames Number of frames
 * @param pModel Owner model
 */
extern "C" void fn_8022D028(Unk8022C4A4Slot* pSlot, u16 frames, RPGrpModel* pModel) {
    RPGrpModelRecord* pRecord = new RPGrpModelRecord(frames, pModel);
    pSlot->mpModelRecord = pRecord;
    pRecord->Clear();
}

/**
 * @brief Puts the slot in its waiting mode once its state has run ahead
 */
extern "C" void fn_8022D790(Unk8022C4A4Slot* pSlot) {
    Unk8022C4A4Sub* pSub;
    Unk8022C4A4State* pState = pSlot->mpState;
    pSub = pState->mpSub;

    if (pSub == NULL) {
        fn_8022D590(pSlot, 0);
    } else if (pSlot->mCounter > 0) {
        if (pSub->mUnk1BC < 0.0f && pSub->mUnk0C < pSlot->mUnk18) {
            fn_8021C9D4(pState, 2);
            pSlot->mCounter = 0;
        }
    }
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8022E310(Unk803C4438* pObj) {
    fn_80219CD8(pObj);

    pObj->mpVtbl = lbl_803C4438;

    pObj->mUnk34 = kE310B;
    pObj->mUnk38 = kE310A;
    pObj->mUnk3C = kE310B;
    pObj->mUnk40 = kE310A;
    pObj->mUnk48 = kE310B;
    pObj->mUnk4C = kE310C;
    pObj->mUnk50 = kE310B;
    pObj->mUnk54 = kE310A;
    pObj->mUnk5C = kE310A;
    pObj->mUnk60 = kE310A;
    pObj->mUnk64 = kE310D;
    pObj->mUnk68 = kE310A;
    pObj->mUnk70 = kE310C;
    pObj->mUnk74 = kE310A;
    pObj->mUnk78 = kE310B;
    pObj->mUnk7C = kE310D;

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
 * @brief Destructor
 */
Unk803C43D8::~Unk803C43D8() {}

/**
 * @brief Destructor
 */
Unk803C43E4::~Unk803C43E4() {}

/**
 * @brief Counts down and calls the state handler when it reaches zero
 */
extern "C" void fn_8022D924(Unk8022C4A4Slot* pSlot) {
    if (pSlot->mpState->mState == 1) {
        if (--pSlot->mCounter == 0) {
            fn_8022D590(pSlot, 1);
        }
    }
}

/**
 * @brief Calls the base handler unless the slot's state is in mode 2
 */
extern "C" void fn_8022E93C(Unk8022C4A4Slot* pSlot) {
    Unk8022C4A4State* pState;

    if (fn_8021CAD4(pSlot->mpState) != 0) {
        pState = (Unk8022C4A4State*)fn_8021BD48(pSlot->mpState);
        if (pState != NULL && pState->mMode == 2) {
            return;
        }
    }

    fn_80217328(pSlot);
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
 * @brief Destructor
 */
Unk803C4468::~Unk803C4468() {}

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

/**
 * @brief Refills the queue of the object from its array and releases the entries
 */
extern "C" void fn_8022CD70(Unk8022C5E8Obj* pObj) {
    Unk8022C5E8Holder* pHolder = pObj->mpHolder;
    {
        TListNodeList* pList = pHolder->mpList;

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
        TListNodeList* pList = pHolder->mpQueue;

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
    TListNode* pEntry;
    TListNode* pFreeNode;
    s32 offset;
    s32 i = pHolder->mCount - 1;
    offset = i * 4;
    do {
        pList = pHolder->mpQueue;
        pFreeNode = pList->mpFreeNode;
        pEntry = *(TListNode**)((u8*)pHolder->mpEntries + offset);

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

    s32 j = pObj->mCount - 1;
    do {
        fn_80224778(pObj->mpHolder->mpEntries[j]);
    } while (--j >= 0);
}

/**
 * @brief Refills the queue of the object from its array and releases the entries
 */
extern "C" void fn_8022CECC(Unk8022C5E8Obj* pObj) {
    Unk8022C5E8Holder* pHolder = pObj->mpHolder;
    {
        TListNodeList* pList = pHolder->mpList;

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
        TListNodeList* pList = pHolder->mpQueue;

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
    TListNode* pEntry;
    TListNode* pFreeNode;
    s32 offset;
    s32 i = pHolder->mCount - 1;
    offset = i * 4;
    do {
        pList = pHolder->mpQueue;
        pFreeNode = pList->mpFreeNode;
        pEntry = *(TListNode**)((u8*)pHolder->mpEntries + offset);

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

    s32 j = pObj->mCount - 1;
    do {
        fn_80224778(pObj->mpHolder->mpEntries[j]);
    } while (--j >= 0);
}
