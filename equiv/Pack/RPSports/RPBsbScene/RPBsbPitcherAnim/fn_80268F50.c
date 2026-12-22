// Behaviour-equivalent tier: the global object's constructor for RPBsbPitcherAnim.
// Stores two floats into the object, then registers it with the global destructor chain.
#include <Pack/types_pack.h>

extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_801BEA7C(void* pObj, s32 flag);
extern f32 lbl_804BE1D0;
extern f32 lbl_804BE1D4;
extern f32 lbl_804BE1D8;
extern f32 lbl_804BE1DC;
extern "C" u8 lbl_804A7400[0xC];
extern "C" u8 lbl_804A740C[0x10];

extern "C" void fn_80268F50() {
    *(f32*)(lbl_804A740C + 0x8) = lbl_804BE1DC;
    *(f32*)(lbl_804A740C + 0x0) = lbl_804BE1D8;
    *(f32*)(lbl_804A740C + 0x4) = lbl_804BE1D4 - lbl_804BE1D0;

    __register_global_object(lbl_804A740C, (void*)fn_801BEA7C, lbl_804A7400);
}
