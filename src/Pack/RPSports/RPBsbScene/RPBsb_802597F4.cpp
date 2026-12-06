#include <revolution/MTX/vec.h>
#include <types.h>

/**
 * @brief Object operated on by this unit
 */
struct Unk802597F4 {
    u8 pad_00[0x3C]; // at 0x0
    f32 mUnk3C;      // at 0x3C
    f32 mUnk40;      // at 0x40
};

/**
 * @brief Value compared against the threshold above
 */
struct Unk80259BFC {
    u8 pad_00[0x8]; // at 0x0
    f32 mUnk08;     // at 0x8
};

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);
extern "C" void fn_801C4994(void* pObj);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pStub);

// Extern Data
extern "C" u8 lbl_803C54D8[];
extern "C" const f32 lbl_804C3408;
extern "C" const f32 lbl_804C3418;

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80259A50(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((u8*)pObj + 0x2C, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" u8* fn_80259AAC(u8* pObj) {
    fn_801C4994(pObj);
    __ct__15RP_DEBUG_STUB_1Fv(pObj + 0x2C);

    u32 vt = (u32)lbl_803C54D8;
    f32 zero = lbl_804C3418;
    f32 one = lbl_804C3408;

    *(u32*)(pObj + 0x28) = vt;
    *(u32*)(pObj + 0x2C) = vt + 0x18;
    *(u32*)(pObj + 0x30) = 0;
    *(u32*)(pObj + 0x34) = 1;
    *(u32*)(pObj + 0x38) = 0;
    *(u32*)(pObj + 0x3C) = 0;
    *(u32*)(pObj + 0x40) = 0;
    *(u32*)(pObj + 0x44) = 0;
    *(u32*)(pObj + 0x48) = 0;
    *(u32*)(pObj + 0x4C) = 0;
    *(u32*)(pObj + 0x50) = 0;
    *(u32*)(pObj + 0x54) = 0;
    *(u32*)(pObj + 0x58) = 0;
    *(u32*)(pObj + 0x5C) = 0;
    *(u32*)(pObj + 0x60) = 0;
    *(u32*)(pObj + 0x64) = 0;
    *(u32*)(pObj + 0x68) = 0;
    *(u32*)(pObj + 0x6C) = -1;
    *(u8*)(pObj + 0xF4) = 1;
    *(u8*)(pObj + 0xF5) = 0;
    *(u8*)(pObj + 0xF6) = 0;
    *(u8*)(pObj + 0xF7) = 2;
    *(u32*)(pObj + 0xF8) = 0;
    *(u32*)(pObj + 0xFC) = 0;
    *(u32*)(pObj + 0x100) = 0;
    *(u32*)(pObj + 0x104) = 0;
    *(u32*)(pObj + 0x108) = 0;
    *(u32*)(pObj + 0x10C) = 0;
    *(u32*)(pObj + 0x110) = 0;
    *(u32*)(pObj + 0x114) = 0;
    *(f32*)(pObj + 0x118) = one;
    *(u32*)(pObj + 0x11C) = 0;
    *(f32*)(pObj + 0x120) = zero;
    *(u8*)(pObj + 0x124) = 0;
    *(f32*)(pObj + 0x128) = zero;
    *(f32*)(pObj + 0x12C) = zero;
    *(f32*)(pObj + 0x130) = zero;
    *(f32*)(pObj + 0x134) = zero;
    *(f32*)(pObj + 0x138) = zero;
    *(f32*)(pObj + 0x13C) = zero;
    *(f32*)(pObj + 0x140) = zero;
    *(f32*)(pObj + 0x144) = one;
    *(u8*)(pObj + 0x154) = 0;

    return pObj;
}

/**
 * @brief Checks the magnitude of the specified vector against the threshold
 *        of this object
 *
 * @param pObj Object holding the threshold
 * @param pVec Vector to measure
 * @return Whether the magnitude is below the threshold
 */
extern "C" void* fn_80259BB4(void* pObj, int freeFlag) {
    void* (*fn)(void*, int) = fn_80259A50;
    return fn((u8*)pObj - 0x2C, freeFlag);
}

extern "C" BOOL fn_80259BBC(Unk802597F4* pObj, Vec* pVec) {
    return PSVECMag(pVec) < pObj->mUnk40;
}

/**
 * @brief Checks the value of the specified object against the threshold of
 *        this object
 *
 * @param pObj Object holding the threshold
 * @param pValue Object holding the value
 * @return Whether the value is below the threshold
 */
extern "C" BOOL fn_80259BFC(Unk802597F4* pObj, Unk80259BFC* pValue) {
    return pValue->mUnk08 < pObj->mUnk3C;
}
