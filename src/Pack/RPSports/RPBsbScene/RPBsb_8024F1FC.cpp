#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysAvatar.h>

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
extern "C" void fn_80271580(void* pObj, f32 f);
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

/**
 * @brief Switches the scene panels and resets the state
 *
 * @param pObj Object
 */
extern "C" void fn_802500F4(void* pObj) {
    u8* pSelf = (u8*)pObj;

    ((UnkVirtual*)*(void**)(pSelf + 0x128))->v3();
    ((UnkVirtual28*)*(void**)(pSelf + 0x120))->v9();

    fn_8027169C(pSelf, *(void**)(pSelf + 0x120));

    if (fn_80271EE8(pSelf) != 0) {
        fn_80283FE0(lbl_804BF840, 1, 1);
        fn_80257738(*(void**)*(void**)(pSelf + 0x100), 0);
    }

    fn_80275A44(*(void**)(pSelf + 0x108), 0);
    *(u8*)((u8*)lbl_804BF840 + 0xAC) = 1;

    if (fn_80271EE8(pSelf) != 0) {
        fn_80278C80(*(void**)(pSelf + 0x108), 1, 1);
        fn_80278C6C(*(void**)(pSelf + 0x10C), 2, 1);
        fn_80278AF4(*(void**)(pSelf + 0x10C), 3);
    } else {
        u8* pEntry = (u8*)*(void**)(pSelf + 0x100) +
                     *(s32*)(pSelf + 0x224) * 8;

        if (*(u8*)(pEntry + 0x22) != 0) {
            fn_80278C6C(*(void**)(pSelf + 0x108), 3, 1);
        } else {
            fn_80278C80(*(void**)(pSelf + 0x108), 0, 1);
        }

        fn_80278C6C(*(void**)(pSelf + 0x10C), 2, 1);
    }

    fn_80278AF4(*(void**)(pSelf + 0x108), 0xE);
    fn_80278AF4(*(void**)(pSelf + 0x10C), 3);

    u8* pPanel = (u8*)fn_802640B0(*(void**)(pSelf + 0x2B0), 1);
    u8* pBase = *(u8**)(pSelf + 0x100);
    void* pArg = *(void**)pBase;

    *(u8*)((u8*)*(void**)(pSelf + 0x11C) + 0xF4) = 0;
    fn_80257610(pArg, 1);
    *(u8*)(pPanel + 0xF4) = 1;
    fn_802651C4((u32)*(void**)(pSelf + 0x2B0));

    f32 f = lbl_804C32B8;
    *(s32*)(pSelf + 0xFC) = 0;
    *(f32*)(pSelf + 0xF8) = f;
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

extern "C" void fn_801BEB18(f32* pMtx);
extern "C" void fn_801BEB00(f32* pMtx, f32 rx, f32 ry, f32 rz);
extern "C" void fn_8025E4CC(void* pObj, int arg1, f32 f1, f32 f2);
extern "C" f32 lbl_804BDE20;
extern "C" f32 lbl_804BDE24;
extern "C" f32 lbl_804BDE28;
extern "C" f32 lbl_804BDE2C;
extern "C" f32 lbl_804BDE30;
extern "C" f32 lbl_804BDE40;
extern "C" u8 lbl_804C32F8;
extern "C" u8 lbl_804C32F9;
extern "C" u8 lbl_804C32FA;
extern "C" u8 lbl_804C32FB;
extern "C" f32 lbl_804A6454[3];
extern "C" f32 lbl_804C32C4;
extern "C" f32 lbl_804BDE58;
extern "C" f32 lbl_804C3300;
extern "C" f32 lbl_804BDE60;
extern "C" f32 lbl_804BDE5C;
extern "C" u8 lbl_804BF77C;
extern "C" u8 lbl_804C32FC;
extern "C" u8 lbl_804C32FD;
extern "C" u8 lbl_804C32FE;
extern "C" u8 lbl_804C32FF;

struct Mtx12 {
    f32 m[12];
};

extern "C" s32 lbl_804BF740;
extern "C" void fn_80270E90(void* pObj);
extern "C" void fn_8024F4C4(void* pObj, s32 arg1, s32 arg2);
extern "C" s32 fn_801F9390(s32, s32, void*);
extern "C" void fn_801EE518(void*, s32);
extern "C" void fn_801F7F34(s32);
extern "C" void fn_80270E1C(void*, s32, s32, s32);
extern "C" void fn_80271010(void*, s32);
extern "C" void fn_80273F24(void*, s32, s32);
extern "C" s32 fn_8028B4F8(void*);
extern "C" void fn_8028B50C(void*, void*);

extern "C" void fn_8024F7C0(UnkScene* pObj) {
    u8 spB;
    u8 spA;
    u8 sp9;
    u8 sp8;
    f32 temp_f2;
    f32 temp_f31;
    void* temp_r3;
    void* temp_r30;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r29;
    u32 temp_r0;

    temp_r29 = *(u32*)((u8*)pObj + 0x104);
    temp_r28 = *(s32*)((u8*)lbl_804BF730 + 0x6C);
    temp_r26 = fn_801F9390(lbl_804BF740, -1, lbl_804BF730);
    temp_r0 = *(u32*)((u8*)pObj + 0xFC);
    temp_f2 = *(f32*)((u8*)pObj + 0xF8) + *(f32*)((u8*)pObj + 0xF0);
    temp_r27 = *(s32*)((u8*)*(u32*)((u8*)pObj + 0x118) + 0x188);
    *(f32*)((u8*)pObj + 0xF8) = temp_f2;

    switch (temp_r0) {
    case 0:
        // fn_80271564(pObj); (prototype clash: declared f32)
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (temp_r27 & 0x40000) {
            if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE20) {
                fn_80273F24((void*)temp_r29, 0x15, 0);
                *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            }
        }
        *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        return;
    case 1:
        // fn_80271564(pObj); (prototype clash: declared f32)
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE24) {
            fn_80270E90(pObj);
            fn_80271170(pObj, 0x50);
            fn_80270F58(pObj, 0x3A);
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
            return;
        }
        break;
    case 2:
        // fn_80271564(pObj); (prototype clash: declared f32)
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE28) {
            if (fn_80271EE8(pObj) != 0) {
                if (temp_r27 & 0x02000000) {
                    fn_80270E1C(pObj, 4, 0, 1);
                } else {
                    temp_r3 = (void*)*(u32*)((u8*)pObj + 0x128);
                    ((UnkVirtual28*)temp_r3)->v3();
                    fn_80270E1C(pObj, 4, 1, 1);
                    if (temp_r27 & 0x800000) {
                        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0xF);
                    } else if (*(s32*)((u8*)pObj + 0x228) == 0) {
                        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0xF);
                    } else {
                        fn_8024F4C4(pObj, 0, 1);
                        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x120) + 0x124) = 0;
                        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x120) + 0xF4) = 1;
                        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0x11);
                    }
                }
            } else if (temp_r27 & 0x02000000) {
                fn_80270E1C(pObj, 4, 0, 1);
            } else if (temp_r27 & 0x800000) {
                fn_80270E1C(pObj, 4, 1, 1);
                if (*(s32*)((u8*)pObj + 0x274) != 0) {
                    fn_801F7F34(temp_r26);
                }
            } else {
                fn_80270E1C(pObj, 4, -1, 1);
            }
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
            return;
        }
        break;
    case 3:
        // fn_80271564(pObj); (prototype clash: declared f32)
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE40) {
            fn_80271010(pObj, 0);
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
            return;
        }
        break;
    case 4:
        // fn_80271564(pObj); (prototype clash: declared f32)
        temp_f31 = *(f32*)((u8*)pObj + 0xF0);
        temp_r30 = (void*)*(u32*)((u8*)pObj + 0x128);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x11C) + 0x54) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x11C);
        ((UnkVirtual28*)temp_r3)->v10(temp_f31);
        *(u32*)((u8*)*(u32*)((u8*)pObj + 0x2B0) + 0x14) = (u32)temp_r30;
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B0);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        fn_80256B10((void*)*(u32*)*(u32*)((u8*)pObj + 0x100),
                    (void*)*(u32*)((u8*)pObj + 0x2B0));
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B4);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        temp_r3 = (void*)*(u32*)((u8*)pObj + 0x2B8);
        ((UnkVirtualF*)temp_r3)->v1(temp_f31);
        if (*(f32*)((u8*)pObj + 0xF8) > lbl_804BDE2C) {
            sp8 = lbl_804C32F8;
            sp9 = lbl_804C32F9;
            spA = lbl_804C32FA;
            spB = lbl_804C32FB;
            fn_801F5634((void*)temp_r28, 5, 1, &sp8);
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
            return;
        }
        break;
    case 5:
        fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 0x14);
        *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
        *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        return;
    case 6:
        if (temp_f2 > lbl_804BDE30) {
            fn_801EE518(lbl_804BF730, 0);
            *(u32*)((u8*)*(u32*)((u8*)pObj + 0x290) + 0x34) =
                *(u32*)((u8*)*(u32*)((u8*)pObj + 0x28C) + 0x50);
            *(u32*)((u8*)*(u32*)((u8*)pObj + 0x290) + 0x38) =
                *(u32*)((u8*)*(u32*)((u8*)pObj + 0x28C) + 0x54);
            fn_8028B50C((void*)*(u32*)((u8*)pObj + 0x290),
                        (void*)*(u32*)((u8*)pObj + 0x118));
            *(u8*)((u8*)*(u32*)*(u32*)((u8*)pObj + 0x100) + 0x5C) = 0;
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
            return;
        }
        break;
    case 7:
        if (fn_8028B4F8((void*)*(u32*)((u8*)pObj + 0x290)) != 0) {
            fn_801C48F4(pObj, (u8*)pObj + 0x1E4);
        }
        break;
    }
}

extern "C" void fn_80250298(UnkScene* pObj) {
    f32 s = lbl_804BDE58;
    f32 dx = lbl_804C32C4 * s;
    f32 dy = lbl_804C32B8 * s;
    f32 f31 = pObj->unkF0;
    f32* pVec = (f32*)*(u32*)((u8*)*(void**)((u8*)pObj + 0x100) + 8);
    f32 vx = pVec[2];
    f32 vy = pVec[3];
    f32 vz = pVec[4];
    void* pMgr = *(void**)((u8*)lbl_804BF730 + 0x6C);
    f32 f25 = lbl_804C3300;
    u8 color[4];
    f32 angle[3];
    f32 d[3] = {dx, dy, dx};
    f32 v[3] = {vx, vy, vz};
    Mtx12 mtx;
    (void)d;
    (void)v;

    for (s32 i = 0; i < 2; i++) {
        angle[0] = lbl_804A6454[0];
        angle[1] = lbl_804A6454[1];
        angle[2] = lbl_804A6454[2];
        u8* p;

        fn_801BEB18(mtx.m);
        if (i == 0) {
            p = (u8*)*(u32*)((u8*)pObj + 0x2A0);
            fn_801BEB00(mtx.m, lbl_804C32B8, lbl_804BDE60, lbl_804C32B8);
        } else {
            p = (u8*)*(u32*)((u8*)pObj + 0x2A4);
            fn_801BEB00(mtx.m, lbl_804C32B8, f25 + lbl_804BDE60,
                        lbl_804C32B8);
            f32 t = angle[0];
            angle[0] = angle[2];
            angle[2] = t;
        }

        for (s32 j = 0; j < 9; j++) {
            mtx.m[3] = angle[0];
            mtx.m[7] = angle[1];
            mtx.m[11] = angle[2];

            *(f32*)(p + 0xE8) = vx;
            *(f32*)(p + 0xEC) = vy;
            *(f32*)(p + 0xF0) = vz;
            for (s32 k = 0; k < 12; k++) {
                *(f32*)(p + 0x7C + k * 4) = mtx.m[k];
            }
            fn_8025E4CC(p, 0, lbl_804C32C4, lbl_804C32B8);

            if ((u32)p != pObj->unk120) {
                ((UnkVirtual28*)p)->v11();
            }

            angle[0] += dx;
            angle[1] += dy;
            angle[2] += dx;
            p += 0x4F0;
        }
    }

    pObj->unkF8 += f31;
    if (pObj->unkFC == 0 && pObj->unkF8 > lbl_804BDE5C &&
        lbl_804BF77C == 0) {
        color[0] = lbl_804C32FC;
        color[1] = lbl_804C32FD;
        color[2] = lbl_804C32FE;
        color[3] = lbl_804C32FF;
        fn_801F5634(pMgr, 5, 1, color);
        fn_801C48F4(pObj, (u8*)pObj + 0x184);
    }
}

extern "C" void fn_80250588(UnkScene* pObj) {
    f32 f = lbl_804C32B8;
    pObj->unkFC = 0;
    pObj->unkF8 = f;

    ((UnkVirtual*)pObj->unk128)->v3();

    fn_8026DFA0(*(u32*)((u8*)pObj + 0x12C + pObj->unk224 * 4), 0);
    fn_8026DFA0(*(u32*)((u8*)pObj + 0x12C + (pObj->unk224 ^ 1) * 4), 1);

    fn_80278AF4((void*)pObj->unk108, 0x15);
    fn_80275A44((void*)pObj->unk108, 1);

    ((u8*)lbl_804BF840)[0xAC] = 0;
    fn_80283FE0(lbl_804BF840, 1, 0);
    fn_80257738((void*)*(u32*)pObj->unk100, 1);

    s32 i = 0;
    s32 j;
    u8* p;
    do {
        p = (u8*)((i == 0) ? *(u32*)((u8*)pObj + 0x2A0) : *(u32*)((u8*)pObj + 0x2A4));
        j = 0;
        do {
            ((UnkVirtual28*)p)->v9();
            fn_8025E290(p);
            p += 0x4F0;
            j++;
        } while (j < 9);
        i++;
    } while (i < 2);

    u8* pPanel = (u8*)fn_802640B0((void*)pObj->unk2B0, 1);
    u8* pBase = *(u8**)((u8*)pObj + 0x100);
    void* pArg = *(void**)pBase;
    *(u8*)(pObj->unk11C + 0xF4) = 0;
    fn_80257610(pArg, 1);
    pPanel[0xF4] = 0;

    fn_80270F58(pObj, 0x38);
    fn_80271008(pObj, 0x4D);
}

extern "C" void fn_802506FC(UnkScene* pObj) {
    u8 arr[4];
    f32 f = pObj->unkF0;
    void* p = *(void**)((u8*)lbl_804BF730 + 0x6C);

    fn_80271580(pObj, f);

    f32 sum = pObj->unkF8 + f;
    pObj->unkF8 = sum;

    switch (pObj->unkFC) {
    case 0:
        if (sum > lbl_804BDE34) {
            arr[0] = lbl_804C3304;
            arr[1] = lbl_804C3305;
            arr[2] = lbl_804C3306;
            arr[3] = lbl_804C3307;
            fn_801F5634(p, 5, 1, arr);
            fn_801C48F4(pObj, (u8*)pObj + 0x164);
        }
        break;
    }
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

extern "C" void fn_801F5298(void* pObj, s32 arg1, s32 arg2, s32 arg3);
extern "C" void fn_801F5014(void* pObj, s32 arg1, s32 arg2, s32 arg3, f32 f1, f32 f2);
extern "C" void fn_801FCD88(u32 pObj, u32 arg);
extern "C" void fn_801FCDA4(u32 pObj);
extern "C" s32 fn_801FCD90(u32 pObj);
extern "C" void fn_801F5248(void* pObj);
extern "C" void fn_801F4FDC(void* pObj, s32 arg);
extern "C" s32 fn_80271D74(void* pObj);
extern "C" void setSceneFadeColor__10RPSysSceneFQ34nw4r2ut5Color(void* pObj, void* pColor);
extern "C" void startFadeOut__10RPSysSceneFv(void* pObj);
extern "C" void startFadeIn__10RPSysSceneFv(void* pObj);
extern "C" u32 isSceneBlank__10RPSysSceneCFv(void* pObj);
extern "C" f32 lbl_804BF778;
extern "C" f32 lbl_804C3308;
extern "C" f32 lbl_804BDE18;
extern "C" f32 lbl_804BDE1C;

extern "C" void fn_802507CC(void* pObj) {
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
        if (sum > lbl_804C32C4) {
            fn_801F5298(*(void**)((u8*)lbl_804BF730 + 0x6C), 4, 2, 0);
            fn_801F5014(*(void**)((u8*)lbl_804BF730 + 0x6C), 4, 3, 0,
                        lbl_804C32B8, lbl_804BF778);

            for (s32 i = 0; i < 2; i++) {
                u32 p = (i == 0) ? *(u32*)((u8*)pObj + 0x2A0)
                                : *(u32*)((u8*)pObj + 0x2A4);
                u8* pEntry = (u8*)*(u32*)((u8*)pObj + 0x100) + i * 8;

                if (*(u8*)(pEntry + 0x22) != 0) {
                    fn_801FCD88(*(u32*)((u8*)lbl_804BF730 + 0x78),
                                *(u32*)((u8*)p + 0x3C));
                }
            }

            *(f32*)((u8*)*(u32*)((u8*)lbl_804BF730 + 0x78) + 0x70) = lbl_804C3308;
            fn_801FCDA4(*(u32*)((u8*)lbl_804BF730 + 0x78));

            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 1:
        if (sum > lbl_804BDE18) {
            fn_80271008((UnkScene*)pObj, 0x4C);
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 2:
        if (fn_801FCD90(*(u32*)((u8*)lbl_804BF730 + 0x78)) != 0) {
            u32 color = 0xFFFFFFFF;

            setSceneFadeColor__10RPSysSceneFQ34nw4r2ut5Color(*(void**)((u8*)pObj + 0x140), &color);
            startFadeOut__10RPSysSceneFv(*(void**)((u8*)pObj + 0x140));
            if (fn_80271EE8(pObj) == 0) {
                fn_80283FE0(lbl_804BF840, 1, 0);
            }
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 3:
        if (isSceneBlank__10RPSysSceneCFv(*(void**)((u8*)pObj + 0x140))) {
            fn_801F5248(*(void**)((u8*)lbl_804BF730 + 0x6C));
            fn_801F4FDC(*(void**)((u8*)lbl_804BF730 + 0x6C), 3);
            *(u8*)((u8*)lbl_804BF840 + 0xAC) = 1;
            *(f32*)((u8*)pObj + 0xF8) = lbl_804C32B8;
            *(u32*)((u8*)pObj + 0xFC) = *(u32*)((u8*)pObj + 0xFC) + 1;
        }
        break;
    case 4:
        if (sum > lbl_804BDE1C) {
            startFadeIn__10RPSysSceneFv(*(void**)((u8*)pObj + 0x140));
            if (fn_80271D74(pObj) != 0) {
                fn_80278AF4((void*)*(u32*)((u8*)pObj + 0x108), 3);
                fn_801C48F4(pObj, (u8*)pObj + 0x4C);
            } else {
                fn_801C48F4(pObj, (u8*)pObj + 0x164);
            }
        }
        break;
    }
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


extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void fn_802638D0();
extern "C" void fn_80263878();
extern "C" void fn_80263680(u8* pObj, u8* pArg);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void fn_802591CC(u8* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802589B8(u8* pObj, void* pArg);
extern "C" s32 fn_801F93C4(s32 arg0, s32 arg1);
extern "C" s32 fn_80259538(u32 pObj);

extern "C" void fn_80250C64(void* pObj, void* pArg) {
    struct Vec {
        f32 x, y, z;
    } v;
    s32 a = *(s32*)pArg;

    fn_8025749C(&v, (void*)a);

    *(u32*)((u8*)pObj + 0x2A8) = (u32)__construct_new_array(
        ::operator new[](0x24C4), (void*)fn_802638D0, (void*)fn_80263878, 0x414, 9);
    *(u32*)((u8*)pObj + 0x2AC) = (u32)__construct_new_array(
        ::operator new[](0x24C4), (void*)fn_802638D0, (void*)fn_80263878, 0x414, 9);

    RPSysKokeshiGenInfo genInfo;
    s32 count = 0;
    s32 outer = 0;
    s32 off414 = 0;
    s32 off4F0 = 0;
    s32 off4 = 0;
    do {
        u8* pBase = (u8*)pObj;
        u8* pEntry = (u8*)pArg + 0x1C;
        u8* pObj24 = (u8*)pObj + off4;
        s32 inner = 0;
        do {
            s32 layout;
            if (*(u8*)(pEntry + 6) != 0) {
                layout = -1;
            } else {
                layout = fn_801F93C4(lbl_804BF740, inner);
            }

            u8* pElem;
            if (inner == 0) {
                pElem = (u8*)(*(u32*)((u8*)pObj + 0x2A8) + off414);
            } else {
                pElem = (u8*)(*(u32*)((u8*)pObj + 0x2AC) + off414);
            }

            u8* pSrc;
            if (inner == 0) {
                pSrc = (u8*)(*(u32*)((u8*)pObj + 0x2A0) + off4F0);
            } else {
                pSrc = (u8*)(*(u32*)((u8*)pObj + 0x2A4) + off4F0);
            }
            RPSysAvatar* pAvatar = *(RPSysAvatar**)(pSrc + 0x40);
            genInfo = pAvatar->GetGenInfo();

            if (*(u8*)(pEntry + 6) != 0) {
                *(u32*)(pElem + 0x34) = 1;
                *(u8*)(pElem + 0xF6) = 1;
            } else {
                *(u32*)(pElem + 0x34) = (outer != 0);
                *(u8*)(pElem + 0xF6) = 0;
            }

            if (outer > 0) {
                *(u32*)(pElem + 0x30) = fn_80259538(*(u32*)((u8*)pObj + 0x2A8));
            } else {
                *(u8*)(pElem + 0xF5) = *(u8*)(*(u32*)(pBase + 0x298) + 0xF5);
            }

            *(u32*)(pElem + 0x38) = *(u32*)(pObj24 + 0x22C);
            fn_802591CC(pElem, inner, layout);

            s32 next = outer + 1;
            if (next > 9) {
                next = 0xA;
            }
            *(u32*)(pElem + 0x10C) = count;
            count++;
            *(u32*)(pElem + 0x114) = next;
            *(u32*)(pElem + 0x234) = *(u32*)((u8*)pObj + 0x2B0);
            fn_802589B8(pElem, *(void**)(pBase + 0x12C));
            *(u32*)(pElem + 0x58) = a;
            fn_80263680(pElem, (u8*)&genInfo);

            inner++;
            pEntry += 8;
            *(f32*)(pElem + 0xDC) = v.x;
            pBase += 4;
            pObj24 += 0x24;
            *(f32*)(pElem + 0xE0) = v.y;
            *(f32*)(pElem + 0xE4) = v.z;
        } while (inner < 2);
        outer++;
        off4F0 += 0x4F0;
        off4 += 4;
        off414 += 0x414;
    } while (outer < 9);
}

extern "C" void* fn_80269DF4(u8* pObj);
extern "C" s32 fn_801F93C4(s32 arg0, s32 arg1);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void fn_802591CC(u8* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802591F4(u8* pObj);
extern "C" void fn_802589B8(u8* pObj, void* pArg);

extern "C" void fn_80250F60(void* pObj, void* pArg) {
    struct Vec {
        f32 x, y, z;
    } v;
    s32 states[2];
    u8* pEntry;
    u8* p;
    s32 i;

    fn_8025749C(&v, *(void**)pArg);

    states[0] = 0x12;
    states[1] = 0x13;

    f32 f31v = lbl_804C3308;
    pEntry = (u8*)pArg + 0x1C;
    i = 0;
    do {
        p = (u8*)::operator new(0x498);
        if (p != NULL) {
            p = (u8*)fn_80269DF4(p);
        }
        *(u8**)((u8*)pObj + i * 4 + 0x298) = p;

        s32 layout;
        if (*(u8*)(pEntry + 6) != 0) {
            layout = -1;
        } else {
            layout = fn_801F93C4(lbl_804BF740, i);
        }

        if (*(u8*)(pEntry + 6) != 0) {
            *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x34) = 1;
            *(u8*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0xF6) = 1;
        } else {
            *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x34) = 0;
            *(u8*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0xF6) = 0;
        }

        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x38) =
            *(s32*)((u8*)pObj + i * 0x24 + 0x22C);
        fn_802591CC(*(u8**)((u8*)pObj + i * 4 + 0x298), i, layout);

        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x10C) = states[i];
        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x114) = 1;

        p = *(u8**)((u8*)pObj + i * 4 + 0x298);
        if (*(s32*)(p + 0x34) == 0) {
            *(u8*)(p + 0xF5) = *(u8*)(pEntry + 5);
        } else {
            fn_802591F4(p);
        }

        p = *(u8**)((u8*)pObj + i * 4 + 0x298);
        ((UnkVirtual28*)p)->v7();

        *(s32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x234) = *(s32*)((u8*)pObj + 0x2B0);

        p = *(u8**)((u8*)pObj + i * 4 + 0x298);
        *(f32*)(p + 0xDC) = v.x;
        *(f32*)(p + 0xE0) = v.y;
        *(f32*)(p + 0xE4) = v.z;
        *(f32*)(*(u32*)((u8*)pObj + i * 4 + 0x298) + 0x488) = f31v;

        fn_802589B8(*(u8**)((u8*)pObj + i * 4 + 0x298),
                    *(void**)((u8*)pObj + i * 4 + 0x12C));

        i++;
        pEntry += 8;
    } while (i < 2);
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

