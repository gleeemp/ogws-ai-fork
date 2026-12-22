// Behaviour-equivalent tier: places the tennis scene object by copying the
// rotation entry its two sound queries select (lbl_804A6418) and building a
// single-axis rotation from it. Offsets and member names follow the unit's own
// header (include/Pack/RPSports/RPTnsScene/RPTns_8024DFCC.h) and source
// (src/Pack/RPSports/RPTnsScene/RPTns_8024DFCC.cpp).

#include <Pack/RPSports/RPTnsScene/RPTns_8024DFCC.h>

#include <nw4r/math.h>

extern "C" s32 fn_801BDDE0(f32* pDst, f32* pSrcMtx, nw4r::math::MTX34* pMtx);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" s32 fn_8021CAF8(void* pObj);

extern "C" f32 lbl_8038C890[4];
extern "C" f32 lbl_804A47AC[9];

//! One axis-angle entry of the placement table
struct Vec3F {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

extern "C" Vec3F lbl_804A6418[4];
extern "C" const f32 lbl_804C3290;
extern "C" const f32 lbl_804C3294;
extern "C" const f32 lbl_804C3298;

// The two queries pick the table row: each one sets a bit of the index, the
// second query's bit being the low one.
extern "C" void fn_8024E180(Unk8024DFCC* pObj) {
    u32 index = 0;

    if (fn_8021CAD4(pObj->mpSound) != 0) {
        index |= 2;
    }

    if (fn_8021CAF8(pObj->mpSound) != 0) {
        index |= 1;
    }

    Vec3F* pPos = &lbl_804A6418[index];

    pObj->mUnk08 = pPos->x;
    pObj->mUnk0C = pPos->y;
    pObj->mUnk10 = pPos->z;

    f32 angle = lbl_804C3298 * (lbl_804C3290 + lbl_8038C890[index]);

    nw4r::math::MTX34 mtx;

    nw4r::math::MTX34RotXYZFIdx(&mtx, lbl_804C3294, angle, lbl_804C3294);

    fn_801BDDE0(&pObj->mMtx.a[0], lbl_804A47AC, &mtx);
}
