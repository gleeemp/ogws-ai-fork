#ifndef RP_SPORTS_BOXBALLUTL_H
#define RP_SPORTS_BOXBALLUTL_H
#include <Pack/types_pack.h>

//! Wraps a phase into the range from -1 to 1
static inline f32 WrapPhase(f32 phase) {
    while (phase > 1.0f) {
        phase -= 2.0f;
    }
    while (phase < -1.0f) {
        phase += 2.0f;
    }
    return phase;
}

/**
 * @brief Deletes an object when a non-zero flag is given
 */
#define DECOMP_DELETING_DTOR(name)                                              \
    extern "C" void* name(void* pObj, int freeFlag) {                           \
        if (pObj != NULL && freeFlag > 0) {                                     \
            ::operator delete(pObj);                                                   \
        }                                                                      \
        return pObj;                                                           \
    }


/**
 * @brief Stores one axis of a vector into one column of a matrix
 */
static inline void SetMtxAxis(nw4r::math::MTX34* pMtx,
                              const nw4r::math::VEC3* pVec, int axis) {
    if (pVec != NULL) {
        pMtx->m[0][axis] = pVec->x;
        pMtx->m[1][axis] = pVec->y;
        pMtx->m[2][axis] = pVec->z;
    }
}

//! Where a value lies between two bounds, from 0 to 1
static inline f32 ClampedRatio(f32 value, f32 low, f32 high) {
    if (value <= low) {
        return 0.0f;
    }
    if (value >= high) {
        return 1.0f;
    }
    return (value - low) / (high - low);
}

//! Mixes `start` and `end` by `t`
//! fabricated
static inline f32 Lerp(f32 start, f32 end, f32 t) {
    return start * (1.0f - t) + end * t;
}

#endif
