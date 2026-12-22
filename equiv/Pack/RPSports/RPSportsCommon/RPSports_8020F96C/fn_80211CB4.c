// Behaviour-equivalent tier: appends the event of a completed physical test to
// the socket's ring, then hands the ring to the socket's sender.
#include <Pack/RPSports/RPSportsCommon/RPSports_80213E14.h>

#include <types.h>

// Extern Functions
extern "C" bool fn_801CEAC8(void* pObj, s32 playerNo);
extern "C" void fn_801CEA9C(void* pObj, s32 playerNo);
extern "C" void fn_802131C8(Unk80213E14Socket* pObj, s32* pRing, void* pArg,
                            s32 a, s32 b, s32 c, void* pMode, void* pArg2);

/**
 * @brief The test record's first argument block, as seen by this unit
 */
struct Unk80211CB4RecordArg {
    char unk00[0x8]; // at 0x0
    u8 mUnk08;       // at 0x8
};

/**
 * @brief The completed test's record, as seen by this unit
 */
struct Unk80211CB4Record {
    s32 mRankNew;                  // at 0x0
    s32 mRankPrev;                 // at 0x4
    char unk08[0x10 - 0x8];        // at 0x8
    Unk80211CB4RecordArg* mpArg0; // at 0x10
};

/**
 * @brief Appends one event of a completed physical test to the socket ring
 *
 * The rank difference picks the event kind: a fall of more than nine places,
 * a smaller fall, a rise of more than nine, a smaller rise, or no change at
 * all. When the WiiConnect24 manager accepts the player, the event is queued
 * first; the ring is sent at the end either way.
 *
 * @param pObj The host I/O socket holding the ring
 * @param pRecord The completed test's record
 */
extern "C" void fn_80211CB4(Unk80213E14Socket* pObj,
                            Unk80211CB4Record* pRecord) {
    Unk80211CB4RecordArg* pArg0 = pRecord->mpArg0;
    pObj->mCount = 0;
    pObj->mUnk14 = 0;
    u8 player = pArg0->mUnk08;

    if (!fn_801CEAC8(pObj->mpNwc24Mgr, player)) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 0;
        pObj->mEntries[pObj->mCount].mUnk08 = 0;
        pObj->mEntries[pObj->mCount].mUnk0C = 0;
        pObj->mCount++;
        fn_801CEA9C(pObj->mpNwc24Mgr, player);
    }

    s32 diff = pRecord->mRankNew - pRecord->mRankPrev;
    if (diff < -9) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2A;
        pObj->mCount++;
    } else if (diff < 0) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2B;
        pObj->mCount++;
    } else if (diff > 9) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2D;
        pObj->mCount++;
    } else if (diff > 0) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2C;
        pObj->mCount++;
    } else {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2E;
        pObj->mCount++;
    }

    fn_802131C8(pObj, &pObj->mCount, 0, 0, 2, 0, 0, pRecord);
}
