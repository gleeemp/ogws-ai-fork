#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);

/**
 * @brief Frees the given object when a positive free flag is set
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8027DFF8(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the given object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Free flag
 * @return Object
 */
extern "C" void* fn_8027E3BC(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E414() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E418() {}
