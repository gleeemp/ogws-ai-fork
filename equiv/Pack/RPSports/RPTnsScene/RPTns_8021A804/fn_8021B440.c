#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_80219840(u8* pObj, u8* pOther, void* pData, f32 arg1, f32 arg2);
extern "C" void fn_80219968(u8* pObj, void* pData, u32 arg1, u8* pOther, f32 arg2, f32 arg3);
extern "C" void fn_802232F0(void* pOther, f32 value);

// Extern Data
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" f32 lbl_804C24D0;
extern "C" f32 lbl_804C24E0;
extern "C" f32 lbl_804C24E8;
extern "C" f32 lbl_804C2538;
extern "C" f32 lbl_804C253C;

/**
 * @brief Advances the shared generator one step and returns its next value, scaled by lbl_804C24D0
 */
static f32 NextRandom(u32& seed, u32& mix) {
    seed = seed * 0x41C64E6D + 0x3039;
    if ((mix & 1) != 0) {
        mix ^= 0x11020;
    }
    mix >>= 1;
    s32 value = ((seed ^ mix) >> 1) & 0x7FFF;
    return value / lbl_804C24D0;
}

/**
 * @brief Rolls the shared generator into pObj's 0x8 slot, then dispatches the rolls to the object helpers
 */
extern "C" void fn_8021B440(u8* pObj, u8* pOther) {
    {
        u32 seed = lbl_804BF678;
        u32 mix = lbl_804BF67C;

        f32 unit = NextRandom(seed, mix);
        lbl_804BF678 = seed;
        lbl_804BF67C = mix;
        *(f32*)(pObj + 0x8) = unit;
    }

    if (lbl_804C24E0 == *(f32*)(pObj + 0x68)) {
        u8* pData = *(u8**)(*(u8**)(pObj + 0x4) + 0x14);

        fn_80219968(pObj, pObj + 0x60, *(u32*)(pData + 0x8), pOther + 0x8, *(f32*)(pData + 0xC),
                    *(f32*)(pData + 0x14));
    }

    {
        u32 seed = lbl_804BF678;
        u32 mix = lbl_804BF67C;

        f32 first = NextRandom(seed, mix);
        f32 unit = NextRandom(seed, mix);
        lbl_804BF678 = seed;
        lbl_804BF67C = mix;

        f32 scale = lbl_804C24E8 * unit;
        if (first >= lbl_804C2538) {
            scale += lbl_804C24E8;
        }
        fn_80219840(pObj, pOther, pObj + 0x60, *(f32*)(pObj + 0x8), scale);
    }

    {
        u32 seed = lbl_804BF678;
        u32 mix = lbl_804BF67C;
        u8* pData = *(u8**)(pObj + 0x4);

        f32 first = NextRandom(seed, mix);
        lbl_804BF678 = seed;
        lbl_804BF67C = mix;

        if (first <= lbl_804C253C) {
            f32 second = NextRandom(seed, mix);
            f32 unit = NextRandom(seed, mix);
            lbl_804BF678 = seed;
            lbl_804BF67C = mix;

            f32 volume;
            if (second >= lbl_804C24E8) {
                volume = *(f32*)(pData + 0xA0) * unit;
            } else {
                volume = -*(f32*)(pData + 0xA4) * unit;
            }
            fn_802232F0(pOther, volume);
        } else {
            fn_802232F0(pOther, lbl_804C24E0);
        }
    }
}
