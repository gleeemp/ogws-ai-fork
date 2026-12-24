#ifndef RP_TNS_SCENE_8023D650_H
#define RP_TNS_SCENE_8023D650_H
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <types.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class Unk803C4A90;

/**
 * @brief One of the ten objects Unk803C4A40 owns, 0x24 bytes each
 *
 * fn_8023D650 builds them and fn_8023E038 (RPTns_8023D998.cpp) clears the word
 * at 0x0 and builds the three-entry animation array at 0x1C.
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk8023D650Item {
public:
    void Reset(); // defined in RPTns_8023D650_inline.h

public:
    Unk803C4A4C* mpScene;    // at 0x0 (the object that owns the manager)
    f32 mUnk04;              // at 0x4 (animation timer)
    s32 mState;             // at 0x8 (2 = its animation is updated)
    nw4r::math::VEC3 mPos;  // at 0xC
    s32 mUnk18;             // at 0x18
    Unk803C4A90* mpAnimArray; // at 0x1C (the three animation objects)
    Unk803C4A90* mpAnim;    // at 0x20 (the first of the three animations)
};

// Node of the two lists Unk803C4A40 owns, and the lists
typedef RPTnsNodeList<Unk8023D650Item> Unk8023D650List;
typedef Unk8023D650List::Node Unk8023D650Node;

// The element constructor the node array is built with, and the function that
// builds a list: both live in this unit (fn_8023D954, fn_8023D874).
extern "C" Unk8023D650Node* fn_8023D954(Unk8023D650Node* pNode);
extern "C" Unk8023D650List* fn_8023D874(Unk8023D650List* pList, s32 numNodes);

// The constructor of the objects the manager holds, in RPTns_8023D998.cpp.
extern "C" Unk8023D650Item* fn_8023E038(Unk8023D650Item* pItem);

// Clears both lists of the manager and fills the second one with its objects.
extern "C" void fn_8023D778(Unk803C4A40* pObject) DECOMP_DONT_INLINE;

/**
 * @brief Constructs the manager, its ten objects and its two node lists
 *
 * Defined here rather than beside the class it constructs: it is this unit that
 * builds the object, and only this unit's header knows its objects and lists.
 */
inline Unk803C4A40::Unk803C4A40() {
    mNumObject = 10;
    mpObject = new Unk8023D650Item*[mNumObject];

    s32 i = mNumObject - 1;
    do {
        Unk8023D650Item* pItem = new Unk8023D650Item;

        if (pItem != NULL) {
            pItem = fn_8023E038(pItem);
        }

        mpObject[i] = pItem;
    } while (--i >= 0);

    Unk8023D650List* pList = new Unk8023D650List;

    if (pList != NULL) {
        pList = fn_8023D874(pList, mNumObject);
    }

    mpActiveList = pList;

    pList = new Unk8023D650List;

    if (pList != NULL) {
        pList = fn_8023D874(pList, mNumObject);
    }

    mpFreeList = pList;

    fn_8023D778(this);
}

//! @}

#endif
