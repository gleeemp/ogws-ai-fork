#include <Pack/types_pack.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" void fn_80228540(void* pObj);
extern "C" void fn_80243A14(void* pObj);

// Declarations of data defined in other units
extern "C" u8 lbl_803C4CD8[];

/**
 * @brief Unused stub
 */
extern "C" void fn_80243704() {}

/**
 * @brief Resets the animation timer of the scene object
 *
 * @param pObj Object
 */
extern "C" void fn_80243708(u8* pObj) {
    *(f32*)(pObj + 0x64) = 40.7f;
    *(f32*)(pObj + 0x68) = 0.0f;
    *(f32*)(pObj + 0x6C) = -20.0f;

    *(u32*)(pObj + 0x60) = 0;
    *(f32*)(pObj + 0x38) = 40.0f;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 *
 * @return Object
 */
extern "C" void* fn_80243734(void* pObj) {
    fn_80228540(pObj);

    *(void**)pObj = lbl_803C4CD8;

    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80243770(void* pObj, int freeFlag) {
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
 * @brief Stores a widget in the widget array of the object
 *
 * @param pObj Object
 * @param index Widget index
 * @param pWidget Widget
 */
extern "C" void fn_802437CC(u8* pObj, s32 index, u32* pWidget) {
    *(u32**)(pObj + 0x5C + index * 4) = pWidget;
}

/**
 * @brief Clears the widget array of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802437DC(void* pObj) {
    *(u32*)((u8*)pObj + 0x4C) = 0;
    *(u32*)((u8*)pObj + 0x50) = 0;

    fn_80243A14(pObj);
}
