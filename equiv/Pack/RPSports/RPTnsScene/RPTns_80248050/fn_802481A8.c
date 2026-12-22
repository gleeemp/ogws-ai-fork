#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <nw4r/math.h>

// Behaviour-equivalent tier: the unit's random table pick. Steps the two-word
// generator shared by the sports code, takes a random index below five, and loads
// that entry's position and matrix into the scene object, then sets the timer.
// Types as the unit's matched functions use them.

extern "C" void fn_801BD924(nw4r::math::MTX33* pOut, const nw4r::math::MTX33* pIn);

extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

struct Unk802481A8Obj {
    u8 pad00[0x8];                    // at 0x0
    nw4r::math::VEC3 mPos;            // at 0x8
    nw4r::math::MTX33 mMtx;           // at 0x14
    u8 pad_38[0x60 - 0x38];           // at 0x38
    s32 mTimer;                       // at 0x60
    s32 mIndex;                       // at 0x64
    nw4r::math::VEC3* mpPosArray;     // at 0x68
    nw4r::math::MTX33* mpEntryArray;  // at 0x6C
};

extern "C" void fn_802481A8(Unk802481A8Obj* pObj) {
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;

    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }

    u32 y = x >> 1;
    u32 r = seed ^ y;
    lbl_804BF67C = y;

    s32 index = (s32)(r >> 1) % 5;
    pObj->mIndex = index;

    nw4r::math::VEC3* pPos = &pObj->mpPosArray[index];
    nw4r::math::MTX33* pEntry = &pObj->mpEntryArray[index];

    pObj->mPos.x = pPos->x;
    pObj->mPos.y = pPos->y;
    pObj->mPos.z = pPos->z;

    pObj->mMtx = *pEntry;
    fn_801BD924(&pObj->mMtx, &pObj->mMtx);

    pObj->mTimer = 0x1E0;
}
