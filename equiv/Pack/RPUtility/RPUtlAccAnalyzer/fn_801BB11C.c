// Behaviour-equivalent tier: pushes one vector into the vector ring buffer.
#include <Pack/types_pack.h>
#include <nw4r/math.h>

/**
 * @brief Ring buffer of vectors
 */
struct RPUtlVecRing {
    u32 mCount;                    // at 0x00
    u32 mCapacity;                 // at 0x04
    nw4r::math::VEC3* mpEntries;    // at 0x08
    u32 mIndex;                    // at 0x0C
};

/**
 * @brief Pushes a vector into the ring buffer
 */
extern "C" void fn_801BB11C(RPUtlVecRing* pRing, nw4r::math::VEC3* pValue) {
    nw4r::math::VEC3 value = *pValue;

    pRing->mIndex = (pRing->mIndex + 1) % pRing->mCapacity;
    pRing->mpEntries[pRing->mIndex] = value;
}
