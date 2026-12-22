#ifndef RP_BOX_802F5A68_H
#define RP_BOX_802F5A68_H
#include <Pack/types_pack.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Message value of the boxing scene, at offset 0xA8
 * @details Created by fn_802F5A68 (an empty 0x1C-byte object) and driven by
 * fn_802F57A0, fn_802F57CC and fn_802F5818, which ramp @ref mUnk00 from one
 * value to the next over the frames held at 0x12.
 */
struct Unk802F5A68Msg {
    f32 mUnk00; // at 0x0 (0x1.0p0 once the message has reached its value)
    f32 mUnk04; // at 0x4
    f32 mUnk08; // at 0x8
    u32 mUnk0C; // at 0xC (message state)
    u16 mUnk10; // at 0x10 (frames elapsed)
    u16 mUnk12; // at 0x12 (frames of the ramp)
    u16 mUnk14; // at 0x14
    u16 mUnk16; // at 0x16
};

//! @}

#endif
