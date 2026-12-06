#include <Pack/RPSports/RPTnsScene.h>

// Declarations of functions defined in other units
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pBlock);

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
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
