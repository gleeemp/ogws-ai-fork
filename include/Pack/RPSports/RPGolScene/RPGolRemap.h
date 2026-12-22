#ifndef RP_SPORTS_GOL_SCENE_REMAP_H
#define RP_SPORTS_GOL_SCENE_REMAP_H
#include <types.h>

//! Moves a value from one range to another, linearly
static inline f32 Remap(f32 outLow, f32 outHigh, f32 inLow, f32 inHigh,
                        f32 value) {
    inHigh -= inLow;
    if (0.0f == inHigh) {
        return outLow;
    }
    return outLow + (outHigh - outLow) * (value - inLow) / inHigh;
}

//! Limits a value to a range
static inline f32 Clamp(f32 low, f32 high, f32 value) {
    if (value < low) {
        value = low;
    } else if (value > high) {
        value = high;
    }
    return value;
}

//! Moves a value from one range to another and limits the result
static inline f32 LimitedRemap(f32 outLow, f32 outHigh, f32 inLow, f32 inHigh,
                               f32 value) {
    return Clamp(outLow, outHigh, Remap(outLow, outHigh, inLow, inHigh, value));
}

#endif
