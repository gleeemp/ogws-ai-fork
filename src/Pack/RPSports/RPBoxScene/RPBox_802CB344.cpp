#include <Pack/types_pack.h>

#include <egg/gfxe/eggScreen.h>

// Extern Data
//! @brief Pointer to the boxing scene
extern "C" void* lbl_804BF958;

// Extern Functions
//! @brief Releases the object the scene holds at 0xA4
extern "C" void fn_802EC8D4(void* pObj);

/**
 * @brief Non-polymorphic base carrying the object's vtable pointer at 0xEC
 */
struct Unk802CB794BaseEC {
    char pad0[0xEC]; // at 0x0
};

/**
 * @brief Object the scene holds at 0xAC
 */
class Unk802CB794Sub : public Unk802CB794BaseEC {
public:
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
};

/**
 * @brief Non-polymorphic base carrying the object's vtable pointer at 0x408
 */
struct Unk802CB794Base {
    char pad0[0x408]; // at 0x0
};

/**
 * @brief Unknown object the scene holds at 0x9C
 */
class Unk802CB794Sub2 : public Unk802CB794Base {
public:
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
    virtual void vf03(); // at 0x14
    virtual void vf04(); // at 0x18
    virtual void vf05(); // at 0x1C
    virtual void vf06(); // at 0x20
    virtual void vf07(); // at 0x24
    virtual void vf08(); // at 0x28
};

/**
 * @brief Object operated on by fn_802CB794
 */
struct Unk802CB794 {
    char pad0[0x9C];
    Unk802CB794Sub2* mpSub9C; // at 0x9C
    void* mpUnkA0;            // at 0xA0
    void* mpUnkA4;            // at 0xA4
    char padA8[0xAC - 0xA8];
    Unk802CB794Sub* mpSubAC; // at 0xAC
};

/**
 * @brief Shuts the object down and clears the current scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802CB794(Unk802CB794* pObj) {
    pObj->mpSub9C->vf08();
    pObj->mpSubAC->vf07();
    fn_802EC8D4(pObj->mpUnkA4);

    lbl_804BF958 = NULL;
}

// Extern Data for fn_802CB344
extern void* spCurrent__13RPGrpRenderer;
extern const f32 lbl_804C4D20;
extern const f64 lbl_804C4D28;

extern "C" u16 sTVModeWidths__Q23EGG6Screen[];
extern "C" u16 sTVModeHeights__Q23EGG6Screen[];
extern "C" s32 sTVMode__Q23EGG6Screen;
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside the
// class's own constructor.
extern "C" char __vt__11RPGrpScreen[];

// Extern Functions for fn_802CB344
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__Q23EGG6ScreenFv(void* pObj);
extern "C" void fn_801AF454(void* pRenderer);
extern "C" void fn_801AF58C(void* pRenderer, u32 index, void* pObj);
extern "C" void fn_801AF628(void* pRenderer, u8 index, void* pArg);

// .sdata2 constants owned by this unit
static const f32 lbl_804C4D38 = 100000.0f;
static const f32 lbl_804C4D3C = 1.0f;
static const f32 lbl_804C4D40 = 10000.0f;
static const f32 lbl_804C4D44 = 512.0f;
static const f32 lbl_804C4D48 = 256.0f;
static const f32 lbl_804C4D4C = 128.0f;
static const f32 lbl_804C4D50 = 64.0f;

/**
 * @brief Screen object, as seen by this unit
 */
struct UnkScreen802CB344 {
    u8 pad00[0x4];   // at 0x0
    s32 m04;         // at 0x4
    f32 m08;         // at 0x8
    f32 m0C;         // at 0xC
    u8 pad10[0x8];   // at 0x10
    f32 m18;         // at 0x18
    f32 m1C;         // at 0x1C
    u8 pad20[0x14];  // at 0x20
    u16 m34;         // at 0x34
    u8 pad36[0x2];   // at 0x36
    void* m38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    f32 m40;         // at 0x40
    f32 m44;         // at 0x44
    u8 pad48[0x20];  // at 0x48
};

/**
 * @brief Object operated on by fn_802CB344
 */
struct Unk802CB344 {
    u8 pad00[0xB8];              // at 0x0
    void* mpB8[8];               // at 0xB8
    UnkScreen802CB344* mpD8[8];  // at 0xD8
};

extern "C" void fn_802CB344(Unk802CB344* pObj) {
    void* pRenderer = spCurrent__13RPGrpRenderer;

    for (s32 i = 0; i < 8; i++) {
        UnkScreen802CB344* pScreen = (UnkScreen802CB344*)::operator new(0x68);
        if (pScreen != NULL) {
            __ct__Q23EGG6ScreenFv(pScreen);
            pScreen->m38 = __vt__11RPGrpScreen;
            pScreen->m1C = lbl_804C4D38;
        }

        pObj->mpD8[i] = pScreen;
        pScreen->m18 = lbl_804C4D3C;
        pScreen->m1C = lbl_804C4D40;

        switch (i) {
        case 0:
            pScreen->m40 = lbl_804C4D20;
            pScreen->m44 = lbl_804C4D20;
            pScreen->m34 |= 1;
            pScreen->m08 = lbl_804C4D44;
            pScreen->m0C = lbl_804C4D48;
            if (pScreen->m04 != 0) {
                pScreen->m34 |= 1;
                pScreen->m04 = 0;
            }
            if (!(pScreen->m34 & 8)) {
                pScreen->m34 |= 1;
            }
            pScreen->m34 |= 8;
            break;
        case 1:
            pScreen->m40 = lbl_804C4D20;
            pScreen->m44 = lbl_804C4D20;
            pScreen->m34 |= 1;
            pScreen->m08 = lbl_804C4D4C;
            pScreen->m0C = lbl_804C4D50;
            if (pScreen->m04 != 0) {
                pScreen->m34 |= 1;
                pScreen->m04 = 0;
            }
            if (!(pScreen->m34 & 8)) {
                pScreen->m34 |= 1;
            }
            pScreen->m34 |= 8;
            break;
        default: {
            f32 width = (f32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];
            f32 height = (f32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

            pScreen->m40 = lbl_804C4D20;
            pScreen->m44 = lbl_804C4D20;
            pScreen->m34 |= 1;
            ((EGG::Frustum*)pScreen)->SetSizeX(width);
            ((EGG::Frustum*)pScreen)->SetSizeY(height);
            if (pScreen->m04 != 0) {
                pScreen->m34 |= 1;
                pScreen->m04 = 0;
            }
            break;
        }
        }
    }

    for (s32 i = 0; i < 5; i++) {
        fn_801AF628(pRenderer, (u8)i, NULL);
    }

    fn_801AF58C(pRenderer, 5, pObj->mpD8[5]);
    fn_801AF58C(pRenderer, 6, pObj->mpD8[6]);
    fn_801AF58C(pRenderer, 7, pObj->mpD8[7]);
    fn_801AF454(pRenderer);

    pObj->mpB8[0] = *(void**)((u8*)pRenderer + 0x14);
    pObj->mpB8[1] = *(void**)((u8*)pRenderer + 0x18);
    pObj->mpB8[2] = *(void**)((u8*)pRenderer + 0x1C);
    pObj->mpB8[3] = *(void**)((u8*)pRenderer + 0x20);
    pObj->mpB8[4] = *(void**)((u8*)pRenderer + 0x24);
    pObj->mpB8[5] = *(void**)((u8*)pRenderer + 0x28);
    pObj->mpB8[6] = *(void**)((u8*)pRenderer + 0x2C);
    pObj->mpB8[7] = *(void**)((u8*)pRenderer + 0x30);

    for (s32 i = 0; i < 5; i++) {
        u8* p = (u8*)pObj->mpB8[i];
        *(u8*)(p + 1) = 0;
        *(u16*)(p + 4) |= 0x20;
    }

    *(u32*)((u8*)pObj->mpB8[0] + 8) = 1;
    *(u16*)((u8*)pObj->mpB8[0] + 4) &= ~0x10;
    *(u16*)((u8*)pObj->mpB8[1] + 4) &= ~0x200;
}
