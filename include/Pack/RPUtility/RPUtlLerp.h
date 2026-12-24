#ifndef RP_UTILITY_LERP_H
#define RP_UTILITY_LERP_H
#include <types.h>

/**
 * @brief Keeps a value between two limits
 */
static inline f32 RPUtlClamp(f32 value, f32 min, f32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }

    return value;
}

/**
 * @brief Linear interpolation from one value to another
 *
 * The limits come by reference: retail loads the members after the weight.
 */
static inline f32 RPUtlLerp(const f32& rFrom, const f32& rTo, f32 weight) {
    return weight * (rTo - rFrom) + rFrom;
}

#endif
