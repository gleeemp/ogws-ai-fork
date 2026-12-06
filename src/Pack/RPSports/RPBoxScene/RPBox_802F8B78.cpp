#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Extern Functions
extern "C" void __dl__FPv(void* pObj);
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

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802F8E80(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        __dl__FPv(pObj);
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

/**
 * @brief Updates the four entries at 0x20
 */

/**
 * @brief Updates the four entries at 0x20
 */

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
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = 0;
        if ((pEntry->unk2C != 0) && (pEntry->unk2C != 1)) {
            flag = 1;
        }
        if (flag != 0) {
            f32 sp8[6];
            if (fn_801C0D90(pEntry->unk88, sp8) != 0) {
                fn_801BA284(pEntry->unk88, sp8, lbl_804C53F8.unk0, lbl_804C53F8.unk4, 1.0f);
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
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

extern "C" void* __nw__FUl(u32 size);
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
    p = (Unk802F9BE8*)__nw__FUl(0x98);
    if (p != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(p);
        __ct__18IRPSysHostIOSocketFv((u8*)p + 4);
        p->vtable = lbl_803CA180;
        p->vtable2 = lbl_803CA180 + 0xc;
    }
    pObj->unkA0 = p;
    ((IUnk802F9BE8*)p)->V6(0, 1);
}

extern "C" f32 lbl_804C5438;

/**
 * @brief Compares each pair of live entries
 */
extern "C" void fn_802F917C(Unk802F9404* pObj) {
    for (s32 i = 0; i < 4; i++) {
        Unk802F9404Entry* pEntry = pObj->unk20[i];
        s32 flag = 0;
        if ((pEntry->unk2C != 0) && (pEntry->unk2C != 1)) {
            flag = 1;
        }
        if ((flag != 0) && (pEntry != pObj->unk30)) {
            for (s32 j = i + 1; j < 4; j++) {
                Unk802F9404Entry* pOther = pObj->unk20[j];
                s32 flag2 = 0;
                if ((pOther->unk2C != 0) && (pOther->unk2C != 1)) {
                    flag2 = 1;
                }
                if ((flag2 != 0) && (pOther != pObj->unk30)) {
                    fn_801C0F28(pEntry->unk88, pOther->unk88, lbl_804C5438);
                }
            }
        }
    }
}

#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>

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
extern "C" void fn_802F9AC0(Unk802F9AC0* pObj) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Unk802F9AC0Entry* pEntry = pObj->unk20[i];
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
