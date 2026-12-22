#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_80219AFC(void* pObj);
extern "C" void fn_8021AFCC(void* pObj, s32 arg);

// Extern Data
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" f32 lbl_804C24D0;

/**
 * @brief Advances the shared random state and stores a uniform value in [0, 1) at 0x8
 */
extern "C" void fn_8021B7E0(u8* pObj) {
    u32 seed = lbl_804BF678;
    u32 x = lbl_804BF67C;

    seed = seed * 0x41C64E6D + 0x3039;
    lbl_804BF678 = seed;
    if ((x & 1) != 0) {
        x ^= 0x11020;
    }
    u32 y = x >> 1;
    lbl_804BF67C = y;
    s32 v = ((seed ^ y) >> 1) & 0x7FFF;
    *(f32*)(pObj + 0x8) = (f32)v / lbl_804C24D0;
    fn_80219AFC(pObj);
    fn_8021AFCC(pObj, 0);
}
