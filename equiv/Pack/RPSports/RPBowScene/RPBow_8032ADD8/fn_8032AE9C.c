// Behaviour-equivalent tier: the bowling unit's flag scoring, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Set of flags counted by this unit
struct Unk8032ADD8FlagSet {
    u32 mUnk0;     // at 0x0
    s32 mCount;    // at 0x4
    u8 mFlags[20]; // at 0x8
};

// Object operated on by this unit (only the fields this body reaches)
struct Unk8032ADD8 {
    u8 pad_00[0xC];          // at 0x0
    Unk8032ADD8FlagSet mSet; // at 0xC
    u8 pad_28[0xB4];         // at 0x28
    f32 mUnkDC;              // at 0xDC
};

/**
 * @brief Scores the set flags by their place in the run of set flags (50 points in
 *        each band of five) and takes the longest run of set flags (10 points each),
 *        then stores the blend of both in mUnkDC
 *
 * @param pObj Object
 */
extern "C" void fn_8032AE9C(Unk8032ADD8* pObj) {
    Unk8032ADD8FlagSet* pSet = &pObj->mSet;
    s32 count = 0;
    s32 score = 0;
    s32 pts = 0;

    for (s32 i = 0; i < pObj->mSet.mCount; i++) {
        if (!pSet->mFlags[i]) {
            continue;
        }

        count++;

        if (count >= 1 && count <= 5) {
            pts = 50;
        }
        if (count >= 6 && count <= 10) {
            pts = 50;
        }
        if (count >= 11 && count <= 15) {
            pts = 50;
        }
        if (count >= 16 && count <= 20) {
            pts = 50;
        }

        score += pts;
    }

    s32 best = 0;
    s32 run;
    for (s32 i = 0; i < pObj->mSet.mCount - 1; i++) {
        if (!pSet->mFlags[i]) {
            continue;
        }

        i++;
        run = 1;

        for (; i < pObj->mSet.mCount; i++) {
            if (!pSet->mFlags[i]) {
                break;
            }

            run++;
        }

        if (best < run) {
            best = run;
        }
    }

    pObj->mUnkDC = 0.8f * (f32)score + (f32)(best * 10);
}
