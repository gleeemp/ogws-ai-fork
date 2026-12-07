#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Extern Data
extern f32 lbl_804C5224;
extern f32 lbl_804C536C;
extern u8 lbl_803C9860[];
extern u8* lbl_804BF958;

// Extern Functions
extern "C" void fn_802E958C(void* pObj);

extern "C" void fn_802F243C() {}
extern "C" void fn_802F2628() {}
extern "C" void fn_802F3388() {}
extern "C" void fn_802F3BC0() {}
extern "C" void fn_802F3CF4() {}
extern "C" void fn_802F3E4C() {}
extern "C" void fn_802F3E50() {}
extern "C" void fn_802F3EE8() {}
extern "C" void fn_802F4340() {}
extern "C" void fn_802F47AC() {}
extern "C" void fn_802F4F3C() {}
extern "C" void fn_802F5748() {}

extern "C" int fn_802F4204() {
    return 2;
}

extern "C" int fn_802F424C() {
    return 1;
}

extern "C" int fn_802F4294() {
    return 3;
}

extern "C" int fn_802F42DC() {
    return 0;
}

extern "C" void* fn_802F41C4(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F420C(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F4254(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F429C(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_802F573C(u8* pObj) {
    *(f32*)(pObj + 0x4) = lbl_804C536C;
}

extern "C" void fn_802F574C(u8* pObj, u32 value) {
    *(u32*)pObj = value;
    *(u8**)(pObj + 0x8) = lbl_803C9860;
}

extern "C" void* fn_802F42E4(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802F5598(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802F5664(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F5760(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

struct Unk802F4F40 {
    u8 pad00[0x2A8]; // at 0x00
    s16 unk2A8;      // at 0x2A8
    s16 unk2AA;      // at 0x2AA
};

extern "C" void fn_802F4F40(Unk802F4F40* pObj) {
    if ((*(u32*)(*(u32*)(lbl_804BF958 + 0xB4) + 0x44) & 0x4) == 0) {
        return;
    }
    pObj->unk2A8 = -1;
    pObj->unk2AA = 0;
}

extern "C" void fn_802F25F4(u8* pObj) {
    f32 zero = lbl_804C5224;
    u16 max = 0xFFFF;
    u32 none = 0;
    *(f32*)(pObj + 0x230) = zero;
    *(u16*)(pObj + 0x22A) = max;
    *(u16*)(pObj + 0x228) = max;
    *(f32*)(pObj + 0x22C) = zero;
    *(u32*)(pObj + 0x234) = none;
    *(u16*)(pObj + 0x226) = none;
    *(u16*)(pObj + 0x224) = none;
    *(u16*)(pObj + 0x23C) = none;
    fn_802E958C(pObj);
}

extern "C" void fn_802F3CC0(u8* pObj) {
    f32 zero = lbl_804C5224;
    u16 max = 0xFFFF;
    u32 none = 0;
    *(f32*)(pObj + 0x230) = zero;
    *(u16*)(pObj + 0x22A) = max;
    *(u16*)(pObj + 0x228) = max;
    *(f32*)(pObj + 0x22C) = zero;
    *(u32*)(pObj + 0x234) = none;
    *(u16*)(pObj + 0x226) = none;
    *(u16*)(pObj + 0x224) = none;
    *(u16*)(pObj + 0x23C) = none;
    fn_802E958C(pObj);
}

extern "C" void fn_802F57A0(u8* pObj, f32 f1, u16 a, u16 b, u16 c) {
    f32 f0 = *(f32*)pObj;
    *(u32*)(pObj + 0xC) = 2;
    *(u16*)(pObj + 0x10) = 0;
    *(f32*)(pObj + 0x4) = f0;
    *(f32*)(pObj + 0x8) = f1;
    *(u16*)(pObj + 0x12) = a;
    *(u16*)(pObj + 0x14) = b;
    *(u16*)(pObj + 0x16) = c;
}

struct Unk80390D00 {
    f32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u16 unk6;  // at 0x6
    u16 unk8;  // at 0x8
    u16 unkA;  // at 0xA
};

extern Unk80390D00 lbl_80390D00[];

extern f32 lbl_804C5230;
extern f32 lbl_804C5234;
extern f32 lbl_804C5294;
extern f32 lbl_804C52B4;
extern f32 lbl_804C52B8;
extern f32 lbl_804C52BC;
extern f32 lbl_804C5304;
extern f32 lbl_804C5368;
extern u8 lbl_803C9718[];
extern u8 lbl_803C9828[];
extern u8 lbl_803C9850[];
extern s32 lbl_804BDC0C;
extern f32 lbl_804BDC30;
extern u8 lbl_804BF615;
extern "C" void fn_801C2A20(void* pObj);

extern "C" u8* fn_802F4180(u8* pObj) {
    fn_801C2A20(pObj);
    *(u32*)(pObj + 0x18) = 0;
    *(u8**)(pObj + 0x0) = lbl_803C9718;
    return pObj;
}

extern "C" u8* fn_802F55F4(u8* pObj) {
    fn_801C2A20(pObj);
    f32 value = lbl_804C5304;
    *(u8**)(pObj + 0x0) = lbl_803C9828;
    *(u8**)(pObj + 0x2E8) = lbl_803C9850;
    *(u32*)(pObj + 0x2D0) = -1;
    *(u32*)(pObj + 0x2D8) = -1;
    *(u32*)(pObj + 0x2D4) = -1;
    *(u32*)(pObj + 0x2CC) = -1;
    *(f32*)(pObj + 0x2E0) = value;
    *(f32*)(pObj + 0x2DC) = value;
    *(u32*)(pObj + 0x2E4) = 0;
    return pObj;
}

struct Unk802F4758 {
    u8 pad00[0xC];  // at 0x00
    u16 unkC;       // at 0x0C
    u8 pad0E[0x2A4 - 0xE]; // at 0x0E
    u32 unk2A4;     // at 0x2A4
};

extern "C" void fn_802F4758(Unk802F4758* pObj) {
    if ((pObj->unkC & 1) == 0) {
        return;
    }
    if (lbl_804BDC0C != 2) {
        return;
    }
    u16* pFlags = *(u16**)((u8*)pObj + pObj->unk2A4 * 4 + 0x18);
    if (lbl_804BF615 != 1) {
        pFlags[4] |= 1;
    } else {
        pFlags[4] &= ~1;
    }
}

struct Unk802F56A4 {
    u32 unk0; // at 0x0
    f32 unk4; // at 0x4
};

extern "C" void* fn_802F3CF8(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F3D38(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F3D78(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern u32 lbl_803C90AC[];
extern u32 lbl_804A9920[];
extern f32 lbl_804A992C[];
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_802DE5E4();

extern "C" void fn_802F4344() {
    *(u32*)((char*)lbl_804A992C + 0x18) = (u32)lbl_803C90AC;

    lbl_804A992C[0] = lbl_804C5224;
    lbl_804A992C[1] = lbl_804C5224;
    lbl_804A992C[2] = lbl_804C5224;
    lbl_804A992C[3] = lbl_804C5230;
    lbl_804A992C[4] = lbl_804C5230;
    lbl_804A992C[5] = lbl_804C5224;

    __register_global_object(lbl_804A992C, (void*)fn_802DE5E4, lbl_804A9920);
}

//! Base of the sub-objects reached through the pointers below
struct Unk802F3DB8Base {
    u8 pad_00[0x174]; // at 0x000
};

//! Sub-object of the pointers below, slot 0x14
class Unk802F3DB8Sub : public Unk802F3DB8Base {
public:
    virtual void v08(); // at 0x08
    virtual void v0C(); // at 0x0C
    virtual void v10(); // at 0x10
    virtual void v14(); // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802F3DB8 {
    u8 pad00[0x10];           // at 0x00
    Unk802F3DB8Sub* unk10;    // at 0x10
    Unk802F3DB8Sub* unk14;    // at 0x14
    Unk802F3DB8Sub* unk18;    // at 0x18
    Unk802F3DB8Sub* unk1C[2]; // at 0x1C
};

/**
 * @brief Calls the slot at 0x14 of the four sub-objects
 */
extern "C" void fn_802F3DB8(Unk802F3DB8* pObj) {
    pObj->unk10->v14();
    pObj->unk14->v14();
    pObj->unk18->v14();
    for (int i = 0; i < 2; i++) {
        pObj->unk1C[i]->v14();
    }
}

//! Sub-object of the pointers below, slot 0x10
class Unk802F3E54Sub : public Unk802F3DB8Base {
public:
    virtual void v08(); // at 0x08
    virtual void v0C(); // at 0x0C
    virtual void v10(); // at 0x10
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802F3E54 {
    u8 pad00[0x10];           // at 0x00
    Unk802F3E54Sub* unk10;    // at 0x10
    Unk802F3E54Sub* unk14;    // at 0x14
    Unk802F3E54Sub* unk18;    // at 0x18
    Unk802F3E54Sub* unk1C[2]; // at 0x1C
};

/**
 * @brief Calls the slot at 0x10 of the four sub-objects
 */
extern "C" void fn_802F3E54(Unk802F3E54* pObj) {
    pObj->unk10->v10();
    pObj->unk14->v10();
    pObj->unk18->v10();
    for (int i = 0; i < 2; i++) {
        pObj->unk1C[i]->v10();
    }
}
