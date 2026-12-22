#include <Pack/RPSports/RPBoxScene/RPBox_802CF94C.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of data defined in this unit
extern "C" const s8 lbl_804C4E08;
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E18;
extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;
extern "C" const f32 lbl_8038FBC8[3];

// Declarations of functions defined in other units
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d,
                           f32 e, f32 f);

/**
 * @brief Builds a scaled vector, transforms it and blends the sub-object size
 */
extern "C" void fn_802D3640(Unk802CF94C* pObj) {
    nw4r::math::VEC3 vec(
        lbl_804C4E18 * (f32)(&lbl_804C4E08)[pObj->mUnk148], lbl_8038FBC8[1],
        lbl_804C4E10);

    void* pMtxOwner = pObj->mpUnk0->mpE4;
    PSMTXMultVec((const f32(*)[4])((u8*)pMtxOwner + 0x1A8), (Vec*)&vec,
                 (Vec*)&vec);

    Unk802D3640Sub* pSub = pObj->mpUnk150;
    pSub->mVec14 = vec;

    Unk802CF94COwner* pOwner = pObj->mpUnk0;
    f32 value;
    if (pObj->mUnk24 == 1) {
        value = pOwner->m218;
    } else {
        value = pSub->m50;
    }

    f32 blend = pOwner->m238 * (lbl_804BDC2C * lbl_804BDC30);
    pSub->m54 = pSub->m50 * (lbl_804C4E14 - blend) + value * blend;

    fn_802FCE9C(pSub, pOwner, pOwner->m254, pOwner->m258, pOwner->m254,
                pOwner->m258, lbl_804C4E14, pOwner->m25C);
}
