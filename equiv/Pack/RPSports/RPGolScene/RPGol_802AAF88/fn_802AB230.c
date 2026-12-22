// Behaviour-equivalent tier: reads one entry from a bit stream, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

/**
 * @brief Stream object this unit walks through
 */
struct Unk802AB230Stream {
    u8 pad_00[0x4];  // at 0x0
    u32 mPos;        // at 0x4
    u32 mEnd;        // at 0x8
    u8 mNeedsInit;   // at 0xC
    u8 pad_0D[0x3];  // at 0xD
    s32 mCount;      // at 0x10
};

/**
 * @brief Reads one entry from a bit stream
 *
 * @param pStream Stream object
 * @param initCount Count restored when the stream is re-armed
 * @param resetCount Flag that resets the count after a successful read
 */
extern "C" u32 fn_802AB230(Unk802AB230Stream* pStream, s32 initCount, s32 resetCount) {
    u32 pos = pStream->mPos;

    pStream->mPos = pos + 1;
    // retail splits this test over the stale position, so a stale end means the stream is done
    if (pos != pStream->mEnd) {
        return 0;
    }

    if (pStream->mNeedsInit != 0) {
        pStream->mCount = initCount;
        pStream->mNeedsInit = 0;
    }

    pStream->mCount--;
    if (pStream->mCount < 0) {
        pStream->mEnd++;
        pStream->mNeedsInit = 1;
        return 0;
    }

    if (resetCount != 0) {
        pStream->mCount = -1;
    }
    return 1;
}
