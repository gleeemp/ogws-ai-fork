// Behaviour-equivalent tier, UNTESTED: the unit's static initialiser: two VEC3 globals built from .sdata2
// constants, each registered with its destructor and list node in the global destructor chain.
//
// The body is byte-identical to retail under the unit's own compiler and flags (32 of 32 instructions,
// 0x80 bytes), yet the harness reports NOT EQUIVALENT from the first trial, and phantom writes moved with
// a one-line edit of this file: it locates the unit's .bss block by name (lbl_804A8794, the object after the
// map's 0x804A8788 hole) while the block really starts at 0x804A8788, then compares writes at symbolic
// addresses (at:804a8788+0x4, arena+0x10034) on both sides. The .bss, the candidate object's relocations
// and this function behave; the address mapping for this unit's data does not, so no verdict is possible
// and no row was added. The block is modelled under its true address.
#include <Pack/types_pack.h>

extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_801BEA7C(void* pObj, s32 flag);

// The unit's .bss block: two list nodes, then the two vectors, 0x10 bytes each.
extern "C" u8 lbl_804A8788[0x30];
extern f32 lbl_804C3CB8;
extern f32 lbl_804C3CBC;
extern f32 lbl_804C3CC0;

extern "C" void fn_8027E038() {
    f32* pFirst = (f32*)&lbl_804A8788[0xC];
    pFirst[0] = lbl_804C3CB8;
    pFirst[1] = lbl_804C3CC0;
    pFirst[2] = lbl_804C3CB8;
    __register_global_object(pFirst, (void*)fn_801BEA7C, &lbl_804A8788[0]);

    f32* pSecond = (f32*)&lbl_804A8788[0x24];
    pSecond[0] = lbl_804C3CBC;
    pSecond[1] = lbl_804C3CB8;
    pSecond[2] = lbl_804C3CB8;
    __register_global_object(pSecond, (void*)fn_801BEA7C, &lbl_804A8788[0x18]);
}
