#ifndef RP_TNS_SCENE_8023A484_H
#define RP_TNS_SCENE_8023A484_H
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <types.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Node of the two lists Unk803C4940 owns
 *
 * TODO(fork): placeholder name. The scene's other list units repeat this
 * 0xC-byte shape under their own names (TListNode in RPTns_8022C4A4.h,
 * Unk8023D650Node in RPTns_8023D650.h); one shared node type needs a header
 * none of them conflicts with.
 */
class Unk8023A484Node {
public:
    Unk803C4990** mpValue;    // at 0x0
    Unk8023A484Node* mpNext;  // at 0x4
    Unk8023A484Node* mpPrev;  // at 0x8
};

// The element constructor __construct_new_array runs on every node.
extern "C" Unk8023A484Node* fn_8023A790(Unk8023A484Node* pNode);

/**
 * @brief Node pool Unk803C4940 owns a pair of
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * layout is the list class of RPTns_8022C4A4.h, but the two are separate
 * classes: each unit's list-building function passes its own element
 * constructor (fn_8023A790 here, fn_8022D49C there), so neither is the other's.
 */
class Unk8023A484List {
public:
    /**
     * @brief Empties the list and rebuilds its free list
     */
    void Reset() {
        mHead.mpNext = NULL;
        mHead.mpPrev = NULL;
        field_0x1C = 0;
        mpFreeNode = mpNodeArray;

        Unk8023A484Node* pNode = mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < mpLastNode);

        pNode->mpNext = NULL;
        field_0x20 = 0;
        field_0x24 = 0;
    }

public:
    Unk8023A484Node* mpNodeArray; // at 0x0
    Unk8023A484Node* mpLastNode;  // at 0x4
    Unk8023A484Node mHead;        // at 0x8
    Unk803C4990** mpValue;        // at 0x14
    Unk8023A484Node* mpFreeNode;  // at 0x18
    u32 field_0x1C;               // at 0x1C
    u32 field_0x20;               // at 0x20
    Unk8023A484Node* field_0x24;  // at 0x24
};

// Builds a list of the given node count (the unit's body, fn_8023A6B0).
extern "C" Unk8023A484List* fn_8023A6B0(Unk8023A484List* pList, s32 numNodes);

// Clears both lists of the pool and fills the second one with its entries.
extern "C" void fn_8023A5B4(Unk803C4940* pObject);

/**
 * @brief The vptr of Unk803C494C, carried as data
 *
 * TODO(fork): the object's class has no constructor symbol in the binary (its
 * base's is fn_80232A34, another unit's free function), so a real constructor
 * cannot store its vtable; fn_8023A484 writes the word at 0x0 through this
 * view instead, as the header of RPTns_8022C4A4 does for its Unk803C4438.
 */
class Unk803C494CData {
public:
    void** mpVtbl; // at 0x0 (lbl_803C494C)
};

/**
 * @brief Builds the pool, its 0x500 entries and its two node lists
 *
 * Defined here rather than beside the class it constructs: it is this unit that
 * builds the pool, and only this unit's header knows its lists.
 */
inline Unk803C4940::Unk803C4940() {
    mNumObject = 0x500;
    mpObject = new Unk803C4990*[mNumObject];

    s32 i = mNumObject - 1;
    do {
        mpObject[i] = new Unk803C4990;
    } while (--i >= 0);

    Unk8023A484List* pList = new Unk8023A484List;

    if (pList != NULL) {
        pList = fn_8023A6B0(pList, mNumObject);
    }

    mpNodeList[0] = pList;

    pList = new Unk8023A484List;

    if (pList != NULL) {
        pList = fn_8023A6B0(pList, mNumObject);
    }

    mpNodeList[1] = pList;

    fn_8023A5B4(this);
}

//! @}

#endif
