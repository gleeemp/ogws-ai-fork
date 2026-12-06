#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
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

/**
 * @brief Object whose third virtual function is called
 */
class Vtbl10 {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
};

/**
 * @brief Object whose sixteenth virtual function is called
 */
class Vtbl44 {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual f32 vfn15(f32 value, f32 ratio);
};

/**
 * @brief Object reached through the field at 0x54
 */
struct UnkModel {
    u8 pad_00[0x8]; // at 0x0
    void* mpUnk08;  // at 0x8
    u8 pad_0C[0x1]; // at 0xC
    u8 mUnk0D;      // at 0xD
    u8 mUnk0E;      // at 0xE
};

/**
 * @brief Object handled by this unit
 */
struct UnkRPBsb {
    u8 pad_00[0x50];   // at 0x0
    Vtbl44* mpUnk50;   // at 0x50
    UnkModel* mpUnk54; // at 0x54
    u8 pad_58[0x380];  // at 0x58
    f32 mUnk3D8;       // at 0x3D8
    f32 mUnk3DC;       // at 0x3DC
};

extern "C" f32 fn_802619E0(UnkRPBsb* pObj) DECOMP_DONT_INLINE;

/**
 * @brief Sets a scale on the object at 0x250 and resets its state
 */
extern "C" void fn_80260314(void* pObj) {
    u8* pUnk = *(u8**)((u8*)pObj + 0x250);

    *(f32*)(pUnk + 0x18) = lbl_804BE154;
    *(u32*)(pUnk + 0x14) = 0;
    fn_801BFD48(pUnk, 0x4000, 0);
}

/**
 * @brief Returns the animation speed for the current state
 */
extern "C" f32 fn_802622A0(void* pObj) {
    if (*(s32*)((u8*)pObj + 0x114) == 1) {
        return lbl_804BE130;
    }

    return lbl_804BE12C;
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622BC(void* pObj) {
    fn_8026EA24(*(void**)((u8*)pObj + 0x48), 5, lbl_804C367C,
                lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622D0(void* pObj) {
    fn_8026E8EC(*(void**)((u8*)pObj + 0x48), 3, lbl_804C367C,
                lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622E4(void* pObj) {
    fn_8026E8EC(*(void**)((u8*)pObj + 0x48), 2, lbl_804C367C,
                lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_802622F8(void* pObj) {
    fn_8026E8EC(*(void**)((u8*)pObj + 0x48), 0, lbl_804C367C,
                lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_8026230C(void* pObj) {
    fn_8026EA24(*(void**)((u8*)pObj + 0x48), 0, lbl_804C367C,
                lbl_804C3660);
}

/**
 * @brief Forwards a rotation to the object at 0x48
 */
extern "C" void fn_80262320(void* pObj) {
    fn_8026EA24(*(void**)((u8*)pObj + 0x48), 1, lbl_804C367C,
                lbl_804C3660);
}

/**
 * @brief Forwards a scale to the object at 0x48
 */
extern "C" void fn_80262334(void* pObj) {
    fn_8026EAC8(*(void**)((u8*)pObj + 0x48), 1, lbl_804C3660);
}

/**
 * @brief Stores a position and a value
 */
extern "C" void fn_80262344(void* pObj, const f32* pSrc, f32 value) {
    *(f32*)((u8*)pObj + 0x1A0) = pSrc[0];
    *(f32*)((u8*)pObj + 0x1A4) = pSrc[1];
    *(f32*)((u8*)pObj + 0x1A8) = pSrc[2];
    *(f32*)((u8*)pObj + 0x22C) = value;
}

/**
 * @brief Stores a position and a value
 */
extern "C" void fn_80262364(void* pObj, const f32* pSrc, f32 value) {
    *(f32*)((u8*)pObj + 0x194) = pSrc[0];
    *(f32*)((u8*)pObj + 0x198) = pSrc[1];
    *(f32*)((u8*)pObj + 0x19C) = pSrc[2];
    *(f32*)((u8*)pObj + 0x228) = value;
}

/**
 * @brief Updates the sub-objects when the owner is active
 */
extern "C" void fn_8026038C(u8* pObj, int arg) {
    if (*(u8*)(pObj + 0xF4) == 0) {
        return;
    }

    *(u8*)(pObj + 0x248) = 1;

    if (arg != 0) {
        (*(Vtbl10**)(pObj + 0x238))->vfn1();
    } else {
        u32 state = *(u32*)(*(u8**)(pObj + 0x64) + 0xC);

        switch (state) {
        case 1:
        case 2:
        case 3:
        case 4:
            (*(Vtbl10**)(pObj + 0x238))->vfn1();
            break;
        case 6:
        case 7:
            (*(Vtbl10**)(pObj + 0x23C))->vfn1();
            break;
        }
    }

    *(u32*)(pObj + 0x24C) = *(u32*)(*(u8**)(pObj + 0x64) + 0xC);
}

/**
 * @brief Calls the third virtual function of the two objects at 0x238, 0x23C
 */
extern "C" void fn_80260334(u8* pObj) {
    (*(Vtbl10**)(pObj + 0x238))->vfn2();
    (*(Vtbl10**)(pObj + 0x23C))->vfn2();
    *(u8*)(pObj + 0x248) = 0;
}

/**
 * @brief Tests whether a scaled value exceeds a random threshold
 */
extern "C" int fn_80261A90(UnkRPBsb* pObj, f32 value) {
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
extern "C" f32 fn_802619E0(UnkRPBsb* pObj) DECOMP_DONT_INLINE {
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

    return pObj->mpUnk50->vfn15(value, ratio);
}

// ---- retry T1794 ----
extern "C" void fn_801BEC2C(Vec* pOut, const void* pMtx, s32 idx);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern u32 lbl_804BE158;
extern u32 lbl_804BF7C8;
extern Vec lbl_804A711C;

struct Vtbl3C {
    u32 mOffsetToTop;                       // at 0x0
    void* mpRTTI;                          // at 0x4
    void (*vfn0)();                        // at 0x8
    void (*vfn1)();                        // at 0xC
    void (*vfn2)();                        // at 0x10
    void (*vfn3)();                        // at 0x14
    void (*vfn4)();                        // at 0x18
    void (*vfn5)();                        // at 0x1C
    void (*vfn6)();                        // at 0x20
    void (*vfn7)();                        // at 0x24
    void (*vfn8)();                        // at 0x28
    void (*vfn9)();                        // at 0x2C
    void (*vfn10)();                       // at 0x30
    void (*vfn11)();                       // at 0x34
    void (*vfn12)();                       // at 0x38
    void (*vfn13)(void* pThis, u16 id, void* pMtx); // at 0x3C
};

/**
 * @brief Polymorphic part of the object reached at 0xA8, its vtable pointer sits at 0x44
 */
struct UnkA8ObjVtBase {
    u8 pad_00[0x44]; // at 0x0
};

struct UnkA8ObjVt : public UnkA8ObjVtBase {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(u16 id, void* pMtx);
};

struct UnkA8Obj {
    u8 pad_00[0x44];
    Vtbl3C* mpVtbl; // at 0x44
};

struct Unk40Obj {
    u8 pad_00[0xA8];
    UnkA8Obj* mpA8;
};

extern "C" void fn_8026044C(u8* pObj) {
    u8 mtx[0x30];
    Vec t;
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    Vec v4;

    UnkA8Obj* pA8 = ((Unk40Obj*)*(void**)(pObj + 0x40))->mpA8;

    ((UnkA8ObjVt*)pA8)->v13((u16)lbl_804BE158, mtx);

    fn_801BEC2C(&t, mtx, 3);

    pA8 = ((Unk40Obj*)*(void**)(pObj + 0x40))->mpA8;

    ((UnkA8ObjVt*)pA8)->v13((u16)lbl_804BF7C8, mtx);

    fn_801BEC2C(&v0, mtx, 0);
    fn_801BEC2C(&v1, mtx, 1);
    fn_801BEC2C(&v2, mtx, 2);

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

    *(f32*)(pObj + 0x20C) = t.x;
    *(f32*)(pObj + 0x210) = t.y;
    *(f32*)(pObj + 0x214) = t.z;
}

struct UnkRPBsbMatrix {
    u8 pad_00[0x3B4];
    f32 mUnk3B4;
    f32 mUnk3B8;
    f32 mUnk3BC;
};

extern "C" void fn_80260CD4(UnkRPBsbMatrix* pObj, f32* pOut) {
    u8 mtx[0x30];
    Vec t;
    Vec v0;
    Vec v1;
    Vec v2;
    Vec v3;
    Vec v4;

    UnkA8Obj* pA8 = ((Unk40Obj*)*(void**)((u8*)pObj + 0x40))->mpA8;

    ((UnkA8ObjVt*)pA8)->v13((u16)lbl_804BE158, mtx);

    fn_801BEC2C(&t, mtx, 3);

    pA8 = ((Unk40Obj*)*(void**)((u8*)pObj + 0x40))->mpA8;

    ((UnkA8ObjVt*)pA8)->v13((u16)lbl_804BF7C8, mtx);

    fn_801BEC2C(&v0, mtx, 0);
    fn_801BEC2C(&v1, mtx, 1);
    fn_801BEC2C(&v2, mtx, 2);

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

extern s8 lbl_804BF7D0;
extern s8 lbl_804BF7D1;
extern Vec lbl_804A7380;
extern Vec lbl_804A738C;
extern Vec lbl_804A73A4;
extern Vec lbl_804A7398;
extern f32 lbl_804BE140;
extern f32 lbl_804BE144;
extern f32 lbl_804BE148;
extern f32 lbl_804BE14C;
extern f32 lbl_804BE150;
extern "C" void fn_801BEA7C();
extern "C" void __register_global_object(void* pObj, void* pDtor,
                                         void* pNode);

struct UnkMtx3x4 {
    f32 m[12];
};

extern "C" int fn_80261DA0(u8* pObj) {
    UnkModel* pModel = *(UnkModel**)(pObj + 0x54);
    f32* pMtx = (f32*)pModel->mpUnk08;

    if (!lbl_804BF7D0) {
        lbl_804A738C.x = lbl_804C3660;
        lbl_804A738C.y = lbl_804C3664;
        lbl_804A738C.z = lbl_804C3660;
        __register_global_object(&lbl_804A738C, (void*)fn_801BEA7C,
                                 &lbl_804A7380);
        lbl_804BF7D0 = 1;
    }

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

    fn_80254AD0(&a, pMtx);
    fn_80253060(&b, pMtx);
    fn_80258978(&c, pObj);

    fn_801BF1CC(&d, (Vec*)(pObj + 0xDC), &c);
    if (lbl_804C3660 != d.x || lbl_804C3660 != d.y || lbl_804C3660 != d.z) {
        PSVECNormalize(&d, &d);
    }

    f32 s = lbl_804BE140;
    d.x *= s;
    d.y *= s;
    d.z *= s;

    PSVECCrossProduct(&lbl_804A738C, &d, &e);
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

    if (!lbl_804BF7D1) {
        lbl_804A73A4.x = lbl_804C3660;
        lbl_804A73A4.y = lbl_804C3674;
        lbl_804A73A4.z = lbl_804C3660;
        __register_global_object(&lbl_804A73A4, (void*)fn_801BEA7C,
                                 &lbl_804A7398);
        lbl_804BF7D1 = 1;
    }

    a4.x += lbl_804A73A4.x;
    a4.y += lbl_804A73A4.y;
    a4.z += lbl_804A73A4.z;

    f32 len = a4.x * a4.x + a4.y * a4.y + a4.z * a4.z;
    bool flag = len <= lbl_804C3668;
    if (flag) {
        PSVECNormalize(&a4, &a4);
    } else {
        a4.x = lbl_804C3660;
        a4.y = lbl_804C3664;
        a4.z = lbl_804C3660;
    }

    f32* pMtx = (f32*)(*(UnkModel**)(pObj + 0x54))->mpUnk08;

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

extern "C" void fn_80261AF4(u8* pObj, f32 value) {
    UnkModel* pModel = *(UnkModel**)(pObj + 0x54);

    if (pModel == NULL) {
        return;
    }
    if (*(u8*)(pObj + 0x409) != 0) {
        return;
    }

    f32* pMtx = (f32*)pModel->mpUnk08;
    UnkMtx3x4 mtx;
    u32* pMtxDst = (u32*)&mtx;
    if (pMtx != NULL && fn_80254B08(pMtx, *(u32*)(pObj + 0x10C)) != 0) {
    } else if (*(u8*)(pObj + 0x3E1) == 0) {
        return;
    }

    Vec a;
    fn_80260A0C((f32*)&a, pObj);

    Vec b;
    fn_801BEC50(&b, pObj + 0x25C, &a);

    Vec f = b;



    u32* pMtxWords = (u32*)pMtx;
    for (int i = 0; i < 12; i++) {
        pMtxDst[i] = pMtxWords[i];
    }

    Vec g;
    g.x = mtx.m[3];
    g.y = mtx.m[7];
    g.z = mtx.m[11];

    Vec c;
    fn_801BF1CC(&c, &f, &g);

    Vec d;
    fn_801BF32C(&d, &c, value);

    Vec e;
    fn_801BF308(&e, &g, &d);

    f = e;
    mtx.m[3] = f.x;
    mtx.m[7] = f.y;
    mtx.m[11] = f.z;

    pMtx[0] = mtx.m[0];
    pMtx[1] = mtx.m[1];
    pMtx[2] = mtx.m[2];
    pMtx[3] = mtx.m[3];
    pMtx[4] = mtx.m[4];
    pMtx[5] = mtx.m[5];
    pMtx[6] = mtx.m[6];
    pMtx[7] = mtx.m[7];
    pMtx[8] = mtx.m[8];
    pMtx[9] = mtx.m[9];
    pMtx[10] = mtx.m[10];
    pMtx[11] = mtx.m[11];

    *(u8*)(pObj + 0x3E1) = 0;
}

/**
 * @brief Rebuilds the orientation matrix from the animation vectors
 */
extern "C" void fn_802613E0(u8* pObj, f32 value) {
    Vec v38;
    Vec v2C;
    Vec v20;
    Vec v14;
    Vec v8;

    fn_801BEC2C(&v38, pObj + 0x7C, 2);
    fn_801BEC2C(&v2C, pObj + 0x7C, 1);

    fn_8025C0AC(&v14, &v38, (Vec*)(pObj + 0x194),
                *(f32*)(pObj + 0x228) * value);
    v38 = v14;
    fn_8025C0AC(&v8, &v2C, (Vec*)(pObj + 0x1A0), *(f32*)(pObj + 0x22C) * value);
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

        *(f32*)(pObj + 0x7C) = v20.x;
        *(f32*)(pObj + 0x8C) = v20.y;
        *(f32*)(pObj + 0x9C) = v20.z;
        *(f32*)(pObj + 0x80) = v2C.x;
        *(f32*)(pObj + 0x90) = v2C.y;
        *(f32*)(pObj + 0xA0) = v2C.z;
        *(f32*)(pObj + 0x84) = v38.x;
        *(f32*)(pObj + 0x94) = v38.y;
        *(f32*)(pObj + 0xA4) = v38.z;
    }
}

extern "C" void fn_80261CF0(UnkRPBsbMatrix* pObj) {
    Vec a;
    Vec b;
    Vec c;
    Vec d;

    UnkModel* pModel = *(UnkModel**)((u8*)pObj + 0x54);
    void* pSrc = pModel->mpUnk08;

    fn_80258978(&a, pObj);
    a.y = lbl_804C3660;
    fn_80254AD0(&b, pSrc);
    b.y = lbl_804C3660;
    fn_801BF1CC(&c, &b, &a);
    fn_801BF1CC(&d, &b, (Vec*)((u8*)pObj + 0xDC));

    f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&c,
                                  (const nw4r::math::VEC3*)&d);

    if (dot > lbl_804C3660) {
        *((u8*)pObj + 0x3FD) = 1;
    }
}

// ---- retry T2338 ----
extern f32 lbl_804BE17C;

/**
 * @brief Tests whether the model of the object has been hit
 */
extern "C" int fn_802621B4(UnkRPBsb* pObj, int arg) {
    Vec c;
    Vec e;
    Vec a;
    Vec b;
    Vec d;

    UnkModel* pModel = pObj->mpUnk54;
    void* pModelData = pModel->mpUnk08;

    if (pModel->mUnk0D == 0) {
        return 0;
    }

    if (arg != 0 && *(u8*)((u8*)pModelData + 0xAD) == 0) {
        return 0;
    }

    fn_80260A0C((f32*)&a, (u8*)pObj);
    fn_801BEC50(&b, (u8*)pObj + 0x25C, &a);

    c = b;

    fn_80254AD0(&d, pModelData);
    fn_801BF1CC(&e, &d, &c);

    if (PSVECMag(&e) < lbl_804BE17C) {
        if (*(u8*)((u8*)pModelData + 0xA9) == 0) {
            *(u8*)((u8*)pModelData + 0xA9) = 1;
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
extern "C" int fn_80262010(u8* pObj) {
    UnkModel* pModel = *(UnkModel**)(pObj + 0x54);
    f32* pMtx = (f32*)pModel->mpUnk08;

    Vec a;
    Vec b;
    Vec c;
    Vec d;
    Vec e;
    Vec f;

    fn_80254AD0(&a, pMtx);
    fn_80253060(&b, pMtx);
    fn_80258978(&c, pObj);

    fn_801BF1CC(&d, (Vec*)(pObj + 0xDC), &c);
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

struct UnkModelHolder {
    u8 pad_00[0x40];         // at 0x0
    void* mpUnk40;           // at 0x40
    u8 pad_44[0x60];         // at 0x44
    RPGrpModel* mpModel;     // at 0xA4
    UnkA8Obj* mpA8;          // at 0xA8
};

struct UnkCharacterModel {
    u8 pad_00[0x40];           // at 0x0
    UnkModelHolder* mpHolder;  // at 0x40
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

    RPGrpModel* pModel = pObj->mpHolder->mpModel;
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

    ((UnkA8ObjVt*)pObj->mpHolder->mpA8)
        ->v13((u16)pObj->mUnk100, &mtx2);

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
