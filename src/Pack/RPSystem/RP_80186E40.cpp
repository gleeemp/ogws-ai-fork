#include <Pack/RPSystem.h>

// TODO(fork): mangled ctor/dtor kept as a function pointer: __construct_array is what MWCC
// emits for an array member of a class, not for a hand-written call.
extern "C" void __ct__Q23EGG8Vector3fFv();
// TODO(fork): mangled ctor/dtor kept as a function pointer: __construct_array is what MWCC
// emits for an array member of a class, not for a hand-written call.
extern "C" void __dt__Q23EGG8Vector3fFv();
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

extern "C" u8 lbl_804A3DA0[];
extern "C" u8 lbl_804A3DB0[];

extern "C" void fn_80186E98();

extern "C" void fn_80186E40() {
    __construct_array(lbl_804A3DB0, (void*)__ct__Q23EGG8Vector3fFv,
                      (void*)__dt__Q23EGG8Vector3fFv, 0xC, 4);
    __register_global_object(NULL, (void*)fn_80186E98, lbl_804A3DA0);
}

extern "C" void fn_80186E98() {
    __destroy_arr(lbl_804A3DB0, (void*)__dt__Q23EGG8Vector3fFv, 0xC, 4);
}
