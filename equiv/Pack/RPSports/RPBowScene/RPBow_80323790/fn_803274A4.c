// Behaviour-equivalent tier: copies a five-word block from one object to another.
#include <Pack/types_pack.h>

struct Unk803274A4Block {
    u32 mW0; // at 0x0
    u32 mW1; // at 0x4
    u32 mW2; // at 0x8
    u32 mW3; // at 0xC
    u32 mW4; // at 0x10
};

/**
 * @brief Copies the five words of a block to another block
 *
 * @param pDst Destination block
 * @param pSrc Source block
 */
extern "C" void fn_803274A4(Unk803274A4Block* pDst, const Unk803274A4Block* pSrc) {
    pDst->mW0 = pSrc->mW0;
    pDst->mW1 = pSrc->mW1;
    pDst->mW2 = pSrc->mW2;
    pDst->mW3 = pSrc->mW3;
    pDst->mW4 = pSrc->mW4;
}
