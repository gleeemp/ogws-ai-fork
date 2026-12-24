#ifndef RP_TNS_SCENE_8023A484_H
#define RP_TNS_SCENE_8023A484_H
#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <types.h>

//! @addtogroup rp_tns_scene
//! @{

// Node of the two lists Unk803C4940 owns, and the lists
typedef RPTnsNodeList<Unk803C4990> Unk8023A484List;
typedef Unk8023A484List::Node Unk8023A484Node;

// The element constructor __construct_new_array runs on every node.
extern "C" Unk8023A484Node* fn_8023A790(Unk8023A484Node* pNode);

// Builds a list of the given node count (the unit's body, fn_8023A6B0).
extern "C" Unk8023A484List* fn_8023A6B0(Unk8023A484List* pList, s32 numNodes);

// Clears both lists of the pool and fills the second one with its entries.
extern "C" void fn_8023A5B4(Unk803C4940* pObject) DECOMP_DONT_INLINE;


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

    mpActiveList = pList;

    pList = new Unk8023A484List;

    if (pList != NULL) {
        pList = fn_8023A6B0(pList, mNumObject);
    }

    mpFreeList = pList;

    fn_8023A5B4(this);
}

//! @}

#endif
