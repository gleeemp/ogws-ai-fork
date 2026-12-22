// Behaviour-equivalent tier: the bowling unit's lane scoring, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Set of flags packed 30 to a word, with its bit count
struct Unk8032AFE4Set {
    u32 mBits[4]; // at 0x0
    s32 mCount;   // at 0x10
};

// One entry of a lane, only the fields this body reaches
struct Unk8032AFE4Lane {
    u8 pad_00[0x60];       // at 0x0
    Unk8032AFE4Set mSets[4]; // at 0x60
    u8 mFlags[3];          // at 0xB0
    u8 pad_B3;             // at 0xB3
    s32 mUnkB4;            // at 0xB4
};

// Object scored by this unit (only the fields this body reaches)
struct Unk8032AFE4Obj {
    u8 pad_00[0x18];  // at 0x0
    s32 mCount;       // at 0x18
    u8 pad_1C[0x44];  // at 0x1C
    f32 mUnk60;       // at 0x60
    f32 mUnk64;       // at 0x64
    f32 mUnk68;       // at 0x68
    f32 mUnk6C;       // at 0x6C
    f32 mUnk70;       // at 0x70
};

/**
 * @brief Counts the flags set among the first numBits bits of a packed set
 *
 * @param pBits Packed bits, 30 to a word
 * @param numBits Number of bits to count
 */
static s32 CountFlags(const u32* pBits, s32 numBits) {
    s32 count = 0;

    for (s32 i = 0; i < numBits; i++) {
        if (pBits[i / 30] & (1 << (i % 30))) {
            count++;
        }
    }

    return count;
}

/**
 * @brief Scores the lanes of the object: each set flag of a lane adds its
 *        squared run value to the running score, and the summed score of the
 *        lane's entries is added last
 *
 * @param pObj Object
 * @param idx Lane index
 * @param value Running score
 * @return The score
 */
extern "C" f32 fn_8032AFE4(Unk8032AFE4Obj* pObj, u32 idx, f32 value) {
    s32 count = pObj->mCount;
    Unk8032AFE4Lane* pLane = (Unk8032AFE4Lane*)((u8*)pObj + idx * 0x344);

    for (s32 i = 0; i <= count; i++) {
        Unk8032AFE4Lane* pEntry = (Unk8032AFE4Lane*)((u8*)pLane + i * 0x4C);

        for (s32 j = 0; j < 3; j++) {
            if (pEntry->mFlags[j] == 0) {
                continue;
            }

            s32 x;
            if (j == 0 || CountFlags(pEntry->mSets[j].mBits,
                                    pEntry->mSets[j].mCount) == 0) {
                s32 total = pEntry->mSets[j + 1].mCount;
                x = total - CountFlags(pEntry->mSets[j + 1].mBits, total);
            } else {
                x = CountFlags(pEntry->mSets[j].mBits,
                               pEntry->mSets[j].mCount) -
                    CountFlags(pEntry->mSets[j + 1].mBits,
                               pEntry->mSets[j + 1].mCount);
            }

            value = value * pObj->mUnk60 +
                    pObj->mUnk68 * ((f32)x * (f32)x / pObj->mUnk64);
        }
    }

    s32 sum = 0;
    for (s32 k = 0; k <= pObj->mCount; k++) {
        sum += *(s32*)((u8*)pLane + k * 0x4C + 0xB4);
    }

    return value * pObj->mUnk6C + (f32)sum * pObj->mUnk70;
}
