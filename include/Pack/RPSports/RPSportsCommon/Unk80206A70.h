#ifndef RP_SPORTS_COMMON_UNK_80206A70_H
#define RP_SPORTS_COMMON_UNK_80206A70_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Entry object constructed and sorted by the layout replay helpers
 * @details 0x24 bytes, built on the stack and passed to the message display
 * helpers. Its vtable (lbl_803C34D8) holds the deleting destructor
 * fn_80206A30 at slot 0. TODO(fork): placeholder name; the class is not named
 * in the binary.
 */
struct Unk80206A70 {
    //! Sort key and payload of the entry
    struct Key {
        u32 mUnk0;     // at 0x0
        u32 mUnk4;     // at 0x4
        u32 mUnk8;     // at 0x8
        u32 mUnkC[3];  // at 0xC
        s32 mUnk18;    // at 0x18
        u32 mUnk1C;    // at 0x1C
    };

    u32* mpVtbl; // at 0x0
    Key mKey;    // at 0x4
};

//! @}

#endif
