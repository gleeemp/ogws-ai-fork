#include <Pack/types_pack.h>

/**
 * @brief 36-byte block copied verbatim
 */
struct Unk36 {
    u32 words[9];
};

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void fn_80221908(void* pObj);
extern "C" s32 fn_80248BB8(void* pObj);
extern "C" void fn_8022A4E0(void* pObj, s32 arg, void* pOther, f32 value);
extern "C" void fn_8022256C(void* pObj);
extern "C" void* fn_8021BD48(void* pObj);
extern "C" s32 fn_8021CB1C(void* pObj);
extern "C" BOOL fn_802220B0(void* pObj, void* pData);
extern "C" void fn_8021C1D4(void* pObj, void* pOther);
extern "C" BOOL fn_8021CAD4(void* pObj);

// Extern Data
extern "C" f32 lbl_804C1A20;
extern "C" f32 lbl_804C25A8;
extern "C" f32 lbl_804C25AC;
extern "C" f32 lbl_804C25B4;
extern "C" f32 lbl_804C25D8;
extern "C" f32 lbl_804C25FC;
extern "C" f32 lbl_804C2600;
extern "C" f32 lbl_804C2604;

// Extern Data
extern "C" void* lbl_803C40B8[];
extern "C" f32 lbl_804A4770[3];
extern "C" u32 lbl_804A47AC[9];

extern "C" void fn_80222088(u8* pObj) {
    f32 f = *(f32*)(pObj + 0x74);
    s32 i = *(s32*)(pObj + 0x70);
    *(f32*)(pObj + 0xC) = f;
    *(s32*)(pObj + 0x8) = i;
}

extern "C" void fn_8022209C(u8* pObj) {
    f32 f = *(f32*)(pObj + 0xC);
    s32 i = *(s32*)(pObj + 0x8);
    *(f32*)(pObj + 0x74) = f;
    *(s32*)(pObj + 0x70) = i;
}

extern "C" void* fn_80222A70(u8* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C40B8;
    return pObj;
}

extern "C" void fn_80222B04(u8* pObj) {
    *(f32*)(pObj + 0x20C) = lbl_804A4770[0];
    *(f32*)(pObj + 0x210) = lbl_804A4770[1];
    *(f32*)(pObj + 0x214) = lbl_804A4770[2];
    *(f32*)(pObj + 0x1B8) = lbl_804A4770[0];
    *(f32*)(pObj + 0x1BC) = lbl_804A4770[1];
    *(f32*)(pObj + 0x1C0) = lbl_804A4770[2];
}

extern "C" void* fn_80222AAC(u8* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_80222764(u8* pObj) {
    fn_80221908(pObj);
    if (--*(s32*)(pObj + 0x5C) == 0) {
        u8* pOther = *(u8**)(*(u8**)(pObj + 0x4) + 0x4);
        if (*(s32*)(*(u8**)(pObj + 0x4) + 0x30) == 1) {
            *(s32*)(pOther + 0x80) = fn_80248BB8(*(void**)(*(u8**)(pObj + 0x4) + 0x38));
            fn_8022A4E0(pOther, 0xB, *(void**)(*(u8**)(pObj + 0x4) + 0x40), *(f32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x10) + 0x8));
            fn_8022A4E0(pOther, 0xC, *(void**)(*(u8**)(pObj + 0x4) + 0x40), *(f32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x10) + 0x8));
        } else {
            fn_8022A4E0(pOther, 0xD, *(void**)(*(u8**)(pObj + 0x4) + 0x40), *(f32*)(*(u8**)(*(u8**)(pObj + 0x4) + 0x10) + 0x8));
        }
    }
}

extern "C" void fn_8022281C(u8* pObj) {
    fn_8022256C(pObj);
    if (*(s32*)(pObj + 0x64) != 0) {
        u8* q;
        u8* p = (u8*)fn_8021BD48(*(void**)(pObj + 0x4));
        if (p != NULL) {
            q = *(u8**)(p + 0x1DC);
            if (q == NULL || fn_8021CB1C(q) != fn_8021CB1C(*(void**)(pObj + 0x4))) {
                if (*(s32*)(pObj + 0x58) == 0 && fn_802220B0(pObj, p + 8)) {
                    fn_8021C1D4(*(void**)(pObj + 0x4), p);
                }
            }
        }
    }
}

extern "C" void fn_802224DC(u8* pObj, s32 arg) {
    switch (arg) {
    case 0:
        *(f32*)(pObj + 0xC) = *(f32*)(pObj + 0x68);
        break;
    case 1:
        *(f32*)(pObj + 0xC) = -*(f32*)(pObj + 0x68);
        break;
    case 2: {
        u8* pData = *(u8**)(pObj + 0x4);
        pData = *(u8**)(pData + 0x38);
        if (*(s32*)(pData + 0x14) != 0) {
            *(f32*)(pObj + 0xC) = -*(f32*)(pObj + 0x68);
        } else {
            *(f32*)(pObj + 0xC) = *(f32*)(pObj + 0x68);
        }
        break;
    }
    default:
        return;
    }
    *(s32*)(pObj + 0x8) = arg;
    *(s32*)(pObj + 0x58) = 1;
    *(s32*)(pObj + 0x5C) = 2;
    *(s32*)(pObj + 0x64) = 1;
}

// TODO(fork): 73.98% registers: the 25B4 load is not hoisted to the top and the 36-byte
// copy schedule still differs; struct assignment got it from 69.39%.
extern "C" void fn_802229B8(u8* pObj) {
    f32 f2 = lbl_804C25AC;
    f32 f1 = lbl_804C25A8;
    *(s32*)(pObj + 0x8) = 3;
    *(f32*)(pObj + 0xC) = f2;
    *(f32*)(pObj + 0x10) = f2;
    *(f32*)(pObj + 0x14) = f2;
    *(f32*)(pObj + 0x18) = f1;
    *(f32*)(pObj + 0x24) = lbl_804A4770[0];
    *(f32*)(pObj + 0x28) = lbl_804A4770[1];
    *(f32*)(pObj + 0x2C) = lbl_804A4770[2];
    *(Unk36*)(pObj + 0x30) = *(Unk36*)lbl_804A47AC;
    *(f32*)(pObj + 0x1C) = f2;
    *(f32*)(pObj + 0x20) = f2;
    *(f32*)(pObj + 0x54) = f2;
    *(u32*)(pObj + 0x58) = 0;
    *(u32*)(pObj + 0x5C) = 0;
    *(f32*)(pObj + 0x60) = lbl_804C25B4;
    *(u32*)(pObj + 0x64) = 1;
}
