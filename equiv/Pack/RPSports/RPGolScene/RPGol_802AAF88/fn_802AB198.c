// Behaviour-equivalent tier: one step of the bit stream's counter, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// The stream object's fields this body reaches, at their retail offsets
struct Unk802AB198Stream {
    u8 pad_00[4];  // at 0x0
    u32 pos;       // at 0x4
    u32 end;       // at 0x8
    u8 hasCount;   // at 0xC
    s32 count;     // at 0x10
};

/**
 * @brief Advances the stream by one step and reports whether the step is taken
 *
 * @param pObj Stream object
 * @param arg1 Argument, zero refuses the step
 * @param arg2 Argument, nonzero resets the count to -1 when the step is taken
 */
extern "C" u32 fn_802AB198(Unk802AB198Stream* pObj, u32 arg1, s32 arg2) {
    u32 pos = pObj->pos;

    pObj->pos = pos + 1;
    if (pObj->end != pos) {
        return 0;
    }

    if (pObj->hasCount != 0) {
        pObj->hasCount = 0;
        pObj->count = 0x7FFFFFFF;
    }

    pObj->count--;
    if (pObj->count < 0 || arg1 == 0) {
        pObj->end++;
        pObj->hasCount = 1;
        return 0;
    }

    if (arg2 != 0) {
        pObj->count = -1;
    }
    return 1;
}
