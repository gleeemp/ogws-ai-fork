#ifndef RP_SPORTS_UTL_801CBB98_H
#define RP_SPORTS_UTL_801CBB98_H
#include <Pack/types_pack.h>

/**
 * @brief Entry of the animation frame tables at 0x34 and 0x74
 */
struct Unk801CCB70Entry {
    u8 isValid;   // at 0x0
    u8 pad_01[3]; // at 0x1
    u32 value;    // at 0x4
};

/**
 * @brief Animation frame table, one entry per animation of the object
 */
struct Unk801CCB70Table {
    // total size: 0x40
    Unk801CCB70Entry entries[8]; // at 0x0
};

#endif
