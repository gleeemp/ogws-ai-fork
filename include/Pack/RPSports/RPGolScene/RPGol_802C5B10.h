#ifndef RP_SPORTS_GOL_802C5B10_H
#define RP_SPORTS_GOL_802C5B10_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

//! @addtogroup rp_gol_scene
//! @{

/**
 * @brief Camera of the RPGol_802C5B10 unit
 * @details Its vtable is lbl_803C88D8: the deleting destructor fn_802C6844
 * at 0x8, unk0C at 0xC, the base Reset at 0x10, the base unk14 at 0x14, unk18
 * at 0x18 and unk1C at 0x1C. fn_802C6800 constructs it and sets mState to 5.
 *
 * fabricated: the class is unnamed in the binary. It is named after its unit
 * and the address of its first function, like RPGolCameraC445C. The members
 * from 0x48 on are the ones fn_802C6594 writes and reads.
 */
class RPGolCameraC5B10 : public RPGolCamera {
public:
    nw4r::math::VEC3 mUnk48; // at 0x48
    nw4r::math::VEC3 mUnk54; // at 0x54
    nw4r::math::VEC3 mUnk60; // at 0x60
    nw4r::math::VEC3 mUnk6C; // at 0x6C
    nw4r::math::VEC3 mUnk78; // at 0x78
    f32 mUnk84;              // at 0x84
    f32 mUnk88;              // at 0x88
    f32 mUnk8C;              // at 0x8C
    f32 mUnk90;              // at 0x90
    f32 mUnk94;              // at 0x94
    f32 mUnk98;              // at 0x98
    f32 mUnk9C;              // at 0x9C
    u8 mUnkA0;               // at 0xA0
    u8 mUnkA1;               // at 0xA1
    u8 mUnkA2;               // at 0xA2
    char unkA3[0xA4 - 0xA3]; // at 0xA3
    f32 mUnkA4;              // at 0xA4
    f32 mUnkA8;              // at 0xA8
    f32 mUnkAC;              // at 0xAC
    f32 mUnkB0;              // at 0xB0
    f32 mUnkB4;              // at 0xB4
};

//! @}

#endif
