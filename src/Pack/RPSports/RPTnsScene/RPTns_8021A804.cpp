#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_8021AFCC(void* pObj, s32 arg);
extern "C" void fn_8021C9D4(void* pObj, s32 arg);
extern "C" void fn_80219CD8(void* pObj);
extern "C" BOOL fn_8021C4BC(void* pObj, f32 value);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);

// Extern Data
extern "C" void* lbl_803C3D08[];
extern "C" u8 lbl_803C3CD8[];
extern "C" f32 lbl_804A4770[3];
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" f32 lbl_804C24D0;
extern "C" void fn_80219AFC(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" void fn_8021AB58(void* pObj);

/**
 * @brief Object whose member function pointer is called
 */
class Unk8021B880;

typedef void (Unk8021B880::*Unk8021B880Pmf)();

struct Unk8021B880 {
    u8 pad_00[0xC]; // at 0x0
    s32 index;      // at 0xC
};
extern "C" f32 lbl_804C2508;
extern "C" f32 lbl_804C250C;

/**
 * @brief Object with a vtable whose fifth virtual is called by the loop
 */
class Unk8021BA24 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

/**
 * @brief Pair of objects at 0xD0 in Unk8021BA8C
 */
struct Unk8021BA8CPair {
    Unk8021BA24* pFirst;  // at 0x0
    Unk8021BA24* pSecond; // at 0x4
};

/**
 * @brief Object holding six pairs of sub-objects
 */
struct Unk8021BA8C {
    u8 pad_00[0xD0];             // at 0x0
    Unk8021BA8CPair pairs[6];    // at 0xD0
};

extern "C" void fn_8021B118(u8* pObj) {
    if (--*(u32*)(pObj + 0x10) == 0) {
        fn_8021AFCC(pObj, 0);
    }
}

extern "C" void fn_8021B134(u8* pObj) {
    if (--*(u32*)(pObj + 0x10) == 0) {
        fn_8021C9D4(*(void**)(pObj + 0x4), 2);
    }
}

extern "C" void* fn_8021B98C(u8* pObj) {
    fn_80219CD8(pObj);
    *(void**)pObj = lbl_803C3D08;
    return pObj;
}

extern "C" void* fn_8021B9C8(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_8021BA24(u8* pObj) {
    u8* p = pObj + 0x28;
    for (s32 i = 5; i >= 0; i--) {
        ((Unk8021BA24*)*(void**)(p + 0xD0))->v4();
        ((Unk8021BA24*)*(void**)(p + 0xD4))->v4();
        p -= 8;
    }
}

extern "C" void fn_8021BA8C(u8* pObj, s32 arg) {
    s32 index;
    if (arg == 0) {
        index = 5;
    } else {
        u8* pData = *(u8**)(pObj + 0x38);
        if (*(s32*)(pData + 0x8) >= 0) {
            index = *(s32*)(pData + 0x4);
        } else {
            index = 4;
        }
    }
    Unk8021BA8C* p = (Unk8021BA8C*)pObj;
    p->pairs[index].pFirst->v1();
    p->pairs[index].pSecond->v1();
}

extern "C" void fn_8021B880(Unk8021B880* pObj) {
    Unk8021B880Pmf* pPmf = (Unk8021B880Pmf*)(lbl_803C3CD8 + pObj->index * 0xC);
    (pObj->**pPmf)();
}

extern "C" void fn_8021B154(u8* pObj) {
    u8* pOther = *(u8**)(pObj + 0x4);
    if (*(u32*)(pOther + 0xC0) & 1) {
        if (--*(s32*)(pObj + 0x10) <= 0) {
            if (fn_8021C4BC(pOther, lbl_804C250C)) {
                fn_8021AFCC(pObj, 2);
            }
        }
    }
}

extern "C" void fn_8021B360(u8* pObj) {
    s32 one = 1;

    *(s32*)(pObj + 0x14) = one;
    if (fn_8021CAD4(*(void**)(pObj + 4)) != 0) {
        fn_8021AB58(pObj);
    } else {
        *(s32*)(pObj + 0x14) = one;
    }
    *(f32*)(pObj + 0x18) = lbl_804A4770[0];
    *(f32*)(pObj + 0x1C) = lbl_804A4770[1];
    *(f32*)(pObj + 0x20) = lbl_804A4770[2];
    *(f32*)(pObj + 0x30) = lbl_804A4770[0];
    *(f32*)(pObj + 0x34) = lbl_804A4770[1];
    *(f32*)(pObj + 0x38) = lbl_804A4770[2];
    *(f32*)(pObj + 0x48) = lbl_804A4770[0];
    *(f32*)(pObj + 0x4C) = lbl_804A4770[1];
    *(f32*)(pObj + 0x50) = lbl_804A4770[2];
    *(f32*)(pObj + 0x3C) = lbl_804A4770[0];
    *(f32*)(pObj + 0x40) = lbl_804A4770[1];
    *(f32*)(pObj + 0x44) = lbl_804A4770[2];
    *(f32*)(pObj + 0x54) = lbl_804A4770[0];
    *(f32*)(pObj + 0x58) = lbl_804A4770[1];
    *(f32*)(pObj + 0x5C) = lbl_804A4770[2];
    *(s32*)(pObj + 0x6C) = -1;
}

// TODO(fork): 95.28% registers: retail loads lbl_804C2508 before the 0x10 zero store and keeps it
// in f0; a local declared there loads at the right slot but takes f1, which swaps the array scratch.
extern "C" void fn_8021B8B8(u8* pObj) {
    *(u32*)(pObj + 0xC) = 0;
    *(u32*)(pObj + 0x10) = 0;
    *(u32*)(pObj + 0x14) = 0;
    *(f32*)(pObj + 0x18) = lbl_804A4770[0];
    *(f32*)(pObj + 0x1C) = lbl_804A4770[1];
    *(f32*)(pObj + 0x20) = lbl_804A4770[2];
    *(f32*)(pObj + 0x24) = lbl_804A4770[0];
    *(f32*)(pObj + 0x28) = lbl_804A4770[1];
    *(f32*)(pObj + 0x2C) = lbl_804C2508;
    *(f32*)(pObj + 0x30) = lbl_804A4770[0];
    *(f32*)(pObj + 0x34) = lbl_804A4770[1];
    *(f32*)(pObj + 0x38) = lbl_804A4770[2];
    *(f32*)(pObj + 0x3C) = lbl_804A4770[0];
    *(f32*)(pObj + 0x40) = lbl_804A4770[1];
    *(f32*)(pObj + 0x44) = lbl_804A4770[2];
    *(f32*)(pObj + 0x48) = lbl_804A4770[0];
    *(f32*)(pObj + 0x4C) = lbl_804A4770[1];
    *(f32*)(pObj + 0x50) = lbl_804A4770[2];
    *(f32*)(pObj + 0x54) = lbl_804A4770[0];
    *(f32*)(pObj + 0x58) = lbl_804A4770[1];
    *(f32*)(pObj + 0x5C) = lbl_804A4770[2];
    *(f32*)(pObj + 0x60) = lbl_804A4770[0];
    *(f32*)(pObj + 0x64) = lbl_804A4770[1];
    *(f32*)(pObj + 0x68) = lbl_804A4770[2];
    *(s32*)(pObj + 0x6C) = -1;
    *(u32*)(pObj + 0x70) = 0;
    *(s32*)(pObj + 0x74) = -1;
}
