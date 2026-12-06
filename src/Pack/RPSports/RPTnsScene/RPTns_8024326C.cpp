#include <Pack/RPSports/RPTnsScene.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

/**
 * @brief Destructor of the object owned by the player of this unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802433F8(void* pObj, int freeFlag) {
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
 * @brief Destructor of the object owned by the opponent of this unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80243454(void* pObj, int freeFlag) {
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
