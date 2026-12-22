#ifndef RP_UTILITY_801C4828_OBJ_H
#define RP_UTILITY_801C4828_OBJ_H
#include <Pack/types_pack.h>

//! @addtogroup rp_utility
//! @{

/******************************************************************************
 *
 * Unk803C19F8
 *
 ******************************************************************************/

/**
 * @brief Object of the singleton instance of the unit (0x4 bytes)
 *
 * Evidence: RPUtl_801C4828.cpp creates it with new and deletes it through its
 * virtual destructor, which the vtable carries at 0x8; the vtable at 0x803C19F8
 * has no other user.
 *
 * TODO(fork): placeholder name, taken from the vtable label the object stores.
 * The unit's callers (RPBow_80313028.cpp) only pass the instance around.
 */
class Unk803C19F8 {
public:
    Unk803C19F8() {}
    virtual ~Unk803C19F8(); // at 0x8
};

//! @}

#endif
