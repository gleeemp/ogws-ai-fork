// Behaviour-equivalent tier: the two ball requests of the next serve in the boxing unit
// RPBoxBall, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPUtility/RPUtlRandom.h>

extern const u16 lbl_80391208[2][8];
extern const f32 lbl_804C54D8; // 0.0f

// The unit's serve tables are static, so retail only knows them by address:
// these definitions carry retail's symbol names, and the harness places both
// sides' reads on one copy.
static const u8 lbl_804C54D0[5] = {1, 1, 0, 0, 0}; // sway cue by serve level
static u8 lbl_804BE928[2][2] = {{3, 2}, {2, 1}};    // cue pair by double index

//! How hard the next serve is, from 0 to 4
static inline s32 ServeLevel(f32 rating) {
    if (rating < -0.8f) {
        return 4;
    }
    if (rating < -0.1f) {
        return 3;
    }
    if (rating < 0.1f) {
        return 2;
    }
    return rating < 0.8f;
}

static inline f32 ClampCue(f32 value) {
    if (value < lbl_804C54D8) {
        value = lbl_804C54D8;
    } else if (value > 4.0f) {
        value = 4.0f;
    }
    return value;
}

/**
 * @brief Fills the two requests of the next serve from the current slot
 *
 * @return 0 when the pattern has no slot left
 */
extern "C" int fn_802FAE40(RPBoxBallManager* pObj) {
    pObj->mUnk340 = 1;

    if (pObj->mUnk328 >= 4 || pObj->mSlots[pObj->mUnk328].mKind == 0) {
        pObj->mUnk33C = 0;
        pObj->mUnk338 = 1.0f;
        return 0;
    }

    s32 level = ServeLevel(pObj->mUnk330);

    s32 prevCue[2] = {-1, -1};
    s32 lastCue = pObj->mUnk33C;

    for (s32 i = 0; i < 2; i++) {
        RPBoxBallRequest& rRequest = pObj->mRequests[i];
        if (rRequest.mUnk0 != -1) {
            prevCue[i] = rRequest.mUnk8;
        }
        rRequest.mUnk0 = -1;
        pObj->mpNextEntries[i] = NULL;
        rRequest.mUnk8 = 0;
        rRequest.mUnk9 = 0;
        rRequest.mUnk4 = 1.0f;
        rRequest.mSide = 0;
    }

    s32 single = -2;
    s32 pair = -2;
    f32 rate = 1.0f;

    switch (pObj->mSlots[pObj->mUnk328].mKind) {
    case 1: {
        f32 value = level;
        if (RPUtlRandom::getF32() >= 0.5f) {
            value += 2.0f * (RPUtlRandom::getF32() - 0.5f) > lbl_804C54D8
                         ? 1.0f
                         : -1.0f;
        }
        single = static_cast<s16>(ClampCue(value));
        break;
    }
    case 2: {
        f32 value = prevCue[0] + (3.0f * RPUtlRandom::getF32() - 1.0f);
        single = static_cast<s16>(ClampCue(value));
        rate = 1.5f;
        break;
    }
    case 3:
        single = level;
        break;
    case 4:
        pair = static_cast<s16>(2.0f * RPUtlRandom::getF32());
        break;
    case 5:
        if (level == 2) {
            pair = static_cast<s16>(2.0f * RPUtlRandom::getF32());
        } else {
            pair = lbl_804C54D0[level];
        }
        break;
    }

    f32 power = pObj->mSlots[pObj->mUnk328].mSpeed;
    if (RPUtlRandom::getF32() <= 0.1f) {
        power = lbl_804C54D8;
    }

    if (single >= 0) {
        pObj->mRequests[0].mSide = single < 3;
        s16 ball = 6.0f * RPUtlRandom::getF32();
        pObj->mRequests[0].mUnk8 = single;
        pObj->mRequests[0].mUnk9 = 0;
        pObj->mRequests[0].mUnk4 = power;
        pObj->mUnk33C = 5 - single;
        pObj->mRequests[0].mUnk0 = ball;
    }

    if (pair >= 0) {
        for (s32 i = 0; i < 2; i++) {
            f32 ball = 6.0f * RPUtlRandom::getF32();
            pObj->mRequests[i].mUnk0 = ball;
            pObj->mRequests[i].mSide = i;
            pObj->mRequests[i].mUnk8 = lbl_804BE928[pair][i];
            pObj->mRequests[i].mUnk9 = 0;
            pObj->mRequests[i].mUnk4 = power;
            pObj->mUnk33C = pair + 6;
        }
    }

    s32 wait = pObj->mUnk33C != lastCue ? 56 : 66;
    pObj->mUnk32C = (wait - lbl_80391208[0][pObj->mUnk33C]) / pObj->mUnk338;
    pObj->mUnk338 = rate * pObj->mSlots[pObj->mUnk328].mTimer;
    pObj->mUnk328++;
    return 1;
}
