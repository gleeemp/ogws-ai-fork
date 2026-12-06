#include <types.h>

// Declarations of data defined in other units
extern "C" f32 lbl_804C451C;
extern "C" f32 lbl_804C4520;

// Declarations of functions defined in other units
extern "C" void fn_80291D04(void* pObj);
extern "C" void fn_802ADF00(void* pObj);
extern "C" void fn_802B66C4(void* pArg, void* pUnk4C, void* p3, void* p4,
                           f32 f1, f32 f2, f32 f3);

/**
 * @brief Passes an object to another function
 *
 * @param pObj Object to use
 * @param pArg Argument to pass
 */
extern "C" void fn_802AE064(void* pObj, void* pArg, void* p3, void* p4,
                          f32 f1) {
    fn_802B66C4(pArg, *(void**)((u8*)pObj + 0x4C), p3, p4, f1, lbl_804C451C,
                lbl_804C4520);
}

/**
 * @brief Destructor thunk of the object at 0x50
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_802AE9DC(void* pObj) {
    fn_802ADF00((u8*)pObj - 0x50);
}

/**
 * @brief Destructor thunk of the object at 0x50
 *
 * @param pObj Object to destroy
 */
extern "C" void fn_802AE9E4(void* pObj) {
    fn_80291D04((u8*)pObj - 0x50);
}

extern "C" u32 lbl_803C7F5C[];
extern "C" void fn_80290A48(void* pObj);

extern "C" u8* fn_802AE988(u8* pObj) {
    fn_80290A48(pObj);
    *(u32*)(pObj + 0x00) = (u32)lbl_803C7F5C;
    *(u32*)(pObj + 0x50) = (u32)lbl_803C7F5C + 0xC;
    fn_80290A48(pObj + 0x64);
    *(f32*)(pObj + 0xB8) = 0.0f;
    return pObj;
}


