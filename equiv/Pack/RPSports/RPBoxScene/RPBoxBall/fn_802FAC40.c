// Behaviour-equivalent tier: the ball's entry-pair state test of the boxing unit RPBoxBall,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// One entry: only the state, the follow-up flag and the counter this body tests are known
struct EquivBallEntry {
    u8 pad00[0x24];        // at 0x0
    s32 mState;            // at 0x24
    s32 mUnk28;            // at 0x28
    u8 pad2C[0x58 - 0x2C]; // at 0x2C
    s32 mUnk58;            // at 0x58
};

// A pair of entries tested together: the two pointers sit at 0x24 and 0x28
struct EquivBallPair {
    u8 pad00[0x24];           // at 0x0
    EquivBallEntry* mpFirst;  // at 0x24
    EquivBallEntry* mpSecond; // at 0x28
};

// An entry passes unless it is in the state 1 or 2 (or its follow-up is 1) with the
// counter at 0x58 cleared.
static inline bool CheckEntry(EquivBallEntry* pEntry) {
    if ((pEntry->mState == 1 || pEntry->mState == 2 || pEntry->mUnk28 == 1) &&
        pEntry->mUnk58 == 0) {
        return false;
    }
    return true;
}

/**
 * @brief Tests the two entries of every one of the 0x40 pairs
 *
 * @return 1 when all entries pass, 0 otherwise
 */
extern "C" int fn_802FAC40(EquivBallPair* p) {
    for (int i = 0; i < 0x40; i++, p++) {
        if (!CheckEntry(p->mpFirst)) {
            return 0;
        }
        if (!CheckEntry(p->mpSecond)) {
            return 0;
        }
    }
    return 1;
}
