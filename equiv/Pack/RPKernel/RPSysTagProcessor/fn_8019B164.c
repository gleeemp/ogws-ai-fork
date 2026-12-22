// Behaviour-equivalent tier: the static initializer of RPSysTagProcessor's
// global ut::Color objects. Initialises the four text colours, then registers
// each one with its destructor and its entry in the destructor chain.
#include <Pack/types_pack.h>
#include <nw4r/ut/ut_Color.h>

extern "C" {

extern u8 lbl_804A41E0[0x40];

extern void __dt__Q34nw4r2ut5ColorFv();
extern void __register_global_object(void* pObject, void* pDtor, void* pLink);

/**
 * @brief Initialises the global ut::Color objects and registers their destructors
 */
void fn_8019B164() {
    // The colour block starts at 0x30 in the initializer chain's own area
    nw4r::ut::Color* pColors =
        reinterpret_cast<nw4r::ut::Color*>(lbl_804A41E0 + 0x30);

    pColors[0] = 0xFF;
    __register_global_object(&pColors[0],
                             reinterpret_cast<void*>(__dt__Q34nw4r2ut5ColorFv),
                             lbl_804A41E0 + 0x00);

    pColors[1] = 0xFF0000FF;
    __register_global_object(&pColors[1],
                             reinterpret_cast<void*>(__dt__Q34nw4r2ut5ColorFv),
                             lbl_804A41E0 + 0x0C);

    pColors[2] = 0x00FF00FF;
    __register_global_object(&pColors[2],
                             reinterpret_cast<void*>(__dt__Q34nw4r2ut5ColorFv),
                             lbl_804A41E0 + 0x18);

    pColors[3] = 0x0000FFFF;
    __register_global_object(&pColors[3],
                             reinterpret_cast<void*>(__dt__Q34nw4r2ut5ColorFv),
                             lbl_804A41E0 + 0x24);
}

}
