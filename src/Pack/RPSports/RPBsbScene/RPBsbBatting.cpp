#include <types.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80264194.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>

// Extern Data
extern nw4r::math::_VEC3 lbl_804A880C;
extern nw4r::math::_VEC3 lbl_804A8824;
extern nw4r::math::VEC3 lbl_804A883C;
extern nw4r::math::VEC3 lbl_804A8884;
extern nw4r::math::VEC3 lbl_804A889C;
extern f32 lbl_804BE684;
extern f32 lbl_804BE688;
extern f32 lbl_804BE6FC;
extern f32 lbl_804C3DA0;
extern f32 lbl_804C3DA4;
extern const f32 lbl_804C3DA8;
extern const f32 lbl_804C3DAC;
extern f32 lbl_804C3DB0;
extern f32 lbl_804C3DB4;
extern f32 lbl_804BE700;
extern f32 lbl_804BE704;
extern f32 lbl_804BE794;
extern f32 lbl_804BE6F4;
extern f32 lbl_804BE6FC;
extern f32 lbl_804BE74C;
extern const f32 lbl_804BE750;
extern f32 lbl_804C3DD0;
extern f32 lbl_804C3DD4;
extern f32 lbl_804BE738;
extern f32 lbl_804BE73C;
extern f32 lbl_804BE740;
extern f32 lbl_804BE744;
extern const f32 lbl_804BE748;
extern f32 lbl_804BE754;
extern const f32 lbl_804C3DCC;
extern f32 lbl_804BE680;
extern f32 lbl_804BE710;
extern f32 lbl_804BE714;
extern f32 lbl_804BE718;
extern f32 lbl_804BE71C;
extern f32 lbl_804BE720;
extern f32 lbl_804BE6A0;
extern f32 lbl_804BE6F8;
extern f32 lbl_804BE708;
extern f32 lbl_804BE70C;
extern char lbl_8038DB08[];
extern f32 lbl_804BE784;
extern f32 lbl_804BE788;
extern f32 lbl_804BE78C;
extern f32 lbl_804BE790;
extern f32 lbl_804BE68C;
extern f32 lbl_804BE694;
extern f32 lbl_804BE698;
extern f32 lbl_804BE69C;
extern f32 lbl_804BE6A0;
extern f32 lbl_804BE6A4;
extern f32 lbl_804BE6A8;
extern f32 lbl_804BE6AC;
extern f32 lbl_804BE6B0;
extern f32 lbl_804BE6B4;
extern f32 lbl_804BE6B8;
extern f32 lbl_804BE6BC;
extern f32 lbl_804BE6C0;
extern f32 lbl_804BE6C4;
extern f32 lbl_804BE6C8;
extern f32 lbl_804BE6CC;
extern f32 lbl_804BE6D0;
extern f32 lbl_804BE6D4;
extern f32 lbl_804BE6D8;
extern f32 lbl_804BE6DC;
extern f32 lbl_804BE6E0;
extern f32 lbl_804BE6E4;
extern f32 lbl_804BE6E8;
extern f32 lbl_804BE6EC;
extern f32 lbl_804BE6F0;
extern f32 lbl_804BE780;
extern f32 lbl_804BE758;
extern f32 lbl_804BE75C;
extern f32 lbl_804BE760;
extern f32 lbl_804BE764;
extern f32 lbl_804BE768;
extern f32 lbl_804BE76C;
extern const f32 lbl_804BE770;
extern f32 lbl_804BE774;
extern f32 lbl_804BE778;
extern f32 lbl_804BE77C;
extern f32 lbl_804C3DC4;
extern f32 lbl_804C3DC8;
extern nw4r::math::VEC3 lbl_804A8854;
extern nw4r::math::VEC3 lbl_804A886C;
extern nw4r::math::VEC3 lbl_804A87DC;
extern nw4r::math::VEC3 lbl_804A87F4;
extern nw4r::math::VEC3 lbl_804A88B4;

// Declarations of functions defined in other units
extern "C" void fn_80260334(RPBsbBattingSubObj* pSub, void* pUnk);
extern "C" void fn_80260ED8(RPBsbBattingSubObj* pSub, nw4r::math::VEC3* pVec, s32 unk, f32 f);
extern "C" void fn_802622BC(RPBsbBattingSubObj* pSub);
extern "C" f32 fn_802622A0(RPBsbBattingSubObj* pSub);
extern "C" void fn_802622E4(RPBsbBattingSubObj* pSub);
extern "C" void fn_80262320(RPBsbBattingSubObj* pSub);
extern "C" s32 fn_8026278C(RPBsbBattingSubObj* pSub);
extern "C" void fn_80253400(RPBsbBattingSub54Obj* p54);
extern "C" void fn_802531C8(RPBsbBattingSub54Obj* p54, s32 unk);
extern "C" s32 fn_80261A90(RPBsbBattingSubObj* pSub, f32 f);
extern "C" void fn_80260314(RPBsbBattingSubObj* pSub);
extern "C" void fn_80262344(RPBsbBattingSubObj* pSub, const void* pData, f32 f);
extern "C" void fn_80261658(RPBsbBattingSubObj* pSub);
extern "C" void fn_80253060(nw4r::math::VEC3* pOut, RPBsbBattingLeafObj* pInner);
extern "C" void fn_80253470(RPBsbBattingSub54Obj* p54);
extern "C" void fn_80253DBC(RPBsbBattingSub54Obj* p54, s32 unk);
extern "C" void fn_80261CF0(RPBsbBattingSubObj* pSub);
extern "C" bool fn_802621B4(RPBsbBattingSubObj* pSub, s32 idx);
extern "C" void fn_80258820(RPBsbBattingSubObj* pSub);
extern "C" void fn_8026038C(RPBsbBattingSubObj* pSub, s32 unk);
extern "C" void fn_80285A94(RPBsbBattingObj* pObj, f32 f);
extern "C" void fn_80285870(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj);
extern "C" void fn_802631C8(RPBsbBattingSubObj* pSub, f32 f1, f32 f2);
extern "C" void fn_80262364(void* pObj, const f32* pSrc, f32 value);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_802602F8(void* pOut, void* pObj, s32 idx);
extern "C" void fn_8025C0AC(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                           nw4r::math::VEC3* pB, f32 t);
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn, f32 scale);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" void fn_801BEC50(nw4r::math::VEC3* pOut, const void* pMtx,
                           const nw4r::math::VEC3* pVec);
extern "C" void fn_801BEB18(void* pMtx);
extern "C" void fn_801BEAF4(nw4r::math::MTX34* pMtx,
                           const nw4r::math::VEC3* pAxis, f32 rad);
extern "C" void fn_80257470(nw4r::math::VEC3* pOut, void* pBox, s32 index);
extern "C" void fn_80254AEC(void* pObj, nw4r::math::VEC3* pVec);
extern "C" s32 fn_802629CC(void* pObj);
extern "C" void fn_8026044C(RPBsbBattingSubObj* pSub);
extern "C" void fn_80260300(RPBsbBattingSubObj* pSub);
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut, const void* pMtx,
                           s32 idx);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" int fn_80265074(Unk80264194* pObj, s32* pOut);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" void fn_80254AD0(nw4r::math::VEC3* pOut, void* pObj);
extern "C" void fn_801BF3E8(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" void fn_8026256C(RPBsbBattingSubObj* pSub, s32 unk);
extern "C" void fn_802622D0(RPBsbBattingSubObj* pSub);
extern "C" void fn_8025892C(RPBsbBattingSubObj* pSub, nw4r::math::VEC3* pVec);

/**
 * @brief Empty stub
 */
extern "C" void fn_8028634C(void) {}

/**
 * @brief Transforms the bat direction into the output vector
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_802858F0(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    nw4r::math::VEC3 vec;
    if (pSub->mpUnk54->mpUnk8->mUnkAB) {
        vec.x = lbl_804A880C.x;
        vec.y = lbl_804A880C.y;
        vec.z = lbl_804A880C.z;
    } else {
        vec.x = lbl_804A8824.x;
        vec.y = lbl_804A8824.y;
        vec.z = lbl_804A8824.z;
    }

    if (pSub->mUnkF5) {
        vec.x *= lbl_804C3DA0;
    }

    nw4r::math::VEC3 out;
    fn_801BEC50(&out, pSub->mUnk7C, &vec);

    pOut->x = out.x;
    pOut->y = out.y;
    pOut->z = out.z;
}

/**
 * @brief Updates the bat swing state
 *
 * @param pObj Object
 */
extern "C" void fn_802863B0(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pSub);

    f32 f31 = pSub->mUnk118;
    switch (pObj->mUnk250) {
    case 0: {
        nw4r::math::VEC3 tmp;
        fn_802602F8(&tmp, pSub, pSub->mUnk40C + 1);

        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &tmp, &pos);

        dir.x = diff.x;
        dir.y = diff.y;
        dir.z = diff.z;

        if (pObj->mUnk254 > lbl_804C3DB4 * lbl_804BE704) {
            pObj->mUnk250++;
        }
        break;
    }
    case 1: {
        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &pSub->mUnkDC, &pos);

        dir.x = diff.x;
        dir.y = diff.y;
        dir.z = diff.z;
        break;
    }
    }

    bool shortSwing = dir.LenSq() <= lbl_804C3DA4;
    if (!shortSwing) {
        PSVECNormalize(dir, dir);
        fn_80262364(pSub, &dir.x, lbl_804BE700);
    }

    pObj->mUnk254 += f31;
    if (pObj->mUnk254 > lbl_804BE704) {
        fn_801C48F4(pObj, &pObj->mUnk1EC);
    }
}

/**
 * @brief Caches the bat direction and updates the swing vector
 *
 * @param pObj Object
 * @param pVec Direction vector
 * @param flag Whether to update the swing
 */
extern "C" void fn_802859B8(RPBsbBattingObj* pObj, const nw4r::math::VEC3* pVec,
                           bool flag) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_801C48F4(pObj, &pObj->mUnkCC);

    pSub->mUnk188.x = pVec->x;
    pSub->mUnk188.y = pVec->y;
    pSub->mUnk188.z = pVec->z;

    if (flag) {
        nw4r::math::VEC3 mtx;
        fn_80258978(&mtx, pSub);

        nw4r::math::VEC3 v;
        nw4r::math::VEC3 tmp;
        fn_801BF1CC(&tmp, pVec, &mtx);

        v.x = tmp.x;
        v.y = tmp.y;
        v.z = tmp.z;

        bool shortSwing = v.LenSq() <= lbl_804C3DA4;
        if (!shortSwing) {
            PSVECNormalize(v, v);
            fn_80262364(pSub, &v.x, lbl_804C3DA8);
        }
    }
}

/**
 * @brief Advances the bat swing animation
 *
 * @param pObj Object
 */
// TODO(fork): 90.23% scheduling: the v2 stores, the pInner/mUnk10C stores and the case 1
// adds are scheduled differently; the swing block follows retail's narrowing (frsp) with
// a (f32)(f64) cast, which is a hypothesis, not proven source.
extern "C" void fn_80285D00(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingLeafObj* pInner = pSub->mpUnk54->mpUnk8;
    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;
    f32 f31 = pSub->mUnk118;

    nw4r::math::VEC3 dir;
    fn_80253060(&dir, pInner);

    f32 f = lbl_804BE6A0 * PSVECMag(dir);
    if (f > 0.5f) {
        f = 0.5f;
    } else if (f < 0.25f) {
        f = 0.25f;
    }

    switch (pObj->mUnk250) {
    case 0: {
        f32 swing = f * f31 + pSub->mUnk3E8;
        pSub->mUnk3E8 = swing;
        if (swing > 1.0f) {
            swing = 1.0f;
        } else if (swing < 0.0f) {
            swing = 0.0f;
        }
        pSub->mUnk3E8 = swing;

        if ((f32)(f64)swing >= 1.0f) {
            pSub->mUnk3E0 = 0;
            fn_80253470(p54);
            pInner->mUnkA8 = 1;
            pInner->mUnkC0 = pSub->mUnk10C;

            nw4r::math::VEC3 v2;
            fn_80253060(&v2, pInner);
            f32 x = v2.x;
            f32 y = v2.y;
            f32 z = v2.z;
            f32 scale = lbl_804BE788;
            pSub->mUnk3CC.x = x;
            pSub->mUnk3CC.y = y;
            pSub->mUnk3CC.x = x * scale;
            pSub->mUnk3CC.y = y * scale;
            pSub->mUnk3CC.z = z * scale;
            if (pSub->mUnk3CC.y < 0.0f) {
                pSub->mUnk3CC.y = 0.0f;
            }

            nw4r::math::VEC3 v3;
            fn_801BF32C(&v3, &pSub->mUnk3CC, f31);
            pSub->mUnk3C0 = v3.x;
            pSub->mUnk3C4 = v3.y;
            pSub->mUnk3C8 = v3.z;
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 1: {
        f32 scale = lbl_804BE788;
        pSub->mUnk3CC.x *= scale;
        pSub->mUnk3CC.y *= scale;
        pSub->mUnk3CC.z *= scale;

        nw4r::math::VEC3 v2;
        fn_801BF32C(&v2, &pSub->mUnk3CC, f31);
        pSub->mUnk3C0 += v2.x;
        pSub->mUnk3C4 += v2.y;
        pSub->mUnk3C8 += v2.z;

        if (pObj->mUnk254 >= lbl_804BE784) {
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 2: {
        f32 scale = lbl_804BE790 * f31;
        pSub->mUnk3C0 *= scale;
        pSub->mUnk3C4 *= scale;
        pSub->mUnk3C8 *= scale;

        if (pObj->mUnk254 >= lbl_804BE78C) {
            fn_80253DBC(p54, 0);
            fn_801C48F4(pObj, &pObj->mUnk20C);
        }
        break;
    }
    }

    pObj->mUnk254 += f31;
}

/**
 * @brief Resets the object and its sub-object
 *
 * @param pObj Object
 */
extern "C" void fn_80285FB4(RPBsbBattingObj* pObj) {
    f32 f = 0.0f;
    pObj->mUnk250 = 0;
    pObj->mUnk254 = f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pSub->mUnk3E8 = f;
    pSub->mUnk3D8 = lbl_804BE688;
}

/**
 * @brief Moves the bat position along the swing and starts the swing effects
 *
 * @param pObj Object
 */
// TODO(fork): 99.39% scheduling: retail loads lbl_804C3DBC before the fadds and stores 0x254
// after the fcmpo; a local for the 30.0 limit and the pInner declaration order did not move it.
extern "C" void fn_80285FD8(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingLeafObj* pInner = pSub->mpUnk54->mpUnk8;

    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 tmp;
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 normal;
    nw4r::math::VEC3 v50;
    nw4r::math::VEC3 v44;
    nw4r::math::VEC3 cross;
    nw4r::math::VEC3 v2c;
    nw4r::math::VEC3 v20;
    nw4r::math::VEC3 v14;
    nw4r::math::VEC3 v8;

    fn_80258978(&pos, pSub);
    fn_80254AD0(&tmp, pInner);

    dir.x = tmp.x;
    dir.z = tmp.z;
    dir.y = 0.0f;

    normal.x = 1.0f;
    normal.y = 0.0f;
    normal.z = -1.0f;

    f32 f30 = pSub->mUnk118;

    v44.x = 0.0f;
    v44.y = 0.0f;
    v44.z = 0.0f;

    bool shortSwing = dir.LenSq() <= 1.1920929e-7f;

    if (!shortSwing) {
        fn_801BF3E8(&cross, &dir, &normal);
        v44.x = cross.x;
        v44.y = cross.y;
        v44.z = cross.z;
    }

    f32 mag = PSVECMag(v44);
    f32 dist = PSVECMag(tmp);

    switch (pObj->mUnk250) {
    case 0:
        fn_8025C0AC(&v2c, &pos, &pSub->mUnk1B8, lbl_804BE710);
        pos.x = v2c.x;
        pos.y = v2c.y;
        pos.z = v2c.z;
        if (pSub->mUnk3FE) {
            pSub->mUnk124 = 1;
            pObj->mUnk250++;
        }
        break;
    case 1:
        if (pInner->mUnkAD) {
            f32 t = pObj->mUnk254;
            t += f30;
            pObj->mUnk254 = t;
            if (t > 30.0f && pSub->mUnk400 == 0 && pInner->mUnkA9 == 0) {
                fn_801C48F4(pObj, &pObj->mUnk6C);
            }
        } else if (dist < lbl_804BE71C) {
            if (mag > lbl_804BE718) {
                f32 scale = lbl_804BE720;
                v44.x *= scale;
                v44.y *= scale;
                v44.z *= scale;
                fn_801BF308(&v20, &pSub->mUnk1B8, &v44);
                v50.x = v20.x;
                v50.y = v20.y;
                v50.z = v20.z;
                fn_8025C0AC(&v14, &pos, &v50, lbl_804BE714);
                pos.x = v14.x;
                pos.y = v14.y;
                pos.z = v14.z;
            } else {
                fn_8025C0AC(&v8, &pos, &pSub->mUnk1B8, lbl_804BE710);
                pos.x = v8.x;
                pos.y = v8.y;
                pos.z = v8.z;
            }
            if (!pObj->mUnk258) {
                pSub->mUnk3DC = lbl_804BE680;
                pSub->mUnk3D8 = lbl_804BE680;
                fn_8026256C(pSub, 1);
                pObj->mUnk258 = 1;
            }
        }
        break;
    }

    if (fn_802621B4(pSub, 0)) {
        fn_801C48F4(pObj, &pObj->mUnk22C);
    }
    fn_8025892C(pSub, &pos);
}

/**
 * @brief Resets the sub-object and clears the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_802862C8(RPBsbBattingObj* pObj) {
    f32 f = 1.0f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_802631C8(pSub, f, f);
    fn_802622BC(pSub);

    pSub->mUnk124 = 0;
    pSub->mUnk3F0 = 0;
    pObj->mUnk254 = 0.0f;
    pObj->mUnk250 = 0;
    pObj->mUnk258 = 0;
    pSub->mUnk3FE = 0;

    fn_80260ED8(pSub, &lbl_804A883C, 1, lbl_804BE684);
}

/**
 * @brief Resets the object and its sub-object
 *
 * @param pObj Object
 */
extern "C" void fn_80286350(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_802631C8(pSub, 0.1f, lbl_804BE6FC);

    f32 f = 0.0f;
    pSub->mUnk164.z = f;
    pSub->mUnk164.y = f;
    pSub->mUnk164.x = f;
    pObj->mUnk254 = f;
    pObj->mUnk250 = 0;
}

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_8028651C(RPBsbBattingObj* pObj) {
    f32 f = 0.0f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pSub->mUnk164.z = f;
    pSub->mUnk164.y = f;
    pSub->mUnk164.x = f;
    fn_80260334(pSub, pSub);
    pObj->mUnk250 = 0;
    pObj->mUnk254 = 0.0f;
}

/**
 * @brief Updates the swing vector, the effects and the swing phase
 *
 * @param pObj Object
 */
// TODO(fork): 99.91% registers: the stack slots of tmp, tmp2 and the effect vectors are allocated
// in a different order; the opcodes are otherwise identical.
extern "C" void fn_80286570(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;

    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 v;
    fn_80258978(&pos, pSub);
    f32 mag = PSVECMag(pos);
    f32 f31 = pSub->mUnk118;

    pSub->mUnk3FF = 0;

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk40C == 3 && pObj->mUnk254 > lbl_804BE708) {
            fn_802631C8(pSub, lbl_804BE6F8, lbl_804BE6FC);
            fn_802622D0(pSub);
            pObj->mUnk250++;
        }
        break;
    case 1:
        if (pObj->mUnk254 > lbl_804BE70C) {
            pSub->mUnk3FF = 1;
            pObj->mUnk250++;
        }
        break;
    case 3:
        break;
    case 2: {
        if (mag < 2.0f) {
            nw4r::math::VEC3 vec;
            fn_80258978(&vec, pObj->mpUnk24C);
            {
                RPSysEffect effect(lbl_8038DB08, 0, 0);
                effect.create();
                effect.setPos(vec);
                effect.update();
            }
            pObj->mUnk250++;
        }
    } break;
    }

    nw4r::math::VEC3 dir;
    fn_801BF1CC(&dir, &pSub->mUnk188, &pos);
    dir.y = 0.0f;
    bool flag = false;
    int shortSwing = dir.LenSq() <= 1.1920929e-7f;

    if (shortSwing) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        flag = true;
    } else {
        f32 mag2 = PSVECMag(dir);
        PSVECNormalize(dir, dir);
        if (mag2 > pSub->mUnk224 * f31) {
            nw4r::math::VEC3 tmp;
            fn_801BF32C(&tmp, &dir, pSub->mUnk224 * f31);
            v = tmp;
        } else {
            nw4r::math::VEC3 tmp2;
            fn_801BF32C(&tmp2, &dir, mag2);
            flag = true;
            v = tmp2;
        }
    }

    pSub->mUnk164.x = v.x;
    pSub->mUnk164.y = v.y;
    pSub->mUnk164.z = v.z;

    pObj->mUnk254 += f31;

    if (flag) {
        pSub->mUnk410--;
        if (++pSub->mUnk40C >= 4) {
            pSub->mUnk40C = 0;
            fn_801C48F4(pObj, &pObj->mUnk2C);
        } else if (pSub->mUnk410 <= 0) {
            nw4r::math::VEC3 vec;
            fn_80258978(&vec, pObj->mpUnk24C);
            {
                RPSysEffect effect(lbl_8038DB08, 0, 0);
                effect.create();
                effect.setPos(vec);
                effect.update();
            }
            fn_801C48F4(pObj, &pObj->mUnk1CC);
        } else {
            nw4r::math::VEC3 vec;
            fn_80258978(&vec, pObj->mpUnk24C);
            {
                RPSysEffect effect(lbl_8038DB08, 0, 0);
                effect.create();
                effect.setPos(vec);
                effect.update();
            }
            fn_801C48F4(pObj, &pObj->mUnk1AC);
        }
    }
}

/**
 * @brief Initializes the swing state and updates the swing vector
 *
 * @param pObj Object
 */
extern "C" void fn_802868DC(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_8026038C(pSub, 1);
    fn_802631C8(pSub, lbl_804BE6F4, lbl_804BE6FC);
    fn_802622E4(pSub);

    pObj->mUnk254 = 0.0f;
    pObj->mUnk250 = 0;

    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pSub);

    nw4r::math::VEC3 v;
    nw4r::math::VEC3 tmp;
    fn_802602F8(&tmp, pSub, pSub->mUnk40C + 1);

    pSub->mUnk188.x = tmp.x;
    pSub->mUnk188.y = tmp.y;
    pSub->mUnk188.z = tmp.z;

    fn_801BF1CC(&v, &pSub->mUnk188, &pos);

    bool shortSwing = v.LenSq() <= 1.1920929e-7f;
    if (!shortSwing) {
        PSVECNormalize(v, v);
    }

    fn_80262364(pSub, &v.x, lbl_804BE700);

    fn_80258820(pSub);
}

/**
 * @brief Advances the bat swing motion and its effects
 *
 * @param pObj Object
 */
extern "C" void fn_802869E0(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingLeafObj* pInner;
    Unk80264194* p234;
    RPBsbBattingSub54Obj* p54;
    p54 = pSub->mpUnk54;
    p234 = pSub->mpUnk234;
    pInner = p54->mpUnk8;

    nw4r::math::VEC3 v80;
    nw4r::math::VEC3 v74;
    nw4r::math::VEC3 v68;
    nw4r::math::VEC3 v5C;
    nw4r::math::VEC3 v50;
    nw4r::math::VEC3 v44;
    nw4r::math::VEC3 v38;
    nw4r::math::VEC3 v2C;
    nw4r::math::VEC3 v20;
    nw4r::math::VEC3 v14;
    nw4r::math::VEC3 v08;

    fn_80258978(&v80, pSub);

    v74.x = 0.0f;
    v74.y = 1.0f;
    v74.z = 0.0f;

    fn_80257470(&v50, p234->mp44, 1);

    fn_80254AD0(&v44, pInner);

    f32 f31 = pSub->mUnk118;

    fn_801BF1CC(&v38, &v50, &v80);

    v68 = v38;
    v68.y = 0.0f;
    bool shortSwing = v68.LenSq() <= 1.1920929e-7f;

    if (shortSwing) {
        v68.x = -1.0f;
        v68.y = 0.0f;
        v68.z = 1.0f;
    } else {
        PSVECNormalize(v68, v68);
    }

    f32 scale = lbl_804BE780 * f31;
    pSub->mUnk3C0 *= scale;
    pSub->mUnk3C4 *= scale;
    pSub->mUnk3C8 *= scale;
    pSub->mUnk3DC =
        (lbl_804BE68C * f31) * (lbl_804BE684 - pSub->mUnk3DC) + pSub->mUnk3DC;

    switch (pObj->mUnk250) {
    case 0: {
        nw4r::math::MTX34 m90;
        fn_801BEB18(&m90);
        fn_801BEAF4(&m90, &v74,
                    pSub->mUnkF5 ? lbl_804BE6B8 : lbl_804BE6B4);
        fn_801BEC50(&v2C, &m90, &v68);
        v68 = v2C;
        fn_80262364(pSub, &v68.x,
                    pSub->mUnkF5 ? lbl_804BE6C0 : lbl_804BE6BC);
        pObj->mUnk254 = 0.0f;
        pObj->mUnk250++;
        break;
    }
    case 1:
        if (pObj->mUnk254 > (pSub->mUnkF5 ? lbl_804BE6CC : lbl_804BE6C8)) {
            pSub->mUnk409 = 1;
            fn_8026044C(pSub);
            fn_80260300(pSub);
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    case 2: {
        fn_8025C0AC(&v20, &v44, &pSub->mUnk20C, lbl_804BE6E4);
        v44 = v20;
        fn_80254AEC(pInner, &v44);
        if (pObj->mUnk254 > lbl_804BE6D0) {
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 3: {
        fn_8026044C(pSub);
        fn_8025C0AC(&v14, &v44, &pSub->mUnk20C, lbl_804BE6E4);
        v44 = v14;
        fn_80254AEC(pInner, &v44);
        fn_80262364(pSub, &v68.x, lbl_804BE6C4);
        if (pObj->mUnk254 > lbl_804BE6D4) {
            v5C.x = v68.x;
            v5C.z = v68.z;
            v5C.y = lbl_804BE6F0;
            f32 f = fn_802629CC(pSub) ? lbl_804BE6E8 : lbl_804BE6EC;
            fn_801BF32C(&v08, &v5C, f);
            pInner->mUnk6C.x = v08.x;
            pInner->mUnk6C.y = v08.y;
            pInner->mUnk6C.z = v08.z;
            pInner->mUnkA8 = 0;
            pInner->mUnkC0 = -1;
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 4: {
        fn_80262364(pSub, &v68.x, lbl_804BE6C4);
        f32 limit = fn_802629CC(pSub) ? lbl_804BE6D8 : lbl_804BE6DC;
        if (pObj->mUnk254 > limit) {
            fn_80253DBC(p54, 0);
            pObj->mUnk254 = 0.0f;
            pObj->mUnk250++;
        }
        break;
    }
    case 5:
        fn_80262364(pSub, &v68.x, lbl_804BE6C4);
        if (pObj->mUnk254 > lbl_804BE6E0) {
            if (pSub->mUnkE8.x > pSub->mUnkE8.z) {
                if (pSub->mUnk114 == 1 || pSub->mUnk114 == 2) {
                    break;
                }
            }
            pSub->mUnk3F0 = 0x14;
        }
        break;
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE6B0;
    pSub->mUnk164.z *= lbl_804BE6B0;
}

/**
 * @brief Resets the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_80286E58(RPBsbBattingObj* pObj) {
    f32 f = lbl_804C3DAC;
    pObj->mUnk250 = 0;
    pObj->mUnk254 = f;
}

/**
 * @brief Updates the batting swing and the bat matrix
 *
 * @param pObj Object
 */
// TODO(fork): 99.74% registers: the case 1 subtraction still takes its operands in the wrong
// float registers (retail keeps the difference in f1, ours in f2); declaration order of
// d/t/f4 is fixed, the last swap survives every reshape tried.
extern "C" void fn_80286E6C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 f31 = pSub->mUnk118;

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk408 && pSub->mUnk114 != 3) {
            pSub->mUnk3F0 = 0x28;
            fn_80260ED8(pSub, &lbl_804A88B4, 0, lbl_804BE684);
            fn_801C48F4(pObj, &pObj->mUnk18C);
        } else {
            if (fn_8026278C(pSub)) {
                pSub->mUnk3DC = (lbl_804BE68C * f31) *
                                        (lbl_804BE684 - pSub->mUnk3DC) +
                                    pSub->mUnk3DC;
            } else {
                pSub->mUnk3DC = (lbl_804BE68C * f31) *
                                        (lbl_804BE680 - pSub->mUnk3DC) +
                                    pSub->mUnk3DC;
            }
            if (pObj->mUnk254 > lbl_804BE774) {
                pSub->mUnk3F0 = pSub->mUnk3F4;
                fn_80260ED8(pSub, &lbl_804A886C, 0, lbl_804BE684);
                pObj->mUnk250++;
            }
        }
        break;
    case 1: {
        f32 d = lbl_804BE684 - pSub->mUnk3DC;
        f32 t = lbl_804BE68C * f31;
        f32 f4 = lbl_804BE778 * f31;
        pSub->mUnk3DC = t * d + pSub->mUnk3DC;
        pSub->mUnk3C0 *= f4;
        pSub->mUnk3C4 *= f4;
        pSub->mUnk3C8 *= f4;

        nw4r::math::VEC3 pos;
        fn_80258978(&pos, pSub);

        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &pSub->mUnkDC, &pos);

        bool shortSwing = diff.LenSq() <= lbl_804C3DA4;
        if (!shortSwing) {
            PSVECNormalize(diff, diff);
            fn_80262364(pSub, &diff.x, lbl_804BE77C);
        }
        break;
    }
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE6B0;
    pSub->mUnk164.z *= lbl_804BE6B0;
}

/**
 * @brief Handles the batting state machine and the bat animation
 *
 * @param pObj Object
 */
extern "C" void fn_80287094(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;
    RPBsbBattingLeafObj* pInner = p54->mpUnk8;
    f32 f31 = pSub->mUnk118;

    switch (pObj->mUnk250) {
    case 0: {
        f32 f = pSub->mUnk3E8 + lbl_804BE6A4 * f31;
        pSub->mUnk3E8 = f;
        if (f > lbl_804C3DA8) {
            f = lbl_804C3DA8;
        } else if (f < lbl_804C3DAC) {
            f = lbl_804C3DAC;
        }
        pSub->mUnk3E8 = f;

        if (pObj->mUnk254 >= lbl_804C3DA8 && !pInner->mUnkA8) {
            nw4r::math::VEC3 vec;
            pSub->mUnk3E0 = 0;
            fn_80285870(&vec, pObj);
            fn_80260ED8(pSub, &vec, 0, lbl_804BE680);
            fn_80253400(p54);
            fn_802531C8(p54, 0);
            if (fn_80261A90(pSub, lbl_804C3DC4)) {
                pSub->mUnk3E1 = 1;
                ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
                fn_80260314(pSub);
                p54->mUnkE = 1;
                pObj->mUnk250 = 2;
                pObj->mUnk254 = lbl_804C3DAC;
            } else {
                s32 v = pSub->mUnk10C;
                pInner->mUnkA8 = 1;
                pInner->mUnkC0 = v;
                pObj->mUnk250++;
                pObj->mUnk254 = lbl_804C3DAC;
            }
        }
        break;
    }
    case 1:
        if (pObj->mUnk254 >= lbl_804BE768) {
            ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
        }
        if (pObj->mUnk254 >= lbl_804BE76C) {
            fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
            pSub->mUnk1D0.z = lbl_804C3DAC;
            pSub->mUnk1D0.y = lbl_804C3DAC;
            pSub->mUnk1D0.x = lbl_804C3DAC;
            fn_801C48F4(pObj, &pObj->mUnk16C);
        }
        break;
    case 2:
        pSub->mUnk3E1 = 1;
        if (pObj->mUnk254 >= lbl_804BE770) {
            fn_802531C8(p54, 1);
            pInner->mUnkA9 = 0;
            fn_80261658(pSub);
            pObj->mUnk254 = lbl_804C3DAC;
            pObj->mUnk250++;
        }
        break;
    case 3:
        if (pObj->mUnk254 >= lbl_804BE698) {
            fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
            fn_801C48F4(pObj, &pObj->mUnk6C);
        }
        break;
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE69C;
    pSub->mUnk164.z *= lbl_804BE69C;
}

/**
 * @brief Handles the batting state machine and the bat matrix
 *
 * @param pObj Object
 */
extern "C" void fn_80287380(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;
    f32 f31 = pSub->mUnk118;
    RPBsbBattingLeafObj* pInner = p54->mpUnk8;

    nw4r::math::VEC3 vec;
    fn_80253060(&vec, pInner);
    f32 f3 = PSVECMag(vec) * lbl_804BE6A0;
    if (f3 > lbl_804BE6AC) {
        f3 = lbl_804BE6AC;
    } else if (f3 < lbl_804BE6A8) {
        f3 = lbl_804BE6A8;
    }

    switch (pObj->mUnk250) {
    case 0: {
        f32 f = pSub->mUnk3E8 + f3 * f31;
        pSub->mUnk3E8 = f;
        if (f > lbl_804C3DA8) {
            f = lbl_804C3DA8;
        } else if (f < lbl_804C3DAC) {
            f = lbl_804C3DAC;
        }
        pSub->mUnk3E8 = f;

        if ((f32)(f64)f >= lbl_804C3DA8 && !pInner->mUnkA8) {
            pSub->mUnk3E0 = 0;
            fn_80253400(p54);
            fn_802531C8(p54, 0);
            if (fn_80261A90(pSub, lbl_804C3DA8)) {
                pSub->mUnk3E1 = 1;
                pSub->mUnk164.z = lbl_804C3DAC;
                pSub->mUnk164.y = lbl_804C3DAC;
                pSub->mUnk164.x = lbl_804C3DAC;
                ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
                fn_80260314(pSub);
                p54->mUnkE = 1;
                pObj->mUnk250 = 3;
                pObj->mUnk254 = lbl_804C3DAC;
            } else {
                s32 v = pSub->mUnk10C;
                pInner->mUnkA8 = 1;
                pInner->mUnkC0 = v;

                nw4r::math::VEC3 vec2;
                fn_80253060(&vec2, pInner);
                f32 x = vec2.x;
                f32 y = vec2.y;
                f32 z = vec2.z;
                f32 f4 = lbl_804BE760;
                pSub->mUnk3CC.x = x;
                pSub->mUnk3CC.y = y;
                pSub->mUnk3CC.x = x * f4;
                pSub->mUnk3CC.y = y * f4;
                pSub->mUnk3CC.z = z * f4;
                if (pSub->mUnk3CC.y < lbl_804C3DAC) {
                    pSub->mUnk3CC.y = lbl_804C3DAC;
                }

                nw4r::math::VEC3 vec3;
                fn_801BF32C(&vec3, &pSub->mUnk3CC, f31);
                pSub->mUnk3C0 = vec3.x;
                pSub->mUnk3C4 = vec3.y;
                pSub->mUnk3C8 = vec3.z;
                pObj->mUnk250++;
                pObj->mUnk254 = lbl_804C3DAC;
            }
        }
        break;
    }
    case 1: {
        pSub->mUnk3DC += (lbl_804BE68C * f31) *
                             (lbl_804BE680 - pSub->mUnk3DC);
        f32 f4 = lbl_804BE760;
        pSub->mUnk3CC.x *= f4;
        pSub->mUnk3CC.y *= f4;
        pSub->mUnk3CC.z *= f4;

        nw4r::math::VEC3 v;
        fn_801BF32C(&v, &pSub->mUnk3CC, f31);
        pSub->mUnk3C0 += v.x;
        pSub->mUnk3C4 += v.y;
        pSub->mUnk3C8 += v.z;

        if (pObj->mUnk254 >= lbl_804BE758) {
            pObj->mUnk254 = lbl_804C3DAC;
            pObj->mUnk250++;
        }
        break;
    }
    case 2: {
        nw4r::math::VEC3 v;
        fn_8025C0AC(&v, &pSub->mUnk70, &lbl_804A87F4, lbl_804C3DC8);
        pSub->mUnk70.x = v.x;
        pSub->mUnk70.y = v.y;
        pSub->mUnk70.z = v.z;

        if (fn_8026278C(pSub)) {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->mUnk3DC);
        } else {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE680 - pSub->mUnk3DC);
        }

        if (pObj->mUnk254 >= lbl_804BE75C) {
            ((void (*)(RPBsbBattingSubObj*))fn_80260334)(pSub);
            fn_801C48F4(pObj, &pObj->mUnk16C);
        }
        break;
    }
    case 3:
        pSub->mUnk3E1 = 1;
        if (fn_8026278C(pSub)) {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->mUnk3DC);
        }
        if (pObj->mUnk254 >= lbl_804BE764) {
            fn_802531C8(p54, 1);
            pInner->mUnkA9 = 0;
            fn_80261658(pSub);
            pObj->mUnk254 = lbl_804C3DAC;
            pObj->mUnk250++;
        }
        break;
    case 4:
        if (fn_8026278C(pSub)) {
            pSub->mUnk3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->mUnk3DC);
        }
        if (pObj->mUnk254 >= lbl_804BE698) {
            fn_801C48F4(pObj, &pObj->mUnk6C);
        }
        break;
    }

    pObj->mUnk254 += f31;
    pSub->mUnk164.x *= lbl_804BE6B0;
    pSub->mUnk164.z *= lbl_804BE6B0;
}

/**
 * @brief Resets the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_80287080(RPBsbBattingObj* pObj) {
    f32 f = lbl_804C3DAC;
    pObj->mUnk250 = 0;
    pObj->mUnk254 = f;
}

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_80287334(RPBsbBattingObj* pObj) {
    pObj->mUnk250 = 0;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = lbl_804C3DAC;
    pSub->mUnk3E8 = lbl_804C3DAC;
    fn_80262320(pSub);
    pSub->mUnk3D8 = lbl_804BE688;
}

/**
 * @brief Resets the object's field and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_8028791C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = lbl_804C3DAC;
    fn_80260334(pSub, pObj);
}

/**
 * @brief Copies a direction vector chosen by the object's state
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_80285870(nw4r::math::VEC3* pOut, RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    if (pSub->mUnkF5) {
        nw4r::math::VEC3* pVec = &lbl_804A8884;
        if (pSub->mUnk3EC == 1) {
            pVec = &lbl_804A889C;
        }
        pOut->x = pVec->x;
        pOut->y = pVec->y;
        pOut->z = pVec->z;
    } else {
        nw4r::math::VEC3* pVec = &lbl_804A889C;
        if (pSub->mUnk3EC == 1) {
            pVec = &lbl_804A8884;
        }
        pOut->x = pVec->x;
        pOut->y = pVec->y;
        pOut->z = pVec->z;
    }
}

/**
 * @brief Handles the bat state machine and the bat matrix
 *
 * @param pObj Object
 */
extern "C" void fn_80287CC8(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    fn_80261CF0(pSub);

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk3FD) {
            fn_80260ED8(pSub, &lbl_804A886C, 0, lbl_804BE684);
            pObj->mUnk250++;
        }
        break;
    case 1:
        break;
    }

    if (fn_802621B4(pSub, 1)) {
        fn_801C48F4(pObj, &pObj->mUnk12C);
    } else if (lbl_804C3DAC == pSub->mUnk164.y) {
        fn_801C48F4(pObj, &pObj->mUnk6C);
    }
}

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_802877FC(RPBsbBattingObj* pObj) {
    pObj->mUnk250 = 0;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = lbl_804C3DAC;
    pSub->mUnk3E8 = lbl_804C3DAC;
    fn_80262320(pSub);
    pSub->mUnk3D8 = lbl_804BE688;
}

/**
 * @brief Advances the swing charge and applies the swing once it is charged
 *
 * @param pObj Object
 */
extern "C" void fn_80287848(RPBsbBattingObj* pObj) {
    f32 charged = lbl_804BE750;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 f31 = pSub->mUnk118;
    f32 f = pObj->mUnk254;
    f += f31;
    pObj->mUnk254 = f;

    if (f > charged) {
        fn_802631C8(pSub, lbl_804C3DCC, lbl_804C3DA8);
        fn_80260ED8(pSub, &lbl_804A8854, 0, lbl_804BE684);
        fn_802859B8(pObj, &pSub->mUnk1B8, true);
    } else if (f > lbl_804BE74C) {
        f32 charge = pSub->mUnk224 - lbl_804BE754 * f31;
        pSub->mUnk224 = charge;
        if (charge < lbl_804C3DAC) {
            pSub->mUnk224 = lbl_804C3DAC;
        }
    }

    fn_80285A94(pObj, f31);
}

/**
 * @brief Updates the bat charge from the sub-object animation
 *
 * @param pObj Object
 */
extern "C" void fn_80287930(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 f31 = lbl_804C3DD0 - lbl_804C3DD4 * pSub->mpUnk50->VF_0x48();
    f32 f30 = pSub->mUnk118;
    fn_80261CF0(pSub);

    switch (pObj->mUnk250) {
    case 0:
        if (pSub->mUnk3FD) {
            nw4r::math::VEC3 vec;
            fn_80285870(&vec, pObj);
            fn_80260ED8(pSub, &vec, 0, lbl_804BE680);
            pObj->mUnk250++;
        }
        break;
    case 1:
        break;
    }

    pObj->mUnk254 += f30;
    pSub->mUnk164.x *= lbl_804BE69C;
    pSub->mUnk164.z *= lbl_804BE69C;

    s32 local8;
    s32 hit = fn_80265074(pSub->mpUnk234, &local8);
    if (fn_802621B4(pSub, 1)) {
        fn_801C48F4(pObj, &pObj->mUnk14C);
    } else if (hit != 0 && pSub->mUnk114 != local8) {
        fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
        pSub->mUnk164.z = lbl_804C3DAC;
        pSub->mUnk164.y = lbl_804C3DAC;
        pSub->mUnk164.x = lbl_804C3DAC;
        pSub->mUnk1D0.z = lbl_804C3DAC;
        pSub->mUnk1D0.y = lbl_804C3DAC;
        pSub->mUnk1D0.x = lbl_804C3DAC;
        fn_802631C8(pSub, lbl_804C3DCC, lbl_804C3DA8);
        fn_80260ED8(pSub, &lbl_804A8854, 0, lbl_804BE684);
        fn_802859B8(pObj, &pSub->mUnk1B8, true);
    } else if (pObj->mUnk254 > f31) {
        fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
        fn_801C48F4(pObj, &pObj->mUnk6C);
    }
}

/**
 * @brief Rebuilds the bat matrix from the sub-object direction
 *
 * @param pObj Object
 */
extern "C" void fn_80287B1C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = lbl_804C3DAC;
    pObj->mUnk250 = 0;
    fn_80262320(pSub);

    nw4r::math::VEC3 v50;
    fn_801BEC2C(&v50, &pSub->mUnk7C, 0);
    if (lbl_804C3DAC != v50.x || lbl_804C3DAC != v50.y ||
        lbl_804C3DAC != v50.z) {
        PSVECNormalize(v50, v50);
    }

    f32 scale = pSub->mUnk3EC == 1 ? lbl_804C3DA8 : lbl_804C3DA0;
    v50.x *= scale;
    v50.y *= scale;
    v50.z *= scale;

    nw4r::math::VEC3 v44;
    v44.x = v50.x;
    v44.z = v50.z;
    v44.y = lbl_804BE738;
    if (lbl_804C3DAC != v44.x || lbl_804C3DAC != v44.y ||
        lbl_804C3DAC != v44.z) {
        PSVECNormalize(v44, v44);
    }

    fn_80262344(pSub, &v44, lbl_804BE694);

    nw4r::math::VEC3 v38;
    nw4r::math::VEC3 v2c;
    fn_801BF32C(&v2c, &v50, lbl_804BE73C);
    pSub->mUnk164.x = v2c.x;
    pSub->mUnk164.y = v2c.y;
    pSub->mUnk164.z = v2c.z;

    fn_801BEC2C(&v38, &pSub->mUnk7C, 2);

    nw4r::math::VEC3 v20;
    fn_801BF32C(&v20, &v50, lbl_804BE740);

    nw4r::math::VEC3 v14;
    fn_801BF32C(&v14, &v38, lbl_804BE744);

    nw4r::math::VEC3 v8;
    fn_801BF308(&v8, &v20, &v14);

    pSub->mUnk1D0.x = v8.x;
    pSub->mUnk1D0.y = v8.y;
    pSub->mUnk1D0.z = v8.z;
    pSub->mUnk1D0.y = lbl_804BE748;

    pSub->mpSound5C->unk60(0x17, 0);
}

/**
 * @brief Clears the swing state and the bat placement
 *
 * @param pObj Object
 */
extern "C" void fn_80287D90(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    pObj->mUnk254 = lbl_804C3DAC;
    pObj->mUnk250 = 0;

    f32 f = fn_802622A0(pSub);
    pSub->mUnk164.x = lbl_804C3DAC;
    pSub->mUnk164.y = f;
    pSub->mUnk164.z = lbl_804C3DAC;

    fn_80262320(pSub);
    pSub->mpSound5C->unk60(0x16, 0);
}

// TODO(fork): 95.87% registers: the p54/pLeaf locals land in r31/r29 instead of
// retail's r29/r31, and the mpUnk234 index loads are scheduled after the leaf
// flag test; the stack slots now follow retail (dir 0x2C as a block local).
extern "C" void fn_80285A94(RPBsbBattingObj* pObj, f32 f) {
    f32 f30 = f;
    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    RPBsbBattingLeafObj* pLeaf = pSub->mpUnk54->mpUnk8;
    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;

    nw4r::math::VEC3 dirCopy;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 v;
    nw4r::math::VEC3 zero;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 d;
    {
        nw4r::math::VEC3 dir;
        fn_802858F0(&dir, pObj);
        dirCopy = dir;
    }
    fn_801BF1CC(&diff, &pSub->mUnk188, &dirCopy);

    bool shortDir = diff.LenSq() <= lbl_804C3DA4;
    if (shortDir) {
        v.x = v.y = v.z = lbl_804C3DAC;
    } else {
        f32 mag = PSVECMag(diff);
        PSVECNormalize(diff, diff);
        f32 max = pSub->mUnk224 * f30;
        if (mag > max) {
            nw4r::math::VEC3 tmp;
            fn_801BF32C(&tmp, &diff, max);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        } else {
            nw4r::math::VEC3 tmp;
            fn_801BF32C(&tmp, &diff, mag);
            v.x = tmp.x;
            v.y = tmp.y;
            v.z = tmp.z;
        }
    }

    zero.x = lbl_804C3DAC;
    zero.y = lbl_804C3DAC;
    zero.z = lbl_804C3DAC;

    if (pLeaf->mUnkAB == 0 && pSub->mpUnk234->mIndex >= 0 &&
        pSub->mpUnk234->mIndex != pSub->mUnk10C && p54->mUnkE == 0) {
        nw4r::math::VEC3 m;
        fn_8025C0AC(&m, &pSub->mUnk164, &zero, lbl_804C3DB0);
        pSub->mUnk164 = m;
    } else {
        pSub->mUnk164 = v;
    }

    if ((pSub->mUnk3FD && pLeaf->mUnkAB) || p54->mUnkE) {
        fn_80258978(&pos, pSub);
        fn_801BF1CC(&d, &pSub->mUnk188, &pos);
        bool shortDir2 = d.LenSq() <= lbl_804C3DA4;
        if (!shortDir2) {
            PSVECNormalize(d, d);
            fn_80262364(pSub, &d.x, lbl_804BE794);
        }
    }
}
