#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Extern Functions
extern "C" void fn_802D8BFC(void* pObj);
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802D8E28(void* pObj);
extern "C" f32 fn_801EFA00(void* pObj, s32 arg);

// Extern Data
extern f32 lbl_804C5764;
extern f32 lbl_804C57C8;
extern u8 lbl_803C9C08[];

/**
 * @brief Global object read by fn_80304A3C
 */
struct Unk804BF958 {
    u8 pad00[0x68]; // at 0x00
    void* unk68;    // at 0x68
    u8 pad6C[0x24]; // at 0x6C
    void* unk90;    // at 0x90
};
extern Unk804BF958* lbl_804BF958;

/**
 * @brief Object initialized by fn_803001EC
 */
struct Unk803001EC {
    u8 pad00[0x20]; // at 0x00
    u32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
    f32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
};

extern "C" void fn_803001EC(Unk803001EC* pObj) {
    pObj->unk20 = 0;
    pObj->unk38 = 0.0f;
    pObj->unk34 = 0.0f;
    pObj->unk30 = 0.0f;
    pObj->unk2C = 0.0f;
    pObj->unk28 = 0.0f;
    pObj->unk24 = 0.0f;
}

extern "C" void fn_80300318(void* pObj) {
    fn_802D8BFC(pObj);
}

extern "C" void fn_80301B9C(void* pObj) {
    fn_802D8E28(pObj);
}

extern "C" void fn_803022C8() {}

extern "C" void fn_803048BC() {}

extern "C" void fn_803048C0(Mtx pMtx) {
    PSMTXIdentity(pMtx);
}

extern "C" s32 fn_803022CC() {
    return 0;
}

extern "C" s32 fn_80302314() {
    return 3;
}

extern "C" f32 fn_80302A2C() {
    return lbl_804C5764;
}

extern "C" u32 fn_8030030C(void* pObj) {
    return (*(u32*)((u8*)pObj + 0x394) >> 7) & 1;
}

extern "C" void fn_803048C4(void* pObj) {
    *(void**)((u8*)pObj + 0x30) = lbl_803C9C08;
}

extern "C" s16 fn_803049DC(void* pObj, u8 idx) {
    return *(s16*)((u8*)pObj + idx * 0x10 + 0x20);
}

extern "C" u32 fn_80304914(void* pObj, u8 idx) {
    return *(s16*)((u8*)pObj + idx * 0x10 + 0x20) == 0x18;
}

extern "C" void fn_80302A34(void* pObj) {
    void* q = *(void**)((u8*)pObj + 0x1C0);
    (*(void (**)(void*))((u8*)*(void**)((u8*)q + 0xE4) + 0x18))(q);
}

extern "C" void fn_80301B50(void* pObj, f32 x) {
    u8* q = *(u8**)((u8*)pObj + 0x140);
    *(f32*)(q + 0x90) += x * *(f32*)q;
}

extern "C" f32 fn_80304A3C(void*, s32 arg) {
    void* q = lbl_804BF958->unk68;
    if (q == NULL) {
        return lbl_804C57C8;
    }
    return fn_801EFA00(q, arg);
}

extern "C" void __dl__FPv(void* pObj);

#define DECL_DTOR_TWIN(name)                                                  \
    extern "C" void* name(void* pObj, s32 size) {                              \
        if (pObj != NULL && size > 0) {                                        \
            __dl__FPv(pObj);                                                  \
        }                                                                     \
        return pObj;                                                          \
    }

DECL_DTOR_TWIN(fn_80302248)
DECL_DTOR_TWIN(fn_80302288)
DECL_DTOR_TWIN(fn_803022D4)
DECL_DTOR_TWIN(fn_80303CA4)
DECL_DTOR_TWIN(fn_80303CE4)
DECL_DTOR_TWIN(fn_80303D24)
DECL_DTOR_TWIN(fn_8030487C)
DECL_DTOR_TWIN(fn_803048D4)

// More externs
extern "C" void* __nw__FUl(u32 size);
extern "C" void fn_801C1084(void* pObj);
extern "C" void fn_802D8C18(void* pObj);
extern "C" void fn_802D8E0C(void* pObj);
extern "C" void fn_802D87F4(void* pObj, s32 a, f32 b, s32 c);
extern "C" void fn_802D8820(void* pObj, s32 a, f32 b, s32 c);
extern "C" void fn_801F9390(void* pObj);
extern "C" void fn_801F8494();
extern "C" void fn_801F8F5C(void* pObj, s32 id);
extern "C" u32 fn_801F8DA8();
extern "C" void* fn_801F8D70();
extern "C" u32 fn_801F8D84();
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_802DE5E4();
extern f32 lbl_804C5688;
extern f32 lbl_804C5698;
extern f32 lbl_804C56A0;
extern f32 lbl_804C5730;
extern f32 lbl_804C5710;
extern f32 lbl_804C5718;
extern f32 lbl_804C5788;
extern u32 lbl_803C90AC[];
extern f32 lbl_804A9DA4[];
extern u32 lbl_804A9D98[];
extern void* lbl_804BF740;

/**
 * @brief Camera-like object handled by the RPBox_803001EC functions
 */
struct Unk803002A4 {
    u8 pad00[0x10];  // at 0x00
    f32 unk10;       // at 0x10
    u8 pad14[0xC];   // at 0x14
    u32 unk20;       // at 0x20
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u32 unk64;       // at 0x64
    u8 unk68;        // at 0x68
    u8 pad69[0xAB];  // at 0x69
    f32 unk114;      // at 0x114
    u8 pad118[0xC];  // at 0x118
    f32 unk124;      // at 0x124
    u8 pad128[0xC];  // at 0x128
    f32 unk134;      // at 0x134
    u8 pad138[0x4];  // at 0x138
    u32 unk13C;      // at 0x13C
    u8 pad140[0x4];  // at 0x140
    void* unk144;    // at 0x144
    u32 unk148;      // at 0x148
    u8 pad14C[0x4];  // at 0x14C
    u32 unk150;      // at 0x150
    u32 unk154;      // at 0x154
    u32 unk158;      // at 0x158
    u32 unk15C;      // at 0x15C
    f32 unk160;      // at 0x160
    f32 unk164;      // at 0x164
    u32 unk168;      // at 0x168
    u32 unk16C;      // at 0x16C
    s32 unk170;      // at 0x170
    u8 pad174[0x8];  // at 0x174
    void* unk17C;    // at 0x17C
    u8 pad180[0x24]; // at 0x180
    f32 unk1A4;      // at 0x1A4
    f32 unk1A8;      // at 0x1A8
    f32 unk1AC;      // at 0x1AC
    f32 unk1B0;      // at 0x1B0
    f32 unk1B4;      // at 0x1B4
    f32 unk1B8;      // at 0x1B8
    f32 unk1BC;      // at 0x1BC
    void* unk1C0;    // at 0x1C0
    u8 pad1C4[0x6C]; // at 0x1C4
    f32 unk230;      // at 0x230
    f32 unk234;      // at 0x234
    f32 unk238;      // at 0x238
    u8 pad23C[0x14]; // at 0x23C
    u8 unk250[0x70]; // at 0x250
    u8 pad2C0[0x34]; // at 0x2C0
    u32 unk2F4;      // at 0x2F4
    u8 pad2F8[0x98]; // at 0x2F8
    u32 unk390;      // at 0x390
    u32 unk394;      // at 0x394
};

extern "C" void fn_803002A4(Unk803002A4* pObj, f32 value) {
    pObj->unk60 = 0;
    *(f32*)((u8*)pObj + 0xC4) = value;
    *(f32*)((u8*)pObj + 0x2C0) = 0.0f;
    *(f32*)((u8*)pObj + 0x35C) = 0.0f;
    pObj->unk394 &= ~0x80;
}

extern "C" void fn_80300268(Unk803002A4* pObj, s32 enable) {
    if (enable != 0) {
        pObj->unk394 |= 0x20;
        fn_802D87F4(pObj, 1, lbl_804C56A0, 1);
    } else {
        pObj->unk394 &= ~0x20;
        fn_802D8820(pObj, 1, lbl_804C5698, 1);
    }
}

extern "C" void fn_803002CC(Unk803002A4* pObj, f32 value) {
    pObj->unk60 = 0;
    *(f32*)((u8*)pObj + 0xC4) = value;
    *(f32*)((u8*)pObj + 0x2C0) = value;
    *(f32*)((u8*)pObj + 0x35C) = value;
    if (value > 0.0f) {
        pObj->unk394 |= 0x80;
    } else {
        pObj->unk394 &= ~0x80;
    }
}

extern "C" void fn_80301B1C(Unk803002A4* pObj) {
    fn_802D8C18(pObj);
    fn_801C1084(pObj->unk17C);
}

extern "C" void fn_80301B68(Unk803002A4* pObj) {
    fn_802D8E0C(pObj);
    pObj->unk1A4 = 0.0f;
}

/**
 * @brief Object whose vtable pointer sits at 0x144
 */
struct Unk80301BA0Base {
    u8 pad00[0x144]; // at 0x00
};
struct Unk80301BA0Obj : Unk80301BA0Base {
    virtual void V0();
    virtual void V1();
    virtual void V2(s32 arg);
};

extern "C" void fn_80301BA0(Unk803002A4* pObj, s32 arg) {
    ((Unk80301BA0Obj*)pObj)->V2(arg);
    pObj->unk394 &= ~0x80;
}

struct Unk803037E4Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

extern "C" void fn_803037E4(Unk803002A4* pObj) {
    f32 y = lbl_804C5730;
    Unk803037E4Vec v = *(Unk803037E4Vec*)((u8*)pObj->unk1C0 + 0x68);
    v.y = y;
    pObj->unk10 = v.x;
    *(f32*)((u8*)pObj + 0x20) = v.y;
    *(f32*)((u8*)pObj + 0x30) = v.z;
}

struct Unk80304488 {
    Unk803037E4Vec unk00[2]; // at 0x00
    Unk803037E4Vec unk18[2]; // at 0x18
    f32 unk30[2];           // at 0x30
};

extern "C" void fn_80304488(Unk80304488* pObj, u8 idx, Unk803037E4Vec* pSrcA,
                            Unk803037E4Vec* pSrcB, f32 value) {
    pObj->unk00[idx] = *pSrcA;
    pObj->unk18[idx] = *pSrcB;
    pObj->unk30[idx] = value;
}

extern "C" void fn_80300214(Unk803002A4* pObj) {
    struct Sub {
        u32 unk0;  // at 0x0
        u16 unk4;  // at 0x4
        u8 unk6;   // at 0x6
        u8 pad7;   // at 0x7
        u16 unk8;  // at 0x8
        u16 padA;  // at 0xA
        u32 unkC;  // at 0xC
    };
    Sub* pSub = (Sub*)__nw__FUl(0x10);
    pSub->unk0 = 0;
    pSub->unk6 = 1;
    pSub->unk8 = pObj->unk68;
    pSub->unkC = pObj->unk64;
    pObj->unk40 = pSub;
}

extern "C" u32 fn_80304930(void* pObj, s32 idx) {
    u32 result;
    s16 id = *(s16*)((u8*)pObj + (u8)idx * 0x10 + 0x20);
    if (id == -1) {
        fn_801F9390(lbl_804BF740);
        fn_801F8494();
    } else {
        fn_801F8F5C(lbl_804BF958->unk90, (u16)id);
        result = fn_801F8DA8() == 1;
    }
    return result;
}

extern "C" void* fn_803049EC(void* pObj, u8 idx) {
    u8* pEntry = (u8*)pObj + idx * 0x10;
    if (*(u32*)(pEntry + 0x1C) & 1) {
        return (u8*)*(void**)(pEntry + 0x14) + 0x68;
    }
    fn_801F8F5C(lbl_804BF958->unk90, *(u16*)(pEntry + 0x20));
    return fn_801F8D70();
}

extern "C" s32 fn_80304990(void* pObj, u8 idx) {
    s16 id = *(s16*)((u8*)pObj + idx * 0x10 + 0x20);
    if (id != -1) {
        fn_801F8F5C(lbl_804BF958->unk90, id);
        return (s16)fn_801F8D84();
    }
    return -1;
}

extern "C" void fn_80303D64() {
    *(u32*)((char*)lbl_804A9DA4 + 0x18) = (u32)lbl_803C90AC;

    lbl_804A9DA4[0] = lbl_804C5730;
    lbl_804A9DA4[1] = lbl_804C5730;
    lbl_804A9DA4[2] = lbl_804C5788;
    lbl_804A9DA4[3] = lbl_804C5710;
    lbl_804A9DA4[4] = lbl_804C5710;
    lbl_804A9DA4[5] = lbl_804C5718;

    __register_global_object(lbl_804A9DA4, (void*)fn_802DE5E4, lbl_804A9D98);
}

struct Unk80304A5CModel {
    u8 pad00[0xA4]; // at 0x00
    u32 unkA4;      // at 0xA4
    void* unkA8;    // at 0xA8
    u32 unkAC;      // at 0xAC
    u32 unkB0;      // at 0xB0
};

struct Unk80304A5COut {
    u32 unk00;   // at 0x00
    void* unk04; // at 0x04
    u8 pad08[8]; // at 0x08
    u32 unk10;   // at 0x10
    u32 unk14;   // at 0x14
};

struct Unk80304A5C {
    u8 pad00[0x74];             // at 0x00
    RPGrpModelRecord* unk74[2]; // at 0x74
    u8 unk7C;                   // at 0x7C
};

extern "C" void fn_80304A5C(Unk80304A5C* pObj, s32 idx, Unk80304A5COut* pOut) {
    u8* pEntry = (u8*)pObj + (u8)idx * 0x10;
    pOut->unk00 = ((Unk80304A5CModel*)*(void**)(pEntry + 0x14))->unkA4;
    pOut->unk04 = ((Unk80304A5CModel*)*(void**)(pEntry + 0x14))->unkA8;
    pOut->unk10 = ((Unk80304A5CModel*)*(void**)(pEntry + 0x14))->unkAC;
    pOut->unk14 = ((Unk80304A5CModel*)*(void**)(pEntry + 0x14))->unkB0;
    *(void**)((u8*)pOut->unk04 + 0x38) = pObj->unk74[pObj->unk7C];
    pObj->unk74[pObj->unk7C]->Clear();
    pObj->unk7C++;
    if (pObj->unk7C >= 2) {
        pObj->unk7C = 0;
    }
}

extern "C" void fn_80304B04(Unk80304A5C* pObj) {
    pObj->unk7C = 0;
    for (s32 i = 0; i < 2; i++) {
        pObj->unk74[i]->Clear();
    }
}

extern "C" void fn_80302A48(Unk803002A4* pObj, u8* pArg, nw4r::math::VEC3* pVec) {
    if (pObj->unk170 == 2) {
        return;
    }
    f32 z, y, x;
    x = pVec->x;
    y = pVec->y;
    z = pVec->z;
    pObj->unk230 = x;
    pObj->unk234 = y;
    pObj->unk238 = z;
    if (PSVECMag((Vec*)&pObj->unk230) > lbl_804C5730) {
        nw4r::math::VEC3 out;
        nw4r::math::VEC3TransformNormal(&out, (const nw4r::math::MTX34*)(pArg + 0x14C),
                                        (const nw4r::math::VEC3*)&pObj->unk230);
        fn_801BA284(pObj->unk1C0, &out, lbl_804C5730, lbl_804C5730, lbl_804C5710);
        pObj->unk230 = RPUtlDohMath::VEC3_ZERO.x;
        pObj->unk234 = RPUtlDohMath::VEC3_ZERO.y;
        pObj->unk238 = RPUtlDohMath::VEC3_ZERO.z;
    }
}

extern f32 lbl_804C56A8;
extern "C" void fn_802D8C24(void* pObj);
extern "C" void fn_80300648(Unk803002A4* pObj);

extern "C" void fn_8030031C(Unk803002A4* pObj) {
    fn_802D8C24(pObj);

    pObj->unk1A8 = pObj->unk114;
    pObj->unk1AC = pObj->unk124;
    pObj->unk1B0 = pObj->unk134;

    fn_80300648(pObj);

    nw4r::math::VEC3Sub((nw4r::math::VEC3*)pObj->unk250, (nw4r::math::VEC3*)&pObj->unk1A8,
                        (nw4r::math::VEC3*)&pObj->unk1B4);

    if (pObj->unk13C & 0x1000) {
        if (!(pObj->unk394 & 0x10)) {
            f32 mag = PSVECMag((Vec*)pObj->unk250) * lbl_804C56A8;
            pObj->unk1A4 = mag;
            if (mag < 0.0f) {
                pObj->unk1A4 = 0.0f;
            } else if (mag > lbl_804C5698) {
                pObj->unk1A4 = lbl_804C5698;
            }
        } else {
            pObj->unk1A4 = 0.0f;
        }
        pObj->unk394 |= 0x10;
    } else {
        pObj->unk394 &= ~0x10;
        pObj->unk1A4 = 0.0f;
    }

    pObj->unk1B4 = pObj->unk1A8;
    pObj->unk1B8 = pObj->unk1AC;
    pObj->unk1BC = pObj->unk1B0;
}

extern u32 lbl_803C9B50[];
extern u32 lbl_803C9BC0[];
extern u32 lbl_803C90A0[];
extern "C" void fn_802D8FFC(void* pObj, s32 arg);

extern "C" Unk803002A4* fn_803021B4(Unk803002A4* pObj, s32 arg1, s32 arg2) {
    fn_802D8FFC(pObj, arg1);
    pObj->unk144 = lbl_803C9B50;
    pObj->unk148 = arg2;
    pObj->unk16C = (u32)lbl_803C9BC0;
    pObj->unk154 = -1;
    pObj->unk15C = -1;
    pObj->unk158 = -1;
    pObj->unk150 = -1;
    pObj->unk164 = 0.0f;
    pObj->unk160 = 0.0f;
    pObj->unk168 = 0;
    pObj->unk17C = 0;
    pObj->unk2F4 = (u32)lbl_803C90A0;
    pObj->unk390 = (u32)lbl_803C90A0;
    return pObj;
}

extern u8 lbl_803C9BA0[];
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec, f32 value);

/**
 * @brief Virtual table used by the elements of fn_80302090
 */
struct Unk80302090Vt {
    u8 pad00[0x0C];       // at 0x00
    void (*unk0C)(void*); // at 0x0C
};

/**
 * @brief Element allocated by fn_80302090
 */
struct Unk80302090Elem {
    u8 unk00;              // at 0x00
    u8 unk01;              // at 0x01
    u8 pad02[0x04 - 0x02]; // at 0x02
    s32 unk04;             // at 0x04
    f32 unk08;             // at 0x08
    f32 unk0C;             // at 0x0C
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20]; // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
    f32 unk38;             // at 0x38
    u8 pad3C[0x40 - 0x3C]; // at 0x3C
    s32 unk40;             // at 0x40
    u8 pad44[0x5C - 0x44]; // at 0x44
    Unk80302090Vt* unk5C;  // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

/**
 * @brief Element table owned by fn_80302090's object
 */
struct Unk80302090Entry {
    Unk80302090Elem* unk00; // at 0x00
    u8 pad04[0x3C - 0x04];  // at 0x04
};

/**
 * @brief Polymorphic element base, so the virtual call goes through r12
 */
struct Unk80302090ElemBase {
    u8 pad00[0x5C]; // at 0x00
};

struct Unk80302090ElemPoly : Unk80302090ElemBase {
    virtual void V0();
    virtual void V1();
};

/**
 * @brief Object handled by fn_80302090
 */
struct Unk80302090 {
    u8 pad00[0xE8];             // at 0x00
    u8 unkE8;                   // at 0xE8
    u8 padE9[0xEC - 0xE9];      // at 0xE9
    Unk80302090Entry* unkEC;    // at 0xEC
};

extern "C" void fn_80302090(Unk80302090* pObj, void* pArg) {
    f32 value = lbl_804C5688;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk80302090Elem* pElem = (Unk80302090Elem*)__nw__FUl(0x6C);
        if (pElem != NULL) {
            pElem->unk00 = 0;
            pElem->unk01 = 1;
            pElem->unk04 = 0;
            pElem->unk08 = value;
            pElem->unk0C = value;
            pElem->unk10 = value;
            pElem->unk14 = value;
            pElem->unk18 = value;
            pElem->unk1C = value;
            pElem->unk38 = value;
            pElem->unk34 = value;
            pElem->unk30 = value;
            pElem->unk2C = value;
            pElem->unk28 = value;
            pElem->unk24 = value;
            pElem->unk40 = 0;
            pElem->unk60 = pObj;
            pElem->unk64 = pArg;
            pElem->unk68 = i;
            pElem->unk5C = (Unk80302090Vt*)lbl_803C9BA0;
        }
        pObj->unkEC[i].unk00 = pElem;
        pObj->unkEC[i].unk00->unk40 = i;
        ((Unk80302090ElemPoly*)pObj->unkEC[i].unk00)->V1();

        nw4r::math::VEC3 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        fn_801C1220(pObj, i, &vec, value);
    }
}
