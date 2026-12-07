#include <Pack/types_pack.h>

// Declarations of functions defined in other units
extern "C" void fn_8028E0B0(void* pObj);
extern "C" void fn_8028E0E4(void* pObj);
extern "C" void fn_8028E158(void* pObj);
extern "C" void fn_8028E39C(void* pObj);
extern "C" void fn_8028E3A4(void* pObj);
extern "C" void fn_8028E40C(void* pObj);
extern "C" void fn_8028E584(void* pObj);
extern "C" void fn_8028E814();
extern "C" void fn_8028E858(void* pObj);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);

//! Object owned by the scene handled by this unit
extern void* lbl_804BF850;

struct Unk8028DF74;

//! Destructor of the object operated on by this unit
extern "C" void* fn_8028E030(Unk8028DF74* pObj, int freeFlag);

/**
 * @brief Object operated on by this unit
 */
struct Unk8028DF74 {
    // total size: 0xA0
    u8 pad_00[0x9C];        // offset 0x0, size 0x9C
    void* pUnk_0x9C;        // offset 0x9C, size 0x4
};

/**
 * @brief Unused
 */
extern "C" void fn_8028DF74() {}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8028DF78(Unk8028DF74* pObj) {
    fn_8028E0B0(pObj->pUnk_0x9C);
}

/**
 * @brief Updates this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8028DF80(Unk8028DF74* pObj) {
    fn_8028E0E4(pObj->pUnk_0x9C);
    fn_8028E814();
}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8028DFA8(Unk8028DF74* pObj) {
    fn_8028E158(pObj->pUnk_0x9C);
}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8028DFE8(Unk8028DF74* pObj) {
    fn_8028E40C(pObj->pUnk_0x9C);
}

/**
 * @brief Runs both callbacks of the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8028DFB0(Unk8028DF74* pObj) {
    fn_8028E3A4(pObj->pUnk_0x9C);
    fn_8028E39C(pObj->pUnk_0x9C);
}

/**
 * @brief Destructor at the secondary base offset
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8028E090(u8* pObj, int freeFlag) {
    void* (*pDtor)(Unk8028DF74*, int) = fn_8028E030;
    return pDtor((Unk8028DF74*)(pObj - 0x24), freeFlag);
}

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8028E030(Unk8028DF74* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__Q23EGG5SceneFv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8028DFF0(Unk8028DF74* pObj) {
    fn_8028E858(pObj);

    pObj->pUnk_0x9C = lbl_804BF850;
    fn_8028E584(pObj->pUnk_0x9C);

    *(Unk8028DF74**)((u8*)pObj->pUnk_0x9C + 0x4) = pObj;
}
