#include <Pack/types_pack.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <revolution/MTX.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);

extern "C" void fn_802F7378(void* p);
extern "C" void fn_802F74B4(void* p);
extern "C" void fn_802F8EC0(void* p);
extern "C" void fn_802F9C98(void* p);
extern "C" void fn_802F5748(void);
extern "C" void fn_802F56A4(f32 value);

// Extern Data
extern f32 lbl_804C5670;

extern "C" void* fn_802F9EC0(void* p, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F00(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F0C(void* p) DECOMP_DONT_INLINE;
extern "C" int fn_802FAC40(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7C0(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7CC(void* p) DECOMP_DONT_INLINE;
extern "C" void* fn_802FC528(void* p, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void fn_802FE1F8(void) DECOMP_DONT_INLINE;

extern "C" void fn_802F9F18(void* p) {
    fn_802F7378((u8*)p - 4);
}

extern "C" void fn_802F9F20(void* p) {
    fn_802F74B4((u8*)p - 4);
}

extern "C" void fn_802F9F28(void* p, int freeFlag) {
    fn_802F9EC0((u8*)p - 4, freeFlag);
}

extern "C" void fn_802F9F30(void* p) {
    fn_802F8EC0((u8*)p - 0x10);
}

extern "C" void fn_802F9F38(void* p) {
    fn_802F9F00((u8*)p - 0x10);
}

extern "C" void fn_802F9F40(void* p) {
    fn_802F9F0C((u8*)p - 0x10);
}

extern "C" void fn_802F9F48(void* p) {
    fn_802F9C98((u8*)p - 0x10);
}

/**
 * @brief Deletes an object when a non-zero flag is given
 */
#define DECOMP_DELETING_DTOR(name)                                              \
    extern "C" void* name(void* pObj, int freeFlag) {                           \
        if (pObj != NULL && freeFlag > 0) {                                     \
            __dl__FPv(pObj);                                                   \
        }                                                                      \
        return pObj;                                                           \
    }

DECOMP_DELETING_DTOR(fn_802F9E00)
DECOMP_DELETING_DTOR(fn_802F9E40)
DECOMP_DELETING_DTOR(fn_802F9E80)
DECOMP_DELETING_DTOR(fn_802F9EC0)

/**
 * @brief Sets the state at 0x3C to 2
 */
extern "C" void fn_802F9F00(void* p) {
    *(u32*)((u8*)p + 0x3C) = 2;
}

/**
 * @brief Sets the state at 0x3C to 1
 */
extern "C" void fn_802F9F0C(void* p) {
    *(u32*)((u8*)p + 0x3C) = 1;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802FA17C(void) {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802FC524(void) {}

extern "C" void fn_802FC7D8(void* p) {
    fn_802FAC40((u8*)p - 0x10);
}

extern "C" void fn_802FC7E0(void* p) {
    fn_802FC7C0((u8*)p - 0x10);
}

extern "C" void fn_802FC7E8(void* p) {
    fn_802FC7CC((u8*)p - 0x10);
}

extern "C" void fn_802FC7F0(void* p, int freeFlag) {
    fn_802FC528((u8*)p - 0x10, freeFlag);
}

/**
 * @brief Sets the state at 0x228 to 5
 */
extern "C" void fn_802FC7C0(void* p) {
    *(u32*)((u8*)p + 0x228) = 5;
}

/**
 * @brief Sets the state at 0x228 to 1
 */
extern "C" void fn_802FC7CC(void* p) {
    *(u32*)((u8*)p + 0x228) = 1;
}

extern "C" void* fn_802FAC00(void* p, int freeFlag) {
    if (p != NULL && freeFlag > 0) {
        __dl__FPv(p);
    }
    return p;
}

DECOMP_DELETING_DTOR(fn_802FC740)
DECOMP_DELETING_DTOR(fn_802FC780)
DECOMP_DELETING_DTOR(fn_802FD278)
DECOMP_DELETING_DTOR(fn_802FE3E8)
DECOMP_DELETING_DTOR(fn_802FFCA4)
DECOMP_DELETING_DTOR(fn_802FFCE4)
DECOMP_DELETING_DTOR(fn_802FFD5C)
DECOMP_DELETING_DTOR(fn_803000FC)
DECOMP_DELETING_DTOR(fn_8030013C)
DECOMP_DELETING_DTOR(fn_8030017C)

extern "C" void fn_802FD5A4(void) {
    fn_802FE1F8();
}

extern "C" void fn_802FFF8C(void) {
    fn_802F5748();
}

extern "C" void fn_802FFFD0(void) {
    fn_802F56A4(lbl_804C5670);
}

extern "C" void fn_8030000C(void) {
    fn_802F5748();
}

extern "C" void fn_803000B8(void) {
    fn_802F5748();
}

extern f32 lbl_804C557C;
extern f32 lbl_804C5580;
extern f32 lbl_804C5584;
extern f32 lbl_804C5588;
extern f32 lbl_804C558C;
extern f32 lbl_804C5628;
extern u8 lbl_803C9AFC[];

extern "C" void fn_802F573C(void* p);
extern "C" void PSMTXIdentity(Mtx m);

/**
 * @brief Returns a scaled value selected by a flag at 0x10C
 */
extern "C" f32 fn_802FD2B8(void* p) {
    return ((*(u16*)((u8*)p + 0x10C) & 0x20) ? lbl_804C557C : lbl_804C5580) * lbl_804C5584;
}

/**
 * @brief Returns one of two constants
 */
extern "C" f32 fn_802FD2DC(void*, int flag) {
    return flag ? lbl_804C5588 : lbl_804C558C;
}

/**
 * @brief Tests whether the value at 0x110 is 6
 */
extern "C" u32 fn_802FD2F4(void* p) {
    return (*(u32*)((u8*)p + 0x110) != 6) ? 0 : 0xFFFF;
}

/**
 * @brief Updates the flags at 0x10C
 */
extern "C" void fn_802FD4C8(void* p) {
    *(u16*)((u8*)p + 0x10C) |= 0x40;
    *(u16*)((u8*)p + 0x10E) = *(u16*)((u8*)p + 0x10E) << 1;
}

/**
 * @brief Resets the timer when the object is in state 2
 */
extern "C" void fn_802FD4E4(void* p) {
    if (*(int*)((u8*)p + 0x4) != 2) {
        return;
    }
    f32 value = lbl_804C5580;
    *(u16*)((u8*)p + 0x10E) = 0;
    *(f32*)((u8*)p + 0xEC) = value;
}

/**
 * @brief Initializes the members of this object
 */
extern "C" void fn_802FFD24(void* p) {
    f32 value = lbl_804C5628;
    *(u8**)((u8*)p + 0x1C) = lbl_803C9AFC;
    *(u32*)((u8*)p + 0x4) = -1;
    *(u32*)((u8*)p + 0xC) = -1;
    *(u32*)((u8*)p + 0x8) = -1;
    *(u32*)((u8*)p + 0x0) = -1;
    *(f32*)((u8*)p + 0x14) = value;
    *(f32*)((u8*)p + 0x10) = value;
    *(u32*)((u8*)p + 0x18) = 0;
}

/**
 * @brief Constructor
 */
extern "C" void fn_802FFF58(void* p) {
    fn_802F573C(p);
    PSMTXIdentity(*(Mtx*)((u8*)p + 0xC));
}

/**
 * @brief Constructor
 */
extern "C" void fn_802FFFD8(void* p) {
    fn_802F573C(p);
    PSMTXIdentity(*(Mtx*)((u8*)p + 0xC));
}

extern u8 lbl_803C9B08[];
extern u8 lbl_803C9B20[];
extern u8 lbl_803C9B38[];
extern "C" void fn_802F574C(void* p, int arg);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* p, int freeFlag);

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_802FC528(void* p, int freeFlag) {
    if (p != NULL) {
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_802FFF90(void* p) {
    fn_802F574C(p, 0);
    *(u8**)((u8*)p + 0x8) = lbl_803C9B08;
    return p;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80300010(void* p) {
    fn_802F574C(p, 1);
    *(u8**)((u8*)p + 0x8) = lbl_803C9B20;
    return p;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_803000BC(void* p) {
    fn_802F574C(p, 0);
    *(u8**)((u8*)p + 0x8) = lbl_803C9B38;
    return p;
}

extern Vec VEC3_ZERO__12RPUtlDohMath;
extern f32 lbl_804C5558;
extern f32 lbl_804C5560;
extern f32 lbl_804C5564;
extern u8 lbl_803C9A70[];

extern "C" void fn_802FA3A4(void* p, void* arg);
extern "C" void fn_802DFF60(void* p, void* arg);

/**
 * @brief Updates every active entry of the array at 0x24
 */
extern "C" void fn_802FB884(void* p, void* arg) {
    void** pp = (void**)p;
    for (int i = 0; i < 0x80; i++) {
        void* pEntry = *(pp + 9 + i);
        if (*(int*)((u8*)pEntry + 0x24) == 2) {
            fn_802FA3A4(pEntry, arg);
        }
    }
}

/**
 * @brief Updates every active entry of the array at 0x24
 */
extern "C" void fn_802FB8EC(void* p, void* arg) {
    void** pp = (void**)p;
    for (int i = 0; i < 0x80; i++) {
        void* pEntry = *(pp + 9 + i);
        if (*(int*)((u8*)pEntry + 0x24) == 2) {
            fn_802DFF60(arg, *(void**)((u8*)pEntry + 0x20));
        }
    }
}

/**
 * @brief Initializes the matrices of this object
 */
extern "C" void fn_802FCA2C(void* p) {
    PSMTXIdentity(*(Mtx*)((u8*)p + 0x68));
    PSMTXIdentity(*(Mtx*)((u8*)p + 0x4));
    PSMTXIdentity(*(Mtx*)((u8*)p + 0x34));
    f32 value = lbl_804C5558;
    *(u32*)((u8*)p + 0x0) = 0;
    *(f32*)((u8*)p + 0x64) = value;
}

/**
 * @brief Initializes vectors and angles
 */
extern "C" void fn_802FD1A4(void* p) {
    *(f32*)((u8*)p + 0x38) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x3C) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x40) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x20) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x24) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x28) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x58) = lbl_804C5564;
    *(f32*)((u8*)p + 0x44) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x48) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x4C) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x2C) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x30) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x34) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x5C) = lbl_804C5564;
    *(f32*)((u8*)p + 0x54) = lbl_804C5560;
    *(f32*)((u8*)p + 0x50) = lbl_804C5560;
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_802FD228(void* p, u32 a, u32 b) {
    *(u32*)((u8*)p + 0x0) = a;
    *(u8**)((u8*)p + 0x60) = lbl_803C9A70;
    *(u32*)((u8*)p + 0x4) = b;
    *(f32*)((u8*)p + 0x8) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0xC) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x10) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x14) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x18) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x1C) = VEC3_ZERO__12RPUtlDohMath.z;
}

extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern "C" void* fn_802FFCE4(void* p, int freeFlag);
extern f32 lbl_804C55B0;
extern u8 lbl_803C9AAC[];
extern u8 lbl_803C9AB8[];
extern f32 lbl_804C5674;

/**
 * @brief Array deleting destructor
 */
extern "C" void* fn_802FFD9C(void* p, int freeFlag) {
    if (p != NULL) {
        __destroy_arr((u8*)p + 0x20, (void*)fn_802FFCE4, 0x68, 2);
        if (freeFlag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_80300050(void* p) {
    fn_802F573C(p);
    f32 b = lbl_804C5674;
    f32 a = lbl_804C5670;
    *(f32*)((u8*)p + 0x1C) = a;
    *(f32*)((u8*)p + 0x18) = a;
    *(f32*)((u8*)p + 0xC) = a;
    *(f32*)((u8*)p + 0x20) = a;
    *(f32*)((u8*)p + 0x14) = b;
    *(u8*)((u8*)p + 0x10) = -1;
    PSMTXIdentity(*(Mtx*)((u8*)p + 0x54));
    PSMTXIdentity(*(Mtx*)((u8*)p + 0x24));
    PSMTXIdentity(*(Mtx*)((u8*)p + 0x84));
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_802FE3A0(void* p, u32 a) {
    f32 value = lbl_804C55B0;
    *(u8**)((u8*)p + 0x140) = lbl_803C9AAC;
    *(u32*)((u8*)p + 0x0) = a;
    *(u8**)((u8*)p + 0x20) = lbl_803C9AB8;
    *(u32*)((u8*)p + 0x8) = -1;
    *(u32*)((u8*)p + 0x10) = -1;
    *(u32*)((u8*)p + 0xC) = -1;
    *(u32*)((u8*)p + 0x4) = -1;
    *(f32*)((u8*)p + 0x18) = value;
    *(f32*)((u8*)p + 0x14) = value;
    *(u32*)((u8*)p + 0x1C) = 0;
}

extern "C" void fn_802FA478(void* p);
extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 elemSize, u32 count);
extern u8 lbl_803C9AE4[];
extern u8 lbl_803C9AF0[];

/**
 * @brief Constructor
 */
extern "C" void* fn_802FFC18(void* p) {
    f32 value = lbl_804C5628;
    *(u8**)((u8*)p + 0xF8) = lbl_803C9AE4;
    *(u8**)((u8*)p + 0x1C) = lbl_803C9AF0;
    *(u32*)((u8*)p + 0x4) = -1;
    *(u32*)((u8*)p + 0xC) = -1;
    *(u32*)((u8*)p + 0x8) = -1;
    *(u32*)((u8*)p + 0x0) = -1;
    *(f32*)((u8*)p + 0x14) = value;
    *(f32*)((u8*)p + 0x10) = value;
    *(u32*)((u8*)p + 0x18) = 0;
    __construct_array((u8*)p + 0x20, (void*)fn_802FFD24, (void*)fn_802FFCE4, 0x68, 2);
    return p;
}

/**
 * @brief Updates every entry of the array at 0x24
 */
extern "C" void fn_802FBB98(void* p) {
    u8* pEntry = (u8*)p;
    for (int i = 0; i < 0x80; i++) {
        fn_802FA478(*(void**)(pEntry + 0x24));
        pEntry += 4;
    }
}

static inline bool Check802FAC40(void* pEntry) {
    int state = *(int*)((u8*)pEntry + 0x24);
    if (state == 1 || state == 2 || *(int*)((u8*)pEntry + 0x28) == 1) {
        if (*(int*)((u8*)pEntry + 0x58) == 0) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Tests every pair of entries
 *
 * @return 1 when all entries pass, 0 otherwise
 */
extern "C" int fn_802FAC40(void* p) {
    for (int i = 0; i < 0x40; i++) {
        if (!Check802FAC40(*(void**)((u8*)p + 0x24))) {
            return 0;
        }
        if (!Check802FAC40(*(void**)((u8*)p + 0x28))) {
            return 0;
        }
        p = (u8*)p + 8;
    }
    return 1;
}

/**
 * @brief Adds two vectors into a local vector
 *
 * @param pObj Object holding the first vector at 0x8
 * @param pHolder Object holding a vector pointer at 0x1C
 */
extern "C" void fn_803001BC(void* pObj, void*, void* pHolder) {
    nw4r::math::VEC3 v;
    nw4r::math::VEC3* pB = *(nw4r::math::VEC3**)((u8*)pHolder + 0x1C);
    nw4r::math::VEC3* pA = (nw4r::math::VEC3*)((u8*)pObj + 0x8);

    nw4r::math::VEC3Add(&v, pA, pB);
}

struct UnkEntryFD504 {
    f32 unk0;  // at 0x0
    f32 unk4;  // at 0x4
    f32 unk8;  // at 0x8
    u8 padC[8];
    f32 unk14; // at 0x14
    u8 pad18[0x20];
};

class UnkVirtualFD504 {
public:
    virtual void v0();
    virtual int v1(void* pOwner, UnkEntryFD504* pEntry, f32 f1, f32 f2);
};

struct UnkFD504 {
    u8 pad00[0x24];
    u32 unk24;
    u8 pad28[0xE4];
    u16 unk10C;
    u8 pad10E[0x2E];
    UnkVirtualFD504* unk13C;
};

extern UnkEntryFD504 lbl_80391348[];
extern f32 lbl_804C55A8;

extern "C" void fn_802FD504(UnkFD504* pObj, void*) {
    int result = 0;

    pObj->unk10C &= ~0x100;
    if (pObj->unk13C != NULL) {
        UnkEntryFD504* pEntry = &lbl_80391348[pObj->unk24];
        result = pObj->unk13C->v1(pObj, pEntry, lbl_804C55A8 * pEntry->unk4,
                                 pEntry->unk8);
        pObj->unk13C = NULL;
    }
    if (result != 0) {
        pObj->unk10C |= 0x100;
    }
}



extern f32 lbl_804C5520;
extern "C" void fn_801C01C8(void* pA, void* pB, f32 f);

/**
 * @brief Pairs every object in state 2 with every later one
 */
extern "C" void fn_802FB7E8(u8* pObj) {
    for (s32 i = 0; i < 0x80; i++) {
        if (*(s32*)(*(u8**)(pObj + i * 4 + 0x24) + 0x24) != 2) {
            continue;
        }

        for (s32 j = i + 1; j < 0x80; j++) {
            u8* pOther = *(u8**)(pObj + j * 4 + 0x24);
            if (*(s32*)(pOther + 0x24) != 2) {
                continue;
            }

            fn_801C01C8(*(void**)(*(u8**)(pObj + i * 4 + 0x24) + 0x20),
                        *(void**)(pOther + 0x20), lbl_804C5520);
        }
    }
}
