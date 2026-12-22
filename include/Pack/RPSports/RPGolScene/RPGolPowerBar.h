#ifndef RP_GOL_POWER_BAR_H
#define RP_GOL_POWER_BAR_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>
#include <Pack/RPSports/RPGolScene/RPGolArray.h>

#include <nw4r/math.h>

/**
 * @brief Swing values derived from the acceleration of the controller
 *
 * fabricated names: the binary has none. The functions that update it hold the
 * address of each value, so the values form an object of their own.
 */
struct RPGolSwing {
    f32 mDepth;    // at 0x0 (last depth acceleration)
    f32 mSide;     // at 0x4 (last length of the part beside the axis)
    f32 mForward;  // at 0x8
    f32 mBackward; // at 0xC
    f32 mSpeed;    // at 0x10
};

/**
 * @brief One golfer's power bar (0x1C0 bytes)
 * @details The golfer keeps it at RPGolPlayer+0x8C and passes it to this unit's update functions. The
 * members no matched function has named yet keep their offset.
 */
class RPGolPowerBar : public RPGolStubHead {
public:
    RPGolPowerBar();
    virtual ~RPGolPowerBar() {} // at 0x8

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
    s32 field_0x8C;     // at 0x8C
    s32 field_0x90;     // at 0x90
    s32 field_0x94;     // at 0x94
    f32 field_0x98;     // at 0x98
    RPGolArray<nw4r::math::VEC2> mRatios; // at 0x9C
    u8 field_0xA8;      // at 0xA8
    u8 _A9[0x03];       // at 0xA9
    RPGolSwing mSwing;  // at 0xAC
    f32 field_0xC0;     // at 0xC0
    f32 field_0xC4;     // at 0xC4
    nw4r::math::VEC3 mUnkC8; // at 0xC8 (smoothed direction)
    f32 field_0xD4;     // at 0xD4
    f32 field_0xD8;     // at 0xD8
    f32 field_0xDC;     // at 0xDC
    nw4r::math::VEC3 mUnkE0; // at 0xE0 (axis of the swing)
    f32 field_0xEC;     // at 0xEC
    f32 field_0xF0;     // at 0xF0
    f32 field_0xF4;     // at 0xF4
    f32 field_0xF8;     // at 0xF8
    f32 field_0xFC;     // at 0xFC
    f32 field_0x100;    // at 0x100
    f32 field_0x104;    // at 0x104
    f32 field_0x108[32]; // at 0x108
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
    s32 field_0x1BC;    // at 0x1BC
};

#endif
