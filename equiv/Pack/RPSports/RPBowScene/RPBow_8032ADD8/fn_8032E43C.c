// Behaviour-equivalent tier: the bowling unit's flag counting, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Set of flags packed 30 to a word
struct Unk8032E43C {
    u32 mBits[4]; // at 0x0
    s32 mCount;   // at 0x10
};

/**
 * @brief Counts the flags that are not set
 *
 * @param pObj Set
 */
extern "C" s32 fn_8032E43C(Unk8032E43C* pObj) {
    s32 count = 0;

    for (s32 i = 0; i < pObj->mCount; i++) {
        if (pObj->mBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return pObj->mCount - count;
}
