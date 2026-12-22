// Behaviour-equivalent tier: the ball's per-frame entry reset of the boxing unit
// RPBoxBall, written from the disassembly; certified by equiv_test, not by bytes.
//
// For each of the 0x40 pairs at 0x24, both entries are visited: an entry in
// state 1 or 2 (or with its follow-up at 0x28 at 1) gets its counter at 0x50
// cleared, and an entry in state 2 first winds its model's speed at 0x0 into
// the model's value at 0x90, by 0.08 or 0.3 depending on the flag at 0x54.
#include <Pack/types_pack.h>

// Angles the wind-down uses: one per value of the entry's flag at 0x54
extern f32 lbl_804C5510; // 0.08
extern f32 lbl_804C5514; // 0.3

// The model an entry drives: its speed at 0x0 and the value it winds down at 0x90
struct EquivBallModel {
    f32 mSpeed;            // at 0x0
    u8 pad04[0x90 - 0x4];  // at 0x4
    f32 mUnk90;            // at 0x90
};

// A pair of the ball: two entry pointers
struct EquivBallPair {
    struct EquivBallEntry* mpFirst;   // at 0x24
    struct EquivBallEntry* mpSecond;  // at 0x28
};

// The ball object: 0x40 pairs of entries from 0x24
struct EquivBall {
    u8 pad00[0x24];             // at 0x0
    EquivBallPair mPairs[0x40]; // at 0x24
};

// The fields of an entry the reset step reads
struct EquivBallEntry {
    u8 pad00[0x18];            // at 0x0
    EquivBallModel* mpModel;   // at 0x18
    u8 pad1C[0x24 - 0x1C];     // at 0x1C
    s32 mState;                // at 0x24
    s32 mUnk28;                // at 0x28
    u8 pad2C[0x50 - 0x2C];     // at 0x2C
    u16 mUnk50;                // at 0x50
    u8 pad52[0x54 - 0x52];     // at 0x52
    u8 mUnk54;                 // at 0x54
};

// Clears the counter of a settled entry, winding a slot-2 entry down first
static void ResetEntry(EquivBallEntry* pEntry) {
    if (pEntry->mState == 1 || pEntry->mState == 2 || pEntry->mUnk28 == 1) {
        if (pEntry->mState == 2) {
            EquivBallModel* pModel = pEntry->mpModel;
            f32 angle = pEntry->mUnk54 != 0 ? lbl_804C5514 : lbl_804C5510;

            pModel->mUnk90 = pModel->mUnk90 - pModel->mSpeed * angle;
        }
        pEntry->mUnk50 = 0;
    }
}

/**
 * @brief Resets the entries of every one of the 0x40 pairs
 */
extern "C" void fn_802FBBE4(EquivBall* p) {
    for (int i = 0; i < 0x40; i++) {
        ResetEntry(p->mPairs[i].mpFirst);
        ResetEntry(p->mPairs[i].mpSecond);
    }
}
