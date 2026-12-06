#include <Pack/types_pack.h>

#include <revolution/MTX/mtx.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_8025C0AC(void* pObj, void* pArg1, void* pArg2, f32 arg3);
extern "C" void fn_801BEB18(void* pObj);
extern "C" void fn_8026E8EC(void* pObj, int arg1, f32 arg2, f32 arg3 = 0.0f);
extern "C" void fn_8026EA24(void* pObj, int arg1, f32 arg2, f32 arg3 = 0.0f);
extern "C" f32 fn_801BEB1C(void* pObj, f32 arg);
extern "C" void fn_8026EB8C(void* pObj, f32 arg);
extern "C" void fn_802588A0(void* pObj, void* pArg, int arg2);
extern "C" void fn_8025AF38(void* pObj, void* pArg);
extern "C" void* fn_801C1444(void* pObj);
extern "C" void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
    void* pObj, int type, const void* pMtx);
extern "C" void Calc__10RPGrpModelFv(void* pModel);

/**
 * @brief Object with float and flag fields
 */
struct Unk8025D1B0 {
    u8 unk0[0x120];        // at 0x0
    f32 unk120;            // at 0x120
    u8 unk124[0x278 - 0x124]; // at 0x124
    f32 unk278;            // at 0x278
    u8 unk27C[0x400 - 0x27C]; // at 0x27C
};

/**
 * @brief Object with a set of floats
 */
struct Unk8025E268 {
    u8 unk0[0x4]; // at 0x0
    f32 unk4;     // at 0x4
    f32 unk8;     // at 0x8
    f32 unkC;     // at 0xC
};

/**
 * @brief 3x4 matrix
 */
struct Mtx34 {
    f32 m[3][4]; // at 0x0
};

/**
 * @brief Three-component float vector
 */
struct Vec3 {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Prefix of the object whose vptr sits at 0x28
 */
struct Prefix28 {
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief View of the object with virtual functions at 0x28
 */
class VObj28 : public Prefix28 {
public:
    virtual void vf08();
    virtual void vf0C();
};

/**
 * @brief Object embedded at 0x474 whose first virtual returns a vector
 */
class VObj474 {
public:
    virtual Vec3 vf08();
};

/**
 * @brief Object embedded at 0x498 whose first virtual returns a vector
 */
class VObj498 {
public:
    virtual Vec3 vf08();
};

/**
 * @brief Object embedded at 0x4BC whose first virtual returns a float
 */
class VObj4BC {
public:
    virtual f32 vf08();
};

/**
 * @brief Object with a callback object at 0x48 and state fields
 */
struct Unk8025C2C8 {
    u8 unk0[0x40];   // at 0x0
    void* unk40;     // at 0x40
    u8 unk44[0x48 - 0x44]; // at 0x44
    u32 unk48;       // at 0x48
    u8 unk4C[0x50 - 0x4C]; // at 0x4C
    void* unk50;     // at 0x50
    void* unk54;     // at 0x54
    u8 unk58[0x5C - 0x58]; // at 0x58
    void* unk5C;     // at 0x5C
    u8 unk60[0xF4 - 0x60]; // at 0x60
    u8 unkF4;        // at 0xF4
    u8 unkF5;        // at 0xF5
    u8 unkF6[0xF8 - 0xF6]; // at 0xF6
    u32 unkF8;       // at 0xF8
    u8 unkFC[0x108 - 0xFC]; // at 0xFC
    u32 unk108;      // at 0x108
    u8 unk10C[0x118 - 0x10C]; // at 0x10C
    f32 unk118;      // at 0x118
    u32 unk11C;      // at 0x11C
    f32 unk120;      // at 0x120
    u8 unk124[0x268 - 0x124]; // at 0x124
    f32 unk268;      // at 0x268
    f32 unk26C;      // at 0x26C
    f32 unk270;      // at 0x270
    f32 unk274;      // at 0x274
    f32 unk278;      // at 0x278
    f32 unk27C;      // at 0x27C
    u8 unk280;       // at 0x280
    u8 unk281;       // at 0x281
    u8 unk282;       // at 0x282
    u8 unk283;       // at 0x283
    u8 unk284;       // at 0x284
    u8 unk285;       // at 0x285
    u8 unk286;       // at 0x286
    u8 unk287;       // at 0x287
    u8 unk288;       // at 0x288
    u8 unk289[0x28C - 0x289]; // at 0x289
    f32 unk28C;      // at 0x28C
    f32 unk290;      // at 0x290
    f32 unk294;      // at 0x294
    f32 unk298;      // at 0x298
    f32 unk29C;      // at 0x29C
    u8 unk2A0[0x2A8 - 0x2A0]; // at 0x2A0
    void* unk2A8;    // at 0x2A8
    u8 unk2AC[0x2B0 - 0x2AC]; // at 0x2AC
    u32 unk2B0;      // at 0x2B0
    void* unk2B4;    // at 0x2B4
    f32 unk2B8;      // at 0x2B8
    f32 unk2BC;      // at 0x2BC
    f32 unk2C0;      // at 0x2C0
    f32 unk2C4;      // at 0x2C4
    f32 unk2C8;      // at 0x2C8
    f32 unk2CC;      // at 0x2CC
    f32 unk2D0;      // at 0x2D0
    f32 unk2D4;      // at 0x2D4
    f32 unk2D8;      // at 0x2D8
    Mtx34 unk2DC;    // at 0x2DC
    f32 unk30C;      // at 0x30C
    f32 unk310[12];  // at 0x310
    f32 unk340[12];  // at 0x340
    Mtx34 unk370;    // at 0x370
    u8 unk3A0[0x3D0 - 0x3A0]; // at 0x3A0
    Mtx34 unk3D0;    // at 0x3D0
    u8 unk400[0x430 - 0x400]; // at 0x400
    f32 unk430[12];  // at 0x430
    f32 unk460;      // at 0x460
    f32 unk464;      // at 0x464
    f32 unk468;      // at 0x468
    f32 unk46C;      // at 0x46C
    f32 unk470;      // at 0x470
    VObj474 unk474;  // at 0x474
    f32 unk478;      // at 0x478
    f32 unk47C;      // at 0x47C
    f32 unk480;      // at 0x480
    f32 unk484;      // at 0x484
    f32 unk488;      // at 0x488
    f32 unk48C;      // at 0x48C
    f32 unk490;      // at 0x490
    f32 unk494;      // at 0x494
    VObj498 unk498;  // at 0x498
    f32 unk49C;      // at 0x49C
    f32 unk4A0;      // at 0x4A0
    f32 unk4A4;      // at 0x4A4
    f32 unk4A8;      // at 0x4A8
    f32 unk4AC;      // at 0x4AC
    f32 unk4B0;      // at 0x4B0
    f32 unk4B4;      // at 0x4B4
    f32 unk4B8;      // at 0x4B8
    VObj4BC unk4BC;  // at 0x4BC
    f32 unk4C0;      // at 0x4C0
    f32 unk4C4;      // at 0x4C4
    f32 unk4C8;      // at 0x4C8
    f32 unk4CC;      // at 0x4CC
    u8 unk4D0[0x4E0 - 0x4D0]; // at 0x4D0
    f32 unk4E0;      // at 0x4E0
    f32 unk4E4;      // at 0x4E4
    f32 unk4E8;      // at 0x4E8
    u8 unk4EC;       // at 0x4EC
    u8 unk4ED[3];    // at 0x4ED
};

/**
 * @brief Object with a three-entry array at 0x4D0
 */
struct Unk8025E2A8 {
    u8 unk0[0x4D0]; // at 0x0
    s32 unk4D0[3];  // at 0x4D0
};

/**
 * @brief Object with a Vec3 at 0x2B8
 */
struct Unk8025E2F8 {
    u8 unk0[0x2B8]; // at 0x0
    Vec3 unk2B8;    // at 0x2B8
};

/**
 * @brief Object with state fields up to 0x4EC
 */
struct Unk8025C5E4 {
    u8 unk0[0x48];         // at 0x0
    u32 unk48;             // at 0x48
    u8 unk4C[0x118 - 0x4C]; // at 0x4C
    f32 unk118;            // at 0x118
    u32 unk11C;            // at 0x11C
    f32 unk120;            // at 0x120
    u8 unk124;             // at 0x124
    u8 unk125[0x287 - 0x125]; // at 0x125
    u8 unk287;             // at 0x287
    u8 unk288[0x4EC - 0x288]; // at 0x288
    u8 unk4EC;             // at 0x4EC
};

/**
 * @brief Non-polymorphic base holding 0x44 bytes
 */
struct UnkD750Base {
    u8 unk0[0x44]; // at 0x0
};

/**
 * @brief Object whose vtable pointer sits at 0x44
 */
struct UnkD750 : public UnkD750Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(u16 arg0, void* pArg);
};

/**
 * @brief Object with a pointer to UnkD750 at 0xA8
 */
struct UnkD750Owner {
    u8 unk0[0xA8]; // at 0x0
    UnkD750* unkA8; // at 0xA8
};

/**
 * @brief Object with fields used by fn_8025D750
 */
struct Unk8025D750 {
    u8 unk0[0x40];          // at 0x0
    u32 unk40;              // at 0x40
    u32 unk44;              // at 0x44
    u32 unk48;              // at 0x48
    u8 unk4C[0xF8 - 0x4C];  // at 0x4C
    u32 unkF8;              // at 0xF8
    u8 unkFC[0x11C - 0xFC]; // at 0xFC
    u32 unk11C;             // at 0x11C
    f32 unk120;             // at 0x120
    u8 unk124[0x285 - 0x124]; // at 0x124
    u8 unk285;              // at 0x285
    u8 unk286[0x430 - 0x286]; // at 0x286
    u8 unk430[0x30];        // at 0x430
    f32 unk460;             // at 0x460
};

extern "C" void fn_8025E290(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x248);
}

extern "C" void fn_8025DE74(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x168);
}

extern "C" u32 fn_8025E298(u8* pObj, int index) {
    return ((u32*)(pObj + 0x4D0))[index];
}

extern "C" void fn_8025E280(void* pObj, u8* pArg) {
    fn_8025C0AC(pObj, pArg + 0x4, pArg + 0x10, *(f32*)(pArg + 0x1C));
}

extern "C" void fn_8025D1B0(Unk8025D1B0* pObj) {
    pObj->unk278 = 0.0f;
    pObj->unk120 = 0.0f;
    fn_801BEB18((u8*)pObj + 0x400);
}

extern "C" void fn_801BEFC4(Mtx34* pOut, const Mtx34* pA, const Mtx34* pB, f32 f);
extern "C" void fn_802734E0(void* pObj, int arg1, f32 arg2, int arg3);
extern f32 lbl_804BE04C;
extern f32 lbl_804BE034;
extern f32 lbl_804C3430;
extern f32 lbl_804C344C;
extern f32 lbl_804C348C;




extern "C" void fn_8025CF68(Unk8025C2C8* pObj) {
    fn_801BEB18(pObj->unk400);
    pObj->unk11C = 0;
    pObj->unk283 = 1;
}

extern "C" void fn_8025E2A8(Unk8025E2A8* pObj, s32 value) {
    for (int i = 0; i < 3; i++) {
        if (pObj->unk4D0[i] < 0) {
            pObj->unk4D0[i] = value;
            return;
        }
    }

    pObj->unk4D0[0] = pObj->unk4D0[1];
    pObj->unk4D0[1] = pObj->unk4D0[2];
    pObj->unk4D0[2] = value;
}

extern "C" bool fn_8025E2F8(Unk8025E2F8* pObj) {
    Vec3 pos;

    pos.x = pObj->unk2B8.x;
    pos.y = pObj->unk2B8.y;
    pos.z = pObj->unk2B8.z;

    if (pos.x > -0.7f && pos.x < 0.7f && pos.y > -0.5f && pos.y < 0.2f && pos.z < 0.0f) {
        return true;
    }

    return false;
}

extern "C" void fn_8025C5E4(Unk8025C5E4* pObj) {
    f32 value = fn_801BEB1C(pObj, 1.0f);

    *(f32*)(pObj->unk48 + 0xC) = value + 0.5f;
    fn_8026EB8C((void*)pObj->unk48, pObj->unk118);
    fn_8026E8EC((void*)pObj->unk48, 6, 10.0f, 0.0f);
    pObj->unk287 = 0;
    pObj->unk4EC = 0;
    pObj->unk124 = 1;
    pObj->unk120 = 0.0f;
    pObj->unk11C = 0;
}


struct UnkDE7C_Owner {
    u8 unk0[0xA4]; // at 0x0
    u32 unkA4;     // at 0xA4
};

struct UnkDE7C_Model {
    u8 unk0[0x40]; // at 0x0
    u32 unk40;     // at 0x40
};

struct UnkDE7C_ScnHolder {
    u8 unk0[0x8]; // at 0x0
    u32 unk8;     // at 0x8
};

struct UnkDE7C {
    u8 unk0[0x40];          // at 0x0
    u32 unk40;              // at 0x40
    u8 unk44[0x310 - 0x44]; // at 0x44
    u8 unk310[0x30];        // at 0x310
};

extern "C" void fn_8025DE7C(UnkDE7C* pObj) {
    u8 mtx[0x30];

    fn_8025AF38(pObj, mtx);
    UnkDE7C_Model* pModel = (UnkDE7C_Model*)((UnkDE7C_Owner*)pObj->unk40)->unkA4;
    u32 pScn = ((UnkDE7C_ScnHolder*)pModel->unk40)->unk8;
    if (pScn != 0) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            (void*)pScn, 0, mtx);
    }
    Calc__10RPGrpModelFv(pModel);
    pModel = (UnkDE7C_Model*)fn_801C1444((void*)pObj->unk40);
    pScn = ((UnkDE7C_ScnHolder*)pModel->unk40)->unk8;
    if (pScn != 0) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            (void*)pScn, 0, pObj->unk310);
    }
    Calc__10RPGrpModelFv(pModel);
}



extern "C" void fn_8025D750(Unk8025D750* pObj) {
    f32 zero = 0.0f;

    pObj->unk120 = zero;
    pObj->unk11C = 0;
    pObj->unk460 = zero;
    pObj->unk285 = 1;
    fn_8026EA24((void*)pObj->unk48, 4, 5.0f, zero);
    UnkD750* pD750 = ((UnkD750Owner*)pObj->unk40)->unkA8;
    pD750->v13((u16)pObj->unkF8, pObj->unk430);
    fn_802588A0(pObj, pObj->unk430, 0);
}

extern "C" f32 fn_8025E268(Unk8025E268* pObj) {
    f32 hi = pObj->unk8;
    f32 lo = pObj->unk4;
    f32 scale = pObj->unkC;
    return (hi - lo) * scale + lo;
}

extern f32 lbl_804BE058;
extern f32 lbl_804BE05C;
extern f32 lbl_804BDFD0;
extern "C" void fn_8025ABEC(Vec3* pOut, void* pObj);

extern f32 lbl_804BDFE0;
extern "C" void fn_8025CB9C(Unk8025C2C8* pObj) {
    f32 zero = 0.0f;

    pObj->unk283 = 0;
    pObj->unk278 = zero;
    pObj->unk120 = zero;
    *(f32*)(pObj->unk48 + 0xC) = 1.0f;
    fn_8026EA24((void*)pObj->unk48, 1, lbl_804BDFE0, zero);
}

extern f32 lbl_804BDFFC;
extern "C" void fn_8025D404(Unk8025C2C8* pObj) {
    f32 zero = 0.0f;

    pObj->unk120 = zero;
    pObj->unk11C = 0;
    pObj->unk460 = 1.0f;
    pObj->unk285 = 0;
    fn_8026E8EC((void*)pObj->unk48, 3, lbl_804BDFFC, zero);
}

extern "C" void fn_80258A74(void* pObj);
extern "C" void fn_802587B8(void* pObj);
extern "C" void fn_80258790(void* pObj);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" f32 lbl_804BE018;

/**
 * @brief Object with a matrix pair at 0x310 and a draw object at 0x2A8
 */
struct UnkE364Base {
    u8 unk0[0x28]; // at 0x0
};

struct UnkE364Vtbl : public UnkE364Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
};

/**
 * @brief Drawable owned by the object, with a vtable of its own
 */
struct UnkE364Draw {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(void* pArg);
};

/**
 * @brief Camera object whose vtable pointer sits at 0x78
 */
struct UnkE364CamBase {
    u8 unk0[0x78]; // at 0x0
};

struct UnkE364Cam : public UnkE364CamBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(void* pArg);
};

extern "C" void fn_8025E364(void* pArg) {
    u8* pObj = (u8*)pArg;
    UnkE364Vtbl* pVtbl = (UnkE364Vtbl*)pObj;

    fn_80258A74(pObj);

    pVtbl->v13();
    pVtbl->v14();

    Mtx mtx;
    PSMTXConcat((const f32(*)[4])(pObj + 0x310), (const f32(*)[4])(pObj + 0x370),
                mtx);

    UnkE364Draw* pDraw = *(UnkE364Draw**)(pObj + 0x2A8);
    for (s32 i = 0; i < 12; i++) {
        *(f32*)((u8*)pDraw + 8 + i * 4) = ((f32*)mtx)[i];
    }

    (*(UnkE364Draw**)(pObj + 0x2A8))->v4();

    if (*(u8*)(pObj + 0xF4) != 0) {
        fn_802587B8(pObj);

        if (*(u8*)(pObj + 0x287) != 0) {
            fn_80258790(pObj);
            (*(UnkE364Draw**)(pObj + 0x2A8))->v5();
        }
    }

    u8 pos[0xC];
    fn_80258978(pos, pObj);
    (*(UnkE364Cam**)(pObj + 0x5C))->v16(pos);

    f32 out[3];
    fn_8025C0AC(out, pObj + 0x2D0, pObj + 0x2C4, lbl_804BE018);
    *(f32*)(pObj + 0x2D0) = out[0];
    *(f32*)(pObj + 0x2D4) = out[1];
    *(f32*)(pObj + 0x2D8) = out[2];
}

extern "C" void fn_8025C934(Unk8025C2C8* pObj) {
    Vec3 v;

    pObj->unk283 = 0;
    f32 a = pObj->unk29C;
    pObj->unk278 = 0.0f;
    *(f32*)(pObj->unk48 + 0xC) = a;
    fn_8026EA24((void*)pObj->unk48, 2, pObj->unk290, pObj->unk294);
    fn_8025ABEC(&v, pObj);
    ((f32*)&pObj->unk49C)[0] = ((f32*)&pObj->unk4A8)[0];
    ((f32*)&pObj->unk49C)[2] = ((f32*)&pObj->unk4A8)[1];
    ((f32*)&pObj->unk49C)[1] = ((f32*)&pObj->unk4A8)[2];
    pObj->unk4A8 = v.x;
    pObj->unk4AC = v.y;
    pObj->unk4B0 = v.z;
    pObj->unk4B4 = 0.0f;
    pObj->unk4B8 = lbl_804BE058;
    pObj->unk4C0 = pObj->unk4C4;
    pObj->unk4C4 = lbl_804BDFD0;
    pObj->unk4C8 = 0.0f;
    pObj->unk4CC = lbl_804BE05C;
}

extern "C" void fn_8025C188(Vec3* pOut, void* pObj, Vec3* pVec, f32 f);
extern "C" void fn_8025BF00(void* pThis, Vec3* pVec, f32 f1, f32 f2, f32 f3, int arg4, int arg5);
extern "C" void fn_801BF308(Vec3* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_801BF32C(Vec3* pOut, Vec3* pVec, f32 f);
extern "C" int fn_8026E8D4(void* pObj);
extern Vec3 lbl_804A69FC;
extern f32 lbl_804C3430;
extern f32 lbl_804C3448;
extern f32 lbl_804C344C;
extern f32 lbl_804C348C;
extern f32 lbl_804BDFE4;
extern f32 lbl_804BDFE8;
extern f32 lbl_804BDFB4;
extern f32 lbl_804BDFB8;
extern f32 lbl_804BE060;
extern f32 lbl_804BE064;
extern f32 lbl_804BE038;
extern f32 lbl_804BE034;
extern f32 lbl_804BE050;
extern f32 lbl_804BE054;
extern f32 lbl_804BE0C8;

struct Unk8025C48 {
    u8 unk0[0xC]; // at 0x0
    f32 unkC;     // at 0xC
    f32 unk10;    // at 0x10
};

struct Unk8025C664CbBase {
    u8 unk0[0x50]; // at 0x0
};

/**
 * @brief Callback whose 0x2C slot returns a vector
 */
struct Unk8025C664Cb : public Unk8025C664CbBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual Vec3 v9(int arg);
};

/**
 * @brief Drawable whose 0x50 slot sets a colour
 */
struct Unk8025C664Draw {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(u8, u8, u8, u8);
};

/**
 * @brief Object holding a drawable at 0x3C
 */
struct Unk8025C664Owner {
    u8 unk0[0x3C];          // at 0x0
    Unk8025C664Draw* unk3C; // at 0x3C
};

extern "C" void fn_8025CFA8(Unk8025C2C8* pObj) {
    f32 dt = pObj->unk118;
    f32 t = pObj->unk120 + dt;
    pObj->unk120 = t;

    f32 ratio = t / lbl_804BE04C;
    ratio = CLAMP(0.0f, lbl_804C344C, ratio);

    Mtx34 mtx;
    fn_801BEFC4(&mtx, (Mtx34*)((u8*)pObj + 0x3A0), (Mtx34*)((u8*)pObj + 0x400), ratio);
    for (int i = 0; i < 12; i++) {
        ((f32*)&pObj->unk3D0)[i] = ((f32*)&mtx)[i];
    }

    pObj->unk4B4 += pObj->unk4B8 * dt;
    pObj->unk4B4 = CLAMP(0.0f, lbl_804C344C, pObj->unk4B4);
    pObj->unk490 += pObj->unk494 * dt;
    pObj->unk490 = CLAMP(0.0f, lbl_804C344C, pObj->unk490);

    pObj->unk278 += dt;
    f32 alpha = CLAMP(0.0f, lbl_804C348C, lbl_804BE034 * pObj->unk278);
    int alphaI = (int)alpha;

    Unk8025C664Owner* pOwner = (Unk8025C664Owner*)pObj->unk2A8;
    if (pOwner->unk3C != NULL) {
        pOwner->unk3C->v18(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    if (pObj->unk120 >= lbl_804BE04C) {
        if (pObj->unkF4 != 0) {
            fn_802734E0(pObj->unk5C, 0x18, lbl_804C344C, 0);
        }
        fn_801C48F4(pObj, (u8*)pObj + 0x1e8);
    }
}

extern "C" void fn_8025C664(Unk8025C2C8* pObj) {
    Vec3 buf5C;
    Vec3 out44;
    Vec3 vec50;
    Vec3 v8;
    Vec3 v14;
    Vec3 out20;
    Vec3 out38;
    Vec3 out2C;

    buf5C = ((Unk8025C664Cb*)pObj->unk50)->v9(0);

    f32 dt = pObj->unk118;
    fn_8025C188(&out44, pObj, &buf5C, dt);
    vec50 = out44;

    f32 f30 = 0.0f;
    f32 t = ((Unk8025C48*)pObj->unk48)->unk10;
    if (t >= lbl_804BDFE4) {
        f30 = CLAMP(0.0f, lbl_804C344C, (t - lbl_804BDFE4) / lbl_804BDFE8);
    }

    fn_8025BF00(pObj, &buf5C, dt,
                (lbl_804BDFB4 - lbl_804BE060) * f30 + lbl_804BE060,
                (lbl_804BDFB8 - lbl_804BE064) * f30 + lbl_804BE064, 1, -1);

    fn_801BF308(&out38, &lbl_804A69FC, &vec50);
    fn_801BF32C(&out2C, &out38, f30);

    vec50 = out2C;
    v8 = out2C;

    if (pObj->unkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->unk3D0.m[0][3];
    v14.y = pObj->unk3D0.m[1][3];
    v14.z = pObj->unk3D0.m[2][3];
    fn_8025C0AC(&out20, &v14, &v8, lbl_804C344C);

    v8 = out20;
    pObj->unk3D0.m[0][3] = out20.x;
    pObj->unk3D0.m[1][3] = out20.y;
    pObj->unk3D0.m[2][3] = out20.z;

    pObj->unk4B4 += pObj->unk4B8 * dt;
    pObj->unk4B4 = CLAMP(0.0f, lbl_804C344C, pObj->unk4B4);
    pObj->unk490 += pObj->unk494 * dt;
    pObj->unk490 = CLAMP(0.0f, lbl_804C344C, pObj->unk490);

    pObj->unk278 += dt;
    f32 alpha = CLAMP(0.0f, lbl_804C344C, lbl_804C348C - lbl_804BE038 * pObj->unk278);
    int alphaI = (int)alpha;

    Unk8025C664Owner* pOwner = (Unk8025C664Owner*)pObj->unk2A8;
    if (pOwner->unk3C != NULL) {
        pOwner->unk3C->v18(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    if (fn_8026E8D4((void*)pObj->unk48) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x168);
    }
}

struct Unk8025C54 {
    u8 unk0[0x8]; // at 0x0
    void* unk8;   // at 0x8
};

extern "C" void fn_80254AD0(Vec3* pOut, void* pArg);

extern "C" void fn_8025C9F4(Unk8025C2C8* pObj) {
    f32 dt = pObj->unk118;
    f32 max = lbl_804C344C;
    pObj->unk4B4 += pObj->unk4B8 * dt;
    pObj->unk4B4 = CLAMP(0.0f, max, pObj->unk4B4);
    pObj->unk490 += pObj->unk494 * dt;
    pObj->unk490 = CLAMP(0.0f, max, pObj->unk490);

    pObj->unk278 += dt;
    f32 alpha = CLAMP(0.0f, lbl_804C344C, lbl_804C348C - lbl_804BE038 * pObj->unk278);
    int alphaI = (int)alpha;

    Unk8025C664Owner* pOwner = (Unk8025C664Owner*)pObj->unk2A8;
    if (pOwner->unk3C != NULL) {
        pOwner->unk3C->v18(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    pObj->unk120 += dt;
    if (pObj->unk120 > pObj->unk298) {
        goto call;
    }
    if (pObj->unk54 != NULL) {
        Vec3 v;
        fn_80254AD0(&v, ((Unk8025C54*)pObj->unk54)->unk8);
        if (v.x < lbl_804BE0C8 || v.z < lbl_804BE0C8) {
            goto call;
        }
    }
    if (pObj->unk54 != NULL && ((u8*)((Unk8025C54*)pObj->unk54)->unk8)[0xAB] != 0) {
        goto call;
    }
    return;
call:
    fn_801C48F4(pObj, (u8*)pObj + 0x228);
}

extern "C" void fn_801BEDCC(Vec3* pOut, void* pA, void* pB, f32 t, int r0, int r1, int r2);
extern u8 lbl_804A6BB8[];
extern f32 lbl_804A69B4[3];
extern f32 lbl_804C3440;
extern f32 lbl_804C3490;

extern "C" void fn_8025CBCC(Unk8025C2C8* pObj) {
    f32 max = lbl_804C344C;
    f32 dt = pObj->unk118;
    int alphaI;
    Vec3 v;

    {
        pObj->unk4B4 += pObj->unk4B8 * dt;
        pObj->unk4B4 = CLAMP(0.0f, max, pObj->unk4B4);
        pObj->unk490 += pObj->unk494 * dt;
        pObj->unk490 = CLAMP(0.0f, max, pObj->unk490);

        pObj->unk278 += dt;
        f32 alpha = CLAMP(0.0f, max, lbl_804BE034 * pObj->unk278);
        alphaI = (int)alpha;
    }

    Unk8025C664Owner* pOwner = (Unk8025C664Owner*)pObj->unk2A8;
    if (pOwner->unk3C != NULL) {
        pOwner->unk3C->v18(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    Unk8025C48* p48 = (Unk8025C48*)pObj->unk48;
    f32 t = p48->unk10;
    if (t > lbl_804BE054) {
        p48->unkC = lbl_804C344C;
    }

    if (t >= lbl_804C3440 && t < lbl_804C3490) {
        int index = (int)t;
        f32 frac = t - (f32)index;
        f32 mtx[12];

        fn_801BEDCC((Vec3*)mtx, lbl_804A6BB8 + index * 0x30, lbl_804A6BB8 + (index + 1) * 0x30, frac,
                    0, 1, 2);

        for (int i = 0; i < 12; i++) {
            pObj->unk430[i] = mtx[i];
        }

        if (pObj->unkF5 != 0) {
            f32 tmp;
            tmp = pObj->unk430[0];
            pObj->unk430[0] = pObj->unk430[8];
            pObj->unk430[8] = tmp;
            tmp = pObj->unk430[1];
            pObj->unk430[1] = pObj->unk430[9];
            pObj->unk430[9] = tmp;
            tmp = pObj->unk430[2];
            pObj->unk430[2] = pObj->unk430[10];
            pObj->unk430[10] = tmp;
            tmp = pObj->unk430[3];
            pObj->unk430[3] = pObj->unk430[11];
            pObj->unk430[11] = tmp;
            fn_802588A0(pObj, pObj->unk430, 0);
        }
        pObj->unk460 = lbl_804C344C;
    } else {
        pObj->unk460 = 0.0f;
    }

    switch (pObj->unk11C) {
    case 0:
        if (pObj->unk278 > lbl_804BE050) {
            pObj->unk478 = pObj->unk484;
            pObj->unk47C = pObj->unk488;
            pObj->unk480 = pObj->unk48C;
            pObj->unk484 = lbl_804A69B4[0];
            pObj->unk488 = lbl_804A69B4[1];
            pObj->unk48C = lbl_804A69B4[2];
            pObj->unk490 = 0.0f;
            pObj->unk11C++;
        }
        break;

    case 1:
        if (pObj->unk278 > pObj->unk28C) {
            if (pObj->unk282 && pObj->unk281) {
                if (pObj->unk54 != NULL) {
                    fn_80254AD0(&v, ((Unk8025C54*)pObj->unk54)->unk8);
                    if (v.x < lbl_804BE0C8 || v.z < lbl_804BE0C8) {
                        fn_801C48F4(pObj, (u8*)pObj + 0x228);
                    } else {
                        fn_801C48F4(pObj, (u8*)pObj + 0x208);
                    }
                } else {
                    fn_801C48F4(pObj, (u8*)pObj + 0x228);
                }
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0x228);
            }
            pObj->unk2B8 = 0.0f;
            pObj->unk2BC = lbl_804C3448;
            pObj->unk2C0 = 0.0f;
        }
        break;
    }
}

/**
 * @brief Object whose vtable pointer sits at 0x44 (single-argument slot)
 */
struct UnkD750OneArg : public UnkD750Base {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(u16 arg0);
};

extern "C" void fn_8025C1D0(Vec3* pOut, void* pObj, f32 f);
extern "C" void fn_801BEC2C(Vec3* pOut, const void* pMtx, s32 idx);
extern Vec3 lbl_804A6EDC;
extern f32 lbl_804BDF70;
extern f32 lbl_804BDFB4;
extern f32 lbl_804BDFB8;

extern "C" void fn_8025D1C4(Unk8025C2C8* pObj) {
    Mtx34 mtx;  // at 0x80
    Vec3 v74;   // at 0x74
    Vec3 v68;   // at 0x68
    Vec3 v5c;   // at 0x5c
    Vec3 v50;   // at 0x50
    Vec3 v44;   // at 0x44
    Vec3 v38;   // at 0x38
    Vec3 v2c;   // at 0x2c
    Vec3 v20;   // at 0x20
    Vec3 v14;   // at 0x14
    Vec3 v8;    // at 0x8

    f32 dt = pObj->unk118;

    fn_8025C1D0(&v74, pObj, pObj->unk268);
    fn_8025BF00(pObj, &v74, dt, lbl_804BDFB4, lbl_804BDFB8, 1, -1);
    fn_8025C188(&v44, pObj, &v74, dt);

    v68 = v44;
    fn_801BF308(&v38, &lbl_804A69FC, &v68);
    v8 = v38;
    if (pObj->unkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->unk3D0.m[0][3];
    v14.y = pObj->unk3D0.m[1][3];
    v14.z = pObj->unk3D0.m[2][3];
    fn_8025C0AC(&v20, &v14, &v8, lbl_804BDF70);

    v8 = v20;
    pObj->unk3D0.m[0][3] = v20.x;
    pObj->unk3D0.m[1][3] = v20.y;
    pObj->unk3D0.m[2][3] = v20.z;

    UnkD750OneArg* pD750 = (UnkD750OneArg*)((UnkD750Owner*)pObj->unk40)->unkA8;
    pD750->v13((u16)pObj->unkF8);

    v5c = lbl_804A6EDC;
    if (pObj->unkF5 != 0) {
        f32 tmp = v5c.x;
        v5c.x = v5c.z;
        v5c.z = tmp;
    }

    fn_801BEC2C(&v2c, &mtx, 3);
    fn_801BF308(&v50, &v2c, &v5c);

    pObj->unk430[3] = v50.x;
    pObj->unk430[7] = v50.y;
    pObj->unk430[11] = v50.z;

    switch (pObj->unk11C) {
    case 0:
        pObj->unk460 -= lbl_804C344C / lbl_804BDFFC * dt;
        if (pObj->unk120 > lbl_804BDFFC) {
            fn_801C48F4(pObj, (u8*)pObj + 0x168);
        }
        break;
    }

    pObj->unk460 = CLAMP(0.0f, lbl_804C344C, pObj->unk460);
    pObj->unk120 += dt;
}

extern "C" void fn_8025BD6C(void* pThis, Vec3* pVec, f32 f1, f32 f2, f32 f3);
extern "C" void fn_8025C13C(Vec3* pOut, void* pObj, Vec3* pVec, f32 f);
extern f32 lbl_804BE000;
extern f32 lbl_804BE004;
extern f32 lbl_804BDFF4;
extern f32 lbl_804BDFF8;
extern f32 lbl_804BE07C;
extern f32 lbl_804BF7BC;
extern f32 lbl_804C3444;

// TODO(fork): 93% registers: the two off-track bool blocks and the dt/unk268 load order still differ
extern "C" void fn_8025D430(Unk8025C2C8* pObj) {
    Mtx34 mtx;  // at 0x80
    Vec3 v74;   // at 0x74
    Vec3 v68;   // at 0x68
    Vec3 v5c;   // at 0x5c
    Vec3 v50;   // at 0x50
    Vec3 v44;   // at 0x44
    Vec3 v38;   // at 0x38
    Vec3 v2c;   // at 0x2c
    Vec3 v20;   // at 0x20
    Vec3 v14;   // at 0x14
    Vec3 v8;    // at 0x8

    f32 dt = pObj->unk118;

    fn_8025C1D0(&v74, pObj, pObj->unk268);
    fn_8025BD6C(pObj, &v74, dt, lbl_804BE000, lbl_804BE004);
    fn_8025C13C(&v44, pObj, &v74, dt);

    v68 = v44;
    fn_801BF308(&v38, &lbl_804A69FC, &v68);
    v8 = v38;
    if (pObj->unkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->unk3D0.m[0][3];
    v14.y = pObj->unk3D0.m[1][3];
    v14.z = pObj->unk3D0.m[2][3];
    fn_8025C0AC(&v20, &v14, &v8, lbl_804BDF70);

    v8 = v20;
    pObj->unk3D0.m[0][3] = v20.x;
    pObj->unk3D0.m[1][3] = v20.y;
    pObj->unk3D0.m[2][3] = v20.z;

    UnkD750OneArg* pD750 = (UnkD750OneArg*)((UnkD750Owner*)pObj->unk40)->unkA8;
    pD750->v13((u16)pObj->unkF8);

    v5c = lbl_804A6EDC;
    if (pObj->unkF5 != 0) {
        f32 tmp = v5c.x;
        v5c.x = v5c.z;
        v5c.z = tmp;
    }

    fn_801BEC2C(&v2c, &mtx, 3);
    fn_801BF308(&v50, &v2c, &v5c);

    pObj->unk430[3] = v50.x;
    pObj->unk430[7] = v50.y;
    pObj->unk430[11] = v50.z;

    switch (pObj->unk11C) {
    case 0:
        pObj->unk460 += (lbl_804C344C / lbl_804BDFF4) * dt;
        if (pObj->unk120 > lbl_804BDFF4) {
            fn_8026EA24((void*)pObj->unk48, 5, lbl_804C3444, lbl_804C3430);
            pObj->unk460 = lbl_804C344C;
            pObj->unk120 = 0.0f;
            pObj->unk11C++;
        }
        break;

    case 1: {
        bool offTrack = pObj->unk2BC < lbl_804BE07C || pObj->unk2C0 > lbl_804BF7BC;

        if (offTrack) {
            pObj->unk120 = 0.0f;
            pObj->unk11C++;
        }
        break;
    }

    case 2:
        if (pObj->unk120 > lbl_804BDFF8) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1a8);
        } else {
            bool offTrack = pObj->unk2BC < lbl_804BE07C || pObj->unk2C0 > lbl_804BF7BC;

            if (!offTrack) {
                pObj->unk11C = 1;
            }
        }
        break;
    }

    pObj->unk460 = CLAMP(0.0f, lbl_804C344C, pObj->unk460);
    pObj->unk120 += dt;
}

/**
 * @brief Callback object at 0x50 with draw and timer slots
 */
struct UnkD7D8Cb {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8(Vec3* pVec);
    virtual void v9();
    virtual void v10();
    virtual f32 v11(f32 f);
    virtual void v12();
    virtual void v13();
    virtual void v14(f32 f);
};

extern "C" void fn_802539B8(void* pObj, void* pArg);
extern "C" void fn_8025A694(Vec3* pOut, void* pObj, f32* pArg);
extern "C" void fn_8025A80C(void* pObj, void* pArg);
extern f32 lbl_804BDF2C;
extern f32 lbl_804BDF48;
extern f32 lbl_804BDF84;
extern f32 lbl_804BDFCC;
extern f32 lbl_804BDFD0;
extern f32 lbl_804BE044;
extern f32 lbl_804BE074;
extern f32 lbl_804BE078;
extern f32 lbl_804BF79C;
extern f32 lbl_804BF7B8;
extern f32 lbl_804C3494;
extern f32 lbl_804C3458;
extern f32 lbl_804BE048;

extern "C" void fn_8025D7D8(Unk8025C2C8* pObj) {
    Vec3 v6c;   // at 0x6c
    Vec3 v60;   // at 0x60
    Vec3 v54;   // at 0x54
    Vec3 v48;   // at 0x48
    Vec3 v3c;   // at 0x3c
    Vec3 v30;   // at 0x30
    Vec3 v24;   // at 0x24
    Vec3 v18;   // at 0x18
    Vec3 vc;    // at 0xc
    f32 f8;     // at 0x8

    f32 dt = pObj->unk118;
    f32 t = pObj->unk268;
    UnkD7D8Cb* pCb = (UnkD7D8Cb*)pObj->unk50;

    fn_8025C1D0(&v6c, pObj, t);
    fn_8025BF00(pObj, &v6c, dt, lbl_804BDFB4, lbl_804BDFB8, 1, -1);
    fn_8025C188(&v48, pObj, &v6c, dt);

    v60 = v48;
    fn_801BF308(&v3c, &lbl_804A69FC, &v60);
    vc = v3c;
    if (pObj->unkF5 != 0) {
        vc.x = vc.x * lbl_804C3448;
    }

    v18.x = pObj->unk3D0.m[0][3];
    v18.y = pObj->unk3D0.m[1][3];
    v18.z = pObj->unk3D0.m[2][3];
    fn_8025C0AC(&v24, &v18, &vc, lbl_804C344C);

    vc = v24;
    pObj->unk3D0.m[0][3] = v24.x;
    pObj->unk3D0.m[1][3] = v24.y;
    pObj->unk3D0.m[2][3] = v24.z;

    if (pObj->unk464 >= lbl_804C3430) {
        pObj->unk464 += dt;
        if (pObj->unk464 > lbl_804BE044) {
            if (pObj->unk54 != NULL) {
                fn_802539B8((void*)pObj->unk2B0, pObj->unk54);
                f8 = lbl_804C3430;
                fn_8025A694(&v30, pObj, &f8);
                pObj->unk468 = v30.x;
                pObj->unk46C = v30.y;
                pObj->unk470 = v30.z;
                f32 d = CLAMP(0.0f, lbl_804C3494, f8 * lbl_804BDFCC);
                pObj->unk4C0 = lbl_804BDFD0;
                pObj->unk4C4 = d;
                pObj->unk464 = lbl_804C3448;
            }
        }
    }

    f32 alpha = CLAMP(lbl_804C3430, lbl_804C348C, lbl_804BE034 * lbl_804C3430);
    int alphaI = (int)alpha;

    Unk8025C664Owner* pOwner = (Unk8025C664Owner*)pObj->unk2A8;
    if (pOwner->unk3C != NULL) {
        pOwner->unk3C->v18(0xFF, 0xFF, 0xFF, (u8)alphaI);
    }

    if (t == 0.0f) {
        pObj->unk26C = pCb->v11(lbl_804BDF2C);
    }

    if (t >= pObj->unk26C) {
        f8 = 0.0f;
        v54.x = f8;
        v54.y = f8;
        v54.z = lbl_804BDF2C;
        pCb->v8(&v54);
        f32 d = pObj->unk470 - pObj->unk468;
        pCb->v14(d);

        f32 len2 = pObj->unk468 * pObj->unk468 + pObj->unk46C * pObj->unk46C +
                   pObj->unk470 * pObj->unk470;
        pObj->unk4C8 = lbl_804C3430;
        pObj->unk4CC = lbl_804BE048;
        bool hit = len2 <= lbl_804C3458;
        if (hit) {
            pObj->unk46C += d;
            fn_8025A80C(pObj, (u8*)pObj + 0x468);
        }

        *(f32*)(pObj->unk48 + 0xC) = lbl_804BDF84;
        fn_8026EA24((void*)pObj->unk48, 0, lbl_804BDF48, lbl_804BF79C);
        pObj->unk280 = 1;
        pObj->unk281 = 0;
        f32 one = lbl_804C344C;
        for (int i = 0; i < 12; i++) {
            ((f32*)((u8*)pObj + 0x3A0))[i] = ((f32*)&pObj->unk3D0)[i];
        }
        if (pObj->unkF4 != 0) {
            fn_802734E0(pObj->unk5C, 4, one, pObj->unk108);
            fn_802734E0(pObj->unk5C, 5, one, pObj->unk108);
        }
        fn_801C48F4(pObj, (u8*)pObj + 0x1c8);
    } else if (pObj->unk284 != 0) {
        bool inBox = __fabs(pObj->unk2B8) < lbl_804BE074 && pObj->unk2BC > lbl_804BE078 &&
                     pObj->unk2C0 < lbl_804BF7B8;
        if (inBox) {
            fn_801C48F4(pObj, (u8*)pObj + 0x188);
        }
    }
}

extern "C" void fn_8025967C(Unk8025C2C8* pObj, f32 value);
extern "C" void fn_80258CF8(Unk8025C2C8* pObj, f32 value);
extern "C" void fn_80259164(Unk8025C2C8* pObj, const f32* pScale, void* pMtx);
extern "C" void fn_802590E0(Unk8025C2C8* pObj, f32 value);
extern "C" int fn_8025B2C0(Unk8025C2C8* pObj, f32 value);
extern "C" void fn_80254AAC(u8* pObj);
extern "C" void fn_8025DF10(Unk8025C2C8* pObj, f32 value);
extern "C" void fn_801BEA7C(void* pObject);
extern "C" void __register_global_object(void* pObject, void* pDestructor, void* pTable);
extern f32 lbl_804BE0C0;
extern "C" s8 lbl_804BF7AD;
extern "C" f32 lbl_804A6F24[3];
extern char lbl_804A6F18[];

/**
 * @brief View of the shared static block based at lbl_804A69A8
 */
struct Unk804A69A8 {
    u8 pad_00[0xC];          // at 0x0
    f32 vec0C[3];            // at 0xC
    u8 pad_18[0x24 - 0x18];   // at 0x18
    f32 vec24[3];            // at 0x24
    u8 pad_30[0x54 - 0x30];   // at 0x30
    f32 vec54[3];            // at 0x54
    u8 pad_60[0x138 - 0x60];  // at 0x60
    Mtx34 mtx138;            // at 0x138
    Mtx34 mtx168;            // at 0x168
    u8 pad_198[0x588 - 0x198]; // at 0x198
    u8 chain588[0xC];         // at 0x588
    f32 vec594[3];           // at 0x594
    u8 chain5A0[0xC];         // at 0x5A0
    f32 vec5AC[3];           // at 0x5AC
    u8 chain5B8[0xC];         // at 0x5B8
    f32 vec5C4[3];           // at 0x5C4
};
extern "C" Unk804A69A8 lbl_804A69A8;

extern "C" void fn_8025ABEC(Vec3* pOut, void* pObj);
extern "C" void fn_801BF088(Quaternion* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_801BEB14(Mtx34* pMtx, Quaternion* pQuat);
extern "C" void fn_801BEAF4(Mtx34* pMtx, f32* pVec);
extern "C" void fn_801BF308(Vec3* pOut, Vec3* pA, Vec3* pB);
extern f32 lbl_804BE040;
extern f32 lbl_804BE03C;
extern "C" s8 lbl_804BF7B4;
extern "C" s8 lbl_804BF7B5;

/**
 * @brief Updates the object's timers and state for a frame
 *
 * @param pObj Object
 * @param flag State flag stored at 0x288
 * @param arg1 Delta time
 * @param arg2 Value stored at 0x268
 */
/**
 * @brief Updates the object's timers and state for a frame
 *
 * @param pObj Object
 * @param flag State flag stored at 0x288
 * @param arg1 Delta time
 * @param arg2 Value stored at 0x268
 */
extern "C" void fn_8025E4CC(Unk8025C2C8* pObj, u8 flag, f32 arg1, f32 arg2) {
    if (pObj->unk270 > 0.0f) {
        pObj->unk270 -= arg1;
        arg1 = arg1 * pObj->unk274;
    }

    fn_8025967C(pObj, arg1);
    void* p2B4 = pObj->unk2B4;
    pObj->unk118 = arg1;
    pObj->unk268 = arg2;
    pObj->unk288 = flag;
    if (p2B4 != NULL && *(u8*)((u8*)p2B4 + 0x485) != 0) {
        pObj->unk280 = 0;
        pObj->unk464 = 0.0f;
    }

    ((VObj28*)pObj)->vf0C();

    if (pObj->unk285 != 0) {
        f32 value = pObj->unk30C + lbl_804BE0C0 * arg1;
        pObj->unk30C = value;
        if (value > lbl_804C344C) {
            pObj->unk30C = lbl_804C344C;
        }
    } else {
        f32 value = pObj->unk30C - lbl_804BE0C0 * arg1;
        pObj->unk30C = value;
        if (value < 0.0f) {
            pObj->unk30C = 0.0f;
        }
    }

    fn_80258CF8(pObj, arg1);

    if (!lbl_804BF7AD) {
        lbl_804A6F24[0] = lbl_804C344C;
        lbl_804A6F24[1] = lbl_804C344C;
        lbl_804A6F24[2] = lbl_804C344C;
        __register_global_object(lbl_804A6F24, (void*)fn_801BEA7C, lbl_804A6F18);
        lbl_804BF7AD = 1;
    }

    fn_80259164(pObj, lbl_804A6F24, (u8*)pObj + 0x7C);
    fn_802590E0(pObj, arg1);
    fn_8025DF10(pObj, arg1);

    u8* p54 = (u8*)pObj->unk54;
    if (p54 != NULL) {
        u8 flag2 = *(u8*)(p54 + 0xD);
        u8* p8 = *(u8**)(p54 + 0x8);
        if (flag2 != 0 && *(u8*)(p8 + 0xAD) == 0 && *(u8*)(p8 + 0xA8) == 0) {
            if (fn_8025B2C0(pObj, arg1) != 0) {
                fn_80254AAC(p8);
            }
        }
    }

    for (int i = 0; i < 12; i++) {
        pObj->unk340[i] = pObj->unk310[i];
    }
}

/**
 * @brief Object pointed to by 0x2A8, with a virtual at 0x14
 */
class VObj2A8 {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
};

extern "C" void fn_80259688(Unk8025C2C8* pObj);
extern "C" void fn_801BEB00(Mtx34* pMtx, f32 x, f32 y, f32 z);
extern "C" void fn_801C4914(Unk8025C2C8* pObj);
extern f32 lbl_804BDF50;
extern f32 lbl_804BDF54;
extern f32 lbl_804C349C;
extern f32 lbl_804BE01C;
extern f32 lbl_804BE020;

/**
 * @brief Resets the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_8025E714(Unk8025C2C8* pObj) {
    Vec3 v8;

    fn_80259688(pObj);

    pObj->unk2B8 = 0.0f;
    pObj->unk2BC = 1.0f;
    pObj->unk2C0 = 0.0f;
    pObj->unk2C4 = 0.0f;
    pObj->unk2C8 = 1.0f;
    pObj->unk2CC = 0.0f;
    pObj->unk2D0 = 0.0f;
    pObj->unk2D4 = 1.0f;
    pObj->unk2D8 = 0.0f;
    fn_801BEB18(&lbl_804A69A8.mtx138);

    lbl_804A69A8.mtx138.m[0][3] = lbl_804A69A8.vec24[0];
    lbl_804A69A8.mtx138.m[1][3] = lbl_804A69A8.vec24[1];
    lbl_804A69A8.mtx138.m[2][3] = lbl_804A69A8.vec24[2];
    fn_801BEB18(&lbl_804A69A8.mtx168);
    fn_801BEB00(&lbl_804A69A8.mtx168, 0.0f, lbl_804BDF50, 0.0f);

    fn_801BEB18(&pObj->unk370);
    if (pObj->unkF5 != 0) {
        fn_801BEB00(&pObj->unk370, 0.0f, lbl_804BDF54 - lbl_804C349C, 0.0f);
    } else {
        fn_801BEB00(&pObj->unk370, 0.0f, lbl_804BDF54, 0.0f);
    }

    ((VObj2A8*)pObj->unk2A8)->vf14();
    fn_801C4914(pObj);

    pObj->unk268 = 0.0f;
    pObj->unk26C = 0.0f;
    pObj->unk278 = 0.0f;
    pObj->unk27C = 0.0f;
    pObj->unk280 = 0;
    pObj->unk281 = 0;
    pObj->unk283 = 0;
    pObj->unk285 = 0;
    pObj->unk287 = 1;
    pObj->unk288 = 0;
    pObj->unk4EC = 0;
    pObj->unk4E8 = 0.0f;
    pObj->unk4E4 = 0.0f;
    pObj->unk4E0 = 0.0f;
    pObj->unk464 = 1.0f;
    pObj->unk468 = 0.0f;
    pObj->unk46C = 0.0f;
    pObj->unk470 = 0.0f;
    pObj->unk478 = lbl_804A69A8.vec0C[0];
    pObj->unk47C = lbl_804A69A8.vec0C[1];
    pObj->unk480 = lbl_804A69A8.vec0C[2];
    pObj->unk484 = lbl_804A69A8.vec0C[0];
    pObj->unk488 = lbl_804A69A8.vec0C[1];
    pObj->unk48C = lbl_804A69A8.vec0C[2];
    pObj->unk490 = 0.0f;
    pObj->unk494 = 0.0f;

    fn_8025ABEC(&v8, pObj);
    pObj->unk49C = v8.x;
    pObj->unk4A0 = v8.y;
    pObj->unk4A4 = v8.z;
    pObj->unk4A8 = v8.x;
    pObj->unk4AC = v8.y;
    pObj->unk4B0 = v8.z;
    pObj->unk4B4 = 0.0f;
    pObj->unk4B8 = 0.0f;
    pObj->unk4C0 = lbl_804BE01C;
    pObj->unk4C4 = lbl_804BE020;
    pObj->unk4C8 = lbl_804C344C;
    pObj->unk4CC = 0.0f;
    fn_801BEB18(&pObj->unk430);
    pObj->unk460 = 0.0f;
    fn_801BEB18((Mtx34*)&pObj->unk2DC);
    pObj->unk30C = 0.0f;
}

extern "C" void fn_8026EAC8(void* pObj, int arg1, f32 arg2);
extern f32 lbl_804BDF4C;
extern f32 lbl_804C3498;
extern "C" s8 lbl_804BF7B6;

/**
 * @brief Initializes the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_8025DC58(Unk8025C2C8* pObj) {
    Vec3 v14;
    Vec3 v8;
    Vec3 out20;
    Vec3 v2C;
    f32* pVec = lbl_804A69A8.vec5C4;

    *(f32*)((u8*)pObj->unk48 + 0xC) = lbl_804C344C;
    fn_8026EB8C((void*)pObj->unk48, pObj->unk118);
    if (pObj->unk288 != 0) {
        fn_8026EAC8((void*)pObj->unk48, 3, lbl_804C3430);
    } else {
        fn_8026E8EC((void*)pObj->unk48, 3, lbl_804BDF4C, lbl_804C3430);
    }

    pObj->unk464 = lbl_804C3448;

    if (!lbl_804BF7B6) {
        pVec[0] = lbl_804C3430;
        pVec[1] = lbl_804C3430;
        pVec[2] = lbl_804C3430;
        __register_global_object(pVec, (void*)fn_801BEA7C, lbl_804A69A8.chain5B8);
        lbl_804BF7B6 = 1;
    }

    pObj->unk478 = pVec[0];
    pObj->unk47C = pVec[1];
    pObj->unk480 = pVec[2];
    pObj->unk484 = pVec[0];
    pObj->unk488 = pVec[1];
    pObj->unk48C = pVec[2];
    pObj->unk490 = lbl_804C3430;
    pObj->unk494 = lbl_804C3430;

    fn_8025ABEC(&v2C, pObj);
    pObj->unk49C = v2C.x;
    pObj->unk4A0 = v2C.y;
    pObj->unk4A4 = v2C.z;
    pObj->unk4A8 = v2C.x;
    pObj->unk4AC = v2C.y;
    pObj->unk4B0 = v2C.z;
    pObj->unk4B4 = lbl_804C3430;
    pObj->unk4B8 = lbl_804C3430;
    pObj->unk26C = lbl_804C3498;
    pObj->unk470 = lbl_804C3430;
    pObj->unk46C = lbl_804C3430;
    pObj->unk468 = lbl_804C3430;
    pObj->unk4C0 = lbl_804BDFD0;
    pObj->unk4C4 = lbl_804BDFD0;
    pObj->unk4C8 = lbl_804C3430;
    pObj->unk4CC = lbl_804C3430;
    pObj->unk283 = 0;
    pObj->unk285 = 0;
    pObj->unk460 = lbl_804C3430;
    pObj->unk287 = 1;

    v8.x = lbl_804A69A8.vec54[0];
    v8.y = lbl_804A69A8.vec54[1];
    v8.z = lbl_804A69A8.vec54[2];
    if (pObj->unkF5 != 0) {
        v8.x = v8.x * lbl_804C3448;
    }

    v14.x = pObj->unk3D0.m[0][3];
    v14.y = pObj->unk3D0.m[1][3];
    v14.z = pObj->unk3D0.m[2][3];
    fn_8025C0AC(&out20, &v14, &v8, lbl_804C344C);

    pObj->unk3D0.m[0][3] = out20.x;
    pObj->unk3D0.m[1][3] = out20.y;
    pObj->unk3D0.m[2][3] = out20.z;
}

/**
 * @brief Updates the object's transform and matrices
 *
 * @param pObj Object
 * @param dt Delta time
 */
extern "C" void fn_8025DF10(Unk8025C2C8* pObj, f32 dt) {
    Mtx34 mtx140;
    Mtx34 mtx110;
    Mtx34 mtxE0;
    Mtx34 mtxB0;
    Mtx34 mtx80;
    Vec3 saved;
    Vec3 offset;
    Vec3 savedScale;
    Vec3 scale;
    Quaternion q;
    Vec3 v38;
    Vec3 v;
    Vec3 v14;
    Vec3 v8;

    f32 f31 = dt;

    UnkD750* pD750 = ((UnkD750Owner*)pObj->unk40)->unkA8;
    pD750->v13((u16)pObj->unkF8, &mtx140);
    fn_802588A0(pObj, &mtx140, 0);
    fn_801BEFC4(&mtx80, &mtx140, (Mtx34*)pObj->unk430, pObj->unk460);
    for (int i = 0; i < 12; i++) {
        ((f32*)&mtx140)[i] = ((f32*)&mtx80)[i];
    }
    fn_802588A0(pObj, &mtx140, 0);

    if (!lbl_804BF7B4) {
        lbl_804A69A8.vec594[0] = lbl_804C3430;
        lbl_804A69A8.vec594[1] = lbl_804C3430;
        lbl_804A69A8.vec594[2] = lbl_804C3430;
        __register_global_object(lbl_804A69A8.vec594, (void*)fn_801BEA7C, lbl_804A69A8.chain588);
        lbl_804BF7B4 = 1;
    }

    saved.x = mtx140.m[0][3];
    saved.y = mtx140.m[1][3];
    saved.z = mtx140.m[2][3];
    mtx140.m[0][3] = lbl_804A69A8.vec594[0];
    mtx140.m[1][3] = lbl_804A69A8.vec594[1];
    mtx140.m[2][3] = lbl_804A69A8.vec594[2];

    fn_8025ABEC(&scale, pObj);
    savedScale = scale;
    v = pObj->unk498.vf08();
    offset = v;
    fn_801BF088(&q, &savedScale, &offset);
    fn_801BEB14(&mtx110, &q);

    if (!lbl_804BF7B5) {
        lbl_804A69A8.vec5AC[0] = lbl_804C3448;
        lbl_804A69A8.vec5AC[1] = lbl_804C3430;
        lbl_804A69A8.vec5AC[2] = lbl_804C344C;
        __register_global_object(lbl_804A69A8.vec5AC, (void*)fn_801BEA7C, lbl_804A69A8.chain5A0);
        lbl_804BF7B5 = 1;
    }

    pObj->unk4C8 += pObj->unk4CC * f31;
    pObj->unk4C8 = CLAMP(0.0f, lbl_804C344C, pObj->unk4C8);

    f31 = pObj->unk4BC.vf08();
    fn_801BEAF4(&mtxE0, lbl_804A69A8.vec5AC);
    v14 = pObj->unk474.vf08();

    v38 = v14;
    v38.y -= f31 * (f31 < 0.0f ? lbl_804BE040 : lbl_804BE03C);
    fn_801BF308(&v8, &saved, &v38);

    mtx110.m[0][3] = v8.x;
    mtx110.m[1][3] = v8.y;
    mtx110.m[2][3] = v8.z;
    PSMTXConcat((const f32(*)[4])&mtx110, (const f32(*)[4])&mtxE0, (f32(*)[4])&mtxB0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&mtx140, (f32(*)[4])&mtxB0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&lbl_804A69A8.mtx138, (f32(*)[4])&mtxB0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&lbl_804A69A8.mtx168, (f32(*)[4])&mtxB0);
    fn_802588A0(pObj, &mtxB0, 0);
    PSMTXConcat((const f32(*)[4])&mtxB0, (const f32(*)[4])&pObj->unk3D0, (f32(*)[4])&pObj->unk310);
}
