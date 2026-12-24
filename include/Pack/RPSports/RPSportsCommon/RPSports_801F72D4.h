#ifndef RP_SPORTS_801F72D4_H
#define RP_SPORTS_801F72D4_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Record set fn_801F7308 fills in
 *
 * TODO(fork): placeholder name and layout; 0x4 is copied from the copy
 * template, 0x8 is cleared and 0xC holds the context's record index;
 * fn_80212290 keeps the whole 0x24 bytes on its stack.
 */
struct Unk801F7308Record {
    u8 pad_00[0x4]; // at 0x0
    s32 unk_04;     // at 0x4
    u32 unk_08;     // at 0x8
    s32 unk_0C;     // at 0xC
    u8 pad_10[0x24 - 0x10]; // at 0x10
};

//! @}

#endif
