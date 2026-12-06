#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Extern Functions
extern "C" void __dl__FPv(void* pMem);
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

extern "C" void fn_80228540(void* pObj);


// Extern Data
extern void* lbl_803C4E10[];

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void* fn_802483D4(void* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4E10;

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_2* fn_80248410(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Empty virtual function stub
 */
extern "C" void fn_802481A4(void) {}
