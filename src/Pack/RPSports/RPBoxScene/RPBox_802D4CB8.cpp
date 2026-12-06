#include <Pack/types_pack.h>
#include <nw4r/math/math_types.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D4E24(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5028(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5068(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D50A8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D50E8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5128(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5168(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D51A8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D51E8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_802D5228(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Adds two vectors into a local vector
 *
 * @param pObj Object holding the first vector at 0x8
 * @param pUnused Unused
 * @param pHolder Object holding a vector pointer at 0x1C
 */
extern "C" void fn_802D5268(void* pObj, void*, void* pHolder) {
    nw4r::math::VEC3 v;
    nw4r::math::VEC3* pB = *(nw4r::math::VEC3**)((u8*)pHolder + 0x1C);
    nw4r::math::VEC3* pA = (nw4r::math::VEC3*)((u8*)pObj + 0x8);

    nw4r::math::VEC3Add(&v, pA, pB);
}
