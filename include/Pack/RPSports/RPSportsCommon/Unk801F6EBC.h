#ifndef RP_SPORTS_COMMON_UNK_801F6EBC_H
#define RP_SPORTS_COMMON_UNK_801F6EBC_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Entry of the two player tables held by Unk801F6EBC
 * @details 0x3C bytes each, built by __construct_new_array in fn_801F704C and
 * filled by fn_801F7558. Its vtable is not recovered yet, so the three slots
 * keep their offsets as names.
 */
class Unk801F6EBC_Entry {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10

public:
    //! Value fn_801F6ED4 writes through every entry
    u32 mUnkValue; // at 0x4
    char unk08[0x28 - 0x8]; // at 0x8
    //! Set when the entry's medal count is above the limit
    u8 mUnk28; // at 0x28
    //! Result of the key comparison
    u8 mUnk29; // at 0x29
    char unk2A[0x3C - 0x2A]; // at 0x2A
};

/**
 * @brief Holds the two tables of player entries the layouts read from
 * @details 0x10 bytes, built by fn_801F704C; its vtable is lbl_803C2E28 and
 * its two slots call VF_0x0C/VF_0x10 on every entry of the first table.
 * TODO(fork): placeholder name, taken from the constructor; the binary does
 * not name the class.
 */
class Unk801F6EBC {
public:
    //! Destructor
    virtual ~Unk801F6EBC(); // at 0x8
    //! Calls VF_0x0C on every entry of the first table
    virtual void VF_0x0C(); // at 0xC
    //! Calls VF_0x10 on every entry of the first table
    virtual void VF_0x10(); // at 0x10

public:
    u32 mUnk04; // at 0x4
    //! Entries fn_801F6F2C indexes
    Unk801F6EBC_Entry* mpEntry08; // at 0x8
    //! Entries fn_801F6F1C indexes
    Unk801F6EBC_Entry* mpEntry0C; // at 0xC
};

//! @}

#endif
