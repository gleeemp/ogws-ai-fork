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
extern "C" void __dl__FPv(void* pMem);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pStub, int freeFlag);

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
            __dl__FPv(pObj);
        }
    }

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
