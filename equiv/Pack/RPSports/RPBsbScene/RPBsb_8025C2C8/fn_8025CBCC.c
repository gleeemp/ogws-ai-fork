// Behaviour-equivalent tier: the batting-range target's per-frame update. It
// integrates the two drift values and the fade timer, sets the drawable's
// colour alpha, and while the target is in state 0 or 1 it poses the avatar on
// the range's path and hands the state on to fn_801C48F4.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <nw4r/math.h>

extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, void* pArg);
extern "C" void fn_801BEDCC(nw4r::math::MTX34* pOut, void* pA, void* pB, f32 t, int r0, int r1, int r2);
extern "C" void fn_802588A0(Unk803C591C* pObj, void* pArg, int arg2);

/**
 * @brief The record the target's pointer at 0x54 leads to; its 0x8 is the
 * object fn_80254AD0 reads a vector from.
 *
 * TODO(fork): placeholder name, as in RPBsb_8025C2C8.cpp.
 */
struct Unk8025C54 {
    u8 unk0[0x8]; // at 0x0
    void* unk8;   // at 0x8
};

extern u8 lbl_804A6BB8[];
extern f32 lbl_804A69B4[3];
extern f32 lbl_804BE034;
extern f32 lbl_804BE050;
extern f32 lbl_804BE054;
extern f32 lbl_804BE0C8;
extern f32 lbl_804C3430;
extern f32 lbl_804C3440;
extern f32 lbl_804C3448;
extern f32 lbl_804C344C;
extern f32 lbl_804C3490;
extern f32 lbl_804C348C;

extern "C" void fn_8025CBCC(Unk803C591C* pObj) {
    f32 dt = pObj->mUnk118;

    // Both drift values integrate their rate over the frame, clamped to [0, 1].
    // Retail stores each sum before it clamps and stores the clamped value
    // again, so the writes are kept in that order.
    f32 drift = pObj->mUnk4B8 * dt + pObj->mUnk4B4;
    pObj->mUnk4B4 = drift;
    pObj->mUnk4B4 = CLAMP(lbl_804C3430, lbl_804C344C, drift);

    f32 drift2 = pObj->mUnk494 * dt + pObj->mUnk490;
    pObj->mUnk490 = drift2;
    pObj->mUnk490 = CLAMP(lbl_804C3430, lbl_804C344C, drift2);

    // The fade timer runs on, and the alpha is its ramp clamped to [0, 180].
    pObj->mUnk278 += dt;
    f32 alpha = CLAMP(lbl_804C3430, lbl_804C348C, lbl_804BE034 * pObj->mUnk278);
    int alphaI = (int)alpha;

    Unk8025C2A8Color* pColor = pObj->mpDraw2A8->mpColor;
    if (pColor != NULL) {
        pColor->unk50(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    Unk8026E8ECObj* pParam = pObj->mpUnk48;
    f32 t = pParam->mUnk10;
    if (t > lbl_804BE054) {
        pParam->mUnk0C = lbl_804C344C;
    }

    if (t >= lbl_804C3440 && t < lbl_804C3490) {
        int index = (int)t;
        f32 frac = t - (f32)index;

        nw4r::math::MTX34 mtx;
        fn_801BEDCC(&mtx, lbl_804A6BB8 + index * 0x30, lbl_804A6BB8 + (index + 1) * 0x30, frac, 0, 1, 2);
        pObj->mMtx430 = mtx;

        if (pObj->mUnkF5 != 0) {
            // Mirror the pose: swap each row's first four words with the last four.
            for (int i = 0; i < 4; i++) {
                f32 tmp = pObj->mMtx430.a[i];
                pObj->mMtx430.a[i] = pObj->mMtx430.a[i + 8];
                pObj->mMtx430.a[i + 8] = tmp;
            }
            fn_802588A0(pObj, &pObj->mMtx430, 0);
        }
        pObj->mUnk460 = lbl_804C344C;
    } else {
        pObj->mUnk460 = lbl_804C3430;
    }

    switch (pObj->mUnk11C) {
    case 0:
        if (pObj->mUnk278 > lbl_804BE050) {
            pObj->mUnk478 = pObj->mUnk484;
            pObj->mUnk47C = pObj->mUnk488;
            pObj->mUnk480 = pObj->mUnk48C;
            pObj->mUnk484 = lbl_804A69B4[0];
            pObj->mUnk488 = lbl_804A69B4[1];
            pObj->mUnk48C = lbl_804A69B4[2];
            pObj->mUnk490 = lbl_804C3430;
            pObj->mUnk11C++;
        }
        break;

    case 1:
        if (pObj->mUnk278 > pObj->mUnk28C) {
            if (pObj->mUnk282 != 0 && pObj->mUnk281 != 0) {
                if (pObj->mpUnk54 != NULL) {
                    nw4r::math::VEC3 v;
                    fn_80254AD0(&v, ((Unk8025C54*)pObj->mpUnk54)->unk8);
                    if (v.x < lbl_804BE0C8 || v.z < lbl_804BE0C8) {
                        fn_801C48F4(pObj, (u8*)pObj + 0x228);
                    } else {
                        fn_801C48F4(pObj, (u8*)pObj + 0x208);
                    }
                } else {
                    fn_801C48F4(pObj, (u8*)pObj + 0x208);
                }
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0x228);
            }
            pObj->mVec2B8.x = lbl_804C3430;
            pObj->mVec2B8.y = lbl_804C3448;
            pObj->mVec2B8.z = lbl_804C3430;
        }
        break;
    }
}
