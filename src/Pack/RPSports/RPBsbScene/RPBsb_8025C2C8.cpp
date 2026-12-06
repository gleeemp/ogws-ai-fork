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
 * @brief Object with a callback object at 0x48 and state fields
 */
struct Unk8025C2C8 {
    u8 unk0[0x48];   // at 0x0
    u32 unk48;       // at 0x48
    u8 unk4C[0x11C - 0x4C]; // at 0x4C
    u32 unk11C;      // at 0x11C
    f32 unk120;      // at 0x120
    u8 unk124[0x278 - 0x124]; // at 0x124
    f32 unk278;      // at 0x278
    u8 unk27C[0x283 - 0x27C]; // at 0x27C
    u8 unk283;       // at 0x283
    u8 unk284;       // at 0x284
    u8 unk285;       // at 0x285
    u8 unk286[0x290 - 0x286]; // at 0x286
    f32 unk290;      // at 0x290
    f32 unk294;      // at 0x294
    u8 unk298[0x29C - 0x298]; // at 0x298
    f32 unk29C;      // at 0x29C
    u8 unk2A0[0x400 - 0x2A0]; // at 0x2A0
    u8 unk400[0x460 - 0x400]; // at 0x400
    f32 unk460;      // at 0x460
    u8 unk464[0x49C - 0x464]; // at 0x464
    f32 unk49C;      // at 0x49C
    f32 unk4A0;      // at 0x4A0
    f32 unk4A4;      // at 0x4A4
    f32 unk4A8;      // at 0x4A8
    f32 unk4AC;      // at 0x4AC
    f32 unk4B0;      // at 0x4B0
    f32 unk4B4;      // at 0x4B4
    f32 unk4B8;      // at 0x4B8
    u8 unk4BC[0x4C0 - 0x4BC]; // at 0x4BC
    f32 unk4C0;      // at 0x4C0
    f32 unk4C4;      // at 0x4C4
    f32 unk4C8;      // at 0x4C8
    f32 unk4CC;      // at 0x4CC
};

/**
 * @brief Object with a three-entry array at 0x4D0
 */
struct Unk8025E2A8 {
    u8 unk0[0x4D0]; // at 0x0
    s32 unk4D0[3];  // at 0x4D0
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
