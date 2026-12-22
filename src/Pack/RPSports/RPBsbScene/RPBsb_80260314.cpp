#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>
#include <nw4r/math/math_types.h>

// Extern Functions
extern "C" void fn_8026EAC8(void* pObj, int arg, f32 value);
extern "C" void fn_8026EA24(void* pObj, int arg, f32 value, f32 value2);
extern "C" void fn_8026E8EC(void* pObj, int arg, f32 value, f32 value2);
extern "C" void fn_801BFD48(void* pObj, u32 arg, u32 arg2);
extern "C" void fn_80253060(void* pOut, void* pSrc);
extern "C" f32 fn_801BEB1C(f32 max);

// Extern Data
extern f32 lbl_804C3660;
extern f32 lbl_804C367C;
extern f32 lbl_804C3664;
extern f32 lbl_804C3668;
extern f32 lbl_804C366C;
extern f32 lbl_804BE12C;
extern f32 lbl_804BE130;
extern f32 lbl_804BE154;
extern f32 lbl_804BE180;

extern "C" f32 fn_802619E0(Unk80260314Obj* pObj) DECOMP_DONT_INLINE;

/**
 * @brief Sets a scale on the object at 0x250 and resets its state
 */
extern "C" void fn_80260314(Unk80260314Obj* pObj) {
    Unk80260314UtlObj* pUtl = pObj->mpUnk250;

    pUtl->mUnk18 = lbl_804BE154;
    pUtl->mUnk14 = 0;
    fn_801BFD48(pUtl, 0x4000, 0);
}

/**
 * @brief Returns the animation speed for the current state
 */
extern "C" f32 fn_802622A0(Unk80260314Obj* pObj) {
    if (pObj->mUnk114 == 1) {
        return lbl_804BE130;
    }

    return lbl_804BE12C;
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622BC(Unk80260314Obj* pObj) {
    fn_8026EA24(pObj->mpUnk48, 5, lbl_804C367C, lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622D0(Unk80260314Obj* pObj) {
    fn_8026E8EC(pObj->mpUnk48, 3, lbl_804C367C, lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622E4(Unk80260314Obj* pObj) {
    fn_8026E8EC(pObj->mpUnk48, 2, lbl_804C367C, lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622F8(Unk80260314Obj* pObj) {
    fn_8026E8EC(pObj->mpUnk48, 0, lbl_804C367C, lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_8026230C(Unk80260314Obj* pObj) {
    fn_8026EA24(pObj->mpUnk48, 0, lbl_804C367C, lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_80262320(Unk80260314Obj* pObj) {
    fn_8026EA24(pObj->mpUnk48, 1, lbl_804C367C, lbl_804C3660);
}

/**
 * @brief Forwards a scale to the object at 0x48
 */
extern "C" void fn_80262334(Unk80260314Obj* pObj) {
    fn_8026EAC8(pObj->mpUnk48, 1, lbl_804C3660);
}

/**
 * @brief Stores a position and a value
 */
extern "C" void fn_80262344(Unk80260314Obj* pObj, const f32* pSrc, f32 value) {
    pObj->mUnk1A0.x = pSrc[0];
    pObj->mUnk1A0.y = pSrc[1];
    pObj->mUnk1A0.z = pSrc[2];
    pObj->mUnk22C = value;
}

/**
 * @brief Stores a position and a value
 */
extern "C" void fn_80262364(Unk80260314Obj* pObj, const f32* pSrc, f32 value) {
    pObj->mUnk194.x = pSrc[0];
    pObj->mUnk194.y = pSrc[1];
    pObj->mUnk194.z = pSrc[2];
    pObj->mUnk228 = value;
}

/**
 * @brief Creates the effect for the current state while the owner is active
 */
extern "C" void fn_8026038C(Unk80260314Obj* pObj, int arg) {
    if (pObj->mUnkF4 == 0) {
        return;
    }

    pObj->mUnk248 = 1;

    if (arg != 0) {
        pObj->mpUnk238->create();
    } else {
        u32 state = pObj->mpUnk64->mUnk0C;

        switch (state) {
        case 1:
        case 2:
        case 3:
        case 4:
            pObj->mpUnk238->create();
            break;
        case 6:
        case 7:
            pObj->mpUnk23C->create();
            break;
        }
    }

    pObj->mUnk24C = pObj->mpUnk64->mUnk0C;
}

/**
 * @brief Fades the two effects at 0x238, 0x23C out and clears the started flag
 */
extern "C" void fn_80260334(Unk80260314Obj* pObj) {
    pObj->mpUnk238->fade();
    pObj->mpUnk23C->fade();
    pObj->mUnk248 = 0;
}

/**
 * @brief Tests whether a scaled value exceeds a random threshold
 */
extern "C" int fn_80261A90(Unk80260314Obj* pObj, f32 value) {
    if (pObj->mpUnk54->mUnk0E != 0) {
        return 0;
    }

    f32 scaled = fn_802619E0(pObj) * value;
    f32 limit = fn_801BEB1C(lbl_804C3664);

    return limit < scaled;
}

/**
 * @brief Updates the model scale from the vector length and current ratio
 */
extern "C" f32 fn_802619E0(Unk80260314Obj* pObj) DECOMP_DONT_INLINE {
    Vec vec;

    fn_80253060(&vec, pObj->mpUnk54->mpUnk08);

    f32 value = PSVECMag(&vec) / lbl_804BE180;

    if (value > lbl_804C3664) {
        value = lbl_804C3664;
    } else if (value < lbl_804C3660) {
        value = lbl_804C3660;
    }

    f32 ratio = pObj->mUnk3DC / pObj->mUnk3D8;

    if (ratio > lbl_804C3664) {
        ratio = lbl_804C3664;
    } else if (ratio < lbl_804C3660) {
        ratio = lbl_804C3660;
    }

    return pObj->mpUnk50->VF_0x44(value, ratio);
}

// ---- retry ----
extern "C" void fn_801BEC2C(Vec* pOut, const void* pMtx, s32 idx);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern u32 lbl_804BE158;
extern u32 lbl_804BF7C8;
extern Vec lbl_804A711C;

extern "C" void fn_8026044C(Unk80260314Obj* pObj) {
    nw4r::math::MTX34 mtx;
    Vec t;
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    Vec v4;

    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BE158, &mtx);

    fn_801BEC2C(&t, &mtx, 3);

    pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BF7C8, &mtx);

    fn_801BEC2C(&v0, &mtx, 0);
    fn_801BEC2C(&v1, &mtx, 1);
    fn_801BEC2C(&v2, &mtx, 2);

    PSVECNormalize(&v0, &v0);
    PSVECNormalize(&v1, &v1);
    PSVECNormalize(&v2, &v2);

    f32 sx = lbl_804A711C.x;
    f32 sy = lbl_804A711C.y;
    f32 sz = lbl_804A711C.z;

    v0.x *= sx;
    v0.y *= sx;
    v0.z *= sx;
    v1.x *= sy;
    v1.y *= sy;
    v1.z *= sy;
    v2.x *= sz;
    v2.y *= sz;
    v2.z *= sz;

    fn_801BF308(&v3, &v0, &v1);
    fn_801BF308(&v4, &v3, &v2);

    t.x += v4.x;
    t.y += v4.y;
    t.z += v4.z;

    pObj->mUnk20C.x = t.x;
    pObj->mUnk20C.y = t.y;
    pObj->mUnk20C.z = t.z;
}

extern "C" void fn_80260CD4(Unk80260314Obj* pObj, f32* pOut) {
    nw4r::math::MTX34 mtx;
    Vec t;
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    Vec v4;

    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BE158, &mtx);

    fn_801BEC2C(&t, &mtx, 3);

    pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)lbl_804BF7C8, &mtx);

    fn_801BEC2C(&v0, &mtx, 0);
    fn_801BEC2C(&v1, &mtx, 1);
    fn_801BEC2C(&v2, &mtx, 2);

    PSVECNormalize(&v0, &v0);
    PSVECNormalize(&v1, &v1);
    PSVECNormalize(&v2, &v2);

    pOut[0] = v0.x;
    pOut[4] = v0.y;
    pOut[8] = v0.z;
    pOut[1] = v1.x;
    pOut[5] = v1.y;
    pOut[9] = v1.z;
    pOut[2] = v2.x;
    pOut[6] = v2.y;
    pOut[10] = v2.z;

    f32 sx = pObj->mUnk3B4;
    v0.x *= sx;
    v0.y *= sx;
    v0.z *= sx;
    f32 sy = pObj->mUnk3B8;
    v1.x *= sy;
    v1.y *= sy;
    v1.z *= sy;
    f32 sz = pObj->mUnk3BC;
    v2.x *= sz;
    v2.y *= sz;
    v2.z *= sz;

    fn_801BF308(&v3, &v0, &v1);
    fn_801BF308(&v4, &v3, &v2);

    t.x += v4.x;
    t.y += v4.y;
    t.z += v4.z;

    pOut[3] = t.x;
    pOut[7] = t.y;
    pOut[11] = t.z;
}

extern Vec lbl_804A717C;
extern f32 lbl_804C366C;

extern "C" void fn_80260A0C(f32* pDst, u8* pSrc) DECOMP_DONT_INLINE {
    *(Vec*)pDst = lbl_804A717C;

    if (pSrc[0xF5] != 0) {
        pDst[2] *= lbl_804C366C;
    }
}

extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);

extern "C" void fn_8025C0AC(Vec* pOut, Vec* pA, Vec* pB, f32 f);

extern "C" int fn_80254B08(void* pModel, u32 arg);
extern "C" void fn_801BEC50(Vec* pOut, const void* pMtx, const Vec* pVec);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pA, f32 scale);

extern u32 lbl_804BE184;
extern f32 lbl_804BE188;
extern f32 lbl_804BE18C;
extern f32 lbl_804C3674;
extern f32 lbl_804C3678;
extern "C" void fn_801BF3E8(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_802548BC(void* pObj, Vec* pVec);

extern f32 lbl_804BE140;
extern f32 lbl_804BE144;
extern f32 lbl_804BE148;
extern f32 lbl_804BE14C;
extern f32 lbl_804BE150;

struct UnkMtx3x4 {
    f32 m[12];
};

extern "C" int fn_80261DA0(Unk80260314Obj* pObj) {
    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    static RPUtlVec3 sVec738C(lbl_804C3660, lbl_804C3664, lbl_804C3660);

    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec e;
    Vec g;
    Vec i;
    Vec j;
    Vec k;
    Vec f;
    Vec h;

    fn_80254AD0(&a, pData);
    fn_80253060(&b, pData);
    fn_80258978(&c, pObj);

    fn_801BF1CC(&d, &pObj->mUnkDC, &c);
    if (lbl_804C3660 != d.x || lbl_804C3660 != d.y || lbl_804C3660 != d.z) {
        PSVECNormalize(&d, &d);
    }

    f32 s = lbl_804BE140;
    d.x *= s;
    d.y *= s;
    d.z *= s;

    PSVECCrossProduct(sVec738C, &d, &e);
    if (lbl_804C3660 != e.x || lbl_804C3660 != e.y || lbl_804C3660 != e.z) {
        PSVECNormalize(&e, &e);
    }

    f32 s2 = lbl_804BE144;
    e.x *= s2;
    e.y *= s2;
    e.z *= s2;

    fn_801BF308(&f, &c, &d);
    fn_801BF308(&g, &f, &e);
    g.y += lbl_804BE148;

    fn_801BF308(&h, &c, &d);
    fn_801BF1CC(&i, &h, &e);
    i.y += lbl_804BE148;

    fn_801BF1CC(&j, &a, &g);
    fn_801BF1CC(&k, &a, &i);

    f32 magJ = PSVECMag(&j);
    f32 magK = PSVECMag(&k);

    if (PSVECMag(&b) > lbl_804BE150) {
        if (magJ < lbl_804BE14C) {
            return 1;
        }
        if (magK < lbl_804BE14C) {
            return 2;
        }
    }

    return 0;
}



extern "C" void fn_80261658(u8* pObj) {
    Vec a4;
    Vec b98;
    Vec c8c;
    Vec d80;
    Vec e74;
    Vec f68;
    Vec g5c;
    Vec h50;
    Vec i44;
    Vec j38;
    Vec k2c;
    Vec l20;
    Vec m14;
    Vec n08;

    fn_801BEC2C(&a4, pObj + 0x25C, lbl_804BE184);

    if (*(u8*)(pObj + 0xF5) != 0) {
        f32 s = lbl_804C366C;
        a4.x *= s;
        a4.y *= s;
        a4.z *= s;
    }

    if (lbl_804C3660 != a4.x || lbl_804C3660 != a4.y ||
        lbl_804C3660 != a4.z) {
        PSVECNormalize(&a4, &a4);
    }

    fn_801BEC2C(&h50, pObj + 0x7C, 0);
    fn_801BEC2C(&i44, pObj + 0x7C, 1);
    fn_801BF308(&b98, &h50, &i44);
    b98.y = lbl_804C3660;

    fn_80258978(&c8c, pObj);
    d80.x = *(f32*)(pObj + 0x268);
    d80.y = *(f32*)(pObj + 0x278);
    d80.z = *(f32*)(pObj + 0x288);
    fn_801BF1CC(&e74, &d80, &c8c);

    fn_801BF3E8(&j38, &e74, &b98);
    e74 = j38;
    if (lbl_804C3660 != j38.x || lbl_804C3660 != j38.y ||
        lbl_804C3660 != j38.z) {
        PSVECNormalize(&e74, &e74);
    }

    fn_801BF32C(&k2c, &e74, lbl_804BE188);

    a4.x += k2c.x;
    a4.y += k2c.y;
    a4.z += k2c.z;

    static RPUtlVec3 sVec73A4(lbl_804C3660, lbl_804C3674, lbl_804C3660);

    a4.x += sVec73A4.x;
    a4.y += sVec73A4.y;
    a4.z += sVec73A4.z;

    f32 len = a4.x * a4.x + a4.y * a4.y + a4.z * a4.z;
    bool flag = len <= lbl_804C3668;
    if (flag) {
        PSVECNormalize(&a4, &a4);
    } else {
        a4.x = lbl_804C3660;
        a4.y = lbl_804C3664;
        a4.z = lbl_804C3660;
    }

    f32* pMtx = (f32*)(*(Unk80260314Model**)(pObj + 0x54))->mpUnk08;

    fn_80253060(&f68, pMtx);
    fn_801BF3E8(&l20, &f68, &a4);
    g5c = l20;
    fn_801BF32C(&m14, &g5c, lbl_804C3678);

    f68.x -= m14.x;
    f68.y -= m14.y;
    f68.z -= m14.z;

    f32 len2 = f68.x * f68.x + f68.y * f68.y + f68.z * f68.z;
    bool flag2 = len2 <= lbl_804C3668;
    if (flag2) {
        PSVECNormalize(&f68, &f68);
        f32 s2 = lbl_804BE18C;
        f68.x *= s2;
        f68.y *= s2;
        f68.z *= s2;
    } else {
        fn_801BF32C(&n08, &a4, lbl_804BE18C);
        f68 = n08;
    }

    pMtx[27] = f68.x;
    pMtx[28] = f68.y;
    pMtx[29] = f68.z;
    fn_802548BC(pMtx, &a4);
}

extern "C" void fn_80261AF4(Unk80260314Obj* pObj, f32 value) {
    Unk80260314Model* pModel = pObj->mpUnk54;

    if (pModel == NULL) {
        return;
    }
    if (pObj->mUnk409 != 0) {
        return;
    }

    Unk80260314ModelData* pData = pModel->mpUnk08;
    if (pData == NULL || fn_80254B08(pData, pObj->mUnk10C) == 0) {
        if (pObj->mUnk3E1 == 0) {
            return;
        }
    }

    Vec a;
    fn_80260A0C((f32*)&a, (u8*)pObj);

    Vec b;
    fn_801BEC50(&b, &pObj->mMtx25C, &a);

    Vec c = b;

    EGG::Matrix34f mtx = pData->mMtx;

    Vec g;
    g.x = mtx._03;
    g.y = mtx._13;
    g.z = mtx._23;

    Vec d;
    fn_801BF1CC(&d, &c, &g);

    Vec e;
    fn_801BF32C(&e, &d, value);

    Vec f;
    fn_801BF308(&f, &g, &e);

    mtx._03 = c.x;
    mtx._13 = c.y;
    mtx._23 = c.z;

    pData->mMtx = mtx;
    pObj->mUnk3E1 = 0;
}

/**
 * @brief Rebuilds the orientation matrix from the animation vectors
 */
extern "C" void fn_802613E0(Unk80260314Obj* pObj, f32 value) {
    Vec v38;
    Vec v2C;
    Vec v20;
    Vec v14;
    Vec v8;

    fn_801BEC2C(&v38, &pObj->mMtx7C, 2);
    fn_801BEC2C(&v2C, &pObj->mMtx7C, 1);

    fn_8025C0AC(&v14, &v38, &pObj->mUnk194, pObj->mUnk228 * value);
    v38 = v14;
    fn_8025C0AC(&v8, &v2C, &pObj->mUnk1A0, pObj->mUnk22C * value);
    v2C = v8;

    f32 len = v38.x * v38.x + v38.y * v38.y + v38.z * v38.z;
    bool flag = len <= lbl_804C3668;
    if (!flag) {
        PSVECNormalize(&v38, &v38);

        len = v2C.x * v2C.x + v2C.y * v2C.y + v2C.z * v2C.z;
        bool flag2 = len <= lbl_804C3668;
        if (!flag2) {
            PSVECNormalize(&v2C, &v2C);
        } else {
            v2C.x = lbl_804C3660;
            v2C.y = lbl_804C3664;
            v2C.z = lbl_804C3660;
        }

        PSVECCrossProduct(&v2C, &v38, &v20);

        len = v20.x * v20.x + v20.y * v20.y + v20.z * v20.z;
        bool flag3 = len <= lbl_804C3668;
        if (!flag3) {
            PSVECNormalize(&v20, &v20);
        } else {
            v20.x = lbl_804C366C;
            v20.y = lbl_804C3660;
            v20.z = lbl_804C3664;
            PSVECNormalize(&v20, &v20);
        }

        PSVECCrossProduct(&v20, &v2C, &v38);

        len = v38.x * v38.x + v38.y * v38.y + v38.z * v38.z;
        bool flag4 = len <= lbl_804C3668;
        if (!flag4) {
            PSVECNormalize(&v38, &v38);
        } else {
            v38.x = lbl_804C366C;
            v38.y = lbl_804C3660;
            v38.z = lbl_804C366C;
            PSVECNormalize(&v38, &v38);
        }

        pObj->mMtx7C._00 = v20.x;
        pObj->mMtx7C._10 = v20.y;
        pObj->mMtx7C._20 = v20.z;
        pObj->mMtx7C._01 = v2C.x;
        pObj->mMtx7C._11 = v2C.y;
        pObj->mMtx7C._21 = v2C.z;
        pObj->mMtx7C._02 = v38.x;
        pObj->mMtx7C._12 = v38.y;
        pObj->mMtx7C._22 = v38.z;
    }
}

extern "C" void fn_80261CF0(Unk80260314Obj* pObj) {
    Vec a;
    Vec b;
    Vec c;
    Vec d;

    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    fn_80258978(&a, pObj);
    a.y = lbl_804C3660;
    fn_80254AD0(&b, pData);
    b.y = lbl_804C3660;
    fn_801BF1CC(&c, &b, &a);
    fn_801BF1CC(&d, &b, &pObj->mUnkDC);

    f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&c,
                                  (const nw4r::math::VEC3*)&d);

    if (dot > lbl_804C3660) {
        pObj->mUnk3FD = 1;
    }
}

// ---- retry ----
extern f32 lbl_804BE17C;

/**
 * @brief Tests whether the model of the object has been hit
 */
extern "C" int fn_802621B4(Unk80260314Obj* pObj, int arg) {
    Vec c;
    Vec e;
    Vec a;
    Vec b;
    Vec d;

    Unk80260314Model* pModel = pObj->mpUnk54;
    Unk80260314ModelData* pData = pModel->mpUnk08;

    if (pModel->mUnk0D == 0) {
        return 0;
    }

    if (arg != 0 && pData->mUnkAD == 0) {
        return 0;
    }

    fn_80260A0C((f32*)&a, (u8*)pObj);
    fn_801BEC50(&b, (u8*)pObj + 0x25C, &a);

    c = b;

    fn_80254AD0(&d, pData);
    fn_801BF1CC(&e, &d, &c);

    if (PSVECMag(&e) < lbl_804BE17C) {
        if (pData->mUnkA9 == 0) {
            pData->mUnkA9 = 1;
            return 1;
        }
    }

    return 0;
}

extern f32 lbl_804BE120;
extern f32 lbl_804BE124;
extern f32 lbl_804BE128;
extern f32 lbl_804BE134;
extern f32 lbl_804BE138;
extern f32 lbl_804BE13C;

/**
 * @brief Tests the model direction against the collision limits
 */
extern "C" int fn_80262010(Unk80260314Obj* pObj) {
    Unk80260314ModelData* pData = pObj->mpUnk54->mpUnk08;

    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec e;
    Vec f;

    fn_80254AD0(&a, pData);
    fn_80253060(&b, pData);
    fn_80258978(&c, pObj);

    fn_801BF1CC(&d, &pObj->mUnkDC, &c);
    if (lbl_804C3660 != d.x || lbl_804C3660 != d.y || lbl_804C3660 != d.z) {
        PSVECNormalize(&d, &d);
    }

    f32 s = lbl_804BE120;
    d.x *= s;
    d.y *= s;
    d.z *= s;

    fn_801BF308(&e, &c, &d);
    e.y += lbl_804BE124;

    fn_801BF1CC(&f, &a, &e);

    f32 magF = PSVECMag(&f);
    f32 magB = PSVECMag(&b);

    if (lbl_804C3660 != b.x || lbl_804C3660 != b.y || lbl_804C3660 != b.z) {
        PSVECNormalize(&b, &b);
    }

    if (magF < lbl_804BE128 && b.y > lbl_804BE134 && b.y < lbl_804BE138 &&
        magB > lbl_804BE13C) {
        return 1;
    }

    return 0;
}

extern "C" void fn_80258BE4(void* pObj, nw4r::math::MTX34* pOut);

struct UnkMtxObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();

    u32 mPad04;              // at 0x4
    nw4r::math::MTX34 mMtx;   // at 0x8
};

struct UnkCharacterModel {
    u8 pad_00[0x40];               // at 0x0
    RPSysKokeshi* mpKokeshi;       // at 0x40
    u8 pad_44[0xBC];           // at 0x44
    u32 mUnk100;               // at 0x100
    u8 pad_104[0xD8];          // at 0x104
    nw4r::math::MTX34 mMtx;     // at 0x1DC
    u8 pad_20C[0x80];          // at 0x20C
    UnkMtxObj* mpUnk28C;       // at 0x28C
    UnkMtxObj* mpUnk290;       // at 0x290
};

/**
 * @brief Rebuilds the model matrix and forwards it to the attached objects
 */
extern "C" void fn_80262384(UnkCharacterModel* pObj) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 mtx2;

    fn_80258BE4(pObj, &mtx);

    RPGrpModel* pModel = pObj->mpKokeshi->GetNigaoeModel();
    nw4r::g3d::ScnObj* pScnObj = pModel->GetScnObj();

    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    pModel->Calc();

    pObj->mMtx._00 = mtx._00;
    pObj->mMtx._01 = mtx._01;
    pObj->mMtx._02 = mtx._02;
    pObj->mMtx._03 = mtx._03;
    pObj->mMtx._10 = mtx._10;
    pObj->mMtx._11 = mtx._11;
    pObj->mMtx._12 = mtx._12;
    pObj->mMtx._13 = mtx._13;
    pObj->mMtx._20 = mtx._20;
    pObj->mMtx._21 = mtx._21;
    pObj->mMtx._22 = mtx._22;
    pObj->mMtx._23 = mtx._23;

    UnkMtxObj* pMtxObj = pObj->mpUnk28C;
    if (pMtxObj != NULL) {
        pMtxObj->mMtx._00 = mtx._00;
        pMtxObj->mMtx._01 = mtx._01;
        pMtxObj->mMtx._02 = mtx._02;
        pMtxObj->mMtx._03 = mtx._03;
        pMtxObj->mMtx._10 = mtx._10;
        pMtxObj->mMtx._11 = mtx._11;
        pMtxObj->mMtx._12 = mtx._12;
        pMtxObj->mMtx._13 = mtx._13;
        pMtxObj->mMtx._20 = mtx._20;
        pMtxObj->mMtx._21 = mtx._21;
        pMtxObj->mMtx._22 = mtx._22;
        pMtxObj->mMtx._23 = mtx._23;
        pObj->mpUnk28C->v4();
    }

    pObj->mpKokeshi->GetBodyModel()->GetWorldMtx((u16)pObj->mUnk100, &mtx2);

    pMtxObj = pObj->mpUnk290;
    if (pMtxObj != NULL) {
        pMtxObj->mMtx._00 = mtx2._00;
        pMtxObj->mMtx._01 = mtx2._01;
        pMtxObj->mMtx._02 = mtx2._02;
        pMtxObj->mMtx._03 = mtx2._03;
        pMtxObj->mMtx._10 = mtx2._10;
        pMtxObj->mMtx._11 = mtx2._11;
        pMtxObj->mMtx._12 = mtx2._12;
        pMtxObj->mMtx._13 = mtx2._13;
        pMtxObj->mMtx._20 = mtx2._20;
        pMtxObj->mMtx._21 = mtx2._21;
        pMtxObj->mMtx._22 = mtx2._22;
        pMtxObj->mMtx._23 = mtx2._23;
        pObj->mpUnk290->v4();
    }
}

// ---- T11740 batch ----
extern "C" void fn_801BEABC(void* pOut, const void* pMtx);
extern "C" void fn_801BEB18(void* pMtx);
extern f32 lbl_804BE19C;
extern f32 lbl_804BE1A0;
extern f32 lbl_804BE1A4;
extern f32 lbl_804BE1A8;
extern f32 lbl_804BE1AC;
extern f32 lbl_804BE1B0;
extern f32 lbl_804BE1B4;
extern nw4r::math::VEC3 lbl_804A7134[];
extern nw4r::math::VEC3 lbl_804A714C[];

/**
 * @brief Builds an orientation frame from a direction vector
 */
extern "C" void fn_802607C4(void* pObj, const Vec* pVec, f32* pOut) {
    (void)pObj;
    Vec v;
    Vec w;
    Vec x;
    Vec y;
    Vec z;

    v.x = pVec->x;
    v.y = pVec->y;
    v.z = pVec->z;

    bool isZero = v.x * v.x + v.y * v.y + v.z * v.z <= 0.00000011920929f;
    if (!isZero) {
        PSVECNormalize(&v, &v);
    } else {
        v.x = 1.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    }

    w.x = v.x;
    w.y = v.y;
    w.z = 0.0f;

    f32 mag = PSVECMag(&w);
    f32 vz = v.z;
    if (mag < lbl_804BE19C && vz > 0.0f) {
        PSVECNormalize(&w, &w);
        fn_801BF32C(&z, &w, lbl_804BE19C);
        v = z;

        f32 t = 1.0f - lbl_804BE19C * lbl_804BE19C;
        f32 s = nw4r::math::FSqrt(t);
        f32 sign = (vz > 0.0f) ? 1.0f : -1.0f;
        v.z = sign * s;
    }

    x.x = 0.0f;
    x.y = 0.0f;
    x.z = 1.0f;
    PSVECCrossProduct(&x, &v, &y);
    PSVECCrossProduct(&v, &y, &x);

    pOut[0] = v.x;
    pOut[4] = v.y;
    pOut[8] = v.z;
    pOut[1] = y.x;
    pOut[5] = y.y;
    pOut[9] = y.z;
    pOut[2] = x.x;
    pOut[6] = x.y;
    pOut[10] = x.z;

    f32 t = (v.z - lbl_804BE1A0) / (lbl_804BE1A4 - lbl_804BE1A0);
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }

    Vec tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = t * (lbl_804BE1AC - lbl_804BE1A8) + lbl_804BE1A8;
    pOut[3] = tmp.x;
    pOut[7] = tmp.y;
    pOut[11] = tmp.z;
}

/**
 * @brief Updates the aim vector and its distance from the bat matrix
 */
extern "C" void fn_80260604(Unk80260314Obj* pObj, const nw4r::math::MTX34* pMtx,
                            const Vec* pPos) {
    nw4r::math::MTX34 mtx;
    Vec v20;
    Vec v14;
    Vec v8;
    f32 mag;
    f32 scale;
    f32 value;

    fn_80254AD0(&v20, pObj->mpUnk54->mpUnk08);
    fn_801BEABC(&mtx, pMtx);
    fn_801BEC50(&v8, &mtx, &v20);

    v14.x = v8.x - pPos->x;
    v14.y = v8.y - pPos->y;
    v14.z = v8.z - pPos->z;

    fn_802607C4(pObj, &v14, pObj->mMtx324[1].a);

    f32 f31 = 0.0f;
    f32 f30 = 1.0f;
    bool isZero = v14.x * v14.x + v14.y * v14.y + v14.z * v14.z <= 0.00000011920929f;
    if (!isZero) {
        mag = PSVECMag(&v14);
        f31 = mag - lbl_804BE1B0;
        if (f31 < 0.0f) {
            f30 = -1.0f;
        }
        scale = f31 / mag;
        v14.x *= scale;
        v14.y *= scale;
        v14.z *= scale;
    }

    if (v14.z > lbl_804BE1B4) {
        scale = lbl_804BE1B4 / v14.z;
        v14.x *= scale;
        v14.y *= scale;
        v14.z *= scale;
    }

    mag = PSVECMag(&v14);
    value = f30 * mag;
    pObj->mUnk3DC = value;
    if (pObj->mUnk3E8 > 0.0f) {
        pObj->mUnk3DC = pObj->mUnk3E8 * (f31 - value) + value;
    } else if (value > pObj->mUnk3D8) {
        pObj->mUnk3DC = pObj->mUnk3D8;
    }
}

/**
 * @brief Resets the swing matrices from the base pose and refreshes the frame
 */
extern "C" void fn_80260ED8(Unk80260314Obj* pObj, const void* pArg, int arg,
                           f32 value) {
    pObj->mUnk3E0 = 0;

    for (s8 i = 0; i < 3; i++) {
        pObj->mMtx294[i] = pObj->mMtx324[i];
    }
    pObj->mUnk3E4 = 0.0f;

    if (pObj->mUnk114 == 2 && arg != 0) {
        pObj->mUnk3B4 = lbl_804A714C[0].x;
        pObj->mUnk3B8 = lbl_804A714C[0].y;
        pObj->mUnk3BC = lbl_804A714C[0].z;
    } else {
        pObj->mUnk3B4 = lbl_804A7134[0].x;
        pObj->mUnk3B8 = lbl_804A7134[0].y;
        pObj->mUnk3BC = lbl_804A7134[0].z;
    }

    fn_801BEB18(pObj->mMtx324[0].a);
    fn_802607C4(pObj, (const Vec*)pArg, pObj->mMtx324[1].a);
    fn_801BEB18(pObj->mMtx324[2].a);

    pObj->mUnk3DC = value;
}

extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut, const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 value);
extern "C" void fn_802588A0(void* pObj, void* pMtx, int value);
extern f32 lbl_804BE198;

/**
 * @brief Advances the swing and rebuilds the three matrices that hang off it
 */
extern "C" void fn_80260A48(Unk80260314Obj* pObj, f32 value) {
    EGG::Matrix34f a;
    EGG::Matrix34f b;
    EGG::Matrix34f c;
    EGG::Matrix34f d;
    EGG::Matrix34f e;
    EGG::Matrix34f f;
    EGG::Matrix34f g;
    EGG::Matrix34f h;
    Vec v;
    Vec offset;

    pObj->mUnk3E4 += lbl_804BE198 * value;
    if (pObj->mUnk3E4 > 1.0f) {
        pObj->mUnk3E4 = 1.0f;
    }

    fn_80260CD4(pObj, a.a);

    fn_801BEFC4(&f, &pObj->mMtx294[0], &pObj->mMtx324[0], pObj->mUnk3E4);
    c = f;
    PSMTXConcat(a.mtx, c.mtx, b.mtx);

    if (pObj->mUnk3E0 != 0) {
        Unk80260314Model* pModel = pObj->mpUnk54;
        if (pModel != NULL && pModel->mUnk0D != 0) {
            v.x = pObj->mMtx324[1]._03;
            v.y = pObj->mMtx324[1]._13;
            v.z = pObj->mMtx324[1]._23;
            fn_80260604(pObj, &b, &v);
        }
    }

    fn_801BEFC4(&g, &pObj->mMtx294[1], &pObj->mMtx324[1], pObj->mUnk3E4);
    d = g;
    PSMTXConcat(b.mtx, d.mtx, b.mtx);

    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.x = pObj->mUnk3DC;
    pObj->mMtx324[2]._03 = offset.x;
    pObj->mMtx324[2]._13 = offset.y;
    pObj->mMtx324[2]._23 = offset.z;

    fn_801BEFC4(&h, &pObj->mMtx294[2], &pObj->mMtx324[2], pObj->mUnk3E4);
    e = h;
    PSMTXConcat(b.mtx, e.mtx, pObj->mMtx25C.mtx);

    fn_802588A0(pObj, &pObj->mMtx25C, 2);

    pObj->mMtx25C._03 += pObj->mUnk3C0;
    pObj->mMtx25C._13 += pObj->mUnk3C4;
    pObj->mMtx25C._23 += pObj->mUnk3C8;
}

extern "C" void fn_8025882C(void* pObj);
extern "C" void fn_802602F8(Vec* pDst, Unk80260314Obj* pObj, int index);
extern Vec lbl_804A71F4;
extern f32 lbl_804BE15C;
extern f32 lbl_804BE160;
extern f32 lbl_804BE164;
extern f32 lbl_804BE168;
extern f32 lbl_804BE16C;
extern f32 lbl_804BE170;
extern f32 lbl_804BE174;
extern f32 lbl_804BE194;

/**
 * @brief Picks the target the aim effect follows from the current state
 */
extern "C" void fn_802610CC(Unk80260314Obj* pObj) {
    Vec v38;
    Vec vB0;
    Vec vA4;
    Vec v98b;
    Vec v8C;
    Vec v98;
    Vec v74;
    Vec v68;
    Vec v5C;
    Vec v50;
    Vec v44;
    Vec v38b;
    Vec v2C;
    Vec v20;
    Vec v14;
    Vec tail;

    v38.x = 0.0f;
    v38.y = 0.0f;
    v38.z = 0.0f;

    fn_80258978(&vB0, pObj);
    fn_801BF1CC(&vA4, &pObj->mUnkDC, &vB0);

    vA4.y = 0.0f;
    if (0.0f != vA4.x || vA4.y != vA4.y || 0.0f != vA4.z) {
        PSVECNormalize(&vA4, &vA4);
    }

    f32 f31 = lbl_804BE194;

    switch (pObj->mUnk3F0) {
    case 0: {
        Unk80260314Model* pModel = pObj->mpUnk54;
        if (pModel != NULL) {
            Unk80260314ModelData* pData = pModel->mpUnk08;
            if (pModel->mUnk0D == 0) {
                break;
            }
            fn_80254AD0(&v98, pData);
            v38.x = v98.x;
            v38.y = v98.y;
            v38.z = v98.z;
        }
        break;
    }
    case 10:
        v38.x = pObj->mUnkE8.x;
        v38.y = pObj->mUnkE8.y;
        v38.z = pObj->mUnkE8.z;
        f31 = lbl_804BE15C;
        break;
    case 20:
        v38.x = pObj->mUnkE8.x;
        v38.y = pObj->mUnkE8.y;
        v38.z = pObj->mUnkE8.z;
        f31 = lbl_804BE160;
        break;
    case 30:
        pObj->mUnk3F0 = pObj->mUnk3F0 + 1;
        pObj->mUnk3F8 = 0.0f;
        // fall through
    case 31: {
        fn_801BF32C(&v74, &vA4, 20.0f);
        fn_801BF308(&v68, &vB0, &v74);
        v38.x = v68.x;
        v38.z = v68.z;
        v38.y = lbl_804BE16C;
        f31 = lbl_804BE164;
        f32 cur = pObj->mUnk3F8 + 1.0f;
        pObj->mUnk3F8 = cur;
        if (cur > lbl_804BE170) {
            fn_8025882C(pObj);
            pObj->mUnk3F0 = pObj->mUnk3F0 + 1;
            pObj->mUnk3F8 = 0.0f;
        }
        break;
    }
    case 32: {
        fn_801BF32C(&v5C, &vA4, 20.0f);
        fn_801BF308(&v50, &vB0, &v5C);
        v98b.x = v50.x;
        v98b.y = lbl_804BE16C;
        v98b.z = v50.z;
        fn_801BF308(&v44, &vA4, &lbl_804A71F4);
        fn_801BF32C(&v38b, &v44, 20.0f);
        fn_801BF308(&v2C, &vB0, &v38b);
        v8C.x = v2C.x;
        v8C.y = v2C.y;
        v8C.z = v2C.z;
        fn_8025C0AC(&v20, &v98b, &v8C, pObj->mUnk3F8 / lbl_804BE174);
        v38.x = v20.x;
        v38.y = v20.y;
        v38.z = v20.z;
        f32 cur = pObj->mUnk3F8 + 1.0f;
        pObj->mUnk3F8 = cur;
        if (cur > lbl_804BE174) {
            pObj->mUnk3F8 = lbl_804BE174;
        }
        f31 = 1.0f;
        break;
    }
    case 40:
        fn_802602F8(&v14, pObj, 1);
        v38.x = v14.x;
        v38.y = v14.y;
        v38.z = v14.z;
        f31 = lbl_804BE168;
        break;
    default:
        break;
    }

    fn_8025C0AC(&tail, (Vec*)&pObj->mUnk148, &v38, f31);
    v38.x = tail.x;
    v38.y = tail.y;
    v38.z = tail.z;
    pObj->mUnk148 = tail.x;
    pObj->mUnk14C = tail.y;
    pObj->mUnk150 = tail.z;
}
