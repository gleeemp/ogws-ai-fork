#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80248050.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <nw4r/math.h>

// Behaviour-equivalent tier: the unit's random table pick. Steps the two-word
// generator shared by the sports code, takes a random index below five, and
// loads that entry's position and matrix into the scene object, then sets the
// match timer. Same body as Unk80248050::unk14 in the unit's source.

extern "C" void fn_801BD924(nw4r::math::MTX33* pOut,
                           const nw4r::math::MTX33* pIn);

extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;

extern "C" void unk14__11Unk80248050Fv(Unk80248050* pObj) {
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

    *(Unk8023E50CMtx*)&pObj->mRot = *(Unk8023E50CMtx*)pEntry;

    fn_801BD924(&pObj->mRot, &pObj->mRot);

    pObj->mTimer = 0x1E0;
}
