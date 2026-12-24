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
f32 lbl_804A9230[18];
extern "C" u32 lbl_803C8138[16];

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 lbl_804A9230[];

// Small-data variable (.sdata), so it stays extern
extern "C" f32 lbl_804BE880;

// Shared curve constants, owned by other units
extern "C" const f32 lbl_804C44A8;
extern "C" const f32 lbl_804C44AC;

// Curve constants owned by this unit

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

    *(u32**)pObj = lbl_803C8138;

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
                0.02f, 2.3f, 25.0f, 0.5f);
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
extern "C" f32 fn_802B59FC(f32 a, f32 b) {
    f32 t = (b > lbl_804C44AC ? lbl_804C44AC : b) - a;

    if (t <= 0.0f) {
        return 0.0f;
    }

    f32 result;

    if (t < lbl_804C44A8) {
        result = Remap(0.2f, 1.0f, 0.0f, lbl_804C44A8, t);
    } else {
        result = Remap(1.0f, lbl_804BE880, lbl_804C44A8, 1.0f, t);
    }

    return LimitLow(result, 0.2f);
}

/**
 * @brief Scaled, eased blend of t with clamping by index
 * @details Multiplies t by the table entry at index, blends it through the two ramps, then clamps
 * to [0.08, 1] for index 2 and [0.08, 0.2 or the table max] for index 3.
 */
extern "C" f32 fn_802B58D8(f32 value, void*, u16 index) {
    f32 scaled = value * lbl_804A9230[index];
    f32 threshold = Curve(0.2f, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.55f);
    f32 result;

    if (scaled > 0.2f) {
        result = Curve(scaled, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.55f);
    } else {
        result = Curve(scaled, lbl_804C4644, 0.2f, lbl_804C4644, threshold, lbl_804C4390);
    }

    if (index == 2) {
        return fn_8029683C(result, lbl_804C4644, 1.0f);
    }
    if (index == 3) {
        return fn_8029683C(result, lbl_804C4644, 0.75f);
    }

    return LimitLow(result, lbl_804C4644);
}

/**
 * @brief Eased blend of t between two ramps, divided by the table entry at index
 * @details Picks the lower or upper ramp by comparing t with the ramp's knee at 0.2.
 */
extern "C" f32 fn_802B5808(f32 value, void*, u16 index) {
    f32 threshold = Curve(0.2f, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.55f);
    f32 result;

    if (value > threshold) {
        result = InverseCurve(value, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.55f);
    } else {
        result = InverseCurve(value, lbl_804C4644, threshold, lbl_804C4644, 0.2f, lbl_804C4390);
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

// The vtable retail holds at lbl_803C8138, in slot order: the two-word header,
// then the deleting destructor and the thirteen overrides the club item class
// provides. The class itself is unnamed in the binary, so the table is written
// out under its retail name instead of a recovered class (R7).
extern "C" u32 lbl_803C8138[16] = {
    0,
    0,
    (u32)fn_802B5C00,
    (u32)fn_802B5AD8,
    (u32)fn_802B5AC8,
    (u32)fn_802B59FC,
    (u32)fn_802B58D8,
    (u32)fn_802B5808,
    (u32)fn_802B57CC,
    (u32)fn_802B5798,
    (u32)fn_802B5AC0,
    (u32)fn_802B5AB8,
    (u32)fn_802B5AB0,
    (u32)fn_802B5AA8,
    (u32)fn_802B5800,
    (u32)fn_802B5764,
};
