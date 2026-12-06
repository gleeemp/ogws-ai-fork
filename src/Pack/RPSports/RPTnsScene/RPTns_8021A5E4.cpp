#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

extern "C" void fn_80219CD8(void* pObj);
extern "C" void* fn_8022E81C(void* pMem);
extern "C" void* fn_8024C010(void* pMem, void* pOwner);

// Extern Functions
extern "C" s32 fn_80221F20(void* pObj, s32 idx, f32* pA, void* pVec, f32* pB, s32 count);
extern "C" void fn_80219968(void* pObj, void* pOut, s32 arg, void* p, f32 a, f32 b);

// Extern Data
extern "C" f32 lbl_804A4770[];
extern "C" f32 lbl_804C1A20;

/**
 * @brief Updates the aim point of the player from the stick input
 *
 * @param pObj Object
 */
extern "C" void fn_8021A6B0(u8* pObj) {
    f32 fA;
    f32 fB;
    s32 state;

    if (fn_80221F20(*(void**)((u8*)*(void**)(pObj + 0x4) + 0x14), 0, &fA, pObj + 0x54,
                    &fB, 4)) {
        fn_80219968(pObj, pObj + 0x48, 0, pObj + 0x54, fA * lbl_804C1A20, fB);
        state = 0;
    } else if (fn_80221F20(*(void**)((u8*)*(void**)(pObj + 0x4) + 0x14), 1, &fA,
                           pObj + 0x54, &fB, 4)) {
        fn_80219968(pObj, pObj + 0x48, 1, pObj + 0x54, fA * lbl_804C1A20, fB);
        state = 1;
    } else {
        *(f32*)(pObj + 0x48) = lbl_804A4770[0];
        *(f32*)(pObj + 0x4C) = lbl_804A4770[1];
        *(f32*)(pObj + 0x50) = lbl_804A4770[2];
        *(f32*)(pObj + 0x54) = lbl_804A4770[0];
        *(f32*)(pObj + 0x58) = lbl_804A4770[1];
        *(f32*)(pObj + 0x5C) = lbl_804A4770[2];
        state = -1;
    }

    if (*(s32*)(pObj + 0x6C) != state) {
        *(s32*)(pObj + 0x6C) = state;
        *(f32*)(pObj + 0x30) = lbl_804A4770[0];
        *(f32*)(pObj + 0x34) = lbl_804A4770[1];
        *(f32*)(pObj + 0x38) = lbl_804A4770[2];
        *(f32*)(pObj + 0x3C) = lbl_804A4770[0];
        *(f32*)(pObj + 0x40) = lbl_804A4770[1];
        *(f32*)(pObj + 0x44) = lbl_804A4770[2];
    }
}
/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_2* fn_8021A654(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
extern void* lbl_803C3CA8[];

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void* fn_8021A5E4(void* pObj) {
    fn_80219CD8(pObj);

    *(void**)pObj = lbl_803C3CA8;

    void* pFirst = ::operator new(0x4474);
    if (pFirst != NULL) {
        pFirst = fn_8024C010(pFirst, pObj);
    }
    *(void**)((u8*)pObj + 0xC) = pFirst;

    void* pSecond = ::operator new(0x44C);
    if (pSecond != NULL) {
        pSecond = fn_8022E81C(pSecond);
    }
    *(void**)((u8*)pObj + 0x10) = pSecond;

    return pObj;
}
