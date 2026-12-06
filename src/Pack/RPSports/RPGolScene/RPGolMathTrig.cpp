#include <Pack/types_pack.h>

#include <nw4r/math.h>

/**
 * @brief Computes the arc cosine of the specified value
 *
 * @param x Value in the range [-1, 1]
 * @return Angle in radians
 */
extern "C" f32 fn_802A3B84(f32 x) {
    return nw4r::math::Atan2Rad(nw4r::math::FSqrt(1.0f - x * x), x);
}

/**
 * @brief Scales the specified value by a power of the specified base on a
 * logarithmic scale
 *
 * @param base Base of the curve
 * @param value Value to scale
 * @return Scaled value
 */
extern "C" f32 fn_802A3BF4(f32 base, f32 value) {
    f32 absValue = value > 0.0f ? value : -value;

    if (absValue < 0.001f) {
        return 0.0f;
    }

    if (base <= 0.0f) {
        return 1.0f;
    }

    if (base >= 1.0f) {
        return 0.0f;
    }

    f32 scale = 1.442695f * nw4r::math::FLog(1.0f / base);
    f32 result = nw4r::math::FExp(nw4r::math::FLog(absValue) / scale);

    return value < 0.0f ? -result : result;
}

/**
 * @brief Scales the specified value by a power of the specified base on a
 * logarithmic scale
 *
 * @param base Base of the curve
 * @param value Value to scale
 * @return Scaled value
 */
extern "C" f32 fn_802A3CF4(f32 base, f32 value) {
    f32 absValue = value > 0.0f ? value : -value;

    if (absValue < 0.001f) {
        return 0.0f;
    }

    if (base <= 0.0f) {
        return 0.0f;
    }

    f32 logValue = nw4r::math::FLog(absValue);
    f32 logBase = nw4r::math::FLog(1.0f / base);

    f32 result = nw4r::math::FExp(1.442695f * (logBase * logValue));

    return value < 0.0f ? -result : result;
}
