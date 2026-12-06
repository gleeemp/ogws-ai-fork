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

/**
 * @brief Object at 0x1C0 with a vtable pointer at 0xE4
 */
struct Unk80302A34Base {
    u8 pad00[0xE4]; // at 0x00
};
struct Unk80302A34Obj : Unk80302A34Base {
    virtual void V0(); // at 0x08
    virtual void V1(); // at 0x0C
    virtual void V2(); // at 0x10
    virtual void V3(); // at 0x14
    virtual void V4(); // at 0x18
};

extern "C" void fn_80302A34(void* pObj) {
    ((Unk80302A34Obj*)*(void**)((u8*)pObj + 0x1C0))->V4();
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

#define DECL_DTOR_TWIN(name)                                                  \
    extern "C" void* name(void* pObj, s32 size) {                              \
        if (pObj != NULL && size > 0) {                                        \
            ::operator delete(pObj);                                                  \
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

extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_802DE5E4();

// Extern Data
extern f32 lbl_804A9CC8[];
extern f32 lbl_804C5688;
extern f32 lbl_804C5698;
extern f32 lbl_804C56A4;
extern f32 lbl_804C56F4;
extern f32 lbl_804C56F8;
extern f32 lbl_804C56FC;
extern f32 lbl_804C5700;
extern u32 lbl_803C90AC[];
extern f32 lbl_80391550[];
extern s8 lbl_804C4E08[];
extern f32 lbl_8039152C[];
extern "C" f32 fn_802D97B0(void* pObj);
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern f32 lbl_804BF980;
extern f32 lbl_804BF984;
extern f32 lbl_804BF988;
extern f32 lbl_803914D8[];

/**
 * @brief Global object with a vtable at 0x18
 */
struct Unk8030231CObj {
    f32 unk00; // at 0x00
    f32 unk04; // at 0x04
    f32 unk08; // at 0x08
    f32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    u32 unkVt; // at 0x18
};

extern "C" void fn_8030231C() {
    f32* pData = lbl_803914D8;
    Unk8030231CObj* pObj1 = (Unk8030231CObj*)((u8*)lbl_804A9CC8 + 0x60);
    pObj1->unk00 = 0.0f;
    pObj1->unkVt = (u32)lbl_803C90AC;
    pObj1->unk04 = 0.0f;
    pObj1->unk08 = 0.0f;
    pObj1->unk0C = 1.0f;
    pObj1->unk10 = 1.0f;
    pObj1->unk14 = 1.0f;
    __register_global_object(pObj1, (void*)fn_802DE5E4, (u8*)lbl_804A9CC8 + 0x54);

    Unk8030231CObj* pObj2 = (Unk8030231CObj*)((u8*)lbl_804A9CC8 + 0x88);
    pObj2->unkVt = (u32)lbl_803C90AC;
    pObj2->unk00 = 0.0f;
    pObj2->unk04 = 0.0f;
    pObj2->unk08 = lbl_804C56F4;
    pObj2->unk0C = 1.0f;
    pObj2->unk10 = 0.0f;
    pObj2->unk14 = lbl_804C56F8;
    __register_global_object(pObj2, (void*)fn_802DE5E4, (u8*)lbl_804A9CC8 + 0x7C);

    Unk8030231CObj* pObj3 = (Unk8030231CObj*)((u8*)lbl_804A9CC8 + 0xB0);
    pObj3->unkVt = (u32)lbl_803C90AC;
    pObj3->unk00 = 0.0f;
    pObj3->unk04 = 0.0f;
    pObj3->unk08 = lbl_804C56FC;
    pObj3->unk0C = 1.0f;
    pObj3->unk10 = 0.0f;
    pObj3->unk14 = lbl_804C5700;
    __register_global_object(pObj3, (void*)fn_802DE5E4, (u8*)lbl_804A9CC8 + 0xA4);

    lbl_804BF980 = -pData[0x58 / 4];
    lbl_804BF984 = nw4r::math::FSqrt(pData[0x60 / 4] * pData[0x60 / 4] +
                                    pData[0x64 / 4] * pData[0x64 / 4] +
                                    pData[0x68 / 4] * pData[0x68 / 4]);
    lbl_804BF988 = nw4r::math::FSqrt(pData[0x6C / 4] * pData[0x6C / 4] +
                                    pData[0x70 / 4] * pData[0x70 / 4] +
                                    pData[0x74 / 4] * pData[0x74 / 4]);
}

// More externs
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
extern f32 lbl_804C56A4;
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
    void* unk00;     // at 0x00
    u8 pad04[0xC];   // at 0x04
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
    void* unk140;    // at 0x140
    void* unk144;    // at 0x144
    u32 unk148;      // at 0x148
    u32 unk14C;      // at 0x14C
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

/**
 * @brief Inner object whose matrix fields are read at 0x108 and 0x33C
 */
struct Unk80301990Inner {
    u8 pad00[0xE4]; // at 0x00
    u8* unkE4;      // at 0xE4
};

extern "C" void fn_80301990(Unk803002A4* pObj) {
    if (!(pObj->unk394 & 0x20)) {
        nw4r::math::VEC3 v;
        v.y = lbl_8039152C[1];
        v.z = lbl_8039152C[2];
        v.x = lbl_8039152C[0] + lbl_804C56A4;
        v.x *= (f32)lbl_804C4E08[pObj->unk148];

        PSMTXMultVec((const f32(*)[4])(((Unk80301990Inner*)pObj->unk00)->unkE4 + 0x33C),
                     (Vec*)&v, (Vec*)&v);

        f32 t = -(lbl_804BF984 + lbl_804BF988);
        nw4r::math::VEC3 vMtx(*(f32*)(((Unk80301990Inner*)pObj->unk00)->unkE4 + 0x3A8),
                             *(f32*)(((Unk80301990Inner*)pObj->unk00)->unkE4 + 0x3B8),
                             *(f32*)(((Unk80301990Inner*)pObj->unk00)->unkE4 + 0x3C8));
        v.x = vMtx.x * t + v.x;
        v.y = vMtx.y * t + v.y;
        v.z = vMtx.z * t + v.z;

        if (v.y <= fn_802D97B0(pObj->unk00)) {
            v.y = fn_802D97B0(pObj->unk00);
        }

        Mtx m;
        PSMTXInverse((const f32(*)[4])(((Unk80301990Inner*)pObj->unk00)->unkE4 + 0x108), m);
        PSMTXMultVec(m, (Vec*)&v, (Vec*)&v);

        f32* pSub = (f32*)pObj->unk14C;
        pSub[5] = v.x;
        pSub[6] = v.y;
        pSub[7] = v.z;

        f32 a = lbl_80391550[4];
        f32 b = lbl_80391550[5];
        fn_802FCE9C(pSub, pSub, a, b, a, b, lbl_804C5698, lbl_80391550[6]);
    }
}

// Extern Functions
extern "C" void fn_802D8F34(void* pObj);
extern "C" void fn_801BA6B0(void* pObj, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec, f32 value);
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_802FD1A4(void* pObj);

// Extern Data
extern f32 lbl_804C569C;
extern f32 lbl_804C56D0;
extern f32 lbl_804C56A0;

/**
 * @brief Object at 0x17C with a vtable pointer at 0xE4
 */
struct Unk80301BE4Base {
    u8 pad00[0xE4]; // at 0x00
};
struct Unk80301BE4Obj : Unk80301BE4Base {
    virtual void V0();
    virtual void V1();
};

extern "C" void fn_80301BE4(Unk803002A4* pObj) {
    fn_802D8F34(pObj);
    ((Unk80301BE4Obj*)pObj->unk17C)->V1();
    fn_801BA6B0(pObj->unk17C, lbl_804C56D0, lbl_804C5698, lbl_804C56D0,
                lbl_804C5698);

    for (s32 i = 0; i < 3; i++) {
        f32 value = 0.0f;
        nw4r::math::VEC3 vec(0.0f, 0.0f, 0.0f);
        switch (i) {
        case 0:
            vec.y = lbl_804A9CC8[0];
            value = lbl_804A9CC8[1];
            break;
        case 1:
            vec.y = lbl_804A9CC8[2];
            value = lbl_804A9CC8[3];
            break;
        case 2:
            vec.y = lbl_804A9CC8[4];
            vec.z = lbl_804A9CC8[5];
            value = lbl_804A9CC8[6];
            break;
        }
        fn_801C1220(pObj->unk17C, (u8)i, &vec, value);
    }

    u8* pInner = (u8*)pObj->unk00;
    nw4r::math::VEC3 vPos(*(f32*)(pInner + 0x124), *(f32*)(pInner + 0x134),
                         *(f32*)(pInner + 0x144));
    *(f32*)((u8*)pObj + 0x184) = 0.0f;
    *(f32*)((u8*)pObj + 0x18C) = 0.0f;
    *(f32*)((u8*)pObj + 0x194) = 0.0f;
    *(f32*)((u8*)pObj + 0x1A0) = 0.0f;
    *(f32*)((u8*)pObj + 0x198) = 0.0f;
    *(f32*)((u8*)pObj + 0x180) = 0.0f;
    *(f32*)((u8*)pObj + 0x190) = 1.0f;

    f32 f7 = fn_802D97B0(pInner);
    f32 f8 = 0.0f;
    f32 f9 = (f32)lbl_804C4E08[pObj->unk148];
    f32 f6 = f9;
    f32 f4 = f7;
    f32 f5 = f8;

    *(f32*)((u8*)pObj + 0x248) = f7;
    *(f32*)((u8*)pObj + 0x24C) = f8;
    *(f32*)((u8*)pObj + 0x244) = f9;
    *(f32*)((u8*)pObj + 0x238) = f9;
    *(f32*)((u8*)pObj + 0x23C) = f7;
    *(f32*)((u8*)pObj + 0x240) = f8;
    *(f32*)((u8*)pObj + 0x220) = f9;
    *(f32*)((u8*)pObj + 0x224) = f7;
    *(f32*)((u8*)pObj + 0x228) = f8;
    *(f32*)((u8*)pObj + 0x1B4) = f6;
    *(f32*)((u8*)pObj + 0x1B8) = f7;
    *(f32*)((u8*)pObj + 0x1BC) = f5;
    *(f32*)((u8*)pObj + 0x22C) = f6;
    *(f32*)((u8*)pObj + 0x230) = f4;
    *(f32*)((u8*)pObj + 0x234) = f5;
    *(f32*)((u8*)pObj + 0x1A8) = f6;
    *(f32*)((u8*)pObj + 0x1AC) = f4;
    *(f32*)((u8*)pObj + 0x1B0) = f5;

    *(f32*)((u8*)pObj + 0x1D8) = RPUtlDohMath::VEC3_ZERO.x;
    *(f32*)((u8*)pObj + 0x1DC) = RPUtlDohMath::VEC3_ZERO.y;
    *(f32*)((u8*)pObj + 0x1E0) = RPUtlDohMath::VEC3_ZERO.z;
    *(f32*)((u8*)pObj + 0x1E4) = vPos.x;
    *(f32*)((u8*)pObj + 0x1E8) = vPos.y;
    *(f32*)((u8*)pObj + 0x1EC) = vPos.z;
    *(f32*)((u8*)pObj + 0x1CC) = vPos.x;
    *(f32*)((u8*)pObj + 0x1D0) = vPos.y;
    *(f32*)((u8*)pObj + 0x1D4) = vPos.z;
    *(f32*)((u8*)pObj + 0x1C0) = RPUtlDohMath::AXIS_YP.x;
    *(f32*)((u8*)pObj + 0x1C4) = RPUtlDohMath::AXIS_YP.y;
    *(f32*)((u8*)pObj + 0x1C8) = RPUtlDohMath::AXIS_YP.z;

    fn_802FCA2C((u8*)pObj + 0x25C);
    fn_802FCA2C((u8*)pObj + 0x2F8);

    *(f32*)((u8*)pObj + 0x1F0) = *(f32*)((u8*)pObj + 0x1A8);
    *(f32*)((u8*)pObj + 0x1F4) = *(f32*)((u8*)pObj + 0x1AC);
    *(f32*)((u8*)pObj + 0x1F8) = *(f32*)((u8*)pObj + 0x1B0);
    *(f32*)((u8*)pObj + 0x204) = 1.0f + *(f32*)((u8*)pObj + 0x1B0);
    nw4r::math::VEC3Sub((nw4r::math::VEC3*)((u8*)pObj + 0x208),
                        (nw4r::math::VEC3*)((u8*)pObj + 0x1F0),
                        (nw4r::math::VEC3*)((u8*)pObj + 0x1FC));
    PSVECNormalize((Vec*)((u8*)pObj + 0x208), (Vec*)((u8*)pObj + 0x214));

    *(u32*)((u8*)pObj + 0x154) = -1;
    *(u32*)((u8*)pObj + 0x150) = -1;
    *(u32*)((u8*)pObj + 0x15C) = -1;
    *(u32*)((u8*)pObj + 0x158) = -1;
    *(f32*)((u8*)pObj + 0x164) = 0.0f;
    *(f32*)((u8*)pObj + 0x160) = 0.0f;
    *(u32*)((u8*)pObj + 0x168) = 0;
    *(u32*)((u8*)pObj + 0x154) = 0;
    *(u32*)((u8*)pObj + 0x150) = 0;

    fn_802FD1A4(*(void**)((u8*)pObj + 0x14C));
    *(f32*)(*(u8**)((u8*)pObj + 0x14C) + 0x54) = 0.0f;
    *(f32*)(*(u8**)((u8*)pObj + 0x14C) + 0x5C) = lbl_804C569C;
    pObj->unk1A4 = 0.0f;
    pObj->unk394 |= 0x20;
    fn_802D87F4(pObj, 1, lbl_804C56A0, 1);
}

// Extern Functions
extern "C" void fn_802D8FF8();
extern "C" void* fn_801C1314(void* pObj, s32 arg);
extern "C" void* fn_802FD228(void* pObj, u32 arg1, u32 arg2);
struct Unk80302090;
extern "C" void fn_80302090(Unk80302090* pObj, void* pArg);

// Extern Data
extern f32 lbl_804A9CC8[];
extern f32 lbl_804C569C;
extern f32 lbl_804C56A4;
extern f32 lbl_804C56B0;
extern f32 lbl_804C56B4;
extern f32 lbl_804C56C0;
extern f32 lbl_804C56C4;
extern f32 lbl_804C56D0;
extern f32 lbl_804C56D4;
extern f32 lbl_804C56D8;
extern f32 lbl_804C56DC;
extern f32 lbl_804C56E0;
extern f32 lbl_804C56E4;
extern f32 lbl_804C56E8;
extern f32 lbl_804C56EC;
extern f32 lbl_804C56F0;

/**
 * @brief Inner object holding a value at 0x140
 */
struct Unk80301F0CSub {
    u8 pad00[0x140]; // at 0x00
    u32 unk140;      // at 0x140
};

/**
 * @brief Object at 0x0 of the object handled by fn_80301F0C
 */
struct Unk80301F0CWorld {
    u8 pad00[0xE4]; // at 0x00
    Unk80301F0CSub* unkE4; // at 0xE4
};

extern "C" void fn_80301F0C(Unk803002A4* pObj) {
    fn_802D8FF8();

    u8* pCam = (u8*)::operator new(0x10C);
    if (pCam != NULL) {
        pCam = (u8*)fn_801C1314(pCam, 3);
    }
    pObj->unk17C = pCam;
    pObj->unk140 = pCam;
    fn_80302090((Unk80302090*)pCam, pObj);

    u8* pSub = (u8*)::operator new(0x64);
    if (pSub != NULL) {
        pSub = (u8*)fn_802FD228(pSub, (u32)pObj->unk140,
                               ((Unk80301F0CWorld*)*(void**)pObj)->unkE4->unk140);
    }
    f32 v[3] = {0.0f, 0.0f, 0.0f};
    pObj->unk14C = (u32)pSub;

    *(f32*)lbl_804A9CC8 = lbl_804C56D4;
    lbl_804A9CC8[1] = lbl_804C56A4;
    lbl_804A9CC8[2] = lbl_804C56B0;
    lbl_804A9CC8[3] = lbl_804C56D8;
    lbl_804A9CC8[4] = lbl_804C56DC;
    lbl_804A9CC8[5] = lbl_804C56E0;
    lbl_804A9CC8[6] = lbl_804C56E4;
    lbl_804A9CC8[10] = lbl_804C56E8;
    lbl_804A9CC8[7] = v[0];
    lbl_804A9CC8[8] = v[1];
    lbl_804A9CC8[9] = v[2];
    lbl_804A9CC8[11] = lbl_804C56B4;
    lbl_804A9CC8[12] = lbl_804C5698;
    lbl_804A9CC8[13] = lbl_804C56EC;
    lbl_804A9CC8[14] = lbl_804C56F0;
    lbl_804A9CC8[15] = lbl_804C569C;
    lbl_804A9CC8[16] = lbl_804C56D0;
    lbl_804A9CC8[17] = lbl_804C56B4;
    lbl_804A9CC8[18] = lbl_804C56C4;
    lbl_804A9CC8[19] = lbl_804C56C0;
    lbl_804A9CC8[20] = lbl_804C5698;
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
    Sub* pSub = (Sub*)::operator new(0x10);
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
extern "C" void fn_802FC7F8(void* pObj);

/**
 * @brief Object handled by fn_80300648
 */
struct Unk80300648 {
    u8 pad00[0x108];          // at 0x00
    nw4r::math::MTX34 unk108; // at 0x108
    u8 pad138[0x1A8 - 0x138]; // at 0x138
    nw4r::math::MTX34 unk1A8; // at 0x1A8
    u8 pad1D8[0x25C - 0x1D8]; // at 0x1D8
    u8 unk25C[0x34];         // at 0x25C
    nw4r::math::MTX34 unk290; // at 0x290
    u8 pad2C0[0x2D0 - 0x2C0]; // at 0x2C0
    f32 unk2D0;              // at 0x2D0
    u8 pad2D4[0x2E0 - 0x2D4]; // at 0x2D4
    f32 unk2E0;              // at 0x2E0
    u8 pad2E4[0x2F0 - 0x2E4]; // at 0x2E4
    f32 unk2F0;              // at 0x2F0
    u8 pad2F4[0x2F8 - 0x2F4]; // at 0x2F4
    u8 unk2F8[0x34];         // at 0x2F8
    nw4r::math::MTX34 unk32C; // at 0x32C
    u8 pad35C[0x36C - 0x35C]; // at 0x35C
    f32 unk36C;              // at 0x36C
    u8 pad370[0x37C - 0x370]; // at 0x370
    f32 unk37C;              // at 0x37C
    u8 pad380[0x38C - 0x380]; // at 0x380
    f32 unk38C;              // at 0x38C
};

/**
 * @brief Sets one local axis of a matrix (inlined by the retail build)
 */
static void SetBase(nw4r::math::MTX34* pMtx, s32 axis,
                    const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

extern "C" void fn_80300648(Unk803002A4* pArg) {
    Unk80300648* pObj = (Unk80300648*)pArg;
    fn_802FC7F8((u8*)pObj + 0x25C);
    fn_802FC7F8((u8*)pObj + 0x2F8);

    nw4r::math::VEC3 vBase;
    vBase.x = pObj->unk2D0;
    vBase.y = pObj->unk2E0;
    vBase.z = pObj->unk2F0;
    nw4r::math::VEC3 vDiff;
    vDiff.x = pObj->unk36C;
    vDiff.y = pObj->unk37C;
    vDiff.z = pObj->unk38C;
    nw4r::math::VEC3 vA;
    vA.x = vBase.x - vDiff.x;
    vA.y = vBase.y - vDiff.y;
    vA.z = vBase.z - vDiff.z;

    nw4r::math::VEC3 vB;
    vB.x = pObj->unk108._00;
    vB.y = pObj->unk108._10;
    vB.z = pObj->unk108._20;

    PSVECNormalize((Vec*)&vA, (Vec*)&vA);
    SetBase(&pObj->unk290, RPUtlDohMath::AxisType_X, &vB);
    SetBase(&pObj->unk290, RPUtlDohMath::AxisType_Y, &vA);
    RPUtlDohMath::MTX34Normalize(&pObj->unk290, &pObj->unk290, RPUtlDohMath::AxisOrder_YX);

    nw4r::math::VEC3 vC;
    vC.x = pObj->unk36C - pObj->unk1A8._00;
    vC.y = pObj->unk37C - pObj->unk1A8._01;
    vC.z = pObj->unk38C - pObj->unk1A8._02;
    PSVECNormalize((Vec*)&vC, (Vec*)&vC);
    SetBase(&pObj->unk32C, RPUtlDohMath::AxisType_X, &vB);
    SetBase(&pObj->unk32C, RPUtlDohMath::AxisType_Y, &vC);
    RPUtlDohMath::MTX34Normalize(&pObj->unk32C, &pObj->unk32C, RPUtlDohMath::AxisOrder_YX);

    fn_802FC7F8((u8*)pArg + 0x25C);
    fn_802FC7F8((u8*)pArg + 0x2F8);
}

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
        Unk80302090Elem* pElem = (Unk80302090Elem*)::operator new(0x6C);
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

// Extern Functions
extern "C" s32 fn_801C0D90(void* pObj, Vec* pOut);
extern "C" void fn_802D8840(void* pObj, Vec* pVec, f32 a, f32 b, f32 c);

// Extern Data
extern f32 lbl_804C56AC;
extern f32 lbl_8039152C[];
extern s8 lbl_804C4E08[];
extern f32 lbl_804BF984;
extern f32 lbl_804BF988;

/**
 * @brief Component-wise vector difference
 */
static nw4r::math::VEC3 VecSub(const nw4r::math::VEC3& rA,
                               const nw4r::math::VEC3& rB) {
    return nw4r::math::VEC3(rA.x - rB.x, rA.y - rB.y, rA.z - rB.z);
}

/**
 * @brief Sub-object with a vector at 0x68
 */
struct Unk80300420Sub {
    u8 pad00[0x68];          // at 0x00
    nw4r::math::VEC3 unk68;  // at 0x68
};

/**
 * @brief Inner object holding a matrix pointer at 0xE4
 */
struct Unk80300420Inner {
    u8 pad00[0xE4]; // at 0x00
    void* unkE4;    // at 0xE4
};

/**
 * @brief Object handled by fn_80300420
 */
struct Unk80300420View {
    void* unk00;             // at 0x00
    u8 pad04[0x114 - 0x04];  // at 0x04
    f32 unk114;              // at 0x114
    u8 pad118[0xC];          // at 0x118
    f32 unk124;              // at 0x124
    u8 pad128[0xC];          // at 0x128
    f32 unk134;              // at 0x134
    u8 pad138[0x8];          // at 0x138
    Unk80300420Sub* unk140;  // at 0x140
    s32 unk144;              // at 0x144
    s32 unk148;              // at 0x148
    u8 pad14C[0x30];         // at 0x14C
    void* unk17C;            // at 0x17C
    u8 pad180[0x24];         // at 0x180
    f32 unk1A4;              // at 0x1A4
    f32 unk1A8;              // at 0x1A8
    f32 unk1AC;              // at 0x1AC
    f32 unk1B0;              // at 0x1B0
    u8 pad1B4[0x30];         // at 0x1B4
    nw4r::math::VEC3 unk1E4;  // at 0x1E4
    u8 pad1F0[0xAC];         // at 0x1F0
    f32 unk29C;              // at 0x29C
    u8 pad2A0[0xC];          // at 0x2A0
    f32 unk2AC;              // at 0x2AC
    u8 pad2B0[0xC];          // at 0x2B0
    f32 unk2BC;              // at 0x2BC
    u8 pad2C0[0x78];         // at 0x2C0
    f32 unk338;              // at 0x338
    u8 pad33C[0xC];          // at 0x33C
    f32 unk348;              // at 0x348
    u8 pad34C[0xC];          // at 0x34C
    f32 unk358;              // at 0x358
    u8 pad35C[0x38];         // at 0x35C
    u32 unk394;              // at 0x394
};

extern "C" void fn_80300420(Unk80300420View* pObj) {
    nw4r::math::VEC3 v;
    if (fn_801C0D90(pObj->unk17C, (Vec*)&v) != 0) {
        fn_802D8840(pObj, (Vec*)&v, lbl_804C56AC, lbl_804C56A0,
                    lbl_804C5698);
        f32 mag = PSVECMag((Vec*)&v);
        pObj->unk1A4 = (pObj->unk1A4 > mag) ? pObj->unk1A4 : mag;
    }

    nw4r::math::VEC3 dir;
    dir.x = lbl_8039152C[0];
    dir.y = lbl_8039152C[1];
    dir.z = lbl_8039152C[2];
    dir.x *= (f32)lbl_804C4E08[pObj->unk148];

    nw4r::math::VEC3 out;
    PSMTXMultVec(
        (const f32(*)[4])((u8*)((Unk80300420Inner*)pObj->unk00)->unkE4 +
                         0x33C),
        (Vec*)&dir, (Vec*)&out);

    nw4r::math::VEC3 diff(pObj->unk140->unk68.x - out.x,
                          pObj->unk140->unk68.y - out.y,
                          pObj->unk140->unk68.z - out.z);

    f32 mag = PSVECMag((Vec*)&diff);
    f32 limit = lbl_804BF984 + lbl_804BF988;
    bool flag = false;
    if (mag >= limit) {
        f32 t = limit / mag;
        flag = true;
        pObj->unk140->unk68.x = diff.x * t + out.x;
        pObj->unk140->unk68.y = diff.y * t + out.y;
        pObj->unk140->unk68.z = diff.z * t + out.z;
    }

    nw4r::math::VEC3 mid;
    f32 dist;
    RPUtlDohMath::GetMidPoint(&mid, &dist, pObj->unk1E4,
                              *(nw4r::math::VEC3*)&out,
                              pObj->unk140->unk68, lbl_804BF984,
                              lbl_804BF988);

    pObj->unk29C = out.x;
    pObj->unk2AC = out.y;
    pObj->unk2BC = out.z;
    pObj->unk338 = mid.x;
    pObj->unk348 = mid.y;
    pObj->unk358 = mid.z;
    if (flag) {
        pObj->unk394 |= 2;
    }

    pObj->unk114 = pObj->unk140->unk68.x;
    pObj->unk124 = pObj->unk140->unk68.y;
    pObj->unk134 = pObj->unk140->unk68.z;
    pObj->unk1A8 = pObj->unk140->unk68.x;
    pObj->unk1AC = pObj->unk140->unk68.y;
    pObj->unk1B0 = pObj->unk140->unk68.z;
}

// Extern Data
extern f32 lbl_803914D8[];

/**
 * @brief Inner object read by fn_803007D0
 */
struct Unk803007D0Inner {
    u8 pad00[0x374];         // at 0x00
    f32 unk374;             // at 0x374
    u8 pad378[0x380 - 0x378]; // at 0x378
    f32 unk380;             // at 0x380
    f32 unk384;             // at 0x384
    u8 pad388[0x390 - 0x388]; // at 0x388
    f32 unk390;             // at 0x390
    f32 unk394;             // at 0x394
    u8 pad398[0x3A0 - 0x398]; // at 0x398
    f32 unk3A0;             // at 0x3A0
    u8 pad3A4[0x404 - 0x3A4]; // at 0x3A4
    f32 unk404;             // at 0x404
    u8 pad408[0x40C - 0x408]; // at 0x408
    f32 unk40C;             // at 0x40C
};

/**
 * @brief Object handled by fn_803007D0
 */
struct Unk803007D0 {
    Unk803007D0Inner* unk00; // at 0x00
    u8 pad04[0x148 - 0x04];   // at 0x04
    s32 unk148;             // at 0x148
};

extern "C" void fn_803007D0(Unk803007D0* pObj) {
    Unk803007D0Inner* pInner = pObj->unk00;
    f32 limitLo = lbl_803914D8[0];
    f32 limitHi = lbl_803914D8[3];
    f32 height = pInner->unk404;
    f32 t;

    if (height < limitLo) {
        t = limitLo;
    } else if (height > limitHi) {
        t = limitHi;
    } else {
        t = height;
    }

    f32 scaleLo = lbl_803914D8[2];
    f32 scaleHi = lbl_803914D8[6];
    f32 value = pInner->unk40C;
    f32 ratio;

    if (value <= scaleLo) {
        ratio = lbl_804C5688;
    } else if (value >= scaleHi) {
        ratio = lbl_804C5698;
    } else {
        ratio = (value - scaleLo) / (scaleHi - scaleLo);
    }

    f32 a = fn_80302A2C();
    f32 b = fn_80302A2C();
    (void)a;
    (void)b;
    (void)t;
    (void)ratio;
}
