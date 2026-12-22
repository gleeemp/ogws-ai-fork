#ifndef RP_SPORTS_RP_BOX_SCENE_RPBOX_803001EC_PRIV_H
#define RP_SPORTS_RP_BOX_SCENE_RPBOX_803001EC_PRIV_H
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>
#include <Pack/RPSports/RPBoxScene/RPBoxArm.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

//! Declarations that both halves of the split unit use

// Extern Functions
extern "C" void fn_802FC7F8(void* pObj);

#define DECL_DTOR_TWIN(name)                                                  \
    extern "C" void* name(void* pObj, s32 size) {                              \
        if (pObj != NULL && size > 0) {                                        \
            ::operator delete(pObj);                                                  \
        }                                                                     \
        return pObj;                                                          \
    }
extern "C" void fn_801BA6B0(void* pObj, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_802FCA2C(void* pObj);
extern f32 lbl_804BDC30;

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
}

/**
 * @brief Where a value lies between two bounds, from 0 to 1
 */
static inline f32 Ratio(f32 value, f32 low, f32 high) {
    if (value <= low) {
        return 0.0f;
    }
    if (value >= high) {
        return 1.0f;
    }
    return (value - low) / (high - low);
}

extern f32 lbl_804BDC2C;

/**
 * @brief Moves a vector part of the way to another one
 */
static inline void Blend(nw4r::math::VEC3& rOut,
                         const nw4r::math::VEC3& rFrom,
                         const nw4r::math::VEC3& rTo, f32 ratio) {
    if (ratio == 0.0f) {
        rOut.x = rFrom.x;
        rOut.y = rFrom.y;
        rOut.z = rFrom.z;
    } else if (ratio == 1.0f) {
        rOut.x = rTo.x;
        rOut.y = rTo.y;
        rOut.z = rTo.z;
    } else {
        rOut.x = ratio * (rTo.x - rFrom.x) + rFrom.x;
        rOut.y = ratio * (rTo.y - rFrom.y) + rFrom.y;
        rOut.z = ratio * (rTo.z - rFrom.z) + rFrom.z;
    }
}

/**
 * @brief Moves a vector towards another one by a ratio
 */
static inline void Approach(nw4r::math::VEC3& rValue,
                            const nw4r::math::VEC3& rTarget, f32 ratio) {
    Blend(rValue, rValue, rTarget, ratio);
}
extern u32 lbl_803C90A0[];
extern "C" f32 fn_80302A2C(const RPBoxRoot*) DECOMP_DONT_INLINE;

#endif
