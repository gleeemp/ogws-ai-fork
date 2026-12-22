// Behaviour-equivalent tier: pushes one byte into the byte ring buffer.
#include <Pack/types_pack.h>

/**
 * @brief Ring buffer of bytes
 */
struct RPUtlByteRing {
    u32 mCount;          // at 0x00
    u32 mCapacity;       // at 0x04
    u8* mpEntries;       // at 0x08
    u32 mIndex;          // at 0x0C
};

/**
 * @brief Pushes a byte into the ring buffer
 */
extern "C" void fn_801BB0F0(RPUtlByteRing* pRing, u8* pValue) {
    u32 index = (pRing->mIndex + 1) % pRing->mCapacity;
    pRing->mIndex = index;
    pRing->mpEntries[index] = *pValue;
}
