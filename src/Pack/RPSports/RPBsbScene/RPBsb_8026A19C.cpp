#include <Pack/RPSports/RPBsbScene.h>

struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

typedef f32 Mtx34[3][4];

// Extern Functions
extern "C" void fn_801BF1CC(Vec3* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_801BF32C(Vec3* pOut, Vec3* pIn, f32 scale);
extern "C" void fn_801BEB00(Mtx34 pMtx, f32 rx, f32 ry, f32 rz);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_801BEB18(Mtx34 pMtx);
extern "C" void fn_801BEC50(Vec3* pOut, Mtx34 pMtx, Vec3* pVec);

// Extern Data
extern f32 lbl_804C3720;
extern f32 lbl_804C3724;
extern f32 lbl_804C3728;
extern f32 lbl_804C372C;
extern f32 lbl_804C3730;
extern f32 lbl_804A7584[3];
extern f32 lbl_804A759C[3];
extern u8 lbl_804A74E8[];
extern f32 lbl_804BE264;
extern f32 lbl_804BE268;
extern f32 lbl_804BE26C;
extern f32 lbl_804BE270;
extern f32 lbl_804BE27C;
extern f32 lbl_804BE280;
extern f32 lbl_804BE284;

extern "C" void fn_8026A19C(void* pOut, void*, u8* pIn, f32) {
    Vec3 off;
    Vec3 v;
    Vec3 axis;
    Vec3 tmp;
    Vec3 out;
    f32 scale = lbl_804C3720;
    u8 mirror = pIn[0xD];

    off = *(Vec3*)lbl_804A7584;
    off.x = lbl_804C3724;
    off.y = lbl_804C3724;
    off.z = lbl_804C3724;
    v = *(Vec3*)lbl_804A7584;
    v.y = lbl_804C3724;
    if (pIn[0xE]) {
        fn_801BF1CC(&tmp, (Vec3*)lbl_804A759C, (Vec3*)lbl_804A7584);
        off = tmp;
    }
    v.x += off.x;
    v.y += off.y;
    v.z += off.z;
    PSVECNormalize((Vec*)&v, (Vec*)&v);
    axis.x = lbl_804C3728;
    axis.y = lbl_804C3724;
    axis.z = lbl_804C372C;
    if (mirror != 0) {
        f32 t = v.x;
        v.x = v.z;
        axis.y = axis.y * lbl_804C3730;
        v.z = t;
    }
    f32 negOne = lbl_804C3730;
    f32 zero = lbl_804C3724;
    *(f32*)((u8*)pOut + 0x08) = zero;
    *(f32*)((u8*)pOut + 0x3C) = negOne;
    *(f32*)((u8*)pOut + 0x04) = zero;
    *(f32*)((u8*)pOut + 0x00) = zero;
    *(f32*)((u8*)pOut + 0x14) = zero;
    *(f32*)((u8*)pOut + 0x10) = zero;
    *(f32*)((u8*)pOut + 0x0C) = zero;
    *(f32*)((u8*)pOut + 0x20) = zero;
    *(f32*)((u8*)pOut + 0x1C) = zero;
    *(f32*)((u8*)pOut + 0x18) = zero;
    *(f32*)((u8*)pOut + 0x2C) = zero;
    *(f32*)((u8*)pOut + 0x28) = zero;
    *(f32*)((u8*)pOut + 0x24) = zero;
    *(f32*)((u8*)pOut + 0x38) = zero;
    *(f32*)((u8*)pOut + 0x34) = zero;
    *(f32*)((u8*)pOut + 0x30) = zero;
    fn_801BF32C(&out, &v, scale);
    *(f32*)((u8*)pOut + 0x00) = out.x;
    *(f32*)((u8*)pOut + 0x04) = out.y;
    *(f32*)((u8*)pOut + 0x08) = out.z;
    *(f32*)((u8*)pOut + 0x0C) = axis.x;
    *(f32*)((u8*)pOut + 0x10) = axis.y;
    *(f32*)((u8*)pOut + 0x14) = axis.z;
}

extern "C" void fn_8026A7CC(void* pOut, void*, u8* pIn) {
    Mtx34 mtx;
    Vec3 dir;
    Vec3 axis;
    Vec3 jit;
    Vec3 tmp;
    Vec3 out;
    f32 f31 = lbl_804BE268 * *(f32*)pIn + lbl_804BE264;
    u8 rot = pIn[0xC];
    u8 mirror = pIn[0xD];
    u8 flag = pIn[0xE];

    dir.x = ((Vec3*)(flag ? (lbl_804A74E8 + 0xB4) : (lbl_804A74E8 + 0x9C)))->x;
    dir.y = ((Vec3*)(flag ? (lbl_804A74E8 + 0xB4) : (lbl_804A74E8 + 0x9C)))->y;
    dir.z = ((Vec3*)(flag ? (lbl_804A74E8 + 0xB4) : (lbl_804A74E8 + 0x9C)))->z;
    dir.y = dir.y - lbl_804BE26C * *(f32*)pIn;
    axis = *(Vec3*)(lbl_804A74E8 + 0xE4);
    if (mirror != 0) {
        f32 t = dir.x;
        dir.x = dir.z;
        axis.y = axis.y * lbl_804C3730;
        dir.z = t;
    }
    fn_801BEB18(mtx);
    if (rot != 0) {
        fn_801BEB00(mtx, 0.0f, -lbl_804BE270, 0.0f);
    } else {
        fn_801BEB00(mtx, 0.0f, lbl_804BE270, 0.0f);
    }
    fn_801BEC50(&tmp, mtx, &dir);
    dir = tmp;
    jit.x = 0.0f;
    jit.y = 0.0f;
    jit.z = 0.0f;
    jit.x = fn_801BEB1C(lbl_804BE27C) - 0.5f * lbl_804BE27C;
    jit.y = fn_801BEB1C(lbl_804BE280) - 0.5f * lbl_804BE280;
    jit.z = fn_801BEB1C(lbl_804BE284) - 0.5f * lbl_804BE284;
    dir.x -= jit.x;
    dir.y -= jit.y;
    dir.z -= jit.z;
    f32 negOne = lbl_804C3730;
    f32 zero = lbl_804C3724;
    *(f32*)((u8*)pOut + 0x08) = zero;
    *(f32*)((u8*)pOut + 0x3C) = negOne;
    *(f32*)((u8*)pOut + 0x04) = zero;
    *(f32*)((u8*)pOut + 0x00) = zero;
    *(f32*)((u8*)pOut + 0x14) = zero;
    *(f32*)((u8*)pOut + 0x10) = zero;
    *(f32*)((u8*)pOut + 0x0C) = zero;
    *(f32*)((u8*)pOut + 0x20) = zero;
    *(f32*)((u8*)pOut + 0x1C) = zero;
    *(f32*)((u8*)pOut + 0x18) = zero;
    *(f32*)((u8*)pOut + 0x2C) = zero;
    *(f32*)((u8*)pOut + 0x28) = zero;
    *(f32*)((u8*)pOut + 0x24) = zero;
    *(f32*)((u8*)pOut + 0x38) = zero;
    *(f32*)((u8*)pOut + 0x34) = zero;
    *(f32*)((u8*)pOut + 0x30) = zero;
    fn_801BF32C(&out, &dir, f31);
    *(f32*)((u8*)pOut + 0x00) = out.x;
    *(f32*)((u8*)pOut + 0x04) = out.y;
    *(f32*)((u8*)pOut + 0x08) = out.z;
    *(f32*)((u8*)pOut + 0x0C) = axis.x;
    *(f32*)((u8*)pOut + 0x10) = axis.y;
    *(f32*)((u8*)pOut + 0x14) = axis.z;
}

extern "C" void fn_8025C0AC(Vec3* pOut, void* pA, void* pB, f32 f);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pChain);
extern "C" void fn_801BEA7C(void* pObj);
extern s32 lbl_804BF7F4;
extern f32 lbl_804BE2E4;
extern f32 lbl_804BE2E8;
extern f32 lbl_804BE2EC;
extern f32 lbl_804BE274;
extern f32 lbl_804C3734;
extern f32 lbl_804C3738;
extern f32 lbl_804C373C;
extern f32 lbl_804C3740;
extern f32 lbl_804C3744;
extern f32 lbl_804C3748;
extern f32 lbl_804C374C;
extern f32 lbl_804C3750;
extern f32 lbl_804C3754;
extern f32 lbl_804C3758;
extern u8 lbl_803C5E58[];

extern "C" void fn_8026A350(void* pOut, void*, u8* pIn) {
    Mtx34 mtx;
    Vec3 dir;
    Vec3 axis;
    Vec3 jit;
    Vec3 tmp2;
    Vec3 tmp;
    Vec3 out;
    f32 f31 = *(f32*)pIn;
    s32 idx = *(s32*)(pIn + 0x4);
    s32 ang = *(s32*)(pIn + 0x8);
    u8 mirror = pIn[0xD];
    u8 flag = pIn[0xE];

    if (lbl_804BF7F4 == 0) {
        f32* p = (f32*)(lbl_804A74E8 + 0x2D0);

        p[0] = lbl_804C3734;
        p[1] = lbl_804C3724;
        p[2] = lbl_804C3730;
        __register_global_object(p, (void*)fn_801BEA7C, lbl_804A74E8 + 0x270);
        p[3] = lbl_804C3738;
        p[4] = lbl_804C3724;
        p[5] = lbl_804C373C;
        __register_global_object(p + 3, (void*)fn_801BEA7C, lbl_804A74E8 + 0x27C);
        p[6] = lbl_804C3740;
        p[7] = lbl_804C3724;
        p[8] = lbl_804C3744;
        __register_global_object(p + 6, (void*)fn_801BEA7C, lbl_804A74E8 + 0x288);
        p[9] = lbl_804C3740;
        p[10] = lbl_804C3724;
        p[11] = lbl_804C3744;
        __register_global_object(p + 9, (void*)fn_801BEA7C, lbl_804A74E8 + 0x294);
        p[12] = lbl_804C3734;
        p[13] = lbl_804C3748;
        p[14] = lbl_804C3730;
        __register_global_object(p + 12, (void*)fn_801BEA7C, lbl_804A74E8 + 0x2A0);
        p[15] = lbl_804C3734;
        p[16] = lbl_804C3734;
        p[17] = lbl_804C3730;
        __register_global_object(p + 15, (void*)fn_801BEA7C, lbl_804A74E8 + 0x2AC);
        p[18] = lbl_804C3734;
        p[19] = lbl_804C374C;
        p[20] = lbl_804C3730;
        __register_global_object(p + 18, (void*)fn_801BEA7C, lbl_804A74E8 + 0x2B8);
        p[21] = lbl_804C3734;
        p[22] = lbl_804C3730;
        p[23] = lbl_804C3730;
        __register_global_object(p + 21, (void*)fn_801BEA7C, lbl_804A74E8 + 0x2C4);
        lbl_804BF7F4 = 1;
    }

    f32 t0 = (f31 * (lbl_804A74E8[0x94] - lbl_804A74E8[0x90]) + lbl_804A74E8[0x90]);
    f32 t1 = (f31 * (lbl_804A74E8[0xE4] - lbl_804A74E8[0xE0]) + lbl_804A74E8[0xE0]);
    dir.x = *(f32*)(lbl_804A74E8 + 0x9C);
    dir.y = t1;
    dir.z = *(f32*)(lbl_804A74E8 + 0xA4);
    axis = *(Vec3*)(lbl_804A74E8 + 0x9C);
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    if (flag != 0) {
        fn_801BF1CC(&tmp2, (Vec3*)(lbl_804A74E8 + 0xB4), (Vec3*)(lbl_804A74E8 + 0x9C));
        tmp = tmp2;
    }
    dir.x += tmp.x;
    dir.y += tmp.y;
    dir.z += tmp.z;
    PSVECNormalize((Vec*)&dir, (Vec*)&dir);
    if (mirror != 0) {
        if (ang == 0) {
            ang = 2;
        } else if (ang == 2) {
            ang = 0;
        }
    }
    f32 f29 = *(f32*)(lbl_803C5E58 + 0xB0 + idx * 0xC + ang * 4);
    fn_801BEB18(mtx);
    fn_801BEB00(mtx, 0.0f, f29, 0.0f);
    fn_801BEC50(&tmp2, mtx, &dir);
    dir = tmp2;
    fn_8025C0AC(&tmp, (void*)(lbl_804A74E8 + 0x2D0 + idx * 0x18),
                (void*)(lbl_804A74E8 + 0x2D0 + idx * 0x18 + 0xC), f31);
    axis.x = tmp.x;
    axis.y = tmp.y;
    axis.z = tmp.z;
    if (mirror != 0) {
        f32 t = dir.x;
        dir.x = dir.z;
        axis.y = axis.y * lbl_804C3730;
        dir.z = t;
    }
    jit.x = 0.0f;
    jit.y = 0.0f;
    jit.z = 0.0f;
    jit.x = fn_801BEB1C(lbl_804BE2E4) - 0.5f * lbl_804BE2E4;
    jit.y = fn_801BEB1C(lbl_804BE2E8) - 0.5f * lbl_804BE2E8;
    jit.z = fn_801BEB1C(lbl_804BE2EC) - 0.5f * lbl_804BE2EC;
    dir.x -= jit.x;
    dir.y -= jit.y;
    dir.z -= jit.z;
    f32 negOne = lbl_804C3730;
    f32 zero = lbl_804C3724;
    *(f32*)((u8*)pOut + 0x08) = zero;
    *(f32*)((u8*)pOut + 0x3C) = negOne;
    *(f32*)((u8*)pOut + 0x04) = zero;
    *(f32*)((u8*)pOut + 0x00) = zero;
    *(f32*)((u8*)pOut + 0x14) = zero;
    *(f32*)((u8*)pOut + 0x10) = zero;
    *(f32*)((u8*)pOut + 0x0C) = zero;
    *(f32*)((u8*)pOut + 0x20) = zero;
    *(f32*)((u8*)pOut + 0x1C) = zero;
    *(f32*)((u8*)pOut + 0x18) = zero;
    *(f32*)((u8*)pOut + 0x2C) = zero;
    *(f32*)((u8*)pOut + 0x28) = zero;
    *(f32*)((u8*)pOut + 0x24) = zero;
    *(f32*)((u8*)pOut + 0x38) = zero;
    *(f32*)((u8*)pOut + 0x34) = zero;
    *(f32*)((u8*)pOut + 0x30) = zero;
    f32 t = t0;
    fn_801BF32C(&out, &dir, t);
    *(f32*)((u8*)pOut + 0x00) = out.x;
    *(f32*)((u8*)pOut + 0x04) = out.y;
    *(f32*)((u8*)pOut + 0x08) = out.z;
    *(f32*)((u8*)pOut + 0x0C) = axis.x;
    *(f32*)((u8*)pOut + 0x10) = axis.y;
    *(f32*)((u8*)pOut + 0x14) = axis.z;
}

extern "C" void fn_8026C1B4(void* pObj, void* pArg);
extern "C" void fn_8026C0B4(void* pObj, void* pArg);
extern "C" void fn_8026C3A0(void* pObj, void* pArg);
extern "C" void fn_80253EB4(void* pObj);
extern "C" void fn_80253BBC(void* pObj);
extern "C" void fn_80253D34(void* pObj, void* pArg);
extern "C" void fn_802699BC(void* pObj, u8 arg);
extern u32 lbl_8038CDE8[];

struct BigAA3C {
    f32 m[16]; // at 0x0
    u32 m40;   // at 0x40
};

class UnkAA3CInner {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
};

class UnkAA3C {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual BigAA3C v50(void* pArg);
    virtual void v54();
    virtual void v58();
    virtual void v5C(void* pArg);
};

struct BigA0 {
    u32 w[40];
};

extern "C" void fn_8026AA3C(void* pObj) {
    u8* pSelf = (u8*)pObj;
    UnkAA3CInner* pInner = *(UnkAA3CInner**)(pSelf + 0x14);
    BigAA3C big;
    u32 arr[40];
    f32 f31;
    f32 f30;
    f32 f4;
    f32 f5;
    s32 i;
    s32 j;

    if (pInner == NULL) {
        return;
    }
    switch (*(s32*)(pSelf + 0x2C)) {
    case 1:
        ((UnkAA3C*)pObj)->v5C((void*)(pSelf + 0x18));
        if (true) {
            f32 value;
            f32 f0;

            fn_8026C1B4(pObj, pSelf + 0x18);
            value = *(f32*)(*(u32*)(pSelf + 0x4) + 0x18);
            f31 = value;
            if (f31 > lbl_804C3734) {
                f31 = lbl_804C3734;
            } else if (f31 < lbl_804C3724) {
                f31 = lbl_804C3724;
            }
            f30 = lbl_804C3724;
            f4 = f30 + fn_801BEB1C(f31 * lbl_804BE274);
            f0 = lbl_804C3734;
            if (*(s32*)(pSelf + 0x1C) == 1) {
                *(BigA0*)arr = *(BigA0*)lbl_8038CDE8;
                f32 x = lbl_804C3754 * f31;
                i = (s32)x;
                j = i;
                f5 = lbl_804C3724;
                if (i < 4) {
                    j = i + 1;
                    f5 = x - (f32)i;
                }
                f32 f3 = *(f32*)&arr[15 + i];
                f32 f2 = *(f32*)&arr[15 + j];
                f0 = lbl_804C3758 * (f5 * (f2 - f3) + f3) + lbl_804C3734;
            }
            f4 = f4 * f0;
            *(f32*)(pSelf + 0x18) = f4;
            fn_8026C0B4(pObj, pSelf + 0x18);
            fn_8026C3A0(pObj, pSelf + 0x18);
        }
        big = ((UnkAA3C*)pObj)->v50((void*)(pSelf + 0x18));
        ((UnkAA3CInner*)pInner)->v14();
        fn_80253EB4(pInner);
        fn_80253BBC(pInner);
        fn_80253D34(pInner, &big);
        *(u32*)(*(u32*)(pSelf + 0x8) + 0x54) = (u32)pInner;
        fn_802699BC(*(void**)(pSelf + 0x8), *(u8*)(pSelf + 0x26));
        *(s32*)(pSelf + 0x74) = *(s32*)(pSelf + 0x74) + 1;
        *(s32*)(pSelf + 0x14) = 0;
        *(f32*)(pSelf + 0x40) = lbl_804C3724;
        *(s32*)(pSelf + 0x2C) = 0;
        break;
    }
}

extern "C" s32 fn_8026B250(s32, int, int); /* static */


extern "C" void fn_8026B790(u8 *arg0, s32 arg1) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    (*(f32 *)((u8*)(arg0) + (0))) = 0.0f;
    (*(s32 *)((u8*)(arg0) + (4))) = 0;
    (*(s32 *)((u8*)(arg0) + (8))) = 1;
    (*(s8 *)((u8*)(arg0) + (0xC))) = 0;
    (*(s8 *)((u8*)(arg0) + (0xD))) = 0;
    (*(s8 *)((u8*)(arg0) + (0xE))) = 0;
    (*(f32 *)((u8*)(arg0) + (0x10))) = 0.0f;
    temp_r3 = fn_8026B250(arg1, 0, 3);
    switch (temp_r3) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        (*(s32 *)((u8*)(arg0) + (8))) = 2;
        break;
    case 1:                                         /* switch 1 */
        (*(s32 *)((u8*)(arg0) + (8))) = 1;
        break;
    case 2:                                         /* switch 1 */
        (*(s32 *)((u8*)(arg0) + (8))) = 0;
        break;
    }
    temp_r3_2 = fn_8026B250(arg1, 3, 3);
    switch (temp_r3_2) {                            /* switch 2; irregular */
    case 3:                                         /* switch 2 */
        (*(f32 *)((u8*)(arg0) + (0))) = 0.0f;
        break;
    case 4:                                         /* switch 2 */
        (*(f32 *)((u8*)(arg0) + (0))) = 0.5f;
        break;
    case 5:                                         /* switch 2 */
        (*(f32 *)((u8*)(arg0) + (0))) = 1.0f;
        break;
    }
    temp_r3_3 = fn_8026B250(arg1, 6, 4);
    switch (temp_r3_3) {                            /* switch 3; irregular */
    case 6:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 0;
        return;
    case 7:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 1;
        return;
    case 8:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 2;
        return;
    case 9:                                         /* switch 3 */
        (*(s32 *)((u8*)(arg0) + (4))) = 3;
        return;
    }
}
struct BsbAnimSrc {
    u8 pad_00[0x18]; // at 0x0
    f32 weight;      // at 0x18
};

struct BsbBA9CSub {
    u8 pad_00[0x180]; // at 0x0
    s32 field_0x180;  // at 0x180
};

struct BsbBA9CObj {
    u8 pad_00[0x4];       // at 0x0
    BsbAnimSrc* pAnim;    // at 0x4
    u8 pad_08[0x2C];      // at 0x8
    s32 field_0x34;       // at 0x34
    u8 pad_38[0xC];       // at 0x38
    BsbBA9CSub* field_44; // at 0x44
    u8 pad_48[0x30];      // at 0x48
    s32 field_0x78;       // at 0x78
    u8 pad_7C[0x8];       // at 0x7C
    f32 field_0x84;       // at 0x84
};

struct BsbProbTable {
    f32 p[5];
};

extern "C" s32 fn_802656BC(s32 handle, s32 idx);
extern "C" s32 fn_8026BA00(void* p);
extern "C" s32 fn_801BEBC0(s32 idx);
extern BsbProbTable lbl_8038CE88;
extern f32 lbl_804BE248;
extern f32 lbl_804BE24C;
extern f32 lbl_804BE254;

extern "C" void fn_8026BA9C(BsbBA9CObj* pObj, s32 arg1) {
    f32 probs[5];
    f32 f31 = pObj->pAnim->weight;

    if (f31 > 1.0f) {
        f31 = 1.0f;
    } else if (f31 < 0.0f) {
        f31 = 0.0f;
    }
    f32 f4 = pObj->pAnim->weight;
    if (f4 > 1.0f) {
        f4 = 1.0f;
    } else if (f4 < 0.0f) {
        f4 = 0.0f;
    }
    f32 f30 = 1.0f - ((f32)pObj->field_0x78 / ((40.0f * f4) + 20.0f));
    if (f30 > 1.0f) {
        f30 = 1.0f;
    } else if (f30 < 0.0f) {
        f30 = 0.0f;
    }

    s32 sub = pObj->field_44->field_0x180;
    s32 diff = fn_802656BC(sub, pObj->field_0x34) - fn_802656BC(sub, pObj->field_0x34 ^ 1);
    if (diff < 0) {
        diff = 0;
    } else if (diff > 4) {
        diff = 4;
    }

    *(BsbProbTable*)probs = lbl_8038CE88;

    f32 f29 = probs[diff];
    f29 += fn_801BEB1C(lbl_804BE254);
    if (f29 > 1.0f) {
        f29 = 1.0f;
    } else if (f29 < 0.0f) {
        f29 = 0.0f;
    }

    if (arg1 != 0) {
        f29 += -((f31 * f30) - 1.0f);
        if (f29 > 1.0f) {
            f29 = 1.0f;
        } else if (f29 < 0.0f) {
            f29 = 0.0f;
        }
    }

    f32 x = fn_801BEBC0(2) == 0 ? lbl_804BE24C * f29 : lbl_804BE248 * f29;

    if (fn_8026BA00(pObj) != 0) {
        x *= 0.5f;
    }

    pObj->field_0x84 = x;
}

// Forward declarations
class BsbBCDCSub;

struct BsbBCDCObj {
    u8 pad_00[0x44];      // at 0x0
    void* field_44;       // at 0x44
    BsbBCDCSub* field_48; // at 0x48
};

class BsbBCDCSub {
public:
    virtual void v08();       // at 0x8
    virtual void v0C();       // at 0xC
    virtual void v10();       // at 0x10
    virtual void v14();       // at 0x14
    virtual void v18(f32 f);  // at 0x18

    u8 pad_04[4];   // at 0x4
    void* field_08; // at 0x8
};

extern "C" s32 fn_802685B0(void* pObj, void* pArg);
extern "C" void fn_80254AD0(Vec3* pOut, void* pSrc);
extern s32 lbl_804BE2D8;
extern f32 lbl_804BE2DC;
extern f32 lbl_804BE2E0;

extern "C" s32 fn_8026BCDC(BsbBCDCObj* pObj) {
    void* pAnim = pObj->field_48->field_08;
    BsbBCDCSub* pSub = pObj->field_48;
    void* pOther = pObj->field_44;
    s32 i = 0;

    while (i < lbl_804BE2D8) {
        pSub->v18(lbl_804BE2DC);
        if (fn_802685B0(pOther, pSub) != 0) {
            return 1;
        }
        Vec3 v[2];
        fn_80254AD0(&v[0], pAnim);
        v[1] = v[0];
        if (v[1].x + v[1].z < 2.0f * lbl_804BE2E0) {
            return 0;
        }
        i++;
    }
    return 0;
}

struct BsbBDC8Arg2 {
    u8 pad_00[0x4]; // at 0x0
    s32 field_4;    // at 0x4
};

struct BsbBDC8Obj {
    u8 pad_00[0x4];     // at 0x0
    BsbAnimSrc* pAnim;  // at 0x4
    u8 pad_08[0x44];    // at 0x8
    u8* field_4C;       // at 0x4C
    s32 field_50;       // at 0x50
    s32 field_54;       // at 0x54
    u8 pad_58[0x20];    // at 0x58
    s32 field_78;       // at 0x78
};

extern "C" bool fn_8026BDC8(BsbBDC8Obj* pObj, s32 arg1, BsbBDC8Arg2* arg2) {
    bool flag = (arg2->field_4 - 1) == 0;
    f32 f4 = pObj->pAnim->weight;
    if (f4 > 1.0f) {
        f4 = 1.0f;
    } else if (f4 < 0.0f) {
        f4 = 0.0f;
    }
    f32 t = (f32)pObj->field_78 / ((40.0f * f4) + 20.0f);
    f32 f3 = 1.0f - t;
    if (f3 > 1.0f) {
        f3 = 1.0f;
    } else if (f3 < 0.0f) {
        f3 = 0.0f;
    }
    f32 f5 = pObj->pAnim->weight;
    if (f5 > 1.0f) {
        f5 = 1.0f;
    } else if (f5 < 0.0f) {
        f5 = 0.0f;
    }

    f32 f31;
    if (flag) {
        u8* pEnd = pObj->field_4C + (pObj->field_54 + pObj->field_50);
        f32 ratio = 1.0f;
        if (pEnd != NULL) {
            ratio = (f32)pObj->field_50 / (f32)(s32)pEnd;
        }
        f32 prod = ratio * (f3 * (0.5f + f5));
        f31 = 100.0f * prod;
    } else if (arg1 != 0) {
        f31 = 50.0f * (1.0f - f3 * f5);
    } else {
        f31 = 60.0f * (f3 * f5);
    }

    if (f31 > 100.0f) {
        f31 = 100.0f;
    } else if (f31 < 0.0f) {
        f31 = 0.0f;
    }
    return fn_801BEB1C(100.0f) < f31;
}

struct BsbBF88FadeSrc {
    u8 pad_00[0x18]; // at 0x0
    f32 weight;      // at 0x18
};

struct BsbFadeState {
    f32 time; // at 0x0
    u32 mode; // at 0x4
    u32 flag; // at 0x8
};

struct BsbBF88Obj {
    u8 pad_00[0x4];        // at 0x0
    BsbBF88FadeSrc* pFade; // at 0x4
    u8 pad_08[0x35];       // at 0x8
    u8 field_0x3D;         // at 0x3D
    u8 pad_3E[0x36];       // at 0x3E
    s32 field_0x74;        // at 0x74
};

extern f32 lbl_804BE288;
extern f32 lbl_804BE28C;
extern f32 lbl_804C3788;

extern "C" s32 fn_8026BF88(BsbBF88Obj* pObj, BsbFadeState* pState) {
    f32 weight = pObj->pFade->weight;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    s32 span = (s32)(weight * lbl_804BE288 + lbl_804BE28C);
    s32 diff = pObj->field_0x74 - span;
    f32 ratio = (f32)diff / (f32)span;

    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    f32 threshold = ratio * lbl_804C3788;

    if (fn_801BEB1C(1.0f) <= threshold) {
        pState->time = 0.3f;
        pState->mode = 0;
        pState->flag = 1;
        pObj->field_0x3D = 1;
        return 1;
    }
    return 0;
}

struct BsbCounter {
    u8 pad_00[0x8]; // at 0x0
    u32 count;      // at 0x8
};

extern f32 lbl_804C3794;

struct BsbCounterTable {
    u8 pad_000[0x180];    // at 0x0
    BsbCounter* pCounter; // at 0x180
};

struct BsbC0B4Obj {
    u8 pad_00[0x4];          // at 0x0
    BsbAnimSrc* pFade;       // at 0x4
    u8 pad_08[0x3C];         // at 0x8
    BsbCounterTable* pTable; // at 0x44
};

extern "C" void fn_8026C0B4(void* pObj_, void* pState_) {
    BsbC0B4Obj* pObj = (BsbC0B4Obj*)pObj_;
    BsbCounter* pState = (BsbCounter*)pState_;
    f32 weight = pObj->pFade->weight;
    BsbCounter* pCounter = pObj->pTable->pCounter;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    s32 count = pCounter->count;
    f32 value = fn_801BEB1C(1.0f);
    f32 limit;

    if ((u32)count <= 1) {
        limit = 0.4f * (1.0f - weight) + 0.5f;
    } else {
        limit = (f32)count * lbl_804C3794;
    }

    if (value <= limit) {
        pState->count = 1;
        return;
    }
    if (fn_801BEBC0(2) == 0) {
        pState->count = 0;
        return;
    }
    pState->count = 2;
}

struct BsbWeightTable {
    union {
        u32 w[40];  // at 0x0
        f32 v[8][5]; // at 0x0
    };
};

struct BsbState {
    u8 pad_00[0x4]; // at 0x0
    s32 mode;       // at 0x4
    u8 pad_08[0x8]; // at 0x8
    f32 value;      // at 0x10
};

extern f32 lbl_804C3784;

static f32 BsbInterp(const f32* pRow, f32 t) {
    s32 i = (s32)t;
    s32 j = i;
    f32 frac = 0.0f;

    if (i < 4) {
        j = i + 1;
        frac = t - (f32)i;
    }
    return frac * (pRow[j] - pRow[i]) + pRow[i];
}

extern "C" void fn_8026C1B4(void* pObj_, void* pArg) {
    BsbC0B4Obj* pObj = (BsbC0B4Obj*)pObj_;
    BsbState* pState = (BsbState*)pArg;
    BsbWeightTable table;
    f32 out[4];
    f32 weight = pObj->pFade->weight;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    *(BsbWeightTable*)&table = *(BsbWeightTable*)lbl_8038CDE8;
    f32 t = lbl_804C3754 * weight;

    for (s32 n = 0; n < 2; n++) {
        out[n * 2] = BsbInterp(table.v[4 + n * 2], t);
        out[n * 2 + 1] = BsbInterp(table.v[5 + n * 2], t);
    }

    f32 value = fn_801BEB1C(lbl_804C3784);
    s32 idx = 0;
    f32 sum = 0.0f;

    for (s32 i = 0; i < 4; i++) {
        sum += out[i];
        if (value <= sum) {
            break;
        }
        idx = i + 1;
    }
    if (idx >= 4) {
        idx = 0;
    }
    pState->mode = idx;
}

extern "C" void fn_8026C3A0(void* pObj_, void* pArg) {
    BsbC0B4Obj* pObj = (BsbC0B4Obj*)pObj_;
    BsbState* pState = (BsbState*)pArg;
    BsbWeightTable table;
    s32 row;
    f32 weight = pObj->pFade->weight;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    if (pState->mode == 2) {
        row = 0;
    } else if (pState->mode == 3) {
        row = 1;
    } else if (pState->mode == 1) {
        row = 2;
    } else {
        pState->value = 0.0f;
        return;
    }

    *(BsbWeightTable*)&table = *(BsbWeightTable*)lbl_8038CDE8;
    f32 t = lbl_804C3754 * weight;
    pState->value = fn_801BEB1C(BsbInterp(table.v[row], t));
}

extern "C" s32 fn_8026C4D4(void) {
    return 1;
}

struct BsbMtx {
    f32 m[16]; // at 0x0
};

struct BsbMtxOut {
    BsbMtx mtx; // at 0x0
    u32 w;      // at 0x40
};

// TODO(fork): 99.75% scheduling: the -1.0f store to mtx.mtx.m[15] is emitted before mtx[2]; mwcc hoists it
extern "C" void fn_8026C4DC(u8* pObj) {
    BsbMtxOut mtx;
    BsbMtxOut out;
    void* handle;

    mtx.mtx.m[2] = 0.0f;
    mtx.mtx.m[1] = 0.0f;
    mtx.mtx.m[0] = 0.0f;
    mtx.mtx.m[5] = 0.0f;
    mtx.mtx.m[4] = 0.0f;
    mtx.mtx.m[3] = 0.0f;
    mtx.mtx.m[8] = 0.0f;
    mtx.mtx.m[7] = 0.0f;
    mtx.mtx.m[6] = 0.0f;
    mtx.mtx.m[11] = 0.0f;
    mtx.mtx.m[10] = 0.0f;
    mtx.mtx.m[9] = 0.0f;
    mtx.mtx.m[14] = 0.0f;
    mtx.mtx.m[13] = 0.0f;
    mtx.mtx.m[12] = 0.0f;
    mtx.mtx.m[15] = -1.0f;

    fn_8026A19C(&out, pObj, pObj + 0x18, -1.0f);
    mtx.mtx.m[0] = out.mtx.m[0];
    mtx.mtx.m[1] = out.mtx.m[1];
    mtx.mtx.m[2] = out.mtx.m[2];
    mtx.mtx.m[3] = out.mtx.m[3];
    mtx.mtx.m[4] = out.mtx.m[4];
    mtx.mtx.m[5] = out.mtx.m[5];
    mtx.mtx.m[6] = out.mtx.m[6];
    mtx.mtx.m[7] = out.mtx.m[7];
    mtx.mtx.m[8] = out.mtx.m[8];
    mtx.mtx.m[9] = out.mtx.m[9];
    mtx.mtx.m[10] = out.mtx.m[10];
    mtx.mtx.m[11] = out.mtx.m[11];
    mtx.mtx.m[12] = out.mtx.m[12];
    mtx.mtx.m[13] = out.mtx.m[13];
    mtx.mtx.m[14] = out.mtx.m[14];
    mtx.mtx.m[15] = out.mtx.m[15];
    mtx.w = out.w;

    handle = *(void**)(pObj + 0x14);
    fn_80253EB4(handle);
    fn_80253BBC(handle);
    fn_80253D34(handle, &mtx);
    u8* pField = *(u8**)(pObj + 0x8);
    *(void**)(pField + 0x54) = handle;
    fn_802699BC(pField, *(u8*)(pObj + 0x26));
}