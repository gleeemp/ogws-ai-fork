#ifndef RP_UTILITY_LYT_ENTRY_H
#define RP_UTILITY_LYT_ENTRY_H
#include <Pack/types_pack.h>

// Forward declarations
struct RPUtlLytAnm;

//! @addtogroup rp_utility
//! @{

/**
 * @brief One entry of a layout's entry array, with its own animation object
 *
 * Evidence: its constructor stores the vtable and clears the animation
 * object, the layout, the data and the count; its deleting destructor frees
 * itself. RPUtlLyt allocates an array of them with new[].
 */
class RPUtlLytEntry {
public:
    RPUtlLytEntry();
    virtual ~RPUtlLytEntry();

    RPUtlLytAnm* mpAnmObj; // at 0x4
    void* mpLayout;       // at 0x8
    void* mpData;         // at 0xC
    s32 mCount;           // at 0x10
};

//! @}

#endif
