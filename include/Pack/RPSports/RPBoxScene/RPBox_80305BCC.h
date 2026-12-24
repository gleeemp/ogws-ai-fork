#ifndef RP_SPORTS_BOX_80305BCC_H
#define RP_SPORTS_BOX_80305BCC_H
#include <Pack/types_pack.h>

/**
 * @brief Linear interpolation
 */
static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
}

#endif
