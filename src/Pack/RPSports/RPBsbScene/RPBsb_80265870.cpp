#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pUnk);

extern "C" void fn_802670BC() {}

extern "C" void fn_802671CC() {}


extern "C" void fn_80267334() {}


extern "C" void fn_802674E0() {}

extern "C" void fn_80267548() {}

extern "C" void fn_8026754C() {}

extern "C" void fn_80267550() {}

extern "C" void fn_80267554(void* pObj) {
    fn_801C48F4(pObj, (u8*)pObj + 0x2C);
}

extern "C" u32 fn_8026755C(void* pObj, s32 index) {
    return ((u32*)((u8*)pObj + 0x178))[index];
}

extern "C" void fn_8026756C(void* pObj, s32 index, u32 value) {
    ((u32*)((u8*)pObj + 0x178))[index] += value;
}

extern "C" u8* fn_802640B0(void* pObj, int arg);

extern "C" void fn_802674E4(void* pObj) {
    u8* pUnk = *(u8**)((u8*)pObj + 0xEC);
    u8* pObj2 = *(u8**)(pUnk + 0x0);
    u8* pObj3 = *(u8**)(pUnk + 0xC);
    if (pObj2[0x485] != 0) {
        if (pObj3 != NULL) {
            u8* pObj4 = fn_802640B0(pObj3, 2);
            pObj4[0x3FE] = 1;
        }
        fn_801C48F4(pObj, (u8*)pObj + 0x6C);
    }
}

//! Vector filled by fn_80254AD0
struct Vec4 {
    float x; // at 0x0
    float y; // at 0x4
    float z; // at 0x8
    float w; // at 0xC
};

struct Vec3 {
    float x; // at 0x0
    float y; // at 0x4
    float z; // at 0x8
};

//! Object whose eighth virtual function is called with 0.1f
class Unk80265870Obj {
public:
    virtual void vfn08(); // at 0x8
    virtual void vfn0C(); // at 0xC
    virtual void vfn10(); // at 0x10
    virtual void vfn14(); // at 0x14
    virtual void vfn18(float value); // at 0x18
};

//! Object holding the vector source at 0x184
struct Unk80265870 {
    u8 pad_00[0x184];          // at 0x0
    Unk80265870Obj* pObj;      // at 0x184
};

extern "C" void fn_80254AD0(Vec4* pOut, void* pIn);

extern "C" void fn_80265870(Unk80265870* pObj) {
    Unk80265870Obj* pUnk = pObj->pObj;
    void* pIn = *(void**)((u8*)pUnk + 8);

    f32 scale = 0.1f;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 10; j++) {
            Vec4 vec;
            fn_80254AD0(&vec, pIn);
            if (vec.y < 0.0f) {
                return;
            }
            pUnk->vfn18(scale);
        }
    }
}

//! Argument object of fn_80265B48
struct Unk80265B48Arg {
    u8 pad_00[0x8];  // at 0x0
    u8* p08;         // at 0x8
    u8* p0C;         // at 0xC
    u8 pad_10[0x10]; // at 0x10
    s32 m20;         // at 0x20
};

//! Object handled by fn_80265B48
struct Unk80265B48 {
    u8 pad_00[0xF0]; // at 0x0
    u8* pF0;         // at 0xF0
};

extern "C" int fn_802571A0(void* pObj, Vec4* pVec);
extern "C" int fn_80257164(void* pObj, Vec4* pVec);
extern "C" int fn_8026299C(void* pObj);

extern "C" int fn_80265B48(Unk80265B48* pObj, Unk80265B48Arg* pArg, int flag) {
    u8* pUnk = pObj->pF0;
    u8* pArgUnk = pArg->p08;
    u8* pUnk2 = *(u8**)*(u8**)(pUnk + 0x100);
    Vec4 vec;

    fn_80254AD0(&vec, *(void**)(pArgUnk + 8));

    u8* p0C = pArg->p0C;

    if (pArg->m20 < 0) {
        if (fn_802571A0(pUnk2, &vec) != 0) {
            return 1;
        }
    } else {
        u8* pUnk3 = fn_802640B0(p0C, 2);
        if (fn_8026299C(pUnk3) != 0) {
            return 1;
        }
        if (flag != 0 && fn_80257164(pUnk2, &vec) != 0) {
            return 1;
        }
    }
    return 0;
}

//! Object handled by fn_802670C0
struct Unk802670C0 {
    u8 pad_00[0xEC]; // at 0x0
    u8* pEC;         // at 0xEC
    u8 pad_F0[0x98]; // at 0xF0
    u32 m188;        // at 0x188
};

extern "C" int fn_80265074(void* pObj, s32* pArg);

extern "C" void fn_802670C0(Unk802670C0* pObj) {
    u8* pUnk = pObj->pEC;
    u8* pUnk2 = *(u8**)(pUnk + 0x8);
    u8* pUnk3 = *(u8**)(pUnk + 0xC);

    if (*(u8*)(*(u8**)(pUnk2 + 0x8) + 0xAA) != 0) {
        s32 mode = *(s32*)(*(u8**)(pUnk2 + 0x7C) + 0xC);
        switch (mode) {
        case 10:
            pObj->m188 |= 0x1000;
            fn_801C48F4(pObj, (u8*)pObj + 0xCC);
            break;
        case 11:
            break;
        default:
            if ((pObj->m188 & 0x2000) || (pObj->m188 & 0x4000)) {
                pObj->m188 |= 0x400;
            } else {
                pObj->m188 |= 0x800;
            }
            fn_801C48F4(pObj, (u8*)pObj + 0xCC);
            break;
        }
    } else if (pUnk3 != NULL && fn_80265074(pUnk3, 0) != 0) {
        if ((pObj->m188 & 0x2000) || (pObj->m188 & 0x4000)) {
            pObj->m188 |= 0x400;
        } else {
            pObj->m188 |= 0x800;
        }
        fn_801C48F4(pObj, (u8*)pObj + 0xCC);
    }
}

//! Sub-object reached through the field at 0xEC
struct Unk802671D0EC {
    u8 pad_00[0x4]; // at 0x0
    u8* p04;        // at 0x4
    u8* p08;        // at 0x8
    u8* p0C;        // at 0xC
};

//! Object reached through the field at 0x8 of the sub-object above
struct Unk802671D0Sub {
    u8 pad_00[0xE]; // at 0x0
    u8 m0E;         // at 0xE
};

//! Object reached through the field at 0x180
struct Unk802671D0Obj180 {
    u8 pad_00[0x4]; // at 0x0
    s32 m04;        // at 0x4
};

//! Object handled by fn_802671D0
struct Unk802671D0 {
    u8 pad_00[0xEC];            // at 0x0
    Unk802671D0EC* pEC;         // at 0xEC
    u8* pF0;                    // at 0xF0
    u8 pad_F4[0x7C];            // at 0xF4
    u8 m170;                    // at 0x170
    u8 m171;                    // at 0x171
    u8 m172;                    // at 0x172
    u8 pad_173[0x1];            // at 0x173
    s32 m174;                   // at 0x174
    u8 pad_178[0x8];            // at 0x178
    Unk802671D0Obj180* p180;    // at 0x180
    u8* p184;                   // at 0x184
    u32 m188;                   // at 0x188
};


extern "C" int fn_80271178(void* pObj, void* arg, int flag);
extern "C" int fn_80265DD8(void* pObj, int arg);
extern "C" int fn_80265C10(void* pObj);
extern "C" f32 fn_8026592C(void* pObj, void* pArg, f32* pOutA, f32* pOutB, f32* pOutC);
extern "C" int fn_80264E78(void* pObj, s32 arg);
extern "C" void fn_801BF1CC(Vec3* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_80257470(Vec3* pOut, int arg, int index);
extern "C" int fn_802629CC(void* pObj);
extern "C" void fn_80253060(Vec3* pOut, void* pArg);
extern "C" int fn_802571DC(void* pObj, Vec3* pVec);
extern "C" int fn_80256FD4(void* pObj, Vec3* pVec);
extern f32 lbl_804C36E0;
extern f32 lbl_804C36E8;
extern "C" f32 PSVECMag(const Vec3* pVec);
extern f32 lbl_804C36E4;
extern f32 lbl_804BE200;
extern f32 lbl_804BE1F4;
extern f32 lbl_804BE1F8;
extern f32 lbl_804BE1FC;
extern "C" u8 lbl_804BF7E1;
extern "C" void fn_80265FF4(void* pObj);
extern "C" int fn_802685B0(void* pObj, void* pArg);
extern "C" int fn_8025E2F8(void* pObj);
extern "C" void fn_802539B8(void* pObj, void* pArg);
extern "C" void fn_80268660(void* pObj, int arg1, int arg2, int arg3);
extern "C" s8 lbl_804BF7E0;
extern f32 lbl_804BE204;
extern f32 lbl_804BE208;

extern "C" f32 fn_8026592C(void* pObj, void* pArg, f32* pOutA, f32* pOutB, f32* pOutC) {
    Vec3 dir[3];
    Vec3 vec;
    Vec3 tmp;
    u8* pEC = *(u8**)((u8*)pObj + 0xEC);
    u8* pSub = *(u8**)(pEC + 0x8);
    u8* pUnk = *(u8**)(pSub + 0x8);

    fn_80254AD0((Vec4*)&vec, pUnk);

    u8* pF0 = *(u8**)((u8*)pObj + 0xF0);
    u8* p0 = *(u8**)(*(u8**)(pF0 + 0x100));

    fn_801BF1CC(&tmp, &dir[1], &vec);

    if (fn_802629CC(pArg) != 0) {
        Vec3 d1;
        fn_80257470(&d1, (int)p0, 1);
        dir[0] = d1;
        Vec3 diff;
        fn_801BF1CC(&diff, &dir[0], &vec);
        tmp = diff;
        *pOutA = PSVECMag(&tmp) / lbl_804BE200;
    } else {
        Vec3 d1;
        Vec3 d2;
        Vec3 d3;
        Vec3 diff1;
        Vec3 diff2;
        Vec3 diff3;
        fn_80257470(&d1, (int)p0, 1);
        dir[0] = d1;
        fn_80257470(&d2, (int)p0, 2);
        dir[1] = d2;
        fn_80257470(&d3, (int)p0, 3);
        dir[2] = d3;
        fn_801BF1CC(&diff1, &dir[0], &vec);
        tmp = diff1;
        *pOutA = PSVECMag(&tmp) / lbl_804BE200;
        fn_801BF1CC(&diff2, &dir[1], &vec);
        tmp = diff2;
        *pOutB = PSVECMag(&tmp) / lbl_804BE200;
        fn_801BF1CC(&diff3, &dir[2], &vec);
        tmp = diff3;
        *pOutC = PSVECMag(&tmp) / lbl_804BE200;
    }
    return *(f32*)(pUnk + 0xB8);
}

extern "C" int fn_80265C10(void* pObj) {
    u8* pEC = *(u8**)((u8*)pObj + 0xEC);
    u8* p0C = *(u8**)(pEC + 0xC);
    u8* p08 = *(u8**)(pEC + 0x8);
    s32 arg;

    if (p0C != NULL && fn_80265074(p0C, &arg) != 0) {
        u8* p = fn_802640B0(p0C, arg);
        f32 out0 = lbl_804C36E4;
        f32 out1 = lbl_804C36E4;
        f32 out2 = lbl_804C36E4;
        f32 value = fn_8026592C(pObj, p, &out0, &out1, &out2);
        u32 flags = *(u32*)((u8*)pObj + 0x188);

        if ((flags & 0x2000) || (flags & 0x4000)) {
            *(s32*)(p + 0x3F4) = 30;
            if (fn_80264E78(p0C, arg) != 0) {
                if (p08[0xE] != 0) {
                    *(u32*)((u8*)pObj + 0x188) |= 0x80;
                } else if (value + out0 > lbl_804BE1F4) {
                    *(u32*)((u8*)pObj + 0x188) |= 0x80;
                } else {
                    *(u32*)((u8*)pObj + 0x188) |= 0x20;
                    *(s32*)(p + 0x3F4) = 10;
                    p[0x408] = 1;
                }
            } else if (value + out1 > lbl_804BE1FC) {
                *(u32*)((u8*)pObj + 0x188) |= 0x200;
            } else if (value + out1 > lbl_804BE1F8) {
                *(u32*)((u8*)pObj + 0x188) |= 0x100;
            } else {
                *(u32*)((u8*)pObj + 0x188) |= 0x80;
            }
            if (lbl_804BF7E1 != 0) {
                p[0x408] = 1;
            }
        } else {
            *(s32*)(p + 0x3F4) = 10;
            *(u32*)((u8*)pObj + 0x188) |= 0x20;
        }
        return 1;
    }
    return 0;
}


extern s32 lbl_804BE1E4;
extern s32 lbl_804BE1EC;
extern s32 lbl_804BE1F0;

struct Unk8026614C_180 {
    u8 pad_00[0xC];
    s32 unkC;
    u8 pad_10[0x50];
    s32 unk60;
    s32 unk64;
};

struct Unk8026614C {
    u8 pad_00[0x180];
    Unk8026614C_180* unk180;
    s32 unk188;
};


extern "C" void fn_80267338(Unk802671D0* pObj) {
    Unk802671D0EC* pEC = pObj->pEC;
    u8* p30 = pEC->p08;
    u8* p29 = pEC->p04;

    if (fn_802685B0(pObj, p30) != 0) {
        pObj->m170 = 1;
        lbl_804BF7E0 = 1;
    } else {
        lbl_804BF7E0 = 0;
    }

    Vec4 vec;
    fn_80254AD0(&vec, *(void**)(p30 + 0x8));

    f32 sum = vec.x + vec.z;
    bool flag = false;
    if (sum < lbl_804BE204 && sum > lbl_804BE208) {
        flag = true;
    }
    if (flag && fn_8025E2F8(p29) != 0) {
        pObj->m171 = 1;
    }

    if (*(u8*)(*(u8**)(p30 + 0x8) + 0xAD) != 0) {
        fn_802539B8(pObj->p184, p30);
        fn_801C48F4(pObj, (u8*)pObj + 0x8C);
        return;
    }

    if (fn_80265B48((Unk80265B48*)pObj, (Unk80265B48Arg*)pEC, 1) != 0) {
        pObj->m188 |= 0x10000;
        if (*(u8*)(p29 + 0x280) != 0) {
            fn_80268660(pObj, 1, 0, 0);
        } else if (pObj->m170 != 0) {
            fn_80268660(pObj, 1, 0, 0);
        } else if (pObj->m171 != 0) {
            fn_80268660(pObj, 1, 0, 0);
        } else {
            fn_80268660(pObj, 0, 0, 0);
        }
        fn_801C48F4(pObj, (u8*)pObj + 0xCC);
    }
}

//! Sums columns 1..lbl_804BE1EC of one row of the row table
static inline s32 SumRow(u8* pTable, s32 wordOffset) {
    s32 sum = 0;
    for (s32 i = 1; i <= lbl_804BE1EC; i++) {
        sum += ((s32*)pTable)[i + wordOffset];
    }
    return sum;
}

extern "C" void fn_80267584(Unk802671D0* pObj) {
    if (SumRow((u8*)pObj->p180, 4) > SumRow((u8*)pObj->p180, 14)) {
        pObj->m188 |= 0x800000;
    } else if (SumRow((u8*)pObj->p180, 4) < SumRow((u8*)pObj->p180, 14)) {
        pObj->m188 |= 0x1000000;
    } else {
        pObj->m188 |= 0x2000000;
    }
}

extern "C" void fn_802671D0(Unk802671D0* pObj) {
    Unk802671D0Sub* pSub = (Unk802671D0Sub*)pObj->pEC->p08;

    fn_80265870((Unk80265870*)pObj);

    u8* p0C = pObj->pEC->p0C;

    if (pObj->m174 == 0 &&
        (pSub->m0E != 0 || (p0C != NULL && fn_80265074(p0C, 0) != 0))) {
        if (fn_80271178(pObj->pF0, pSub, 1) != 0) {
            pObj->m174 = 2;
        } else {
            pObj->m174 = 1;
        }
    }

    fn_80265FF4(pObj);

    u32 flags = pObj->m188;
    if (flags & 0x200000) {
        fn_801C48F4(pObj, (u8*)pObj + 0xAC);
        return;
    }
    if (flags & 0x800) {
        fn_801C48F4(pObj, (u8*)pObj + 0xCC);
        return;
    }
    if (fn_80265DD8(pObj, pObj->m174) != 0) {
        pObj->m188 |= 4;
        bool flag;
        if (pObj->p180->m04 == 2 && pObj->m172 != 0) {
            flag = true;
        } else {
            flag = false;
        }
        if (flag) {
            pObj->m188 |= 0x20;
        }
        fn_801C48F4(pObj, (u8*)pObj + 0xCC);
        return;
    }
    if (fn_80265C10(pObj) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0xCC);
    }
}


//! Object handled by fn_80265FF4
struct Unk80265FF4 {
    u8 pad_00[0xEC]; // at 0x0
    u8* pEC;         // at 0xEC
    u8* pF0;         // at 0xF0
    u8 pad_F4[0x94]; // at 0xF4
    u32 m188;        // at 0x188
};

extern f32 lbl_804C36EC;

extern "C" void fn_80265FF4(void* pArg) {
    Unk80265FF4* pObj = (Unk80265FF4*)pArg;
    u8* pUnk;
    u8* pSub = *(u8**)(pObj->pEC + 0x8);
    pUnk = *(u8**)(pSub + 0x8);
    Vec4 vec;

    fn_80254AD0(&vec, pUnk);

    s32 result = fn_80271178(pObj->pF0, pSub, 1);

    if (pUnk[0xAA] == 0) {
        return;
    }

    if (result != 0) {
        pObj->m188 |= 0x8000;
    }

    switch (*(s32*)(*(u8**)(pSub + 0x7C) + 0xC)) {
    case 11:
        pObj->m188 |= 0x200000;
        break;
    case 8:
        if (vec.y > 36.0f) {
            pObj->m188 |= 0x800;
            break;
        }
        if (!(pObj->m188 & 0x2000)) {
            pObj->m188 |= 0x4000;
        }
        break;
    case 5:
        if (!(pObj->m188 & 0x2000) && result == 0) {
            pObj->m188 |= 0x4000;
        }
        break;
    case 9:
    case 10:
        break;
    case 12:
        pObj->m188 |= 0x400000;
        break;
    default:
        if (!(pObj->m188 & 0x2000) && result == 0) {
            pObj->m188 |= 0x4000;
        }
        pObj->m188 |= 0x2000;
        break;
    }
}
