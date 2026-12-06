#include <Pack/types_pack.h>

// Forward declarations
struct UnkScene;

// Extern Functions
extern "C" void fn_802651C4(u32 arg);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" void fn_80267584(u32 arg);
extern "C" void fn_801C4914(u32 arg);
extern "C" u32 fn_802656A4(void* pObj, u32 arg1, u32 arg2);
extern "C" void fn_8025762C(u32 arg0, int arg1, u32 arg2, u32 arg3, u32 arg4);
extern "C" void fn_8027162C(void* pObj);
extern "C" void fn_802718C8(void* pObj, f32 arg);
extern "C" void fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_80272884(void* pObj);
extern "C" void fn_8024F204(void* pObj, int arg);
extern "C" u32 fn_80271EE8(void* pObj);
extern "C" void fn_80278AF4(void* pObj, int arg);
extern "C" void fn_80271ADC(void* pObj);
extern "C" void fn_801BFD48(void* pObj, int arg1, int arg2);
extern "C" void fn_80283FE0(void* pObj, int arg1, int arg2);
extern "C" void fn_80271228(void* pObj, void* pArg, f32 f);
extern "C" void fn_80256B10(void* pObj, void* pArg);
extern "C" void fn_80268754(void* pObj);
extern "C" s32 fn_8027F8F0(void* pObj);
extern "C" void fn_80271564(f32 f);
extern "C" void fn_80271170(void* pObj, s32 arg);
extern "C" void fn_80270EBC(void* pObj);
extern "C" void fn_80274E98(void* pObj);
extern "C" f32 lbl_804C32B8;
extern "C" void fn_8027169C(void* pObj, void* pArg);
extern "C" void fn_80278C80(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80278C6C(void* pObj, s32 arg0, s32 arg1);
extern "C" void* fn_802640B0(void* pObj, s32 arg);
extern "C" void fn_80257610(void* pArg, s32 arg);
extern "C" void fn_80275A44(void* pObj, s32 arg);
extern "C" void fn_80257738(void* pObj, s32 arg);
extern "C" f32 lbl_804BDE38;
extern "C" f32 lbl_804BDE3C;
extern "C" f32 lbl_804BDE34;
extern "C" void fn_80271580(f32 f);
extern "C" void fn_801F5634(void* pObj, s32 arg1, s32 arg2, void* pArg);
extern "C" void fn_8026DFA0(u32 arg0, s32 arg1);
extern "C" void fn_8025E290(void* pObj);
extern "C" void fn_80270F58(UnkScene* pObj, s32 arg);
extern "C" void fn_80271008(UnkScene* pObj, s32 arg);
extern "C" u8 lbl_804C3304;
extern "C" u8 lbl_804C3305;
extern "C" u8 lbl_804C3306;
extern "C" u8 lbl_804C3307;

// Extern Data
extern "C" void* lbl_804BF840;
extern "C" void* lbl_804BF730;

/**
 * @brief Object with a table of virtual functions
 */
class UnkVirtual {
public:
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
};

/**
 * @brief Polymorphic object whose vtable pointer sits at 0x28
 */
struct UnkBase28 {
    u8 pad[0x28]; // at 0x0
};

class UnkVirtual28 : public UnkBase28 {
public:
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
    virtual void v10(f32 f);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34(void* pArg);
    virtual void v35();
};

/**
 * @brief Polymorphic object with one float parameter
 */
class UnkVirtualF {
public:
    virtual void v0();
    virtual void v1(f32 f);
};

/**
 * @brief Object with a pointer at 0x2B0
 */
struct Unk8024F1FC {
    u8 unk0[0x2B0]; // at 0x0
    u32 unk2B0;     // at 0x2B0
};

/**
 * @brief Object with fields at 0xF8/0xFC and a pointer at 0x118
 */
struct Unk8024FE48 {
    u8 unk0[0xF8];   // at 0x0
    f32 unkF8;       // at 0xF8
    u32 unkFC;       // at 0xFC
    u8 unk100[0x18]; // at 0x100
    u32 unk118;      // at 0x118
};

/**
 * @brief Object with a field at 0xF8 and a pointer at 0x278
 */
struct Unk8024FF90 {
    u8 unk0[0xF8];         // at 0x0
    f32 unkF8;             // at 0xF8
    u8 unkFC[0x278 - 0xFC]; // at 0xFC
    u32 unk278;            // at 0x278
};

/**
 * @brief Object with fields at 0xF8/0xFC
 */
struct Unk802507B8 {
    u8 unk0[0xF8]; // at 0x0
    f32 unkF8;     // at 0xF8
    u32 unkFC;     // at 0xFC
};

/**
 * @brief Non-polymorphic base holding 0x28 bytes
 */
struct UnkBase0x28 {
    u8 unk0[0x28]; // at 0x0
};

/**
 * @brief Object whose vtable pointer sits at 0x28
 */
struct Unk8025198C : public UnkBase0x28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 unk2C[0xF0 - 0x2C]; // at 0x2C
    f32 unkF0;            // at 0xF0
};

/**
 * @brief Baseball scene with a large set of sub-objects
 */
struct UnkScene {
    u8 unk0[0x28];   // at 0x0
    UnkVirtual* unk28; // at 0x28
    u8 unk2C[0xC4];  // at 0x2C
    f32 unkF0;       // at 0xF0
    f32 unkF4;       // at 0xF4
    f32 unkF8;       // at 0xF8
    u32 unkFC;       // at 0xFC
    u32 unk100;      // at 0x100
    u8 unk104[0x4];  // at 0x104
    u32 unk108;      // at 0x108
    u32 unk10C;      // at 0x10C
    u8 unk110[0x8];  // at 0x110
    u32 unk118;      // at 0x118
    u32 unk11C;      // at 0x11C
    u32 unk120;      // at 0x120
    u8 unk124[0x4];  // at 0x124
    u32 unk128;      // at 0x128
    u8 unk12C[0x18]; // at 0x12C
    u8 unk144[0xE0]; // at 0x144
    u32 unk224;      // at 0x224
    u32 unk228;      // at 0x228
    u8 unk22C[0x4C]; // at 0x22C
    u32 unk278;      // at 0x278
    u32 unk27C;      // at 0x27C
    u32 unk280;      // at 0x280
    u32 unk284;      // at 0x284
    u32 unk288;      // at 0x288
    u32 unk28C;      // at 0x28C
    u32 unk290;      // at 0x290
    u32 unk294;      // at 0x294
    u8 unk298[0x18]; // at 0x298
    u32 unk2B0;      // at 0x2B0
    u32 unk2B4;      // at 0x2B4
    u32 unk2B8;      // at 0x2B8
    u32 unk2BC;      // at 0x2BC
};

/**
 * @brief Object with a pointer at 0x180
 */
struct Unk8024F460_2 {
    u8 unk0[0x180];  // at 0x0
    u32 unk180;      // at 0x180
};

/**
 * @brief Object with a field at 0x60
 */
struct Unk8024F460_1 {
    u8 unk0[0x60]; // at 0x0
    u32 unk60;     // at 0x60
};

/**
 * @brief Object with state fields at 0x20F/0x274/0x27C/0x280
 */
struct Unk80250AD0Obj {
    u8 unk0[0x20F];       // at 0x0
    u8 unk20F;           // at 0x20F
    u8 unk210[0x64];     // at 0x210
    u32 unk274;          // at 0x274
    u8 unk278[0x4];      // at 0x278
    u32 unk27C;          // at 0x27C
    u32 unk280;          // at 0x280
};

extern "C" void fn_8024F1FC(Unk8024F1FC* pObj) {
    fn_802651C4(pObj->unk2B0);
}

extern "C" void fn_8024F5E4() {}

extern "C" void fn_8024F5E8() {}

extern "C" void fn_8024F5EC() {}

/**
 * @brief Updates the widgets of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8024FE60(void* pObj) {
    f32 f = *(f32*)((u8*)pObj + 0xF0);

    fn_80271228(pObj, *(void**)((u8*)pObj + 0x128), f);

    u32 v128 = *(u32*)((u8*)pObj + 0x128);
    *(u32*)((u8*)*(void**)((u8*)pObj + 0x11C) + 0x54) = v128;
    ((UnkVirtual28*)*(void**)((u8*)pObj + 0x11C))->v10(f);

    *(u32*)((u8*)*(void**)((u8*)pObj + 0x2B0) + 0x14) = v128;
    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B0))->v1(f);

    fn_80256B10(*(void**)*(void**)((u8*)pObj + 0x100),
                *(void**)((u8*)pObj + 0x2B0));

    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B4))->v1(f);

    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B8))->v1(f);

    ((UnkVirtual28*)pObj)->v34(
        *(void**)((u8*)*(void**)((u8*)pObj + 0x118) + 0xEC));

    fn_80268754(*(void**)((u8*)pObj + 0x118));

    *(f32*)((u8*)*(void**)((u8*)pObj + 0x278) + 0x1DC) = f;
    ((UnkVirtual28*)*(void**)((u8*)pObj + 0x278))->v1();

    if (fn_8027F8F0(*(void**)((u8*)pObj + 0x278)) != 0) {
        fn_801C48F4(pObj, (u8*)pObj + 0x1C4);
    }
}


/**
 * @brief Updates the widgets and the state of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8024FFA0(void* pObj) {
    fn_80271564(*(f32*)((u8*)pObj + 0xF0));

    f32 f = *(f32*)((u8*)pObj + 0xF0);
    u32 v128 = *(u32*)((u8*)pObj + 0x128);

    *(u32*)((u8*)*(void**)((u8*)pObj + 0x11C) + 0x54) = v128;
    ((UnkVirtual28*)*(void**)((u8*)pObj + 0x11C))->v10(f);

    *(u32*)((u8*)*(void**)((u8*)pObj + 0x2B0) + 0x14) = v128;
    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B0))->v1(f);

    fn_80256B10(*(void**)*(void**)((u8*)pObj + 0x100),
                *(void**)((u8*)pObj + 0x2B0));

    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B4))->v1(f);
    ((UnkVirtualF*)*(void**)((u8*)pObj + 0x2B8))->v1(f);

    f32 sum = *(f32*)((u8*)pObj + 0xF8) + *(f32*)((u8*)pObj + 0xF0);
    *(f32*)((u8*)pObj + 0xF8) = sum;

    switch (*(s32*)((u8*)pObj + 0xFC)) {
    case 0:
        if (sum > lbl_804BDE38) {
            fn_80271170(pObj, 0x4E);
            fn_80270EBC(pObj);
            fn_80274E98(*(void**)((u8*)pObj + 0x280));
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            (*(s32*)((u8*)pObj + 0xFC))++;
        }
        break;
    case 1:
        if (sum > lbl_804BDE3C) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1A4);
        }
        break;
    }
}

extern "C" void fn_8024FE48(Unk8024FE48* pObj) {
    pObj->unkFC = 0;
    pObj->unkF8 = 0.0f;
    fn_80267584(pObj->unk118);
}

extern "C" void fn_8024FF90(Unk8024FF90* pObj) {
    pObj->unkF8 = 0.0f;
    fn_801C4914(pObj->unk278);
}

extern "C" void fn_802507B8(Unk802507B8* pObj) {
    pObj->unkFC = 0;
    pObj->unkF8 = 0.0f;
}

extern "C" void fn_8024F460(UnkScene* pObj) {
    Unk8024F460_2* p118 = (Unk8024F460_2*)pObj->unk118;
    Unk8024F460_1* p180 = (Unk8024F460_1*)p118->unk180;
    u32 value = p180->unk60;

    fn_8025762C(*(u32*)pObj->unk100, 1, pObj->unk228, value,
                fn_802656A4(p180, pObj->unk228, value));
}

extern "C" void fn_8025198C(Unk8025198C* pObj, f32 arg) {
    pObj->unkF0 = arg;
    fn_8027162C(pObj);
    pObj->v1();
    fn_802718C8(pObj, arg);
    fn_801C4900(pObj, (u8*)pObj + 0x204);
}

extern "C" void fn_802517D4(UnkScene* pObj) {
    fn_80272884(pObj);
    ((UnkVirtual*)pObj->unk280)->v7();
    ((UnkVirtual*)pObj->unk284)->v7();
    ((UnkVirtual*)pObj->unk27C)->v7();
    ((UnkVirtual*)pObj->unk290)->v7();
    ((UnkVirtual*)pObj->unk288)->v7();
    ((UnkVirtual*)pObj->unk28C)->v7();
    ((UnkVirtual*)pObj->unk294)->v7();
    ((UnkVirtual*)pObj->unk2BC)->v7();
}

extern "C" void fn_80250AD0(UnkScene* pObj) {
    fn_8024F204(pObj, 1);
    u32 result = fn_80271EE8(pObj);

    ((Unk80250AD0Obj*)pObj->unk108)->unk274 = pObj->unk120;
    ((Unk80250AD0Obj*)pObj->unk108)->unk27C = (u32)pObj;
    ((Unk80250AD0Obj*)pObj->unk108)->unk280 = pObj->unk2B0;
    fn_80278AF4((void*)pObj->unk108, 2);
    ((Unk80250AD0Obj*)pObj->unk108)->unk20F = result;
    fn_80278AF4((void*)pObj->unk10C, 1);
    ((Unk80250AD0Obj*)pObj->unk10C)->unk20F = result;
    ((u8*)lbl_804BF840)[0xAC] = 0;
    pObj->unkFC = 0;
    pObj->unkF8 = 0.0f;
}

extern "C" void fn_80250B74(UnkScene* pObj) {
    fn_80271ADC(pObj);
    pObj->unk224 = 0;
    ((UnkVirtual*)pObj->unk288)->v3();
    fn_801BFD48((void*)pObj->unk288, 0x3FFE, 0);
    fn_801BFD48((void*)pObj->unk280, 0x4000, 0);
    fn_801BFD48((void*)pObj->unk284, 0x4000, 0);
    fn_801BFD48((void*)pObj->unk28C, 0x3FFE, 0);
    fn_801BFD48((void*)pObj->unk2BC, 0x4000, 0);
    ((UnkVirtual*)pObj->unk280)->v3();
    ((UnkVirtual*)pObj->unk284)->v3();
    ((UnkVirtual*)pObj->unk28C)->v3();
    fn_80283FE0(lbl_804BF840, 0, 0);
    fn_801C48F4(pObj, (u8*)pObj + 0x144);
}


struct Vec3f {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

extern "C" void fn_802728FC(void* pObj);
extern "C" void fn_80268750(void* pObj);

extern "C" void fn_802518A0(UnkScene* pObj) {
    fn_802728FC(pObj);

    if (pObj->unk120 != 0) {
        ((UnkVirtual28*)pObj->unk120)->v11();
    }

    fn_80268750((void*)pObj->unk118);
    ((UnkVirtual*)pObj->unk128)->v5();

    if (pObj->unk11C != 0) {
        ((UnkVirtual28*)pObj->unk11C)->v11();
    }

    f32* pDst = (f32*)((u8*)pObj->unk2B0 + 0xD0);
    f32* pSrc = (f32*)(*(u32*)(pObj->unk100 + 8) + 8);
    Vec3f v;
    v.x = pSrc[0];
    v.y = pSrc[1];
    v.z = pSrc[2];
    pDst[0] = v.x;
    pDst[1] = v.y;
    pDst[2] = v.z;

    ((UnkVirtual*)pObj->unk2B0)->v2();
    ((UnkVirtual*)pObj->unk2B4)->v2();
    ((UnkVirtual*)pObj->unk2B8)->v2();
}

