#include <Pack/RPSports/RPBsbScene.h>

#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPUtility/RPUtlVec3.h>

#include <revolution/MTX/vec.h>

typedef f32 Mtx34[3][4];

// Extern Functions
extern "C" void fn_801BF1CC(Vec* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, Vec* pIn, f32 scale);
extern "C" void fn_801BEB00(Mtx34 pMtx, f32 rx, f32 ry, f32 rz);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_801BEB18(Mtx34 pMtx);
extern "C" void fn_801BEC50(Vec* pOut, Mtx34 pMtx, Vec* pVec);

// Extern Data
extern const f32 lbl_804C3720;
extern const f32 lbl_804C3724;
extern const f32 lbl_804C3728;
extern const f32 lbl_804C372C;
extern const f32 lbl_804C3730;
f32 lbl_804A7584[6];
f32 lbl_804A759C[159];
extern u8 lbl_804A74E8[];
extern f32 lbl_804BE264;
extern f32 lbl_804BE268;
extern f32 lbl_804BE26C;
extern f32 lbl_804BE270;
extern f32 lbl_804BE27C;
extern f32 lbl_804BE280;
extern f32 lbl_804BE284;

// TODO(fork): 95.63% scheduling: the top block load and store order differs.
extern "C" void fn_8026A19C(void* pOut, void*, u8* pIn, f32) {
    Vec off;
    Vec v;
    Vec axis;
    Vec tmp;
    Vec out;
    u8 flag = pIn[0xE];

    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    v = *(Vec*)lbl_804A7584;
    v.y = 0.0f;
    u8 mirror = pIn[0xD];
    f32 scale = 3.28f;
    if (flag) {
        fn_801BF1CC(&tmp, (Vec*)lbl_804A759C, (Vec*)lbl_804A7584);
        off = tmp;
    }
    v.x += off.x;
    v.y += off.y;
    v.z += off.z;
    PSVECNormalize(&v, &v);
    axis.x = 1.2f;
    axis.y = 0.0f;
    axis.z = -1.2f;
    if (mirror != 0) {
        axis.y *= -1.0f;
        f32 t = v.x;
        v.x = v.z;
        v.z = t;
    }
    f32 zero = 0.0f;
    f32 negOne = -1.0f;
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

// TODO(fork): 90.87% scheduling: direction register allocation and load order differ.
extern "C" void fn_8026A7CC(void* pOut, void*, u8* pIn) {
    Mtx34 mtx;
    Vec dir;
    Vec axis;
    Vec jit;
    Vec tmp;
    Vec out;
    f32 f31 = lbl_804BE268 * *(f32*)pIn + lbl_804BE264;
    u8 rot = pIn[0xC];
    u8 mirror = pIn[0xD];
    u8 flag = pIn[0xE];
    u8* pData = lbl_804A74E8;

    Vec* pDir;
    pDir = (Vec*)(pData + 0x9C);
    if (flag != 0) {
        pDir = (Vec*)(pData + 0xB4);
    }
    dir.x = pDir->x;
    pDir = (Vec*)(pData + 0x9C);
    if (flag != 0) {
        pDir = (Vec*)(pData + 0xB4);
    }
    dir.y = pDir->y;
    pDir = (Vec*)(pData + 0x9C);
    if (flag != 0) {
        pDir = (Vec*)(pData + 0xB4);
    }
    dir.z = pDir->z;
    dir.y = dir.y - lbl_804BE26C * *(f32*)pIn;
    axis = *(Vec*)(pData + 0xE4);
    if (mirror != 0) {
        f32 t = dir.x;
        dir.x = dir.z;
        axis.y *= -1.0f;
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
    f32 negOne = -1.0f;
    f32 zero = 0.0f;
    *(f32*)((u8*)pOut + 0x3C) = negOne;
    *(f32*)((u8*)pOut + 0x08) = zero;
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

extern "C" void fn_8025C0AC(Vec* pOut, void* pA, void* pB, f32 f);
extern f32 lbl_804BE2E4;
extern f32 lbl_804BE2E8;
extern f32 lbl_804BE2EC;
extern f32 lbl_804BE274;
extern const f32 lbl_804C3734;
extern const f32 lbl_804C3738;
extern const f32 lbl_804C373C;
extern const f32 lbl_804C3740;
extern const f32 lbl_804C3744;
extern const f32 lbl_804C3748;
extern const f32 lbl_804C374C;
extern const f32 lbl_804C3750;
extern const f32 lbl_804C3754;
extern const f32 lbl_804C3758;
extern u8 lbl_803C5E58[];

extern "C" void fn_8026A350(void* pOut, void*, u8* pIn) {
    Mtx34 mtx;
    Vec dir;
    Vec axis;
    Vec jit;
    Vec tmp2;
    Vec tmp;
    Vec out;
    f32 f31 = *(f32*)pIn;
    s32 idx = *(s32*)(pIn + 0x4);
    s32 ang = *(s32*)(pIn + 0x8);
    u8 mirror = pIn[0xD];
    u8 flag = pIn[0xE];

    static RPUtlVec3 sAxes[4][2] = {
        RPUtlVec3(lbl_804C3734, lbl_804C3724, lbl_804C3730),
        RPUtlVec3(lbl_804C3738, lbl_804C3724, lbl_804C373C),
        RPUtlVec3(lbl_804C3740, lbl_804C3724, lbl_804C3744),
        RPUtlVec3(lbl_804C3740, lbl_804C3724, lbl_804C3744),
        RPUtlVec3(lbl_804C3734, lbl_804C3748, lbl_804C3730),
        RPUtlVec3(lbl_804C3734, lbl_804C3734, lbl_804C3730),
        RPUtlVec3(lbl_804C3734, lbl_804C374C, lbl_804C3730),
        RPUtlVec3(lbl_804C3734, lbl_804C3730, lbl_804C3730),
    };

    f32 t0 = (f31 * (lbl_804A74E8[0x94] - lbl_804A74E8[0x90]) + lbl_804A74E8[0x90]);
    f32 t1 = (f31 * (lbl_804A74E8[0xE4] - lbl_804A74E8[0xE0]) + lbl_804A74E8[0xE0]);
    dir.x = *(f32*)(lbl_804A74E8 + 0x9C);
    dir.y = t1;
    dir.z = *(f32*)(lbl_804A74E8 + 0xA4);
    axis = *(Vec*)(lbl_804A74E8 + 0x9C);
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    if (flag != 0) {
        fn_801BF1CC(&tmp2, (Vec*)(lbl_804A74E8 + 0xB4), (Vec*)(lbl_804A74E8 + 0x9C));
        tmp = tmp2;
    }
    dir.x += tmp.x;
    dir.y += tmp.y;
    dir.z += tmp.z;
    PSVECNormalize(&dir, &dir);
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
    fn_8025C0AC(&tmp, &sAxes[idx][0],
                &sAxes[idx][1], f31);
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
extern const u32 lbl_8038CDE8[];

struct BsbMtx {
    f32 m[16]; // at 0x0
};

struct BsbMtxOut {
    BsbMtx mtx; // at 0x0
    u32 w;      // at 0x40
};

class UnkAA3CInner {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
};

struct BsbMtxFlat {
    f32 m0;  // at 0x00
    f32 m1;  // at 0x04
    f32 m2;  // at 0x08
    f32 m3;  // at 0x0C
    f32 m4;  // at 0x10
    f32 m5;  // at 0x14
    f32 m6;  // at 0x18
    f32 m7;  // at 0x1C
    f32 m8;  // at 0x20
    f32 m9;  // at 0x24
    f32 m10; // at 0x28
    f32 m11; // at 0x2C
    f32 m12; // at 0x30
    f32 m13; // at 0x34
    f32 m14; // at 0x38
    f32 m15; // at 0x3C
    u32 w;   // at 0x40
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
    virtual BsbMtxFlat v50(void* pArg);
    virtual void v54();
    virtual void v58();
    virtual s32 v5C(void* pArg);
};

struct BigA0 {
    u32 w[40];
};

// TODO(fork): 98.39% registers: scratch register colours of the index and interpolation differ.
extern "C" void fn_8026AA3C(void* pObj) {
    u8* pSelf = (u8*)pObj;
    UnkAA3CInner* pInner = *(UnkAA3CInner**)(pSelf + 0x14);
    BsbMtxFlat mtx;
    f32 arr[40];
    f32 f30;
    f32 f31;
    f32 f4;
    f32 f5;
    f32 f3;
    f32 f2;
    s32 j;
    s32 i;
    f32 zero = 0.0f;
    f32 negOne = -1.0f;

    mtx.m2 = zero;
    mtx.m15 = negOne;
    mtx.m1 = zero;
    mtx.m0 = zero;
    mtx.m5 = zero;
    mtx.m4 = zero;
    mtx.m3 = zero;
    mtx.m8 = zero;
    mtx.m7 = zero;
    mtx.m6 = zero;
    mtx.m11 = zero;
    mtx.m10 = zero;
    mtx.m9 = zero;
    mtx.m14 = zero;
    mtx.m13 = zero;
    mtx.m12 = zero;

    if (pInner == NULL) {
        return;
    }
    switch (*(s32*)(pSelf + 0x2C)) {
    case 1:
        if (((UnkAA3C*)pObj)->v5C((void*)(pSelf + 0x18)) == 0) {
            f32 f0;
            f32 x;
            f32 prod;

            fn_8026C1B4(pObj, pSelf + 0x18);
            f31 = *(f32*)(*(u32*)(pSelf + 0x4) + 0x18);
            if (f31 > 1.0f) {
                f31 = 1.0f;
            } else if (f31 < 0.0f) {
                f31 = 0.0f;
            }
            f30 = 0.0f;
            prod = f31 * lbl_804BE274;
            f4 = f30 + fn_801BEB1C(prod - f30);
            f0 = 1.0f;
            switch (*(s32*)(pSelf + 0x1C)) {
            case 1:
                *(BigA0*)arr = *(BigA0*)lbl_8038CDE8;
                x = 4.0f * f31;
                i = (s32)x;
                j = i;
                f5 = 0.0f;
                if (i < 4) {
                    j = i + 1;
                    f5 = x - (f32)i;
                }
                f3 = arr[15 + i];
                f2 = arr[15 + j];
                f0 = 0.01f * (f5 * (f2 - f3) + f3) + 1.0f;
                break;
            }
            f4 = f4 * f0;
            *(f32*)(pSelf + 0x18) = f4;
            fn_8026C0B4(pObj, pSelf + 0x18);
            fn_8026C3A0(pObj, pSelf + 0x18);
        }
        mtx = ((UnkAA3C*)pObj)->v50((void*)(pSelf + 0x18));
        *(u8*)(pSelf + 0x3C) = 1;
        ((UnkAA3CInner*)pInner)->v14();
        fn_80253EB4(pInner);
        fn_80253BBC(pInner);
        fn_80253D34(pInner, &mtx);
        void* pField = *(void**)(pSelf + 0x8);
        *(u32*)((u8*)pField + 0x54) = (u32)pInner;
        fn_802699BC(pField, *(u8*)(pSelf + 0x26));
        *(s32*)(pSelf + 0x14) = 0;
        *(f32*)(pSelf + 0x40) = 0.0f;
        *(s32*)(pSelf + 0x74) = *(s32*)(pSelf + 0x74) + 1;
        *(s32*)(pSelf + 0x2C) = 0;
        break;
    case 0:
        break;
    default:
        break;
    }
}

extern "C" s32 fn_8026B250(s32, int, int); /* static */

/**
 * @brief State of the action an object steps through (0x14 bytes)
 *
 * The object keeps one at its 0x18 and fn_8026B790 fills a stack copy that the
 * caller writes back, so every member is opened by the action set up for the
 * frame and the names are open work (R7).
 */
struct BsbState {
    f32 mUnk00; // at 0x0 (the value the action ends on)
    s32 mUnk04; // at 0x4 (the step the action is at)
    s32 mUnk08; // at 0x8 (the kind the probability reads)
    u8 mUnk0C;  // at 0xC
    u8 mUnk0D;  // at 0xD
    u8 mUnk0E;  // at 0xE
    f32 mUnk10; // at 0x10 (the result of the step)
};

/**
 * @brief Fills the action state of an object from its index
 *
 * @param pState State to fill
 * @param arg1 Action index
 */
extern "C" void fn_8026B790(BsbState* pState, s32 arg1) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    pState->mUnk00 = 0.0f;
    pState->mUnk04 = 0;
    pState->mUnk08 = 1;
    pState->mUnk0C = 0;
    pState->mUnk0D = 0;
    pState->mUnk0E = 0;
    pState->mUnk10 = 0.0f;
    temp_r3 = fn_8026B250(arg1, 0, 3);
    switch (temp_r3) {
    case 0:
        pState->mUnk08 = 2;
        break;
    case 1:
        pState->mUnk08 = 1;
        break;
    case 2:
        pState->mUnk08 = 0;
        break;
    }
    temp_r3_2 = fn_8026B250(arg1, 3, 3);
    switch (temp_r3_2) {
    case 3:
        pState->mUnk00 = 0.0f;
        break;
    case 4:
        pState->mUnk00 = 0.5f;
        break;
    case 5:
        pState->mUnk00 = 1.0f;
        break;
    }
    temp_r3_3 = fn_8026B250(arg1, 6, 4);
    switch (temp_r3_3) {
    case 6:
        pState->mUnk04 = 0;
        return;
    case 7:
        pState->mUnk04 = 1;
        return;
    case 8:
        pState->mUnk04 = 2;
        return;
    case 9:
        pState->mUnk04 = 3;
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
    u8 pad_08[0x4];       // at 0x8
    RPBsbAreaHitTarget* mpUnkC;  // at 0xC
    RPBsbAreaHitTarget* mpUnk10; // at 0x10
    u8 pad_14[0x20];      // at 0x14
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
extern "C" s32 fn_8026BA00(BsbBA9CObj* pObj);

extern "C" s32 fn_801BEBC0(s32 idx);
extern const BsbProbTable lbl_8038CE88;
extern f32 lbl_804BE248;
extern f32 lbl_804BE24C;
extern f32 lbl_804BE254;

/**
 * @brief Tells whether the two targets' counters match the pair of states
 *
 * @param pObj Object whose target at 0xC and target at 0x10 are compared
 * @return 1 when the counters match, 0 otherwise
 */
extern "C" s32 fn_8026BA00(BsbBA9CObj* pObj) {
    RPBsbAreaHitTarget* p10 = pObj->mpUnk10;
    s32 v1C = p10->mpUnk50->mUnk1C;
    u8 f5_10 = p10->mUnkF5;
    s32 v20 = p10->mpUnk50->mUnk20;

    if (pObj->mpUnkC->mUnkF5 != 0) {
        if (f5_10 != 0) {
            if (v20 == 2 && v1C == 2) {
                return 1;
            }
        } else if (v20 == 2 && v1C == 3) {
            return 1;
        }
    } else if (p10->mUnkF5 != 0) {
        if (v20 == 0 && v1C == 3) {
            return 1;
        }
    } else if (v20 == 0 && v1C == 2) {
        return 1;
    }
    return 0;
}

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

extern "C" s32 fn_802685B0(MotionObj* pObj, RPBsbField* pField);
extern "C" void fn_80254AD0(Vec* pOut, const RPBsbFieldData* pData);
extern s32 lbl_804BE2D8;
extern f32 lbl_804BE2DC;
extern f32 lbl_804BE2E0;

/**
 * @brief Tests whether the pose of the field stays inside the controller's box
 *
 * @param pObj Object stepping through the action
 * @return 1 when the pose is inside the box, 0 when it left it or no try is left
 */
extern "C" s32 fn_8026BCDC(Unk803C5F58* pObj) {
    const RPBsbFieldData* pData = pObj->mpUnk48->mpData;
    RPBsbField* pField = pObj->mpUnk48;
    MotionObj* pMotion = pObj->mpUnk44;
    s32 i = 0;

    while (i < lbl_804BE2D8) {
        pField->VF_18(lbl_804BE2DC);
        if (fn_802685B0(pMotion, pField) != 0) {
            return 1;
        }
        Vec v[2];
        fn_80254AD0(&v[0], pData);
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

extern f32 lbl_804BE288;
extern f32 lbl_804BE28C;
extern const f32 lbl_804C3788;

/**
 * @brief Ends the action of an object once the fade of its model has run out
 *
 * @param pObj Object stepping through the action
 * @param pState Action state of the object
 * @return Whether the action ended
 */
extern "C" s32 fn_8026BF88(Unk803C5F58* pObj, BsbState* pState) {
    f32 weight = pObj->mpUnk04->mUnk18;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    s32 span = (s32)(weight * lbl_804BE288 + lbl_804BE28C);
    s32 diff = pObj->mUnk74 - span;
    f32 ratio = (f32)diff / (f32)span;

    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    f32 threshold = ratio * lbl_804C3788;

    if (fn_801BEB1C(1.0f) <= threshold) {
        pState->mUnk00 = 0.3f;
        pState->mUnk04 = 0;
        pState->mUnk08 = 1;
        pObj->mUnk3D = 1;
        return 1;
    }
    return 0;
}

struct BsbCounter {
    u8 pad_00[0x8]; // at 0x0
    u32 count;      // at 0x8
};

extern const f32 lbl_804C3794;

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
    BsbState* pState = (BsbState*)pState_;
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
        pState->mUnk08 = 1;
        return;
    }
    if (fn_801BEBC0(2) == 0) {
        pState->mUnk08 = 0;
        return;
    }
    pState->mUnk08 = 2;
}

struct BsbWeightTable {
    union {
        u32 w[40];  // at 0x0
        f32 v[8][5]; // at 0x0
    };
};

extern const f32 lbl_804C3784;

static f32 BsbInterp(const f32* pRow, f32 t) {
    s32 i = (s32)t;
    s32 j = i;
    f32 frac = lbl_804C3724;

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

    s32 n = 0;
    *(BsbWeightTable*)&table = *(BsbWeightTable*)lbl_8038CDE8;
    f32 t = lbl_804C3754 * weight;

    for (; n < 4; n++) {
        out[n] = BsbInterp(table.v[4 + n], t);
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
    pState->mUnk04 = idx;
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

    if (pState->mUnk04 == 2) {
        row = 0;
    } else if (pState->mUnk04 == 3) {
        row = 1;
    } else if (pState->mUnk04 == 1) {
        row = 2;
    } else {
        pState->mUnk10 = 0.0f;
        return;
    }

    *(BsbWeightTable*)&table = *(BsbWeightTable*)lbl_8038CDE8;
    f32 t = lbl_804C3754 * weight;
    pState->mUnk10 = fn_801BEB1C(BsbInterp(table.v[row], t));
}

extern "C" s32 fn_8026C4D4(void) {
    return 1;
}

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

extern "C" void fn_8026C63C(Unk803C5F58* pObj, f32 f) {
    BsbMtxOut mtx;
    BsbMtxOut out;
    void* handle;
    f32 zero = 0.0f;
    f32 negOne = -1.0f;

    mtx.mtx.m[2] = zero;
    mtx.mtx.m[15] = negOne;
    mtx.mtx.m[1] = zero;
    mtx.mtx.m[0] = zero;
    mtx.mtx.m[5] = zero;
    mtx.mtx.m[4] = zero;
    mtx.mtx.m[3] = zero;
    mtx.mtx.m[8] = zero;
    mtx.mtx.m[7] = zero;
    mtx.mtx.m[6] = zero;
    mtx.mtx.m[11] = zero;
    mtx.mtx.m[10] = zero;
    mtx.mtx.m[9] = zero;
    mtx.mtx.m[14] = zero;
    mtx.mtx.m[13] = zero;
    mtx.mtx.m[12] = zero;

    if (f <= 0.333f) {
        pObj->mUnk18 = zero;
        pObj->mUnk1C = 0;
        pObj->mUnk20 = 1;
    } else if (f <= 0.666f) {
        pObj->mUnk18 = fn_801BEB1C(0.2f);
        pObj->mUnk1C = fn_801BEBC0(4);
        pObj->mUnk20 = fn_801BEBC0(3);
        if (pObj->mUnk1C == 1) {
            pObj->mUnk1C = 0;
        }
    } else {
        pObj->mUnk18 = fn_801BEB1C(0.9f);
        pObj->mUnk1C = fn_801BEBC0(4);
        pObj->mUnk20 = fn_801BEBC0(3);
    }

    fn_8026A350(&out, pObj, (u8*)&pObj->mUnk18);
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

    handle = pObj->mpUnk14;
    fn_80253EB4(handle);
    fn_80253BBC(handle);
    fn_80253D34(handle, &mtx);
    Unk80260314Obj* pObj08 = pObj->mpUnk08;
    pObj08->mpUnk54 = (Unk80260314Model*)handle;
    fn_802699BC(pObj08, pObj->mUnk26);
}

/**
 * @brief Counts the state of a step in the counter block of its object
 *
 * TODO(fork): placeholder name for the counter block; no symbol names it.
 */
struct BsbCountBlock {
    u8 unk00[0x4C]; // at 0x0
    s32 mUnk4C[6]; // at 0x4C (the first switch and the value buckets)
    s32 mUnk64[4]; // at 0x64
};

/**
 * @brief Adds one to the counters the step and its value select
 *
 * @param pCount Counter block
 * @param pState State of the step
 */
// TODO(fork): 99.38% registers: only register colours of the middle block differ.
extern "C" void fn_8026B900(BsbCountBlock* pCount, BsbState* pState) {
    f32 value;
    s32 kind;
    s32 index;

    switch (pState->mUnk08) {
    case 2:
        pCount->mUnk4C[0]++;
        break;
    case 1:
        pCount->mUnk4C[1]++;
        break;
    case 0:
        pCount->mUnk4C[2]++;
        break;
    }

    value = pState->mUnk00;
    if (value < 0.3f) {
        index = 3;
    } else if (value < 0.7f) {
        index = 4;
    } else {
        index = 5;
    }
    kind = pState->mUnk04;
    pCount->mUnk4C[index]++;

    switch (kind) {
    case 0:
        pCount->mUnk64[0]++;
        return;
    case 1:
        pCount->mUnk64[1]++;
        return;
    case 2:
        pCount->mUnk64[2]++;
        return;
    case 3:
        pCount->mUnk64[3]++;
        return;
    }
}
