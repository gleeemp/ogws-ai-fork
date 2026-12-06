#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C18A0[10];
extern "C" void* lbl_804BF6A0;
extern "C" void* lbl_804BF6A4;
extern "C" void* lbl_804BF6A8;
extern "C" void* lbl_804BF6AC;

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub,
                                           int freeFlag);

/**
 * @brief Debug stub kept in the list of this unit
 */
struct Unk801C29B4 {
    void** mpVtbl;             // at 0x0
    Unk801C29B4* mpNext;       // at 0x4
    Unk801C29B4* mpNextUnk;    // at 0x8
    u16 mFlags;                // at 0xC
};

/**
 * @brief Empties the list of this unit
 */
extern "C" void fn_801C29B4() {
    Unk801C29B4* pStub = (Unk801C29B4*)lbl_804BF6A0;

    while (pStub != NULL) {
        Unk801C29B4* pNext = pStub->mpNext;

        pStub->mpNext = NULL;
        pStub->mFlags &= ~1;
        pStub = pNext;
    }

    lbl_804BF6A4 = NULL;
    lbl_804BF6A0 = NULL;
}

/**
 * @brief Appends the specified debug stub to the list of this unit
 *
 * @param pStub Debug stub
 */
extern "C" void fn_801C29F0(Unk801C29B4* pStub) {
    if (lbl_804BF6A0 != NULL) {
        ((Unk801C29B4*)lbl_804BF6A4)->mpNext = pStub;
    } else {
        lbl_804BF6A0 = pStub;
    }

    lbl_804BF6A4 = pStub;
    pStub->mFlags |= 1;
}

/**
 * @brief Creates a debug stub and appends it to both lists of this unit
 *
 * @param pStub Debug stub
 * @return The debug stub
 */
extern "C" Unk801C29B4* fn_801C2A20(Unk801C29B4* pStub) {
    __ct__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pStub);

    pStub->mpVtbl = (void**)lbl_803C18A0;
    pStub->mpNext = NULL;
    pStub->mpNextUnk = NULL;
    pStub->mFlags = 0;

    if (lbl_804BF6A8 != NULL) {
        ((Unk801C29B4*)lbl_804BF6AC)->mpNextUnk = pStub;
    } else {
        lbl_804BF6A8 = pStub;
    }

    lbl_804BF6AC = pStub;
    return pStub;
}

/**
 * @brief Destroys and optionally frees the specified debug stub
 *
 * @param pStub Debug stub
 * @param freeFlag Whether the debug stub should be freed
 * @return The debug stub
 */
extern "C" Unk801C29B4* fn_801C2A8C(Unk801C29B4* pStub, int freeFlag) {
    if (pStub != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pStub, 0);

        if (freeFlag > 0) {
            ::operator delete(pStub);
        }
    }

    return pStub;
}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AE4() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AE8() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AEC() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AF0() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AF4() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AF8() {}

/**
 * @brief Unused
 */
extern "C" void fn_801C2AFC() {}
