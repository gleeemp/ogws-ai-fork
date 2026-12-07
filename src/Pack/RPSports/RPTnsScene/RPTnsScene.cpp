#include <Pack/types_pack.h>

#include <revolution/WPAD.h>

// Declarations of functions defined in other units
extern "C" void fn_8021462C(void* pObj);
extern "C" void fn_80214634(void* pObj);
extern "C" void fn_8021463C(void* pObj);
extern "C" void fn_802147DC(void* pObj);
extern "C" void fn_80214838(void* pObj);
extern "C" void fn_80214884(void* pObj);
extern "C" void fn_80214978(void* pObj);
extern "C" void fn_80214A08(void* pObj);
extern "C" void fn_80214AC8(void* pObj);
extern "C" void fn_80214B64(void* pContext);
extern "C" void fn_80214FBC();
extern "C" void fn_80215000();
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);

//! Object owned by the scene handled by this unit
extern void* lbl_804BF768;

struct Unk80214480;

//! Destructor of the object operated on by this unit
extern "C" void* fn_802145C4(Unk80214480* pObj, int freeFlag);

/**
 * @brief Object operated on by this unit
 */
struct Unk80214480 {
    // total size: 0xA0
    u8 pad_00[0x9C];  // offset 0x0, size 0x9C
    void* pContext;   // offset 0x9C, size 0x4
};

/**
 * @brief Unused
 */
extern "C" void fn_80214488() {}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80214480(Unk80214480* pObj) {
    fn_8021462C(pObj->pContext);
}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8021448C(Unk80214480* pObj) {
    fn_80214634(pObj->pContext);
}

/**
 * @brief Stops the rumble of every controller
 */
extern "C" void fn_80214494() {
    fn_80214FBC();

    for (s32 i = 3; i >= 0; i--) {
        WPADControlMotor(i, 0);
    }
}

/**
 * @brief Resets or tears down the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802144D4(Unk80214480* pObj) {
    if (*(u32*)((u8*)pObj->pContext + 0x10) != 0) {
        fn_8021463C(pObj->pContext);
    } else {
        fn_80214884(pObj->pContext);

        for (s32 i = 3; i >= 0; i--) {
            fn_80214838(pObj->pContext);
        }

        fn_802147DC(pObj->pContext);
        fn_8021463C(pObj->pContext);
    }
}

/**
 * @brief Forwards to the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8021454C(Unk80214480* pObj) {
    fn_80214978(pObj->pContext);
}

/**
 * @brief Runs both callbacks of the object owned by this scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80214554(Unk80214480* pObj) {
    fn_80214AC8(pObj->pContext);
    fn_80214A08(pObj->pContext);
}

/**
 * @brief Constructs the scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8021458C(Unk80214480* pObj) {
    fn_80215000();

    void* pContext = lbl_804BF768;
    pObj->pContext = pContext;
    fn_80214B64(pContext);
}

/**
 * @brief Destructor at the secondary base offset
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80214624(u8* pObj, int freeFlag) {
    void* (*pDtor)(Unk80214480*, int) = fn_802145C4;
    return pDtor((Unk80214480*)(pObj - 0x24), freeFlag);
}

/**
 * @brief Destructor
 *
 * @param pObj Unknown object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802145C4(Unk80214480* pObj, int freeFlag) {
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
