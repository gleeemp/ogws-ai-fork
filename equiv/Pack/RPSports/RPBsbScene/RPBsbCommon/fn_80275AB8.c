// Behaviour-equivalent tier: tests whether a position lies inside the field bounds. It rotates lazily initialised
// bounds by the object's orientation at 0x290 and compares their sum against the position's X and Z.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

/**
 * @brief Bounds the field test rotates by the object's orientation
 *
 * TODO(fork): placeholder type. The three floats at 0x9FC of the unit's block
 * at 0x804A7D00 are filled with (lbl_804C3920, lbl_804C391C, lbl_804C3920) by
 * a lazy registration and are not written by any other function of the unit.
 */
struct Unk804A7D00 {
    char unk000[0x99C];  // at 0x0
    f32 mUnk99C;         // at 0x99C
    char unk9A0[0x9A4 - 0x9A0]; // at 0x9A0
    f32 mUnk9A4;         // at 0x9A4
    char unk9A8[0x9F0 - 0x9A8]; // at 0x9A8
    char unk9F0[0xC];    // at 0x9F0
    nw4r::math::VEC3 mBounds; // at 0x9FC
    char unkA08[0x8];
};

// Extern Functions
extern "C" void fn_801BF308(float* pOut, float* pA, float* pB);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pUnk);
extern "C" void fn_801BEA7C();

// Extern Data
extern "C" Unk804A7D00 lbl_804A7D00;
extern "C" s8 lbl_804BF824;
extern "C" float lbl_804C391C;
extern "C" float lbl_804C3920;
extern "C" float lbl_804C3924;

static nw4r::math::VEC3* getBounds() {
    nw4r::math::VEC3* pBounds = &lbl_804A7D00.mBounds;

    if (lbl_804BF824 == 0) {
        pBounds->x = lbl_804C3920;
        pBounds->y = lbl_804C391C;
        pBounds->z = lbl_804C3920;
        __register_global_object(pBounds, (void*)fn_801BEA7C, &lbl_804A7D00.unk9F0);
        lbl_804BF824 = 1;
    }

    return pBounds;
}

/**
 * @brief Tests whether a position lies inside the field bounds
 *
 * @param pThis Object whose orientation is applied to the bounds
 * @param pPos Position to test
 * @return 1 when inside, 0 when outside
 */
extern "C" s32 fn_80275AB8(Unk8026F108* pThis, const nw4r::math::VEC3* pPos) {
    nw4r::math::VEC3* pBounds = getBounds();

    nw4r::math::VEC3 v;
    fn_801BF308(&v.x, (float*)((u8*)pThis + 0x290), &pBounds->x);

    f32 sum = pPos->x + pPos->z;
    f32 f1 = lbl_804C3924 * v.x + sum;
    f1 += lbl_804C3924 * v.z;

    if (f1 < lbl_804C391C) {
        return 0;
    }

    if (pPos->x < lbl_804A7D00.mUnk99C) {
        return 0;
    }

    if (pPos->z < lbl_804A7D00.mUnk9A4) {
        return 0;
    }

    return 1;
}
