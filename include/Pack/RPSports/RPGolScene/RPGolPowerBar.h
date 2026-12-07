#ifndef RP_GOL_POWER_BAR_H
#define RP_GOL_POWER_BAR_H
#include <Pack/types_pack.h>

/**
 * @brief Screen ratio pair of the power bar's gauge table
 * @details The table's element constructor is EGG::Screen::TVModeRatio's
 * (__ct__Q33EGG6Screen11TVModeRatioFv); that type is private in eggScreen.h, so
 * the pair it builds is declared here.
 */
struct RPGolPowerBarRatio {
    f32 width;  // at 0x0
    f32 height; // at 0x4
};

/**
 * @brief Gauge ratio table at RPGolPowerBar+0x9C
 * @details fn_802B4D90 builds the table with count elements (the power bar asks
 * for 32): a new[] block with a 0x10-byte array header, constructed element by
 * element.
 */
struct RPGolPowerBarRatios {
    RPGolPowerBarRatio* mpData; // at 0x0
    s32 mCount;                 // at 0x4
    s32 mIndex;                 // at 0x8
};

/**
 * @brief One golfer's power bar (0x1C0 bytes, vtable lbl_803C8108)
 * @details fn_802B4D48 builds it and fn_802B4E04 destroys it; the golfer keeps
 * it at RPGolPlayer+0x8C and passes it to this unit's update functions. The
 * members no matched function has named yet keep their offset.
 */
class RPGolPowerBar {
public:
    void* mpVtable;     // at 0x0 (vtable, lbl_803C8108)
    f32 field_0x04;     // at 0x4
    f32 field_0x08;     // at 0x8
    f32 field_0x0C;     // at 0xC
    f32 field_0x10;     // at 0x10
    f32 field_0x14;     // at 0x14
    f32 field_0x18;     // at 0x18
    f32 field_0x1C;     // at 0x1C
    f32 field_0x20;     // at 0x20
    f32 field_0x24;     // at 0x24
    f32 field_0x28;     // at 0x28
    f32 field_0x2C;     // at 0x2C
    f32 field_0x30;     // at 0x30
    f32 field_0x34;     // at 0x34
    f32 field_0x38;     // at 0x38
    f32 field_0x3C;     // at 0x3C
    u8 field_0x40;      // at 0x40
    f32 field_0x44;     // at 0x44
    f32 field_0x48;     // at 0x48
    f32 field_0x4C;     // at 0x4C
    f32 field_0x50;     // at 0x50
    f32 field_0x54;     // at 0x54
    f32 field_0x58;     // at 0x58
    f32 field_0x5C;     // at 0x5C
    f32 field_0x60;     // at 0x60
    u8 _64[0x04];       // at 0x64
    f32 field_0x68;     // at 0x68
    f32 field_0x6C;     // at 0x6C
    f32 field_0x70;     // at 0x70
    f32 field_0x74;     // at 0x74
    f32 field_0x78;     // at 0x78
    f32 field_0x7C;     // at 0x7C
    f32 field_0x80;     // at 0x80
    f32 field_0x84;     // at 0x84
    f32 field_0x88;     // at 0x88
    u32 field_0x8C;     // at 0x8C
    u32 field_0x90;     // at 0x90
    u32 field_0x94;     // at 0x94
    f32 field_0x98;     // at 0x98
    RPGolPowerBarRatios mRatios; // at 0x9C
    u8 field_0xA8;      // at 0xA8
    u8 _A9[0x03];       // at 0xA9
    f32 field_0xAC;     // at 0xAC
    f32 field_0xB0;     // at 0xB0
    f32 field_0xB4;     // at 0xB4
    f32 field_0xB8;     // at 0xB8
    f32 field_0xBC;     // at 0xBC
    f32 field_0xC0;     // at 0xC0
    f32 field_0xC4;     // at 0xC4
    f32 field_0xC8;     // at 0xC8
    f32 field_0xCC;     // at 0xCC
    f32 field_0xD0;     // at 0xD0
    f32 field_0xD4;     // at 0xD4
    f32 field_0xD8;     // at 0xD8
    f32 field_0xDC;     // at 0xDC
    f32 field_0xE0;     // at 0xE0
    f32 field_0xE4;     // at 0xE4
    f32 field_0xE8;     // at 0xE8
    f32 field_0xEC;     // at 0xEC
    f32 field_0xF0;     // at 0xF0
    f32 field_0xF4;     // at 0xF4
    f32 field_0xF8;     // at 0xF8
    f32 field_0xFC;     // at 0xFC
    f32 field_0x100;    // at 0x100
    f32 field_0x104;    // at 0x104
    u8 _108[0x80];      // at 0x108
    u32 field_0x188;    // at 0x188
    s32 field_0x18C;    // at 0x18C
    u8 field_0x190;     // at 0x190
    u8 _191[0x03];      // at 0x191
    f32 field_0x194;    // at 0x194
    f32 field_0x198;    // at 0x198
    f32 field_0x19C;    // at 0x19C
    f32 field_0x1A0;    // at 0x1A0
    s32 field_0x1A4;    // at 0x1A4
    f32 field_0x1A8;    // at 0x1A8
    f32 field_0x1AC;    // at 0x1AC
    f32 field_0x1B0;    // at 0x1B0
    f32 field_0x1B4;    // at 0x1B4
    f32 field_0x1B8;    // at 0x1B8
    u32 field_0x1BC;    // at 0x1BC
};

#endif
