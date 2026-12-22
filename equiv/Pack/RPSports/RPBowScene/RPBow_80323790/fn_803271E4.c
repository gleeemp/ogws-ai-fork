// Behaviour-equivalent tier: copies a three-word vector from one object to another.
#include <Pack/types_pack.h>

struct Unk803271E4Vec {
    u32 mX; // at 0x0
    u32 mY; // at 0x4
    u32 mZ; // at 0x8
};

/**
 * @brief Copies the three words of a vector to another vector
 *
 * @param pDst Destination vector
 * @param pSrc Source vector
 */
extern "C" void fn_803271E4(Unk803271E4Vec* pDst, const Unk803271E4Vec* pSrc) {
    pDst->mX = pSrc->mX;
    pDst->mY = pSrc->mY;
    pDst->mZ = pSrc->mZ;
}
