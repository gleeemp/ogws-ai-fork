#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Extern Functions
extern "C" void* fn_801C1314(void* pObj, s32 arg);
extern "C" void fn_802FD228(void* pA, void* pB);
struct Unk802F8D5C;
extern "C" void fn_802F8D5C(Unk802F8D5C* pObj, void* pArg);
extern "C" u8 lbl_803C1720[];
extern "C" u8 lbl_803C4018[];
extern "C" u8 lbl_803C9920[];
extern "C" u8 lbl_803C9978[];
extern "C" f32 lbl_804C5400;
extern "C" f32 lbl_804C5464;
extern "C" f32 lbl_804C54B0;
extern "C" f32 lbl_804C5438;
extern "C" f32 lbl_804C5414;

/**
 * @brief Object constructed by fn_802F8B78
 */
struct Unk802F8B78 {
    void* unk0;             // at 0x0
    void* unk4;             // at 0x4
    u8 unk8;                // at 0x8
    u8 pad9[0x3];           // at 0x9
    void* unkC;             // at 0xC
    u8 pad10[0x28 - 0x10];   // at 0x10
    EGG::ShadowTexture* unk28; // at 0x28
    s32 unk2C;              // at 0x2C
    s32 unk30;              // at 0x30
    s32 unk34;              // at 0x34
    s32 unk38;              // at 0x38
    f32 unk3C;              // at 0x3C
    f32 unk40;              // at 0x40
    s32 unk44;              // at 0x44
    void* unk48;            // at 0x48
    void* unk4C[2];         // at 0x4C
    void* unk54;            // at 0x54
    u8 pad58[0x88 - 0x58];   // at 0x58
    void* unk88;            // at 0x88
};

/**
 * @brief Constructs the object
 */
extern "C" void fn_802F8B78(Unk802F8B78* pObj, void* pArg, u8 arg2) {
    pObj->unk0 = lbl_803C9920;
    pObj->unk4 = lbl_803C9920 + 0x1C;
    pObj->unk8 = arg2;
    pObj->unkC = pArg;
    pObj->unk48 = lbl_803C9978;
    pObj->unk30 = -1;
    pObj->unk38 = -1;
    pObj->unk34 = -1;
    pObj->unk2C = -1;
    pObj->unk40 = lbl_804C5400;
    pObj->unk3C = lbl_804C5400;
    pObj->unk44 = 0;

    void* p = ::operator new(0x10C);
    if (p != NULL) {
        p = fn_801C1314(p, 4);
    }
    pObj->unk88 = p;
    fn_802F8D5C((Unk802F8D5C*)pObj->unk88, pObj);

    void* q = ::operator new(0xE8);
    if (q != NULL) {
        *(void**)((u8*)q + 0xE4) = lbl_803C1720;
    }
    pObj->unk54 = q;

    for (s32 i = 0; i < 2; i++) {
        void* r = ::operator new(0x64);
        if (r != NULL) {
            fn_802FD228(pObj->unk88, pObj->unk54);
        }
        pObj->unk4C[i] = r;
    }

    EGG::ShadowTexture* pTex = new EGG::ShadowTexture(0x40, 1, 4);
    if (pTex != NULL) {
        *(void**)((u8*)pTex + 0x14) = lbl_803C4018;
    }
    pObj->unk28 = pTex;

    void (*pfn)(void*) = *(void (**)(void*))((u8*)*(void**)((u8*)pTex + 0x14) + 0x18);
    pfn(pTex);

    pTex = pObj->unk28;
    *(f32*)((u8*)pTex + 0x78) = lbl_804C5400;
    *(f32*)((u8*)pTex + 0x7C) = lbl_804C5464;
    *(f32*)((u8*)pTex + 0x80) = lbl_804C5400;
    pTex = pObj->unk28;
    *(u16*)((u8*)pTex + 0x70) |= 2;
    *(f32*)((u8*)pObj->unk28 + 0x74) = lbl_804C54B0;

    pTex = pObj->unk28;
    u8 b0 = *(u8*)((u8*)pTex + 0xF0);
    *(f32*)((u8*)pTex + 0xEC) = lbl_804C5438;
    *(u8*)((u8*)pTex + 0xF0) = b0;
    u8 b1 = *(u8*)((u8*)pTex + 0xF8);
    *(f32*)((u8*)pTex + 0xF4) = lbl_804C5414;
    *(u8*)((u8*)pTex + 0xF8) = b1;
}

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void fn_802F7C84(void* pObj);
extern "C" void fn_802F85E8(void* pObj);
extern "C" void fn_802F8A30(void* pObj);
extern "C" s32 fn_801C0D90(void* pObj, void* pOut);
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802DFEDC(s32 arg0, void* pObj);
extern "C" void fn_801C0F28(void* pObjA, void* pObjB, f32 a);

// Extern Data
struct Unk804C53F8 {
    f32 unk0; // at 0x0
    f32 unk4; // at 0x4
};
extern Unk804C53F8 lbl_804C53F8;

// Forward declarations
struct Unk802F8ED4Sub88;

/**
 * @brief Object operated on by fn_802F8EC0
 */
struct Unk802F8EC0 {
    u8 pad00[0x38]; // at 0x00
    u32 unk38;      // at 0x38
};

/**
 * @brief Sub-object operated on by fn_802F8ED4
 */
struct Unk802F8ED4Sub30 {
    u8 pad00[0x88];          // at 0x00
    Unk802F8ED4Sub88* unk88; // at 0x88
};

/**
 * @brief Sub-object operated on by fn_802F8ED4
 */
struct Unk802F8ED4Sub88 {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
};

/**
 * @brief Object operated on by fn_802F8ED4
 */
struct Unk802F8ED4 {
    u8 pad00[0x30];           // at 0x00
    Unk802F8ED4Sub30* unk30; // at 0x30
};

/**
 * @brief Entry of the array walked by fn_802F9404 and fn_802F9474
 */
struct Unk802F9404Entry {
    u8 pad00[0x2C]; // at 0x00
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    u8 pad34[0x54]; // at 0x34
    void* unk88;    // at 0x88
};

/**
 * @brief Object operated on by fn_802F9404 and fn_802F9474
 */
struct Unk802F9404 {
    u8 pad00[0x20];                // at 0x00
    Unk802F9404Entry* unk20[4];   // at 0x20
    Unk802F9404Entry* unk30;      // at 0x30
};

/**
 * @brief Tests whether the value at 0x38 is 2
 */
extern "C" s32 fn_802F8EC0(Unk802F8EC0* pObj) {
    return pObj->unk38 == 2;
}

extern "C" void fn_801C1220(void* pObj, u8 index, f32* pVec, f32 a);
extern "C" f32 lbl_804C5400;
extern u8 lbl_803C9958[];

struct Unk802F8D5CVtbl {
    u8 pad00[0xC];        // at 0x0
    void (*unk0C)(void*); // at 0xC
};

/**
 * @brief Element created by fn_802F8D5C
 */
struct Unk802F8D5CSub {
    u8 unk0;               // at 0x0
    u8 unk1;               // at 0x1
    u8 pad02[0x4 - 0x2];   // at 0x2
    s32 unk4;              // at 0x4
    f32 unk8;              // at 0x8
    f32 unkC;              // at 0xC
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20];  // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
    f32 unk38;             // at 0x38
    u8 pad3C[0x40 - 0x3C];  // at 0x3C
    s32 unk40;             // at 0x40
    u8 pad44[0x5C - 0x44];  // at 0x44
    Unk802F8D5CVtbl* unk5C; // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

struct Unk802F8D5CSlot {
    Unk802F8D5CSub* unk0;  // at 0x0
    u8 pad04[0x3C - 0x04]; // at 0x4
};

struct Unk802F8D5CSubPolyBase {
    u8 pad00[0x5C];
};

struct Unk802F8D5CSubPoly : Unk802F8D5CSubPolyBase {
    virtual void V0();
    virtual void V1();
};

struct Unk802F8D5C {
    u8 pad00[0xE8];         // at 0x0
    u8 unkE8;               // at 0xE8
    u8 padE9[0xEC - 0xE9];  // at 0xE9
    Unk802F8D5CSlot* unkEC; // at 0xEC
};

extern "C" void fn_802F8D5C(Unk802F8D5C* pObj, void* pArg) {
    f32 value = lbl_804C5400;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk802F8D5CSub* pSub = (Unk802F8D5CSub*)::operator new(0x6C);
        if (pSub != NULL) {
            pSub->unk0 = 0;
            pSub->unk1 = 1;
            pSub->unk4 = 0;
            pSub->unk8 = value;
            pSub->unkC = value;
            pSub->unk10 = value;
            pSub->unk14 = value;
            pSub->unk18 = value;
            pSub->unk1C = value;
            pSub->unk38 = value;
            pSub->unk34 = value;
            pSub->unk30 = value;
            pSub->unk2C = value;
            pSub->unk28 = value;
            pSub->unk24 = value;
            pSub->unk40 = 0;
            pSub->unk60 = pObj;
            pSub->unk64 = pArg;
            pSub->unk68 = i;
            pSub->unk5C = (Unk802F8D5CVtbl*)lbl_803C9958;
        }
        pObj->unkEC[i].unk0 = pSub;
        pObj->unkEC[i].unk0->unk40 = i;
        ((Unk802F8D5CSubPoly*)pObj->unkEC[i].unk0)->V1();

        f32 vec[3];
        vec[0] = value;
        vec[1] = value;
        vec[2] = value;
        fn_801C1220(pObj, (u8)i, vec, value);
    }
}

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802F8E80(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Copies the three values at 0x68..0x70 into the output
 */
extern "C" s32 fn_802F8ED4(Unk802F8ED4* pObj, f32* pOut) {
    if (pObj->unk30 != NULL) {
        Unk802F8ED4Sub88* pSub = pObj->unk30->unk88;
        pOut[0] = pSub->unk68;
        pOut[1] = pSub->unk6C;
        pOut[2] = pSub->unk70;
        return 1;
    }
    return 0;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802F8F0C() {}

extern "C" const f32 lbl_804C547C;
extern "C" const f32 lbl_804C5410;
extern "C" const f32 lbl_804C5480;
extern "C" const f32 lbl_804C5408;

struct Unk802F8F10Color {
    u8 pad00[0x34]; // at 0x00
    u8 unk34;       // at 0x34
    u8 unk35;       // at 0x35
    u8 unk36;       // at 0x36
    u8 unk37;       // at 0x37
};

struct Unk802F8F10Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    u8 pad6C[0x4];  // at 0x6C
    f32 unk70;      // at 0x70
};

struct Unk802F8F10Entry {
    u8 pad00[0x0C];            // at 0x00
    Unk802F8F10Color* unk0C;   // at 0x0C
    u8 pad10[0x28 - 0x10];     // at 0x10
    EGG::ShadowTexture* unk28; // at 0x28
    s32 unk2C;                 // at 0x2C
    u8 pad30[0x88 - 0x30];     // at 0x30
    Unk802F8F10Sub* unk88;     // at 0x88
    u8 pad8C[0xA8 - 0x8C];     // at 0x8C
    f32 unkA8;                 // at 0xA8
    u8 padAC[0xB8 - 0xAC];     // at 0xAC
    f32 unkB8;                 // at 0xB8
};

struct Unk802F8F10 {
    u8 pad00[0x20];              // at 0x00
    Unk802F8F10Entry* unk20[4]; // at 0x20
};

/**
 * @brief Draws the four entries at 0x20
 */
// TODO(fork): 93.03% registers: every instruction matches, and so does the entry guard and its flag; what is left is
// the allocation order of the four hoisted constants (retail f28..f31 in order of first use, ours rotated by one)
// and of the counter `i`, the 0x20 cursor and the 0x4330 conversion constant in r29..r31.
extern "C" void fn_802F8F10(Unk802F8F10* pObj) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Unk802F8F10Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            nw4r::math::MTX34 mtx;
            GXColor color;
            const f32 scale = lbl_804C547C;

            PSMTXScale(mtx, scale, lbl_804C5410, scale);
            Unk802F8F10Sub* pSub = pEntry->unk88;
            PSMTXTransApply(mtx, mtx, pSub->unk68, lbl_804C5408, pSub->unk70);

            f32 t = lbl_804C5410 - pEntry->unkA8;
            f32 blend = pEntry->unkB8 * t;
            t = lbl_804C5410 - blend;

            color.r = (lbl_804C5480 * t) + ((f32)pEntry->unk0C->unk34 * blend);
            color.g = (lbl_804C5480 * t) + ((f32)pEntry->unk0C->unk35 * blend);
            color.b = (lbl_804C5480 * t) + ((f32)pEntry->unk0C->unk36 * blend);
            color.a = pEntry->unk0C->unk37;

            pEntry->unk28->DrawQuad(mtx, color);
        }
    }
}

/**
 * @brief Updates the four entries at 0x20
 */
extern "C" void fn_802F9404(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            fn_802F7C84(pEntry);
        }
    }
}

/**
 * @brief Updates the four entries at 0x20
 */
extern "C" void fn_802F9474(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            fn_802F85E8(pEntry);
        }
    }
}

// Extern Functions
extern "C" void fn_802D0C84(void* pActor, s32 arg);
extern "C" s32 fn_801C0FF4(void* pSub, u32 id, f32 a);
extern "C" f32 lbl_804C5438;

/**
 * @brief Actor operated on by fn_802F9260
 */
struct Unk802F9260Actor {
    u8 pad00[0x144];          // at 0x000 (non-polymorphic base)
    u8 pad144[0x154 - 0x144]; // at 0x144 (vptr is 4 bytes)
    u32 unk154;              // at 0x154
};

/**
 * @brief Non-polymorphic base of the actor, ending at the vptr
 */
struct Unk802F9260ActorBase {
    u8 pad00[0x144]; // at 0x000
};

/**
 * @brief Polymorphic view of the actor: the vptr sits at 0x144
 */
class Unk802F9260ActorPoly : public Unk802F9260ActorBase {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12(s32 arg);
    virtual s32 V13();
};

/**
 * @brief Owner of the actors used by fn_802F9260
 */
struct Unk802F9260Owner {
    u8 pad00[0xE8];             // at 0x00
    Unk802F9260Actor* unkE8[2]; // at 0xE8
};

/**
 * @brief Updates the active entries
 */
// TODO(fork): 97.79% registers: only the callee-saved GPR of six locals differs (retail pObj r28, i r25,
// j r30, pActor r29, k r31); the instruction stream is identical, so this is the allocator's colour order.
extern "C" void fn_802F9260(Unk802F9404* pObj, Unk802F9260Owner* pOwner) {
    s32 k;
    s32 j;
    s32 i;
    for (i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            for (j = 0; j < 2; j++) {
                Unk802F9260Actor* pActor = pOwner->unkE8[j];
                fn_802D0C84(pActor, 0);
                if (((Unk802F9260ActorPoly*)pActor)->V13() != 0) {
                    for (k = 0; k < 4; k++) {
                        if (fn_801C0FF4(pEntry->unk88, pActor->unk154, lbl_804C5438) != 0) {
                            ((Unk802F9260ActorPoly*)pActor)->V12(0x400);
                        }
                    }
                }
            }
        }
    }
}
/**
 * @brief Does nothing
 */
extern "C" void fn_802F94E4() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802F9C94() {}

/**
 * @brief Destroys the object and frees it when requested
 */

extern "C" void fn_802F9354(Unk802F9404* pObj, s32 arg1) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = 0;
        if ((pEntry->unk2C != 0) && (pEntry->unk2C != 1)) {
            flag = 1;
        }
        if (flag != 0) {
            s32 flag2 = 0;
            if ((pEntry->unk2C == 4) || (pEntry->unk30 == 4) || (pEntry->unk2C == 3)) {
                flag2 = 1;
            }
            if (flag2 != 0) {
                fn_802DFEDC(arg1, pEntry->unk88);
            }
        }
    }
}

extern "C" void fn_802F90D0(Unk802F9404* pObj) {
    Unk802F9404Entry* pEntry;
    for (s32 i = 0; i < 4; i++) {
        pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag) {
            f32 sp8[6];
            if (fn_801C0D90(pEntry->unk88, sp8) != 0) {
                fn_801BA284(pEntry->unk88, sp8, lbl_804C53F8.unk0, lbl_804C53F8.unk4, lbl_804C5410);
            }
        }
    }
}

extern "C" void* fn_802F9C98(void* pObj, int size) {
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

// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __ct__18IRPSysHostIOSocketFv(void* pObj);
extern "C" u8 lbl_803CA180[];

struct Unk802F9BE8Owner {
    u8 pad00[0x20];  // at 0x00
    void* unk20[4];  // at 0x20
    u8 pad30[0xA0 - 0x30]; // at 0x30
    void* unkA0;     // at 0xA0
};

struct Unk802F9BE8 {
    void* vtable;   // at 0x0
    void* vtable2;  // at 0x4
};

class IUnk802F9BE8 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6(s32 a, s32 b);
};

extern "C" void fn_802F9BE8(Unk802F9BE8Owner* pObj) {
    Unk802F9BE8* p = (Unk802F9BE8*)pObj;
    for (s32 i = 0; i < 4; i++) {
        fn_802F8A30(((Unk802F9BE8Owner*)p)->unk20[0]);
        p = (Unk802F9BE8*)((u8*)p + 4);
    }
    p = (Unk802F9BE8*)::operator new(0x98);
    if (p != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(p);
        __ct__18IRPSysHostIOSocketFv((u8*)p + 4);
        p->vtable = lbl_803CA180;
        p->vtable2 = lbl_803CA180 + 0xc;
    }
    pObj->unkA0 = p;
    ((IUnk802F9BE8*)p)->V6(0, 1);
}

/**
 * @brief Compares each pair of live entries
 */
extern "C" void fn_802F917C(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = (pEntry->unk2C != 0) && (pEntry->unk2C != 1);
        if (flag && pEntry != pObj->unk30) {
            for (s32 j = i + 1; j < 4; j++) {
                Unk802F9404Entry* pOther = pObj->unk20[j];
                s32 flag2 = (pOther->unk2C != 0) && (pOther->unk2C != 1);
                if (flag2 && pOther != pObj->unk30) {
                    fn_801C0F28(pObj->unk20[i]->unk88, pOther->unk88, lbl_804C5438);
                }
            }
        }
    }
}


struct Unk802F9AC0Entry {
    u8 pad00[0x28]; // at 0x00
    void* unk28;    // at 0x28
    s32 unk2C;      // at 0x2C
    s32 unk30;      // at 0x30
    s32 unk34;      // at 0x34
    s32 unk38;      // at 0x38
    f32 unk3C;      // at 0x3C
    f32 unk40;      // at 0x40
    s32 unk44;      // at 0x44
    u8 pad48[0x9C - 0x48]; // at 0x48
    f32 unk9C;      // at 0x9C
    u8 padA0[0xA4 - 0xA0]; // at 0xA0
    f32 unkA4;      // at 0xA4
    f32 unkA8;      // at 0xA8
};

struct Unk802F9AC0 {
    u8 pad00[0x20];             // at 0x00
    Unk802F9AC0Entry* unk20[4]; // at 0x20
    s32 unk30;                  // at 0x30
    u8 pad34[0x38 - 0x34];       // at 0x34
    s32 unk38;                  // at 0x38
    s32 unk3C;                  // at 0x3C
    s32 unk40;                  // at 0x40
    s32 unk44;                  // at 0x44
    f32 unk48;                  // at 0x48
    f32 unk4C;                  // at 0x4C
    s32 unk50;                  // at 0x50
    u8 pad54[0x58 - 0x54];       // at 0x54
    s32 unk58;                  // at 0x58
    s32 unk5C;                  // at 0x5C
    s32 unk60;                  // at 0x60
    s32 unk64;                  // at 0x64
    f32 unk68;                  // at 0x68
    f32 unk6C;                  // at 0x6C
    s32 unk70;                  // at 0x70
    u8 pad74[0x78 - 0x74];       // at 0x74
    s32 unk78;                  // at 0x78
    u16 unk7C;                  // at 0x7C
    u16 unk7E;                  // at 0x7E
    u8 pad80[0xA0 - 0x80];       // at 0x80
    void* unkA0;                // at 0xA0
    u16 unkA4;                  // at 0xA4
};

class IUnk802F9AC0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
};

/**
 * @brief Resets the entries and the object
 */
// TODO(fork): 96.22% registers: the instruction stream matches; retail keeps the 0x20 cursor in r28 and the
// entry in r29 where mwcc swaps them, and retail loads unkA0 above the trailing stores.
extern "C" void fn_802F9AC0(Unk802F9AC0* pObj) {
    Unk802F9AC0Entry* pEntry;
    for (s32 i = 0; i < 4; i++) {
        pEntry = pObj->unk20[i];
        pEntry->unk38 = -1;
        pEntry->unk34 = -1;
        pEntry->unk40 = 0.0f;
        pEntry->unk3C = 0.0f;
        pEntry->unk44 = 0;
        pEntry->unk30 = 0;
        pEntry->unk2C = 0;
        pEntry->unkA4 = 1.0f;
        pEntry->unk9C = 1.0f;
        pEntry->unkA8 = 1.0f;
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)->GetDrawPathShadowTexture()->SetTexture(
            (RPGrpShadowTexture*)pEntry->unk28);
    }
    pObj->unk30 = 0;
    pObj->unk44 = -1;
    pObj->unk40 = -1;
    pObj->unk4C = 0.0f;
    pObj->unk48 = 0.0f;
    pObj->unk50 = 0;
    pObj->unk3C = 0;
    pObj->unk38 = 0;
    pObj->unk7E = 0;
    pObj->unk78 = 0;
    pObj->unk64 = -1;
    pObj->unk60 = -1;
    pObj->unk6C = 0.0f;
    pObj->unk68 = 0.0f;
    pObj->unk70 = 0;
    pObj->unk5C = 0;
    pObj->unk58 = 0;
    ((IUnk802F9AC0*)pObj->unkA0)->V7();
    pObj->unkA4 = 0;
    pObj->unk7C = 0;
}
