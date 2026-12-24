#ifndef RP_SPORTS_SPORTS_801D1408_H
#define RP_SPORTS_SPORTS_801D1408_H
#include <Pack/types_pack.h>

/**
 * @brief Entry of the object list at 0xC
 */
struct Unk801D1428Entry {
    u8 active;     // at 0x0
    u8 pad_01[3];  // at 0x1
    u32 field_04;  // at 0x4
    f32 x;         // at 0x8
    f32 y;         // at 0xC
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801D1408 {
    s32 field_000;                            // at 0x0
    s32 field_004;                            // at 0x4
    s32 field_008;                            // at 0x8
    void* field_00C;                          // at 0xC
    s32 field_010;                            // at 0x10
    u8 field_014;                             // at 0x14
    u8 pad_015[3];                            // at 0x15
    Unk801D1428Entry* mpEntries10[2];         // at 0x18
    u8 pad_020[0x19C - 0x20];                  // at 0x20
    s32 field_19C;                            // at 0x19C
    s32 field_1A0;                            // at 0x1A0
    s32 field_1A4;                            // at 0x1A4
};

/**
 * @brief Entry list object
 */
struct Unk801D1428 {
    s32 field_000;                        // at 0x0
    s32 field_004;                        // at 0x4
    s32 field_008;                        // at 0x8
    Unk801D1428Entry* mpEntries[2];       // at 0xC
    u8 pad_014[0x19C - 0x14];              // at 0x14
    s32 field_19C;                        // at 0x19C
    s32 field_1A0;                        // at 0x1A0
    s32 field_1A4;                        // at 0x1A4
};

#endif
