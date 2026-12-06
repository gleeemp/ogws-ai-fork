#include <Pack/RPSports/RPTnsScene.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);

/**
 * @brief Scene manager as seen by this unit
 * @details The manager keeps its match timer at 0x4470, after its sound and
 * effect state.
 */
struct Unk8024B728 {
    u8 pad_00[0x4470]; // at 0x0
    s32 field_0x4470;  // at 0x4470
};

/**
 * @brief Restarts the match timer
 *
 * @param pObj Scene manager
 */
extern "C" void fn_8024B728(Unk8024B728* pObj) {
    pObj->field_0x4470 = 30;
}

/**
 * @brief Destructor of the object owned by this unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8024B6CC(void* pObj, int freeFlag) {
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
