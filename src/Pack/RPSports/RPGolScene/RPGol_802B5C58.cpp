#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>

// Extern Functions
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" const f32 lbl_804C4390;
extern "C" const f32 lbl_804C4644;
extern "C" void fn_802A7A64(void* p1, void* p2, void* p3, void* p4, f32 f1,
                            f32 f2, f32 f3, f32 f4, f32 f5);
extern "C" u8* fn_802A7B80(u8* pObj, u32 arg);
extern "C" void* fn_802A7B24(void* pObj, int freeFlag);
extern "C" void fn_802AA6B0();

// Extern Data
extern RPGolPlayerManager* lbl_804BF8D0;
f32 lbl_804A9278[18];
extern "C" u32 lbl_803C8178[16];

extern "C" f32 lbl_804BE880;
extern "C" f32 lbl_804C44A8;
extern "C" f32 lbl_804C44AC;

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802B60F4(void* pObj, int freeFlag) {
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
extern "C" u8* fn_802B6058(u8* pObj) {
    fn_802A7B80(pObj, 0);

    *(u32**)pObj = lbl_803C8178;

    lbl_804A9278[0] = 1.0f;
    lbl_804A9278[1] = 1.0f;
    lbl_804A9278[2] = 0.6f;
    lbl_804A9278[3] = 0.4f;
    lbl_804A9278[4] = 1.0f;
    lbl_804A9278[5] = 1.0f;
    lbl_804A9278[6] = 1.0f;
    lbl_804A9278[7] = 1.0f;
    lbl_804A9278[8] = 1.0f;
    lbl_804A9278[9] = 1.0f;
    lbl_804A9278[10] = 1.0f;
    lbl_804A9278[11] = 1.0f;
    lbl_804A9278[12] = 1.0f;
    lbl_804A9278[13] = 1.0f;
    lbl_804A9278[14] = 1.0f;
    lbl_804A9278[15] = 1.0f;
    lbl_804A9278[16] = 1.0f;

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
extern "C" void fn_802B5FCC(f32 value, void* p1, void* p2, void* p3, void* p4,
                            void* p5) {
    (void)p3;

    fn_802A7A64(p1, p2, p4, p5,
                fn_802A3CF4(0.7f,
                            value > 1.0f ? 1.0f : value),
                0.02f, 3.32f, 11.0f, 0.7f);
}

/**
 * @brief Scales a value into an output
 *
 * @param pObj Object
 * @param value Value
 * @param pOut Output
 */
extern "C" void fn_802B5FBC(void* pObj, f32 value, f32* pOut) {
    (void)pObj;
    *pOut = 0.5f * value;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5FB4() {
    return 0x10F;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5FAC() {
    return 0xF0;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5FA4() {
    return 9.1f;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5F9C() {
    return 2.0f;
}

/**
 * @brief Remaps a value through a piecewise curve
 *
 * @param a Value
 * @param b Limit
 */
extern "C" f32 fn_802B5EF0(f32 a, f32 b) {
    f32 result;
    f32 t = (b > lbl_804C44AC ? lbl_804C44AC : b) - a;

    if (t <= 0.0f) {
        return 0.0f;
    }

    if (t < lbl_804C44A8) {
        result = Remap(0.2f, 1.0f, 0.0f, lbl_804C44A8, t);
    } else {
        result = Remap(1.0f, lbl_804BE880, lbl_804C44A8, 1.0f, t);
    }

    if (result < 0.2f) {
        return 0.2f;
    }

    return result;
}

/**
 * @brief Remaps a table-scaled value through a power curve
 *
 * @param value Value
 * @param index Table index
 */
extern "C" f32 fn_802B5DCC(f32 value, u32, u16 index) {
    f32 scaled = value * lbl_804A9278[index];
    f32 threshold = Curve(0.2f, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.6f);
    f32 result;

    if (scaled > 0.2f) {
        result = Curve(scaled, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.6f);
    } else {
        result = Curve(scaled, lbl_804C4644, 0.2f, lbl_804C4644, threshold, lbl_804C4390);
    }

    if (index == 2) {
        return fn_8029683C(result, lbl_804C4644, 0.75f);
    }
    if (index == 3) {
        return fn_8029683C(result, lbl_804C4644, 0.25f);
    }

    return LimitLow(result, lbl_804C4644);
}

/**
 * @brief Remaps a value through a power curve and normalizes it
 *
 * @param value Value
 * @param index Table index
 */
extern "C" f32 fn_802B5CFC(f32 value, u32, u16 index) {
    f32 threshold = Curve(0.2f, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.6f);
    f32 result;

    if (value > threshold) {
        result = InverseCurve(value, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.6f);
    } else {
        result = InverseCurve(value, lbl_804C4644, threshold, lbl_804C4644, 0.2f, lbl_804C4390);
    }

    return result / lbl_804A9278[index];
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5CF4() {
    return 0.037f;
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B5CC0(RPGolClubItem* pObj) {
    return 1.6f * pObj->V4();
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B5C8C(RPGolClubItem* pObj) {
    return 1.3f * pObj->V4();
}

/**
 * @brief Gets the current state's scale factor
 */
extern "C" f32 fn_802B5C58() {
    u16 state = lbl_804BF8D0->mpCurrentPlayer->mUnk6C;

    if (state == 2) {
        return 0.5f;
    }

    if (state == 3) {
        return 0.01f;
    }

    return 1.0f;
}

// The vtable retail holds at lbl_803C8178, in slot order: the two-word header,
// then the deleting destructor and the thirteen overrides the club item class
// provides. The class itself is unnamed in the binary, so the table is written
// out under its retail name instead of a recovered class (R7).
extern "C" u32 lbl_803C8178[16] = {
    0,
    0,
    (u32)fn_802B60F4,
    (u32)fn_802B5FCC,
    (u32)fn_802B5FBC,
    (u32)fn_802B5EF0,
    (u32)fn_802B5DCC,
    (u32)fn_802B5CFC,
    (u32)fn_802B5CC0,
    (u32)fn_802B5C8C,
    (u32)fn_802B5FB4,
    (u32)fn_802B5FAC,
    (u32)fn_802B5FA4,
    (u32)fn_802B5F9C,
    (u32)fn_802B5CF4,
    (u32)fn_802B5C58,
};
