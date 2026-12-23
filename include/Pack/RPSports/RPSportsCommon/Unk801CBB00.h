#ifndef RP_SPORTS_COMMON_UNK_801CBB00_H
#define RP_SPORTS_COMMON_UNK_801CBB00_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Scene object held by the layout replay objects
 * @details 0xBC bytes, allocated by the layout units and constructed by
 * fn_801CBB00. TODO(fork): placeholder name; the class is not named in the
 * binary.
 */
struct Unk801CBB00 {
    char unk00[0x30 - 0x00]; // at 0x0
    u32 mUnk30;             // at 0x30
    char unk34[0xB4 - 0x34]; // at 0x34
    u8 mUnkB4;              // at 0xB4
    u8 mUnkB5;              // at 0xB5
    u8 mUnkB6;              // at 0xB6
    u8 mUnkB7;              // at 0xB7
    s32 mUnkB8;             // at 0xB8
};

//! @}

#endif
