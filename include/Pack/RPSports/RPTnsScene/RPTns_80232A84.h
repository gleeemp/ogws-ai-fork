#ifndef RP_SPORTS_TNS_80232A84_H
#define RP_SPORTS_TNS_80232A84_H
#include <Pack/types_pack.h>

/**
 * @brief Object with a virtual function table, as seen by this unit
 */
class TnsVObj {
public:
    virtual void v0();  // at 0x08
    virtual void v1();  // at 0x0C
    virtual void v2();  // at 0x10
    virtual void v3();  // at 0x14
    virtual void v4();  // at 0x18
    virtual void v5();  // at 0x1C
    virtual void v6();  // at 0x20
    virtual void v7();  // at 0x24
    virtual void v8();  // at 0x28
    virtual void v9();  // at 0x2C
    virtual void v10(); // at 0x30
    virtual void v11(void*, void*);                   // at 0x34
    virtual void v12(float, void*, void*, void*, void*); // at 0x38
    virtual void v13();                              // at 0x3C
    virtual void v14();                              // at 0x40
};

/**
 * @brief Node of the lists owned by this unit
 */
struct TListNode {
    u32* mpValue;      // at 0x0
    TListNode* mpNext; // at 0x4
    TListNode* mpPrev; // at 0x8
};

/**
 * @brief List of nodes, as seen by this unit
 */
struct TListNodeList {
    TListNode* mpNodeArray; // at 0x0
    TListNode* mpLastNode;  // at 0x4
    TListNode mHead;        // at 0x8
    u32* mpValue;           // at 0x14
    TListNode* mpFreeNode;  // at 0x18
    u32 field_0x1C;         // at 0x1C
    TListNode* field_0x20;  // at 0x20
    TListNode* field_0x24;  // at 0x24

    /**
     * @brief Removes a node from the active list and releases it
     */
    bool remove(TListNode* pNode) {
        for (TListNode* pIt = mHead.mpNext; pIt != NULL;
             pIt = pIt->mpNext) {
            if (*(u32*)pIt->mpValue != (u32)pNode) {
                continue;
            }

            if (pIt->mpNext != NULL) {
                pIt->mpNext->mpPrev = pIt->mpPrev;
            }
            if (pIt->mpPrev != NULL) {
                pIt->mpPrev->mpNext = pIt->mpNext;
            }
            if (pIt == field_0x24) {
                field_0x24 = field_0x24->mpNext;
            }
            pIt->mpNext = mpFreeNode;
            mpFreeNode = pIt;
            return true;
        }

        return false;
    }

    /**
     * @brief Inserts a node at the front of the active list
     */
    bool insert(TListNode* pNode) {
        TListNode* pFree = mpFreeNode;
        if (pFree != NULL) {
            mpFreeNode = pFree->mpNext;
        }
        if (pFree == NULL) {
            return false;
        }

        *pFree->mpValue = (u32)pNode;
        pFree->mpNext = mHead.mpNext;
        pFree->mpPrev = &mHead;
        if (mHead.mpNext != NULL) {
            mHead.mpNext->mpPrev = pFree;
        }
        mHead.mpNext = pFree;
        return true;
    }

    /**
     * @brief Returns the value of the next node and advances the iterator
     */
    void* nextValue() {
        TListNode* pNode = field_0x24;
        if (pNode == NULL) {
            return NULL;
        }

        field_0x20 = pNode;
        field_0x24 = pNode->mpNext;
        return (void*)*pNode->mpValue;
    }
};

/**
 * @brief Scene object whose slots hold the entries of the unit's list
 */
struct TnsSlot {
    void* mpModelData; // at 0x0
    void* mpPathData;  // at 0x4
};

struct TnsSceneObj {
    u8 pad_00[0x4];          // at 0x0
    TListNode* mpEntries[8]; // at 0x4
    TnsSlot mSlots[5];       // at 0x24
    TListNodeList* mpList;   // at 0x4C
};

/**
 * @brief Turns a time in seconds into milliseconds
 */
static inline f32 ToMsec(f32 value) {
    return 1000.0f * value;
}

#endif
