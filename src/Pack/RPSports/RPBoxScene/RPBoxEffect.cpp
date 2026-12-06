#include <Pack/types_pack.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggScreen.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_80307560();

// Extern Data
extern "C" f32 lbl_804BDC30;

//! @brief Singleton object the functions below dispatch to
class Unk804BF990 {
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

    u8 pad_04[0x68]; // at 0x4
    f32 m6C;         // at 0x6C
};

//! @brief The singleton at 0x804BF990
extern Unk804BF990* lbl_804BF990;

extern "C" void fn_802CF3E0() {
    lbl_804BF990->v34();
    fn_80307560();
}

extern "C" void fn_802CF414() {
    lbl_804BF990->m6C = lbl_804BDC30;
    lbl_804BF990->v30();
}

extern "C" void fn_802CF434() {}

extern "C" void fn_802CF80C() {
    lbl_804BF990->v24();
}

//! @brief Object whose field at 0xE0 is cleared by fn_802CF820
struct Unk802CF820 {
    u8 pad_00[0xE0]; // at 0x0
    u32 mE0;         // at 0xE0
};

extern "C" void fn_802CF820(Unk802CF820* pObj) {
    lbl_804BF990->v20();
    pObj->mE0 = 0;
}

extern "C" void* fn_802CF8FC(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

//! @brief Object whose float at 0xC4 is set by fn_802CF93C
struct Unk802CF93C {
    u8 pad_00[0x60]; // at 0x0
    u32 m60;         // at 0x60
    u8 pad_64[0x60]; // at 0x64
    f32 mC4;         // at 0xC4
};

extern "C" void fn_802CF93C(Unk802CF93C* pObj, f32 value) {
    pObj->mC4 = value;
    pObj->m60 = 0;
}

//! @brief Object tested by the predicate functions below
struct Unk802CE2D0 {
    u32 m0;   // at 0x0
    u8 m4;    // at 0x4
    u8 pad_5[0x13]; // at 0x5
    u8 m18;   // at 0x18
};

extern "C" int fn_802CE2D0(Unk802CE2D0* pObj) {
    return (pObj->m0 <= 7 && ((1 << pObj->m0) & 0x83) && pObj->m4 == 6 &&
            (pObj->m18 == 6 || pObj->m18 == 8));
}

//! @brief Object tested by fn_802CE34C (same layout, signed id)
struct Unk802CE34C {
    s32 m0;        // at 0x0
    u8 m4;         // at 0x4
    u8 pad_5[0x13]; // at 0x5
    u8 m18;        // at 0x18
};

extern "C" int fn_802CE34C(Unk802CE34C* pObj) {
    return ((pObj->m0 == 0 || pObj->m0 == 1) && pObj->m4 == 3 && pObj->m18 == 0);
}

//! @brief Object balanced by fn_802CC374
struct Unk802CC374 {
    u8 pad_00[0x38]; // at 0x0
    s32 m38;         // at 0x38
    s32 m3C[3];      // at 0x3C
    u8 pad_48[0x24]; // at 0x48
    f32 m6C[3];      // at 0x6C
    u8 pad_78[0x24]; // at 0x78
    f32 m9C[3];      // at 0x9C
    u8 pad_A8[0x2C]; // at 0xA8
    u8 mD4;          // at 0xD4
};

extern "C" f32 lbl_804C4DA0;
extern "C" f32 lbl_804C4D78;
extern "C" f32 lbl_804C4D88;

//! @brief Object reset by fn_802CC428
struct Unk802CC428 {
    u8 pad00[0x2C];  // at 0x00
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    u8 pad34[0x2];   // at 0x34
    u16 unk36;       // at 0x36
    u32 unk38;       // at 0x38
    u32 unk3C[12];   // at 0x3C
    f32 unk6C[12];   // at 0x6C
    f32 unk9C[12];   // at 0x9C
    u8 unkCC;        // at 0xCC
    u8 unkCD;        // at 0xCD
    u8 padCE[0x2];   // at 0xCE
    f32 unkD0;       // at 0xD0
    u8 unkD4;        // at 0xD4
    u8 padD5[0x5];   // at 0xD5
    u16 unkDA;       // at 0xDA
    u16 unkDC;       // at 0xDC
};

extern "C" void fn_802CC428(Unk802CC428* pObj) {
    f32 value = lbl_804C4D78;
    u32 none = 0;

    pObj->unk2C = value;
    pObj->unk30 = value;
    pObj->unk36 = 0;
    pObj->unkCC = 0;
    pObj->unkCD = 0xFF;
    pObj->unkD0 = lbl_804C4D88;
    pObj->unk38 = none;
    pObj->unkD4 = 0xFF;

    int idx = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            pObj->unk6C[idx] = value;
            pObj->unk9C[idx] = value;
            pObj->unk3C[i * 6 + j] = none;
            idx++;
        }
    }

    pObj->unkDC = 0;
    pObj->unkDA = 0;
}

extern "C" void fn_802CC374(Unk802CC374* pObj) {
    f32 limit = lbl_804C4DA0;
    pObj->mD4 = 2;

    int below = 0;
    int above = 0;
    int i = 0;
    int n = 3;
    do {
        f32 diff = pObj->m6C[i] - pObj->m9C[i];
        if (diff < -limit) {
            pObj->m3C[i] = 1;
            below++;
        } else if (diff > limit) {
            pObj->m3C[i] = 2;
            above++;
        } else {
            pObj->m3C[i] = 3;
        }

        if (below == 2 || above == 2) {
            pObj->mD4 = i;
        }
        i++;
    } while (--n != 0);

    if (below == above) {
        pObj->m38 = 3;
    } else if (below > above) {
        pObj->m38 = 1;
    } else {
        pObj->m38 = 2;
    }
}

//! @brief Interface object reached through Unk802C9BCC::unkC
struct Unk802C9BCC_Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

//! @brief Entry returned by fn_802C9BCC
struct Unk802C9BCC {
    f32 unk0;              // at 0x0
    u16 unk4;              // at 0x4
    u16 unk6;              // at 0x6
    u8 pad08[0x4];         // at 0x8
    Unk802C9BCC_Iface unkC; // at 0xC
};

//! @brief Object at +0xD8 of the +0x414/+0x418 managers
struct Unk804BF958_D8 {
    u8 pad00[0x28]; // at 0x0
    f32 unk28;      // at 0x28
};

struct Unk804BF958_414 {
    u8 pad00[0xB4];           // at 0x0
    void* unkB4;              // at 0xB4
    u8 padB8[0x20];           // at 0xB8
    Unk804BF958_D8* unkD8;    // at 0xD8
};

struct Unk804BF958_B8 {
    u8 pad00[0x28]; // at 0x0
    u8 unk28;       // at 0x28
};

struct Unk804BF958_418 {
    u8 pad00[0xB4];           // at 0x0
    void* unkB4;              // at 0xB4
    Unk804BF958_B8* unkB8;    // at 0xB8
    u8 padBC[0x1C];           // at 0xBC
    Unk804BF958_D8* unkD8;    // at 0xD8
};

struct Unk804BF958_438 {
    u8 pad00[0x68]; // at 0x0
    u32 unk68;      // at 0x68
    u8 pad6C[0x14]; // at 0x6C
    f32 unk80;      // at 0x80
};

//! @brief Manager reached through lbl_804BF958
struct Unk804BF958_9C {
    u8 pad00[0x414];          // at 0x0
    Unk804BF958_414* unk414;  // at 0x414
    Unk804BF958_418* unk418;  // at 0x418
    u8 pad41C[0x18];          // at 0x41C
    void* unk434;             // at 0x434
    Unk804BF958_438* unk438;  // at 0x438
};

struct Unk804BF958_A4 {
    u8 pad00[0x70]; // at 0x0
    u32 unk70;      // at 0x70
};

struct Unk804BF958_B4 {
    u8 pad00[0x4]; // at 0x0
    s32 unk4;      // at 0x4
    u8 pad8[0xC];  // at 0x8
    f32 unk14;     // at 0x14
    u8 pad18[0xC]; // at 0x18
    f32 unk24;     // at 0x24
    u8 pad28[0x1]; // at 0x28
    u8 unk29;      // at 0x29
    u8 pad2A[0x9]; // at 0x2A
    u8 unk33;      // at 0x33
    u8 pad34[0x4]; // at 0x34
    u8 unk38;      // at 0x38
    u8 unk39;      // at 0x39
    u8 pad3A[0xA]; // at 0x3A
    u32 unk44;     // at 0x44
};

//! @brief Global object at 0x804BF958
struct Unk804BF958 {
    u8 pad00[0x44];        // at 0x0
    s32 unk44;             // at 0x44
    u8 pad48[0x20];        // at 0x48
    void* unk68;           // at 0x68
    void* unk6C;           // at 0x6C
    void* unk70;           // at 0x70
    void* unk74;           // at 0x74
    u8 pad78[0x24];        // at 0x78
    Unk804BF958_9C* unk9C; // at 0x9C
    void* unkA0;           // at 0xA0
    Unk804BF958_A4* unkA4; // at 0xA4
    u8 padA8[0xC];         // at 0xA8
    Unk804BF958_B4* unkB4; // at 0xB4
};

extern Unk804BF958* lbl_804BF958;

//! @brief Object updated by fn_802CC8A8
struct Unk802CC8A8 {
    u32 unk0;      // at 0x0
    u8 pad4[1];    // at 0x4
    u8 unk5;       // at 0x5
    u8 pad6[2];    // at 0x6
    f32 unk8;      // at 0x8
    u8 padC[0x20]; // at 0xC
    f32 unk2C;     // at 0x2C
    u8 pad30[0x6]; // at 0x30
    u16 unk36;     // at 0x36
};

extern "C" Unk802C9BCC* fn_802C9BCC(Unk804BF958_9C* pMgr, u32 id);
extern "C" void fn_802E7B90(void* p);
extern "C" void fn_802E7B8C(void* p);
extern "C" void fn_802E7B88(void* p);
extern "C" void fn_802CB9F4(Unk802CC8A8* pObj, u32 a, u32 b);

extern "C" void fn_802CC8A8(Unk802CC8A8* pObj) {
    if ((int)pObj->unk8 == 0) {
        lbl_804BF958->unkA4->unk70 = 0;
    }

    pObj->unk2C -= lbl_804BDC30;
    if (pObj->unk2C <= lbl_804C4D78) {
        pObj->unk2C = lbl_804C4D78;
    }

    lbl_804BF958->unkB4->unk44 |= 0x200;
    void* p434 = lbl_804BF958->unk9C->unk434;
    Unk802C9BCC* pEntry = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
    pObj->unk36 = (u16)(int)pEntry->unk0;

    u32 a = 0;
    u32 b = -1;
    switch (pObj->unk0) {
    case 2:
        fn_802E7B90(p434);
        a = pEntry->unk4;
        b = pEntry->unk6;
        break;
    case 3:
        fn_802E7B8C(p434);
        a = pEntry->unk4;
        b = pEntry->unk6;
        break;
    case 4:
        fn_802E7B88(p434);
        a = pEntry->unk4;
        break;
    }

    if (pObj->unk2C == lbl_804C4D78) {
        Unk802C9BCC* pAgain = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
        (*(void (**)(void))(*((u32*)&pAgain->unkC) + 0x10))();
        pObj->unk5 = 2;
    }

    fn_802CB9F4(pObj, a, b);
}

//! @brief Object updated by fn_802CC160
struct Unk802CC160 {
    u32 unk0;      // at 0x0
    u8 pad4[0x34]; // at 0x4
    u32 unk38;     // at 0x38
    u8 pad3C[0x90]; // at 0x3C
    u8 unkCC;      // at 0xCC
};

extern "C" f32 lbl_804C4D80;
extern "C" f32 lbl_804C4D84;
extern "C" f32 lbl_804C4D8C;
extern "C" f32 lbl_804C4D90;
extern "C" f32 lbl_804C4D94;
extern "C" void* lbl_804BF740;

extern "C" f32 fn_80304A3C(Unk804BF958_438* pObj, u32 arg);
extern "C" u32 fn_803057B8();
extern "C" void* fn_801F9390(void* pObj, u32 arg);
extern "C" void fn_801F813C(void* pObj, u32 arg);
extern "C" int fn_80304914(Unk804BF958_438* pObj, u8 arg);
extern "C" void fn_801F7F34(void* pObj);
extern "C" void fn_801EF944(void* pObj, f32 value, u32 arg);

extern "C" void fn_802CC160(Unk802CC160* pObj) {
    if (pObj->unk0 != 0) {
        return;
    }

    f32 f31 = fn_80304A3C(lbl_804BF958->unk9C->unk438, 0);
    u16 v = fn_803057B8();

    f32 f2 = lbl_804BF958->unk9C->unk414->unkD8->unk28 - lbl_804C4D80;
    f32 f3 = lbl_804BF958->unk9C->unk418->unkD8->unk28 - lbl_804C4D80;
    if (f2 < lbl_804C4D78) {
        f2 = lbl_804C4D78;
    }
    if (f3 < lbl_804C4D78) {
        f3 = lbl_804C4D78;
    }

    f2 = lbl_804C4D80 - lbl_804C4D84 * f2;
    f32 f1 = lbl_804C4D80 - lbl_804C4D84 * f3;
    if (f2 < lbl_804C4D78) {
        f2 = lbl_804C4D78;
    } else if (f2 > lbl_804C4D80) {
        f2 = lbl_804C4D80;
    }
    if (f1 < lbl_804C4D78) {
        f1 = lbl_804C4D78;
    } else if (f1 > lbl_804C4D80) {
        f1 = lbl_804C4D80;
    }

    f1 *= lbl_804C4D88;

    f32 f4;
    switch (pObj->unk38) {
    case 1:
        f4 = lbl_804C4D8C * f2;
        break;
    case 2:
        f4 = lbl_804C4D8C * f1;
        break;
    case 3:
        f4 = lbl_804C4D90 * (f2 + f1) * lbl_804C4D84;
        break;
    }

    f1 = f4 + lbl_804C4D90 * lbl_804BF958->unk9C->unk438->unk80;
    if (f1 < lbl_804C4D78) {
        f1 = lbl_804C4D78;
    }
    f31 = lbl_804C4D94 * f31 + f1;

    void* p = fn_801F9390(lbl_804BF740, 0);
    fn_801F813C(p, 1);

    if (fn_80304914(lbl_804BF958->unk9C->unk438,
                    lbl_804BF958->unk9C->unk418->unkB8->unk28) != 0 &&
        pObj->unk38 == 1) {
        fn_801F7F34(p);
    }

    fn_801EF944(lbl_804BF958->unk68, f31, 0);
}

//! @brief Object updated by fn_802CC4F8
struct Unk802CC4F8 {
    u32 unk0;      // at 0x0
    u8 pad4[0x14]; // at 0x4
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[0x2]; // at 0x1A
    f32 unk1C;     // at 0x1C
};

extern "C" void* lbl_804BF708;

//! @brief Message filled by fn_80306A48 and sent to fn_80306FB4
struct Unk80306A48_Msg {
    u32 unk0;  // at 0x0
    u8 unk4;   // at 0x4
    u8 pad5[3]; // at 0x5
    u32 unk8;  // at 0x8
    u32 unkC;  // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
    u32 unk1C; // at 0x1C
    u32 unk20; // at 0x20
    f32 unk24; // at 0x24
    u32 unk28; // at 0x28
    u32 unk2C; // at 0x2C
    u32 unk30; // at 0x30
    u32 unk34; // at 0x34
    u32 unk38; // at 0x38
    u32 unk3C; // at 0x3C
    u32 unk40; // at 0x40
    u32 unk44; // at 0x44
};

extern "C" void fn_801F8750(void* pObj);
extern "C" int fn_801F8748(void* pObj);
extern "C" void fn_802EC910(Unk804BF958_A4* pObj, u32 arg);
extern "C" void fn_80306A48(void* pDst);
extern "C" void fn_80306FB4(void* pObj, void* pSrc);
extern "C" void fn_802E7B90(void* p);
extern "C" void fn_802E7B8C(void* p);
extern "C" void fn_802E7B88(void* p);
extern "C" void fn_80206AE8(void* pMtx);
extern "C" void fn_80206A10(void* pMtx, u32 idx, s32 value);
extern "C" void fn_80206A30(void* pMtx, s32 value);
extern "C" void fn_801F9150(void* pObj, void* pMtx, u8 value);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

extern "C" void fn_802CC4F8(Unk802CC4F8* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            fn_801F8750(lbl_804BF958->unk9C->unk434);
            lbl_804BF958->unkA4->unk70 = 2;
            fn_802EC910(lbl_804BF958->unkA4, 5);
        } else if (fn_801F8748(lbl_804BF958->unk9C->unk434) == 0) {
            pObj->unk19 = 1;
        }
        break;
    case 1:
        if (n == 0x28) {
            Unk80306A48_Msg buf;
            fn_80306A48(&buf);
            fn_80306FB4(lbl_804BF990, &buf);
        } else if (n == 0xA) {
            pObj->unk19 = 2;
        }
        break;
    case 2:
        if (n == 0) {
            Unk802C9BCC* pEntry = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
            switch (pObj->unk0) {
            case 2:
                fn_802E7B90(lbl_804BF958->unk9C->unk434);
                break;
            case 3:
                fn_802E7B8C(lbl_804BF958->unk9C->unk434);
                break;
            case 4:
                fn_802E7B88(lbl_804BF958->unk9C->unk434);
                break;
            }
            (void)pEntry;
        }
        break;
    }
}

//! @brief Entry reset by fn_802CCA20
struct Unk802CCA20_Entry {
    f32 unk0; // at 0x0
    u16 unk4; // at 0x4
    u16 unk6; // at 0x6
    u16 unk8; // at 0x8
};

//! @brief Object updated by fn_802CCA20
struct Unk802CCA20 {
    s32 unk0;      // at 0x0
    u8 pad4[1];    // at 0x4
    u8 unk5;       // at 0x5
    u8 pad6[0x12]; // at 0x6
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[2];   // at 0x1A
    f32 unk1C;     // at 0x1C
    u8 pad20[4];   // at 0x20
    s32 unk24;     // at 0x24
    u8 pad28[4];   // at 0x28
    f32 unk2C;     // at 0x2C
};

extern "C" f32 lbl_804C4D70;
extern "C" f32 lbl_804C4D74;
extern "C" u32 lbl_8038FB70[];
extern "C" u32 lbl_8038FB7C[];
extern "C" void fn_802EBEC0(void* pObj, u32 arg);
extern "C" int fn_801FBE98(void* pObj);
extern "C" int fn_801FBE84(void* pObj);
extern "C" void fn_801FBEB4(void* pObj);
extern "C" void fn_801F8890(void* pObj, u32 value);

extern "C" void fn_802CCA20(Unk802CCA20* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            f32 value;
            switch (pObj->unk0) {
            case 0:
            case 1:
                value = lbl_804C4D70;
                break;
            case 2:
                value = lbl_804C4D70;
                break;
            case 3:
                value = lbl_804C4D74;
                break;
            case 4:
                value = lbl_804C4D70;
                break;
            default:
                value = lbl_804C4D78;
                break;
            }
            pObj->unk2C = value;

            Unk802C9BCC* pEntry = fn_802C9BCC(lbl_804BF958->unk9C, pObj->unk0 & 0xFF);
            Unk802CCA20_Entry zero = {};
            *(Unk802CCA20_Entry*)pEntry = zero;

            lbl_804BF958->unkA4->unk70 = 2;
            if (lbl_804BF958->unk44 == 1) {
                fn_802EBEC0(lbl_804BF958->unkA0, 0xD);
                pObj->unk19 = 2;
            } else {
                fn_802EBEC0(lbl_804BF958->unkA0, 0xC);
            }
        }
        if (n == 0x3C) {
            fn_801FBEB4(lbl_804BF958->unk74);
            pObj->unk24 = 1;
        }
        if (pObj->unk24 == 1 && fn_801FBE98(lbl_804BF958->unk74) != 0) {
            pObj->unk19 = 1;
        }
        break;

    case 1:
        if (fn_801FBE84(lbl_804BF958->unk74) != 0 && n >= 0x1E) {
            fn_802EBEC0(lbl_804BF958->unkA0, 0xD);
            pObj->unk19 = 2;
        }
        break;

    case 2:
        if (n == 0x1E) {
            s32 idx = pObj->unk0 - 2;
            fn_801F8890(lbl_804BF958->unk70, lbl_8038FB70[idx]);
        } else if (n > 0x1E) {
            if (fn_801F8748(lbl_804BF958->unk70) == 0) {
                pObj->unk19 = 3;
            }
        }
        break;

    case 3:
        if (n == 0xA) {
            Unk80306A48_Msg msg;
            fn_80306A48(&msg);
            msg.unk30 = lbl_804BF958->unk9C->unk438->unk68;
            msg.unk34 = 0;
            msg.unk0 = 3;
            s32 idx = pObj->unk0 - 2;
            msg.unk4 = lbl_8038FB7C[idx];

            Unk80306A48_Msg tmp;
            tmp.unk0 = msg.unk0;
            tmp.unk4 = msg.unk4;
            tmp.unk8 = msg.unk8;
            tmp.unkC = msg.unkC;
            tmp.unk10 = msg.unk10;
            tmp.unk14 = msg.unk14;
            tmp.unk18 = msg.unk18;
            tmp.unk1C = msg.unk1C;
            tmp.unk20 = msg.unk20;
            tmp.unk24 = msg.unk24;
            tmp.unk28 = msg.unk28;
            tmp.unk2C = msg.unk2C;
            tmp.unk30 = msg.unk30;
            tmp.unk34 = msg.unk34;
            tmp.unk38 = msg.unk38;
            tmp.unk3C = msg.unk3C;
            tmp.unk40 = msg.unk40;
            tmp.unk44 = msg.unk44;
            fn_80306FB4(lbl_804BF990, &tmp);
        }
        if (n == 0x1E) {
            pObj->unk5 = 1;
        }
        if (n > 0xA) {
            fn_802CB9F4((Unk802CC8A8*)pObj, 0, 0);
        }
        break;
    }
}

//! @brief Object updated by fn_802CCD48
struct Unk802CCD48 {
    s32 unk0;      // at 0x0
    u8 pad4[3];    // at 0x4
    u8 unk7;       // at 0x7
    u8 pad8[0x10]; // at 0x8
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[2];   // at 0x1A
    f32 unk1C;     // at 0x1C
    u8 pad20[0x18]; // at 0x20
    s32 unk38;     // at 0x38
};

extern void* spCurrent__13RPGrpRenderer;

extern "C" f64 lbl_804C4DA8;
extern "C" f32 lbl_804C4D7C;
extern "C" f32 lbl_804C4DB8;
extern "C" u8 lbl_804C4D60[2][4];
extern "C" u8 lbl_804C4D6B;
extern "C" u8 lbl_804C4D6C;
extern "C" u8 lbl_804C4D6D;
extern "C" u8 lbl_804C4D6E;
extern "C" u8 lbl_804C4DD4;
extern "C" u8 lbl_804C4DD5;
extern "C" u8 lbl_804C4DD6;
extern "C" u8 lbl_804C4DD7;

extern "C" void fn_802E7F04(void* pObj, s32 value);
extern "C" void fn_802CBBF0(void* pObj, u32 arg);
extern "C" void fn_801F5014(void* pObj, u32 a, f32 b, f32 c, u8 d, u32 e);
extern "C" int fn_801F4FA8(void* pObj, u8 value);
extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_801EE840(void* pObj);
extern "C" void fn_801F5634(void* pObj, u32 a, u32 b, u8* pColor);

extern "C" void fn_802CCD48(Unk802CCD48* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            void* p434 = lbl_804BF958->unk9C->unk434;
            if (pObj->unk38 == 3) {
                fn_802E7F04(p434, -1);
            } else {
                fn_802E7F04(p434, (s8)(pObj->unk38 != 1));
            }

            if (pObj->unk7 != 8 || pObj->unk38 != 3) {
                fn_802EBEC0(lbl_804BF958->unkA0, 8);
            }

            lbl_804BF958->unkA4->unk70 = 2;
            fn_802CBBF0(pObj, 0);
        }
        pObj->unk19 = 1;
        break;

    case 1: {
        u8* pTarget = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x84);
        pTarget = *(u8**)(pTarget + 0x18);

        if (pTarget[0] != 0xFF || pTarget[1] != 0xFF || pTarget[0xB] != 0) {
            f32 t;
            if ((f32)n <= lbl_804C4D78) {
                t = lbl_804C4D78;
            } else if ((f32)n >= lbl_804C4DB8) {
                t = lbl_804C4D80;
            } else {
                t = ((f32)n - lbl_804C4D78) / lbl_804C4DB8;
            }

            if ((pObj->unk38 == 2 && pObj->unk0 != 1) || pObj->unk38 == 3) {
                u8 v = (u8)(s32)(lbl_804C4D7C * t);
                u8 a = lbl_804C4D6B;
                pTarget[0] = v;
                pTarget[1] = v;
                pTarget[2] = v;
                pTarget[3] = a;
                u8 color[4];
                color[3] = a;
                color[0] = v;
                color[1] = v;
                color[2] = v;
            } else {
                f32 f = lbl_804C4D80 - t;
                u8 v = (u8)(s32)(lbl_804C4D7C * f);
                u8 r = lbl_804C4D6C;
                u8 g = lbl_804C4D6D;
                u8 b = lbl_804C4D6E;
                pTarget[8] = r;
                pTarget[9] = g;
                pTarget[10] = b;
                pTarget[11] = v;
                u8 color[4];
                color[0] = r;
                color[1] = g;
                color[2] = b;
                color[3] = v;
            }
        }

        u8 sel = (pObj->unk0 == 0 || pObj->unk0 == 7);
        if (n == 0x3C) {
            fn_801F5014(lbl_804BF958->unk6C, 2, lbl_804C4D78, lbl_804C4D78,
                        lbl_804C4D60[sel][pObj->unk38], 1);
        }
        if (n >= 0x3C) {
            if (fn_801F4FA8(lbl_804BF958->unk6C, lbl_804C4D60[sel][pObj->unk38]) != 0) {
                pObj->unk19 = 2;
            }
        }
        if (n == 0x122) {
            fn_802EC938(lbl_804BF958->unkA4, 0);
        }
        break;
    }

    case 2: {
        void* p = lbl_804BF958->unkA0;
        if (n == 0) {
            fn_802EBEC0(p, 9);
        } else {
            u8* pBytes = (u8*)p;
            if (*(u32*)(pBytes + 8) == 0 || *(u32*)(pBytes + 4) == 0) {
                pObj->unk19 = 3;
            }
        }
        break;
    }

    case 3:
        if (n >= 0x5A) {
            u8 color[4];
            color[0] = lbl_804C4DD4;
            color[1] = lbl_804C4DD5;
            color[2] = lbl_804C4DD6;
            color[3] = lbl_804C4DD7;
            fn_801F5634(lbl_804BF958->unk6C, 7, 0, color);
            pObj->unk19 = 4;
        }
        break;

    case 4:
        if (n == 0) {
            fn_802CC160((Unk802CC160*)pObj);
            fn_802EBEC0(lbl_804BF958->unkA0, 0xA);
        }
        if (n == 0) {
            fn_801EE840(lbl_804BF958);
        }
        break;
    }
}

//! @brief Object updated by fn_802CDFC0
struct Unk802CDFC0 {
    s32 unk0;       // at 0x0
    u8 pad4[1];     // at 0x4
    u8 unk5;        // at 0x5
    u8 pad6[2];     // at 0x6
    f32 unk8;       // at 0x8
    u8 padC[0xC];   // at 0xC
    u8 unk18;       // at 0x18
    u8 unk19;       // at 0x19
    u8 pad1A[2];    // at 0x1A
    f32 unk1C;      // at 0x1C
    u8 pad20[4];    // at 0x20
    s32 unk24;      // at 0x24
    u8 pad28[4];    // at 0x28
    f32 unk2C;      // at 0x2C
    u8 pad30[0xB4]; // at 0x30
    u8 unkE4;       // at 0xE4
};

extern "C" void fn_802CBE54(Unk802CDFC0* pObj, u32 a, u8 b, u32 c);
extern "C" void fn_80306FAC(void* pObj, s32 value);

extern "C" void fn_802CDFC0(Unk802CDFC0* pObj) {
    f32 t = lbl_804BDC30;
    pObj->unk2C -= t;
    s32 n = (s32)pObj->unk1C;
    s32 i;

    switch (pObj->unk18) {
    case 0:
        if (lbl_804BF958->unkB4->unk4 == 1) {
            if ((u32)lbl_804BF958->unkB4->unk14 == 0) {
                pObj->unkE4 = (lbl_804BF958->unkB4->unk29 & 1) ^ 1;
                fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 1);
            } else if (lbl_804BF958->unkB4->unk24 >= lbl_804C4D84) {
                if (pObj->unk24 == 0) {
                    pObj->unk24 = 1;
                }
            }
        } else if (lbl_804BF958->unkB4->unk4 == 2) {
            fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 0);
            pObj->unk19 = 1;
        } else if (lbl_804BF958->unkB4->unk4 == 7) {
            for (i = 0; i < 2; i++) {
                int ok = (lbl_804BF958->unkB4->unk39 & (1 << (u8)i)) ||
                         (lbl_804BF958->unkB4->unk4 == 7 && (lbl_804BF958->unkB4->unk38 & (1 << (u8)i)));
                if (ok) {
                    fn_802CBE54(pObj, 1, (u8)i, 1);
                }
            }
            pObj->unk19 = 2;
        } else if (lbl_804BF958->unkB4->unk33 != 0) {
            pObj->unk5 = 6;
        }
        break;

    case 1:
        if (n == 0) {
            fn_802CBE54(pObj, 0, pObj->unkE4, 1);
            fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 1);
        } else if (lbl_804BF958->unkB4->unk4 != 2) {
            fn_802CBE54(pObj, 0, pObj->unkE4, 0);
            fn_802CBE54(pObj, 1, (u8)(1 - pObj->unkE4), 0);
            pObj->unk19 = 0;
        }
        break;

    case 2:
        if (lbl_804BF958->unkB4->unk4 != 7) {
            for (i = 0; i < 2; i++) {
                int ok = (lbl_804BF958->unkB4->unk39 & (1 << (u8)i)) ||
                         (lbl_804BF958->unkB4->unk4 == 7 && (lbl_804BF958->unkB4->unk38 & (1 << (u8)i)));
                if (ok) {
                    fn_802CBE54(pObj, 1, (u8)i, 0);
                }
            }
            pObj->unk19 = 0;
        }
        break;
    }

    if ((u32)pObj->unk8 == 0) {
        fn_802CBBF0(pObj, 1);
    }
    fn_80306FAC(lbl_804BF990, (s32)pObj->unk2C);
}

//! @brief Object tested by fn_802CF2A0
struct Unk802CF2A0 {
    s32 unk0; // at 0x0
};

//! @brief Renderer reached through RPGrpRenderer::spCurrent
struct Unk802CF2A0_Renderer {
    u8 pad00[0x24]; // at 0x0
    u8* unk24;      // at 0x24
};

extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
extern "C" void fn_801AF40C();

extern "C" void fn_802CF2A0(Unk802CF2A0* pObj) {
    if (lbl_804BDC0C != 5) {
        return;
    }
    switch (lbl_804BF615) {
    case 7:

    switch (pObj->unk0) {
    case 1:
        if (*(u16*)(((Unk802CF2A0_Renderer*)spCurrent__13RPGrpRenderer)->unk24 + 4) & 1) {
            EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR, EGG::DrawGX::ZMODE_ALWAYS);

            nw4r::math::VEC3 points[2];
            points[1].z = lbl_804C4D78;
            points[0].z = lbl_804C4D78;
            points[1].x = lbl_804C4D78;
            points[0].x = lbl_804C4D78;
            points[0].y = EGG::Screen::GetSizeYMax() / 2;
            points[1].y = -EGG::Screen::GetSizeYMax() / 2;

            GXColor color = EGG::DrawGX::BLACK;
            EGG::DrawGX::DrawLine(points, 2, color, 8);
        }
        break;

    case 5:
    case 7:
        break;
    }

    fn_801AF40C();
    lbl_804BF990->v2C();
    break;
    }
}

//! @brief Object updated by fn_802CE3A8
struct Unk802CE3A8 {
    s32 unk0;      // at 0x0
    u8 pad4[1];    // at 0x4
    u8 unk5;       // at 0x5
    u8 pad6[0x12]; // at 0x6
    u8 unk18;      // at 0x18
    u8 unk19;      // at 0x19
    u8 pad1A[2];   // at 0x1A
    f32 unk1C;     // at 0x1C
    u8 pad20[4];   // at 0x20
    s32 unk24;     // at 0x24
};

extern "C" s32 fn_80306F98(void* pObj);
extern "C" int fn_802F5AB0(void* pObj);
extern "C" int fn_801EE52C(void* pObj, s8 value);
extern "C" void fn_802EC8E8(void* pObj, u32 value);
extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_802ECF7C(void* pObj, u32 value);
extern "C" void fn_802ED010(void* pObj, u32 a, u32 b);

extern "C" void fn_802CE3A8(Unk802CE3A8* pObj) {
    switch (pObj->unk18) {
    case 0: {
        s32 n = (s32)pObj->unk1C;
        int sent = 0;

        if (n != 0 && fn_80306F98(lbl_804BF990) != 0) {
            s32 tbl2[6];
            s32 a;
            Unk80306A48_Msg msg;
            Unk80306A48_Msg tmp;
            int ok = fn_801EE52C(lbl_804BF958, (s8)fn_802F5AB0(lbl_804BF958->unk9C->unk414->unkB4));

            if (ok == 0) {
                int ok2 = 0;
                if (pObj->unk0 == 1) {
                    if (fn_801EE52C(lbl_804BF958,
                                    (s8)fn_802F5AB0(lbl_804BF958->unk9C->unk418->unkB4)) != 0) {
                        ok2 = 1;
                    }
                }
                if (ok2 == 0) {
                    ok = 0;
                }
            }

            if (ok != 0) {
                int cond = ((*(u16*)((u8*)lbl_804BF958->unk9C->unk414 + 0x1E) & 0x40) == 0);
                tbl2[0] = cond ? 0x17 : 0xB;
                tbl2[1] = cond ? 0x12 : 6;
                tbl2[2] = cond ? 0x13 : 7;
                tbl2[3] = cond ? 0x14 : 8;
                tbl2[4] = cond ? 0x15 : 9;
                tbl2[5] = cond ? 0x16 : 0xA;

                fn_80306A48(&msg);
                msg.unk0 = 4;
                msg.unk4 = (u8)tbl2[pObj->unk24 - 1];
                a = 2;
                if (pObj->unk0 == 1) {
                    a = 1;
                }
                tmp = msg;
                tmp.unk44 = a;
                fn_80306FB4(lbl_804BF990, &tmp);
                pObj->unk19 = 1;
                fn_802EC8E8(lbl_804BF958->unkA4, 0x3C);
                sent = 1;
            }
        } else {
            s32 tbl[6];
            s32 a;
            Unk80306A48_Msg msg;
            Unk80306A48_Msg tmp;
            int cond = ((*(u16*)((u8*)lbl_804BF958->unk9C->unk414 + 0x1E) & 0x40) == 0);

            tbl[0] = cond ? 0x11 : 5;
            tbl[1] = cond ? 0xC : 0;
            tbl[2] = cond ? 0xD : 1;
            tbl[3] = cond ? 0xE : 2;
            tbl[4] = cond ? 0xF : 3;
            tbl[5] = cond ? 0x10 : 4;

            if (pObj->unk24 >= 6) {
                pObj->unk19 = 1;
            } else {
                fn_80306A48(&msg);
                msg.unk0 = 4;
                msg.unk8 = 0x258;
                msg.unk4 = (u8)tbl[pObj->unk24];
                a = 2;
                if (pObj->unk0 == 1) {
                    a = 1;
                }
                tmp = msg;
                tmp.unk44 = a;
                fn_80306FB4(lbl_804BF990, &tmp);
                pObj->unk24++;
            }
        }

        if (sent == 0) {
            if (n == 0x4B) {
                fn_802EC938(lbl_804BF958->unkA4, 6);
            }
            if (n == 0xDFC) {
                fn_802EC8E8(lbl_804BF958->unkA4, 0x3C);
            }
        }
        break;
    }

    case 1: {
        s32 n = (s32)pObj->unk1C;
        if (n > 0x50) {
            pObj->unk19 = 2;
            fn_802ECF7C(lbl_804BF958->unkA4, 0);
        }
        break;
    }

    case 2: {
        s32 n = (s32)pObj->unk1C;
        if (n == 0x1E) {
            fn_801F5014(lbl_804BF958->unk6C, 2, lbl_804C4D78, lbl_804C4D78, 0xC, 0);
        }
        if (n == 0x34) {
            fn_802ED010(lbl_804BF958->unkA4, 3, 0xF);
        }
        if ((u32)pObj->unk1C >= 0x78) {
            pObj->unk5 = 4;
        }
        break;
    }
    }
}

/**
 * @brief Initializes the effect object and its renderer colors
 */
extern "C" void fn_802CF718(void* pObj) {
    u8* p = (u8*)pObj;
    u8* pTarget = *(u8**)((u8*)spCurrent__13RPGrpRenderer + 0x84);
    pTarget = *(u8**)(pTarget + 0x18);

    GXColor black = {0, 0, 0, 0};
    *(GXColor*)pTarget = EGG::DrawGX::WHITE;
    *(GXColor*)(pTarget + 8) = black;

    fn_802CC428((Unk802CC428*)pObj);

    u32 none = 0;
    f32 zero = lbl_804C4D78;

    *(u8*)(p + 0x7) = 0xFF;
    *(u8*)(p + 0x6) = 0xFF;
    *(f32*)(p + 0xC) = zero;
    *(f32*)(p + 0x8) = zero;
    *(u32*)(p + 0x10) = none;
    *(u8*)(p + 0x5) = none;
    *(u8*)(p + 0x4) = none;
    *(u8*)(p + 0x1B) = 0xFF;
    *(u8*)(p + 0x1A) = 0xFF;
    *(f32*)(p + 0x20) = zero;
    *(f32*)(p + 0x1C) = zero;
    *(u32*)(p + 0x24) = none;
    *(u8*)(p + 0x19) = none;
    *(u8*)(p + 0x18) = none;
    *(u32*)(p + 0xE8) = none;

    lbl_804BF990->v28();

    lbl_804BF958->unkA4->unk70 = 2;
}

