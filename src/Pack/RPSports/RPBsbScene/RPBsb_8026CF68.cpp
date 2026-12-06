#include <Pack/types_pack.h>

// Extern Functions
extern "C" f32 fn_80259EF4(void* pObj);
extern "C" void fn_8025A04C(void* pObj);

// Extern Data
extern f32 lbl_804BE2C8;
extern f32 lbl_804BE2CC;
extern f32 lbl_804BE2D0;
extern f32 lbl_804BE2D4;

/**
 * @brief Gets the neutral blend weight
 *
 * @return Blend weight
 */
extern "C" f32 fn_8026D0A8(void) {
    return 1.0f;
}

/**
 * @brief Remaps a normalized blend weight above the half-way point
 *
 * @param arg0 First factor
 * @param arg1 Second factor
 * @return Remapped weight
 */
extern "C" f32 fn_8026D0B0(f32 arg0, f32 arg1) {
    f32 value = arg0 * arg1;

    if (value < 0.5f) {
        return 0.0f;
    }

    return 0.8f * (value - 0.5f) / 0.5f;
}

/**
 * @brief Picks the swing strength bucket for the current pose weight
 *
 * @param pObj Object
 * @param pWeight[out] Bucket weight
 */
extern "C" void fn_8026D358(void* pObj, f32* pWeight) {
    u8* pSelf = (u8*)pObj;

    f32 value = fn_80259EF4(*(void**)((u8*)*(void**)(pSelf + 0x44) + 0x8));

    s32 index;
    if (value > lbl_804BE2D4) {
        index = 4;
    } else if (value > lbl_804BE2D0) {
        index = 3;
    } else if (value > lbl_804BE2CC) {
        index = 2;
    } else {
        index = (value > lbl_804BE2C8) ? 1 : 0;
    }

    f32 weights[5] = {0.0f, 0.25f, 0.5f, 0.75f, 1.0f};

    *pWeight = weights[index];
}

/**
 * @brief Gets the current pose state of the object
 *
 * @param pObj Object
 */
extern "C" void fn_8026D564(void* pObj) {
    fn_8025A04C(*(void**)((u8*)*(void**)((u8*)pObj + 0x44) + 0x8));
}
