#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>

// Extern Functions
extern "C" f32 fn_802A3BF4(f32 base, f32 value);
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" void fn_802A7A64(void* p1, void* p2, void* p3, void* p4, f32 f1,
                            f32 f2, f32 f3, f32 f4, f32 f5);
extern "C" u8* fn_802A7B80(u8* pObj, u32 arg);
extern "C" void* fn_802A7B24(void* pObj, int freeFlag);
extern "C" void fn_802AA6B0();

// Extern Data
extern RPGolPlayerManager* lbl_804BF8D0;
f32 lbl_804A9230[18];
extern "C" u8 lbl_803C8138[];

extern "C" f32 lbl_804C4878;

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 lbl_804A9230[];

// Small-data variable (.sdata), so it stays extern
extern "C" f32 lbl_804BE880;

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802B5C00(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802A7B24(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" u8* fn_802B5B64(u8* pObj) {
    fn_802A7B80(pObj, 1);

    *(u8**)pObj = lbl_803C8138;

    lbl_804A9230[0] = 1.0f;
    lbl_804A9230[1] = 1.0f;
    lbl_804A9230[2] = 0.8f;
    lbl_804A9230[3] = 0.6f;
    lbl_804A9230[4] = 1.0f;
    lbl_804A9230[5] = 1.0f;
    lbl_804A9230[6] = 1.0f;
    lbl_804A9230[7] = 1.0f;
    lbl_804A9230[8] = 1.0f;
    lbl_804A9230[9] = 1.0f;
    lbl_804A9230[10] = 1.0f;
    lbl_804A9230[11] = 1.0f;
    lbl_804A9230[12] = 1.0f;
    lbl_804A9230[13] = 1.0f;
    lbl_804A9230[14] = 1.0f;
    lbl_804A9230[15] = 1.0f;
    lbl_804A9230[16] = 1.0f;

    fn_802AA6B0();

    return pObj;
}

/**
 * @brief Clamps a value and forwards it
 *
 * @param value Value
 * @param p1 Argument
 * @param p2 Argument
 * @param p3 Argument
 * @param p4 Argument
 * @param p5 Argument
 */
extern "C" void fn_802B5AD8(f32 value, void* p1, void* p2, void* p3, void* p4,
                            void* p5) {
    (void)p3;

    fn_802A7A64(p1, p2, p4, p5,
                fn_802A3CF4(0.656f,
                            value > 1.0f ? 1.0f : value),
                0.02f, 2.3f, lbl_804C4878, 0.5f);
}

/**
 * @brief Scales a value into an output
 *
 * @param value Value
 * @param pOut Output
 */
extern "C" void fn_802B5AC8(void* pObj, f32 value, f32* pOut) {
    (void)pObj;
    *pOut = 0.6f * value;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5AC0() {
    return 0xA0;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5AB8() {
    return 0x92;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5AB0() {
    return 8.7f;
}

extern "C" f32 fn_802B5AA8() {
    return 3.0f;
}

/**
 * @brief Eased curve of the clamped difference between two inputs
 *
 * @param a Lower input
 * @param b Upper input, clamped to 1.25
 * @return Curve value, at least 0.2
 */
// TODO(fork): 82.67% registers: the 0.0f comparisons fold differently than retail's
// loads of the zero constant; the permuter did not get past it.
extern "C" f32 fn_802B59FC(f32 a, f32 b) {
    f32 t = (b > 1.25f ? 1.25f : b) - a;

    if (t <= 0.0f) {
        return 0.0f;
    }

    f32 result;

    if (t < 0.25f) {
        f32 denom = 0.25f - 0.0f;

        result = 0.0f == denom ? 0.2f : 0.2f + 0.8f * (t - 0.0f) / denom;
    } else {
        f32 denom = 1.0f - 0.25f;

        result = 0.0f == denom
                     ? 1.0f
                     : 1.0f + (lbl_804BE880 - 1.0f) * (t - 0.25f) / denom;
    }

    if (result < 0.2f) {
        return 0.2f;
    }

    return result;
}

/**
 * @brief Scaled, eased blend of t with clamping by index
 * @details Multiplies t by the table entry at index, blends it through the two ramps, then clamps
 * to [0.08, 1] for index 2 and [0.08, 0.2 or the table max] for index 3.
 */
// TODO(fork): 84.86% other: the blend and both clamps are written; the register order of the assembly
// differs and the value is not yet compared with objdiff
extern "C" f32 fn_802B58D8(f32 t, void*, u16 index) {
    f32 scaled = t * lbl_804A9230[index];
    f32 knee = fn_802A3CF4(0.55f, (0.2f - 0.08f) / (1.0f - 0.08f)) * (1.0f - 0.08f) + 0.08f;
    f32 result;
    if (scaled > 0.2f) {
        result = fn_802A3CF4(0.55f, (scaled - 0.08f) / (1.0f - 0.08f)) * (1.0f - 0.08f) + 0.08f;
    } else {
        result = fn_802A3CF4(0.2f, (scaled - 0.08f) / (0.2f - 0.08f)) * (knee - 0.08f) + 0.08f;
    }
    if (index == 2) {
        return fn_8029683C(result, 0.08f, 1.0f);
    }
    if (index == 3) {
        return fn_8029683C(result, 0.08f, 0.75f);
    }
    return result >= 0.08f ? result : 0.08f;
}

/**
 * @brief Eased blend of t between two ramps, divided by the table entry at index
 * @details Picks the lower or upper ramp by comparing t with the ramp's knee at 0.2.
 */
// TODO(fork): 82.21% other: the prologue loads the float constants in another order and keeps
// the result in f31; the knee and the two ramps are written from the assembly literals
extern "C" f32 fn_802B5808(f32 t, void*, u16 index) {
    f32 knee = fn_802A3CF4(0.55f, (0.2f - 0.08f) / (1.0f - 0.08f)) * (1.0f - 0.08f) + 0.08f;
    f32 result;
    if (t > knee) {
        result = fn_802A3BF4(0.55f, (t - 0.08f) / (1.0f - 0.08f)) * (1.0f - 0.08f) + 0.08f;
    } else {
        result = fn_802A3BF4(0.2f, (t - 0.08f) / (knee - 0.08f)) * (0.2f - 0.08f) + 0.08f;
    }
    return result / lbl_804A9230[index];
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5800() {
    return 0.041f;
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B57CC(RPGolClubItem* pObj) {
    return 2.3f * pObj->V4();
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B5798(RPGolClubItem* pObj) {
    return 1.8f * pObj->V4();
}

/**
 * @brief Gets the current state's scale factor
 */
extern "C" f32 fn_802B5764() {
    u16 state = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;

    if (state == 2) {
        return 0.5f;
    }

    if (state == 3) {
        return 0.25f;
    }

    return 1.0f;
}
