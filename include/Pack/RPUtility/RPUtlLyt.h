#ifndef RP_UTILITY_LYT_H
#define RP_UTILITY_LYT_H
#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytResAccessor;
class RPUtlLytEntry;

//! @addtogroup rp_utility
//! @{

/**
 * @brief Layout wrapper: an object node that owns one layout, its animation
 * entries and the panes looked up in it
 *
 * TODO(fork): placeholder name, taken from the vtable's address. The remaining
 * members are still the free functions fn_801C41F0 to fn_801C45D4 of
 * RPUtlLyt.cpp.
 */
class Unk803C19A8 : public Unk803C17F8 {
public:
    Unk803C19A8();

    virtual ~Unk803C19A8(); // at 0x8
    //! Allocates the entry and pane arrays (fn_801C446C)
    virtual void create(); // at 0xC
    //! Loads the layout and creates its animation objects (fn_801C45D4)
    virtual void init(); // at 0x10
    //! Rewinds every entry's animation object
    virtual void reset(); // at 0x14
    //! Updates the layout
    virtual int calc(); // at 0x18
    //! Draws the layout
    virtual int draw(); // at 0x1C
    //! Removes the node from the list
    virtual void VF_0x24(); // at 0x24
    //! Finds the layout's panes and stores them (fn_801C43D0)
    virtual void findPanes(); // at 0x28

public:
    RPSysLytResAccessor* mpAccessor; // at 0x14
    RPSysLayout* mpLayout;           // at 0x18
    RPUtlLytEntry* mpEntries;        // at 0x1C
    s32 mNumEntries;                 // at 0x20
    void** mppPanes;                 // at 0x24
    s32 mNumPanes;                   // at 0x28
};

//! @}

#endif
