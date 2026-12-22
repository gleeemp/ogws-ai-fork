// Behaviour-equivalent tier: static initializer of the power bar's global objects.
// Constructs the 8-element panel array, registers its destructor, then constructs
// and registers the three single global objects at +0x2A0, +0x300 and +0x360.
#include <Pack/types_pack.h>

extern "C" {

extern u8 lbl_804A8DF8[];
extern u8 lbl_804A8E08[];

extern void fn_80290A48(void* pObj);
extern void fn_80290AE4();
extern void __construct_array(void* pArray, void* pCtor, void* pDtor,
                              u32 elemSize, u32 count);
extern void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern void __register_global_object(void* pObject, void* pDtor, void* pLink);

/**
 * @brief Destroys the static array of power bar panels
 */
void fn_802B4F10() {
    __destroy_arr(lbl_804A8E08, reinterpret_cast<void*>(fn_80290AE4), 0x50, 8);
}

/**
 * @brief Constructs one global object and registers its destructor
 */
static void constructGlobal(u8* pObject, u8* pLink) {
    fn_80290A48(pObject);
    __register_global_object(pObject, reinterpret_cast<void*>(fn_80290AE4), pLink);
}

/**
 * @brief Static initializer of the power bar's global objects
 */
void fn_802B4E60() {
    __construct_array(lbl_804A8DF8 + 0x10, reinterpret_cast<void*>(fn_80290A48),
                      reinterpret_cast<void*>(fn_80290AE4), 0x50, 8);
    __register_global_object(NULL, reinterpret_cast<void*>(fn_802B4F10), lbl_804A8DF8);

    constructGlobal(lbl_804A8DF8 + 0x2A0, lbl_804A8DF8 + 0x290);
    constructGlobal(lbl_804A8DF8 + 0x300, lbl_804A8DF8 + 0x2F0);
    constructGlobal(lbl_804A8DF8 + 0x360, lbl_804A8DF8 + 0x350);
}

}
