#ifndef RP_UTILITY_OBJECT_H
#define RP_UTILITY_OBJECT_H
#include <Pack/types_pack.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Node of the utility object list, sorted by key (vtable lbl_803C17F8)
 *
 * TODO(fork): placeholder name. fn_801BFE4C is the constructor (key -1, state
 * 0), fn_801BFD48 inserts the node into the list and fn_801BFD20 moves its
 * state from 1 to 2. The layout wrapper of RPUtlLyt.cpp and the baseball
 * scene's objects extend it.
 */
class Unk803C17F8 {
public:
    virtual ~Unk803C17F8(); // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual void calc();    // at 0x18
    virtual void draw();    // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24

    Unk803C17F8* mpPrev; // at 0x4
    Unk803C17F8* mpNext; // at 0x8
    s32 mKey;            // at 0xC
    s32 mState;          // at 0x10
};

/**
 * @brief First base of the sequence objects, which carry the node at 0x2C
 *
 * TODO(fork): placeholder name. fn_801C4994 is the constructor.
 */
class Unk801C4994 {
public:
    char unk00[0x28]; // at 0x0

    virtual ~Unk801C4994() {} // at 0x8
};

//! @}

#endif
