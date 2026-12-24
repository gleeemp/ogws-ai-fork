#ifndef RP_UTILITY_OBJECT_H
#define RP_UTILITY_OBJECT_H
#include <Pack/types_pack.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief Node of the utility object list, sorted by key
 *
 * TODO(fork): placeholder name, taken from the vtable's address. fn_801BFD48
 * inserts the node into the list and fn_801BFD20 moves its state from 1 to 2.
 * The layout wrapper of RPUtlLyt.cpp and the baseball scene's objects extend
 * it.
 */
class Unk803C17F8 {
public:
    //! Starts outside the list: key -1, state 0
    Unk803C17F8();

    virtual ~Unk803C17F8(); // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18
    virtual int draw();     // at 0x1C
    virtual int VF_0x20();  // at 0x20
    virtual void VF_0x24(); // at 0x24

    Unk803C17F8* mpPrev; // at 0x4
    Unk803C17F8* mpNext; // at 0x8
    s32 mKey;            // at 0xC
    s32 mState;          // at 0x10
};

//! @}

#endif
