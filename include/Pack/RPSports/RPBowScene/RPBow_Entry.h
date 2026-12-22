#ifndef RP_SPORTS_BOW_ENTRY_H
#define RP_SPORTS_BOW_ENTRY_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

// fabricated: the element types of the arrays RPBow_803547A4.cpp allocates;
// their constructors and destructors live in other units.

/**
 * @brief First block of an entry of the array at offset 0xC
 */
struct UnkB118Blk0 {
    // total size: 0x98
    u32 field_0x00;      // offset 0x0, size 0x4
    f32 field_0x04;    // offset 0x4, size 0x4
    f32 field_0x08;    // offset 0x8, size 0x4
    f32 field_0x0C;    // offset 0xC, size 0x4
    f32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    f32 field_0x18;    // offset 0x18, size 0x4
    f32 field_0x1C;    // offset 0x1C, size 0x4
    f32 field_0x20;    // offset 0x20, size 0x4
    f32 field_0x24;    // offset 0x24, size 0x4
    f32 field_0x28;    // offset 0x28, size 0x4
    f32 field_0x2C;    // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
    f32 field_0x38;    // offset 0x38, size 0x4
    f32 field_0x3C;    // offset 0x3C, size 0x4
    f32 field_0x40;    // offset 0x40, size 0x4
    f32 field_0x44;    // offset 0x44, size 0x4
    f32 field_0x48;    // offset 0x48, size 0x4
    f32 field_0x4C;    // offset 0x4C, size 0x4
    f32 field_0x50;    // offset 0x50, size 0x4
    f32 field_0x54;    // offset 0x54, size 0x4
    f32 field_0x58;    // offset 0x58, size 0x4
    f32 field_0x5C;    // offset 0x5C, size 0x4
    f32 field_0x60;    // offset 0x60, size 0x4
    f32 field_0x64;    // offset 0x64, size 0x4
    f32 field_0x68;    // offset 0x68, size 0x4
    f32 field_0x6C;    // offset 0x6C, size 0x4
    f32 field_0x70;    // offset 0x70, size 0x4
    f32 field_0x74;    // offset 0x74, size 0x4
    f32 field_0x78;    // offset 0x78, size 0x4
    f32 field_0x7C;    // offset 0x7C, size 0x4
    f32 field_0x80;    // offset 0x80, size 0x4
    f32 field_0x84;    // offset 0x84, size 0x4
    f32 field_0x88;    // offset 0x88, size 0x4
    f32 field_0x8C;    // offset 0x8C, size 0x4
    f32 field_0x90;    // offset 0x90, size 0x4
    f32 field_0x94;    // offset 0x94, size 0x4
};

/**
 * @brief Second block of an entry of the array at offset 0xC
 */
struct UnkB118Blk1 {
    // total size: 0x4C
    f32 field_0x00;    // offset 0x0, size 0x4
    f32 field_0x04;    // offset 0x4, size 0x4
    f32 field_0x08;    // offset 0x8, size 0x4
    f32 field_0x0C;    // offset 0xC, size 0x4
    f32 field_0x10;    // offset 0x10, size 0x4
    f32 field_0x14;    // offset 0x14, size 0x4
    f32 field_0x18;    // offset 0x18, size 0x4
    f32 field_0x1C;    // offset 0x1C, size 0x4
    f32 field_0x20;    // offset 0x20, size 0x4
    f32 field_0x24;    // offset 0x24, size 0x4
    f32 field_0x28;    // offset 0x28, size 0x4
    f32 field_0x2C;    // offset 0x2C, size 0x4
    f32 field_0x30;    // offset 0x30, size 0x4
    f32 field_0x34;    // offset 0x34, size 0x4
    f32 field_0x38;    // offset 0x38, size 0x4
    f32 field_0x3C;    // offset 0x3C, size 0x4
    f32 field_0x40;    // offset 0x40, size 0x4
    f32 field_0x44;    // offset 0x44, size 0x4
    f32 field_0x48;    // offset 0x48, size 0x4
};

/**
 * @brief Entry of the array at offset 0xC
 */
struct UnkB118 {
    // total size: 0x118
    UnkB118Blk0 blk0;   // offset 0x0, size 0x98
    f32 field_0x98;     // offset 0x98, size 0x4
    UnkB118Blk1 blk1;   // offset 0x9C, size 0x4C
    u32 field_0xE8;     // offset 0xE8, size 0x4
    u32 field_0xEC;     // offset 0xEC, size 0x4
    nw4r::math::VEC3 vec_0xF0;   // offset 0xF0, size 0xC
    nw4r::math::VEC3 vec_0xFC;   // offset 0xFC, size 0xC
    nw4r::math::VEC3 vec_0x108;  // offset 0x108, size 0xC
    u8 field_0x114;     // offset 0x114, size 0x1
    u8 pad_0x115[0x118 - 0x115];  // offset 0x115, size 0x3

    UnkB118();
    ~UnkB118();
};

/**
 * @brief Entry of the array at offset 0x4: one contact of the ball, laid out
 * like the BallHook of the throw it was copied from
 */
struct UnkA20 : public Bowling::BallHook {
    // total size: 0x20

    UnkA20();
    ~UnkA20();
};

/**
 * @brief Entry of the array at offset 0x28
 */
struct UnkC20 {
    // total size: 0x20
    u32 field_0x00;             // offset 0x0, size 0x4
    u8 field_0x04;              // offset 0x4, size 0x1
    u8 pad_0x05[0x8 - 0x5];     // offset 0x5, size 0x3
    nw4r::math::VEC3 vec_0x08;  // offset 0x8, size 0xC
    nw4r::math::VEC3 vec_0x14;  // offset 0x14, size 0xC

    UnkC20();
};

/**
 * @brief Record of a throw, filled by RPBow_803547A4.cpp
 */
struct Unk803547A4 {
    // total size: 0x2C
    u8 pad_0x00[0x4];  // offset 0x0, size 0x4
    UnkA20* pArrayA;   // offset 0x4, size 0x4
    s32 field_0x08;    // offset 0x8, size 0x4
    UnkB118* pArrayB;  // offset 0xC, size 0x4
    s32 field_0x10;    // offset 0x10, size 0x4
    UnkB118* pCurrent; // offset 0x14, size 0x4
    s32 field_0x18;    // offset 0x18, size 0x4
    s32 field_0x1C;    // offset 0x1C, size 0x4
    s32 field_0x20;    // offset 0x20, size 0x4
    s32 field_0x24;    // offset 0x24, size 0x4
    UnkC20* pArrayC;   // offset 0x28, size 0x4
};

#endif
