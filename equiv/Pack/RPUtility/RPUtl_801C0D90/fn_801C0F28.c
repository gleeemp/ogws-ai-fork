// Behaviour-equivalent tier: cross-manager test. Every object of `pOther` (its entry table at 0xEC, at
// most `mCount` entries at 0xE8, 0x3C bytes each) is offered to fn_801C01C8 together with every object of
// `pMgr`, at the same value. The result is true when any pair was accepted, i.e. the OR of every
// (fn_801C01C8(...) == 1) over both loops; the nested loops always run to the end.
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Functions defined in other units
extern "C" int fn_801C01C8(void* pObj, void* pArg, f32 value);

/**
 * @brief Entry of the table of this unit
 */
struct Unk801C0D90_Entry {
    void* mpObj;             // at 0x00
    nw4r::math::VEC3 mVec04; // at 0x04
    nw4r::math::VEC3 mVec10; // at 0x10
    nw4r::math::VEC3 mVec1C; // at 0x1C
    nw4r::math::VEC3 mVec28; // at 0x28
    f32 unk34;               // at 0x34
    f32 unk38;               // at 0x38
};

/**
 * @brief Manager of the tracked objects of this unit
 */
struct Unk801C0D90 {
    u8 pad_0x00[0xE4];            // at 0x00
    void** mpVtbl;                // at 0xE4
    u8 mCount;                    // at 0xE8
    u8 pad_0xE9[0x3];             // at 0xE9
    Unk801C0D90_Entry* mpEntries; // at 0xEC
};

/**
 * @brief Tests every tracked object against every object of another manager
 *
 * @param pMgr Manager
 * @param pOther Other manager
 * @param value Value forwarded to the test
 * @return Whether any pair was accepted
 */
extern "C" bool fn_801C0F28(Unk801C0D90* pMgr, Unk801C0D90* pOther,
                            f32 value) {
    bool ret = false;

    for (int i = 0; i < pOther->mCount; i++) {
        void* pOtherObj = pOther->mpEntries[i].mpObj;

        for (int j = 0; j < pMgr->mCount; j++) {
            bool accepted = fn_801C01C8(pMgr->mpEntries[j].mpObj, pOtherObj,
                                        value) == 1;
            ret = ret | accepted;
        }
    }

    return ret;
}
