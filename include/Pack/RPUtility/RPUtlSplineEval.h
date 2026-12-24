#ifndef RP_SPORTS_UTLSPLINEEVAL_H
#define RP_SPORTS_UTLSPLINEEVAL_H
#include <Pack/types_pack.h>
#include <nw4r/math.h>

//! Spline point, 0x30 bytes, built as an array by fn_801C71F4
struct UnkSplinePoint {
    nw4r::math::VEC3 unk00; // at 0x0
    f32 unk0C[9];           // at 0xC
};

//! Large state object owned by UnkMgr
struct UnkBig {
    u8 pad[0x18C];                 // at 0x0
    s32 m18C;                      // at 0x18C
    s32 m190;                      // at 0x190
    UnkSplinePoint* m194;          // at 0x194
    s32 m198;                      // at 0x198
    s32 m19C;                      // at 0x19C
    s32 m1A0;                      // at 0x1A0
    f32 m1A4;      // at 0x1A4
    f32 m1A8;      // at 0x1A8
    f32 m1AC;      // at 0x1AC
    f32 m1B0;      // at 0x1B0
    f32 m1B4;      // at 0x1B4
};

// fabricated: Hermite value and companion term at t
static inline void EvalHermite(f32 t, f32 v0, f32 v1, f32 s0, f32 s1,
                               f32* pOut) {
    f32 t2 = t * t;
    f32 h00 = 1.0f + (2.0f * t * t * t - 3.0f * t * t);
    f32 h01 = -2.0f * t * t * t + 3.0f * t * t;
    f32 h10 = t + (t * t * t - 2.0f * t * t);
    f32 h11 = t * t * t - t2;

    pOut[0] = v0 * h00 + v1 * h01 + s0 * h10 + s1 * h11;
    pOut[1] = 0.0f * h00 + v1 * h01 + 1.0f * h10 +
              1.0f * h11;
}

#endif
