#ifndef RP_SPORTS_TNS_OBJECT_POOL_H
#define RP_SPORTS_TNS_OBJECT_POOL_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports_tns
//! @{

/**
 * @brief Linked list whose nodes come from a fixed array
 *
 * The names are not known; the inlines are the ones that the tennis functions
 * expand.
 */
// fabricated
template <typename T> class RPTnsNodeList {
public:
    /**
     * @brief List node
     */
    struct Node {
        T** mpValue;  // at 0x0
        Node* mpNext; // at 0x4
        Node* mpPrev; // at 0x8
    };

public:
    /**
     * @brief Empties the list and rebuilds its free list
     */
    void Reset() {
        mHead.mpNext = NULL;
        mHead.mpPrev = NULL;
        field_0x1C = 0;
        mpFreeNode = mpNodeArray;

        Node* pNode = mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < mpLastNode);

        pNode->mpNext = NULL;
        mpIterNode = NULL;
        mpIterNext = NULL;
    }

    /**
     * @brief Takes the node out of the chain
     *
     * @param pNode List node
     */
    void Unlink(Node* pNode) {
        if (pNode->mpNext != NULL) {
            pNode->mpNext->mpPrev = pNode->mpPrev;
        }
        if (pNode->mpPrev != NULL) {
            pNode->mpPrev->mpNext = pNode->mpNext;
        }
    }

    /**
     * @brief Puts an unlinked node on the free list
     *
     * @param pNode List node
     */
    void Recycle(Node* pNode) {
        if (pNode == mpIterNext) {
            mpIterNext = mpIterNext->mpNext;
        }

        pNode->mpNext = mpFreeNode;
        mpFreeNode = pNode;
    }

    /**
     * @brief Unlinks the node and puts it on the free list
     *
     * @param pNode List node
     */
    void FreeNode(Node* pNode) {
        Unlink(pNode);
        Recycle(pNode);
    }

    /**
     * @brief Puts the object at the head of the list
     *
     * @param pObject Object
     */
    void PushFront(T* pObject) {
        Node* pNode = mpFreeNode;

        if (pNode != NULL) {
            mpFreeNode = pNode->mpNext;
        }
        if (pNode != NULL) {
            *pNode->mpValue = pObject;
            pNode->mpNext = mHead.mpNext;
            pNode->mpPrev = &mHead;

            if (mHead.mpNext != NULL) {
                mHead.mpNext->mpPrev = pNode;
            }

            mHead.mpNext = pNode;
        }
    }

    /**
     * @brief Takes the object at the head out of the list
     */
    T* PopFront() {
        T* pObject;
        Node* pNode = mHead.mpNext;

        if (pNode == NULL) {
            return NULL;
        }

        pObject = *pNode->mpValue;
        FreeNode(pNode);
        return pObject;
    }

    /**
     * @brief Takes the object that the walk stands at out of the list
     */
    T* PopCurrent() {
        T* pObject;

        if (mpIterNode == NULL) {
            return NULL;
        }

        pObject = *mpIterNode->mpValue;
        Unlink(mpIterNode);
        Recycle(mpIterNode);
        return pObject;
    }

    /**
     * @brief Takes the object out of the list
     *
     * @param pObject Object
     * @return Whether the object was in the list
     */
    bool Remove(T* pObject) {
        Node* pNode;

        for (pNode = mHead.mpNext; pNode != NULL; pNode = pNode->mpNext) {
            if (*pNode->mpValue == pObject) {
                FreeNode(pNode);
                return true;
            }
        }

        return false;
    }

    /**
     * @brief Starts a walk over the list
     */
    void Rewind() {
        mpIterNode = NULL;
        mpIterNext = mHead.mpNext;
    }

    /**
     * @brief Takes the next step of the walk
     *
     * @return Object, or NULL past the end of the list
     */
    T* Next() {
        Node* pNode = mpIterNext;

        if (pNode == NULL) {
            return NULL;
        }

        mpIterNode = pNode;
        mpIterNext = pNode->mpNext;
        return *pNode->mpValue;
    }

public:
    Node* mpNodeArray; // at 0x0
    Node* mpLastNode;  // at 0x4
    Node mHead;        // at 0x8
    T** mpValue;       // at 0x14
    Node* mpFreeNode;  // at 0x18
    u32 field_0x1C;    // at 0x1C
    Node* mpIterNode;  // at 0x20
    Node* mpIterNext;  // at 0x24
};

/**
 * @brief Fixed set of objects, each in the list of active or of free objects
 */
// fabricated
template <typename T> class RPTnsObjectPoolBase {
public:
    /**
     * @brief Makes every object free
     */
    void Reset() {
        mpActiveList->Reset();
        mpFreeList->Reset();

        s32 i = mNumObject - 1;
        do {
            mpFreeList->PushFront(mpObject[i]);
        } while (--i >= 0);
    }

    /**
     * @brief Gets an object by its index
     *
     * @param index Object index
     */
    T* GetObject(s32 index) {
        return mpObject[index];
    }

    /**
     * @brief Takes an object out of the free ones
     */
    T* Acquire() {
        T* pObject = mpFreeList->PopFront();

        if (pObject == NULL) {
            return NULL;
        }

        mpActiveList->PushFront(pObject);
        return pObject;
    }

    /**
     * @brief Gives an active object back
     *
     * @param pObject Object
     */
    void Release(T* pObject) {
        if (mpActiveList->Remove(pObject)) {
            mpFreeList->PushFront(pObject);
        }
    }

    /**
     * @brief Gives the active object that the walk stands at back
     */
    void ReleaseCurrent() {
        T* pObject = mpActiveList->PopCurrent();

        if (pObject != NULL) {
            mpFreeList->PushFront(pObject);
        }
    }

public:
    T** mpObject;                   // at 0x0
    s32 mNumObject;                 // at 0x4
    RPTnsNodeList<T>* mpActiveList; // at 0x8
    RPTnsNodeList<T>* mpFreeList;   // at 0xC
};

/**
 * @brief What stands before the pool in a class whose vtable is not known
 */
// fabricated
struct RPTnsObjectPoolHead {
    char unk00[0x4]; // at 0x0
};

/**
 * @brief Pool of a class whose vtable is not known
 */
// fabricated
template <typename T>
class RPTnsObjectPool : public RPTnsObjectPoolHead,
                        public RPTnsObjectPoolBase<T> {};

//! @}

#endif
