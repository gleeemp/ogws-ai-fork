#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pObj, s32 freeFlag);

extern "C" void fn_80228540(void* pObj);

extern "C" void fn_8024AD18(void* pObj);

// Extern Data
extern void* lbl_803C4EA0[];

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" void* fn_8024AFEC(void* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4EA0;

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_2* fn_8024B028(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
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

/**
 * @brief Resets the object and clears its two angles
 *
 * @param pObj Object
 */
extern "C" void fn_8024AEA4(void* pObj) {
    fn_8024AD18(pObj);

    *(f32*)((u8*)pObj + 0x94) = 0.0f;
    *(f32*)((u8*)pObj + 0x98) = 0.0f;
}
