#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <cstring>

extern "C" {
// Extern Functions
void fn_80218AE4(void);
s32 fn_8021CAD4(void* pArg);
void __dl__FPv(void* pBlock);
void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub, int flags);
void fn_80218998(void* pArg, void* pArg2);
void fn_80218C28(void* pArg);
void fn_80218D2C(void* pArg);
void* __nwa__FUl(u32 size);

// Extern Data
extern u8 lbl_803C48D0[];
extern u8 lbl_803C44D0[];
extern const f32 lbl_804C29A0;
extern const f32 lbl_804C29D0;
extern const f32 lbl_804C29D4;
extern const f32 lbl_804C29D8;
extern const f32 lbl_804C29E0;
extern const f32 lbl_804C29E4;
extern const f32 lbl_804C29E8;
extern f32 lbl_804A6078[18];
extern void* lbl_804BDDF8;
extern void* lbl_804BF768;
}

/**
 * @brief Tennis scene state, as seen by this unit
 */
struct Unk8022EEB4 {
    void** vtable;        // at 0x0
    void* p04;            // at 0x4
    u8 pad_08[0x2E0];      // at 0x8
    f32 unk2E8;           // at 0x2E8
    u8 pad_2EC[0xC];      // at 0x2EC
    s32 unk2F8;           // at 0x2F8
    u8 pad_2FC[0x4];      // at 0x2FC
    s32 unk300;           // at 0x300
    u8 pad_304[0x54];     // at 0x304
    void* p358;           // at 0x358
};

extern "C" void fn_8022EEB4(void) {
    f32 f0 = lbl_804C29D8;
    f32 f1 = lbl_804C29D4;
    f32 f2 = lbl_804C29A0;
    f32 f3 = lbl_804C29D0;

    lbl_804A6078[0] = f3;
    lbl_804A6078[1] = f2;
    lbl_804A6078[2] = f1;
    lbl_804A6078[3] = f0;
    lbl_804A6078[4] = f2;
    lbl_804A6078[5] = f1;
    lbl_804A6078[6] = f3;
    lbl_804A6078[7] = f2;
    lbl_804A6078[8] = f3;
    lbl_804A6078[9] = f0;
    lbl_804A6078[10] = f2;
    lbl_804A6078[11] = f3;
    lbl_804A6078[12] = f2;
    lbl_804A6078[13] = f2;
    lbl_804A6078[14] = f1;
    lbl_804A6078[15] = f2;
    lbl_804A6078[16] = f2;
    lbl_804A6078[17] = f3;
}

/**
 * @brief Object with a virtual function at vtable offset 0x4C
 */
class UnkVt8022EF18 {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
};

extern "C" void fn_8022EF18(UnkVt8022EF18* pObj) {
    pObj->v17();
}

extern "C" void fn_8022EFF0(Unk8022EEB4* pSelf) {
    if (pSelf->unk2F8 <= 0) {
        pSelf->unk2E8 = lbl_804C29E8;
    } else {
        pSelf->unk2E8 = lbl_804C29E0;
    }
    pSelf->unk2E8 *= *(f32*)((u8*)pSelf->p04 + 0x88);
}

struct UnkChainA {
    u8 pad_00[0x24]; // at 0x0
    void* p24;      // at 0x24
};

extern "C" void fn_8022F028(Unk8022EEB4* pSelf, void* pArg) {
    void* pA = *(void**)((u8*)lbl_804BF768 + 0x24);

    if (*(s32*)(*(u8**)((u8*)pA + 0x1A0) + 4) != 3) {
        pSelf->unk300 = 0;
        fn_80218998(pSelf, pArg);
    }
}

extern "C" void fn_8022F050(Unk8022EEB4* pSelf) {
    memcpy(pSelf, pSelf->p358, 0x35C);
}

extern "C" void fn_8022F05C(Unk8022EEB4* pSelf) {
    memcpy(pSelf->p358, pSelf, 0x35C);
}

extern "C" void fn_8022F140(Unk8022EEB4* pSelf) {
    fn_80218C28(pSelf);
}

extern "C" Unk8022EEB4* fn_8022F144(Unk8022EEB4* pSelf) {
    fn_80218D2C(pSelf);
    pSelf->vtable = (void**)lbl_803C44D0;
    pSelf->p358 = __nwa__FUl(0xD70);
    return pSelf;
}

extern "C" Unk8022EEB4* fn_8022F18C(Unk8022EEB4* pSelf, int flags) {
    if (pSelf != NULL) {
        if (pSelf != NULL) {
            if (pSelf != NULL) {
                __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pSelf, 0);
            }
        }
        if (flags > 0) {
            __dl__FPv(pSelf);
        }
    }
    return pSelf;
}

/**
 * @brief One entry of the marker array
 */
struct Unk8022F06CEntry {
    f32 x;   // at 0x0
    f32 y;   // at 0x4
    f32 z;   // at 0x8
    f32 w;   // at 0xC
    s32 kind; // at 0x10
};

/**
 * @brief Scene state with the marker array, as seen by fn_8022F06C
 */
struct Unk8022F06C {
    u8 pad_00[0x4];
    void* p04;                     // at 0x4
    f32 field_08;                  // at 0x8
    f32 field_0C;                  // at 0xC
    f32 field_10;                  // at 0x10
    u8 pad_14[0x4C - 0x14];        // at 0x14
    f32 field_4C;                  // at 0x4C
    f32 field_50;                  // at 0x50
    f32 field_54;                  // at 0x54
    Unk8022F06CEntry entries[32];  // at 0x58
    Unk8022F06CEntry* pEntries;    // at 0x2D8
};

/**
 * @brief Places the marker array around the object
 *
 * @param pObj Object
 */
extern "C" void fn_8022F06C(Unk8022F06C* pObj) {
    fn_80218AE4();

    s32 mode = fn_8021CAD4(pObj->p04);
    const Vec* pPos = &((const Vec*)lbl_804BDDF8)[mode != 0];

    f32 x = pPos->x;

    pObj->field_08 = x;
    pObj->field_0C = pPos->y;
    pObj->field_10 = pPos->z;

    // The marker is mirrored when the view is
    if (*(s32*)(*(u8**)((u8*)pObj->p04 + 0x38) + 0x14) != 0) {
        pObj->field_08 = -x;
    }

    pObj->field_4C = pObj->field_08;
    pObj->field_50 = pObj->field_0C;
    pObj->field_54 = pObj->field_10;

    Unk8022F06CEntry* pEntry = &pObj->entries[31];
    do {
        pEntry->x = pObj->field_08;
        pEntry->y = pObj->field_0C;
        pEntry->z = pObj->field_10;
        pEntry->w = lbl_804C29E0;
        pEntry->kind = 3;
    } while (--pEntry >= pObj->entries);

    pObj->pEntries = pObj->entries;
}
