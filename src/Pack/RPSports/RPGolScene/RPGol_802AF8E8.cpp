#include <types.h>
#include <Pack/RPSports/RPGolScene/RPGolRemap.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF8D0;

//! Object reached through the game's management data
struct Gol802AF8E8Ex {
    u8 pad_00[0x334]; // at 0x0
    u8* mp334;        // at 0x334
};

//! Stand-in for the object whose virtual at vtable offset 0x18 is called
class Gol802AF8E8Value {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual f32 v4();
};

// Declarations of functions defined in other units
extern "C" void fn_802A7B24(void* pObj, int arg);

// Extern Data (curve constants and tables)
extern "C" f32 lbl_804C44A8;
extern "C" f32 lbl_804C44AC;
extern "C" const f32 lbl_804C4644;
extern "C" const f32 lbl_804C4390;
extern "C" f32 lbl_804BE880;
f32 lbl_804A8D68[18];
extern "C" u32 lbl_803C7FE8[16];

// Extern Functions (curve helpers)
extern "C" f32 fn_8029683C(f32 value, f32 lo, f32 hi);
extern "C" void fn_802A7B80(void* pObj, int arg);
extern "C" void fn_802AA6B0();
extern "C" void fn_802A7A64(void* p1, void* p2, void* p3, void* p4, f32 f1, f32 f2, f32 f3,
                            f32 f4, f32 f5);

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 * @return Object
 */
extern "C" void* fn_802AFD80(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802A7B24(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs this object
 *
 * @param pObj Object
 */
extern "C" void* fn_802AFCE8(void* pObj) {
    fn_802A7B80(pObj, 2);
    *(u8**)pObj = (u8*)lbl_803C7FE8;
    lbl_804A8D68[0] = 1.0f;
    lbl_804A8D68[1] = 1.0f;
    lbl_804A8D68[2] = 0.8f;
    lbl_804A8D68[3] = 0.8f;
    lbl_804A8D68[4] = 1.0f;
    lbl_804A8D68[5] = 1.0f;
    lbl_804A8D68[6] = 1.0f;
    lbl_804A8D68[7] = 1.0f;
    lbl_804A8D68[8] = 1.0f;
    lbl_804A8D68[9] = 1.0f;
    lbl_804A8D68[10] = 1.0f;
    lbl_804A8D68[11] = 1.0f;
    lbl_804A8D68[12] = 1.0f;
    lbl_804A8D68[13] = 1.0f;
    lbl_804A8D68[14] = 1.0f;
    lbl_804A8D68[15] = 1.0f;
    lbl_804A8D68[16] = 1.0f;
    fn_802AA6B0();
    return pObj;
}

/**
 * @brief Calls the sub-object's update with a scaled value
 *
 * @param p1 Object
 */
extern "C" void fn_802AFC5C(void* p1, void* p2, void*, void* p3, void* p4, f32 value) {
    fn_802A7A64(p1, p2, p3, p4,
                fn_802A3CF4(0.64f,
                            value > 1.0f ? 1.0f : value),
                0.01f, 1.28f, 43.0f, 0.0f);
}

/**
 * @brief Scales the specified value
 */
extern "C" void fn_802AFC4C(void* pObj, f32 value, f32* pOut) {
    (void)pObj;
    *pOut = 0.6f * value;
}

/**
 * @brief Gets the shot type
 */
extern "C" int fn_802AFC44() {
    return 0x3C;
}

/**
 * @brief Gets the shot type
 */
extern "C" int fn_802AFC3C() {
    return 0x37;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AFC34() {
    return 8.3f;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AFC2C() {
    return 6.0f;
}

/**
 * @brief Clamps a value between the two curve constants and returns the mapped value
 *
 * @param a Start
 * @param b End
 */
extern "C" f32 fn_802AFB80(f32 a, f32 b) {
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
 * @brief Maps a value through the curve, clamped by index (registers differ)
 *
 * @param t Value
 * @param index Index into lbl_804A8D68
 */
extern "C" f32 fn_802AFA5C(void* /* unused */, f32 value, u16 index) {
    f32 scaled = value * lbl_804A8D68[index];
    f32 threshold = Curve(0.2f, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.5f);
    f32 result;

    if (scaled > 0.2f) {
        result = Curve(scaled, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.5f);
    } else {
        result = Curve(scaled, lbl_804C4644, 0.2f, lbl_804C4644, threshold, lbl_804C4390);
    }

    if (index == 2) {
        return fn_8029683C(result, lbl_804C4644, 1.0f);
    }
    if (index == 3) {
        return fn_8029683C(result, lbl_804C4644, 1.0f);
    }

    return LimitLow(result, lbl_804C4644);
}

/**
 * @brief Maps a value through the curve, scaled by the index entry (registers differ)
 *
 * @param t Value
 * @param index Index into lbl_804A8D68
 */
extern "C" f32 fn_802AF98C(void* /* unused */, f32 value, u16 index) {
    f32 threshold = Curve(0.2f, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.5f);
    f32 result;

    if (value > threshold) {
        result = InverseCurve(value, lbl_804C4644, 1.0f, lbl_804C4644, 1.0f, 0.5f);
    } else {
        result = InverseCurve(value, lbl_804C4644, threshold, lbl_804C4644, 0.2f, lbl_804C4390);
    }

    return result / lbl_804A8D68[index];
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AF984() {
    return 0.045f;
}

/**
 * @brief Scales the value returned by the virtual at 0x18
 */
extern "C" f32 fn_802AF950(Gol802AF8E8Value* pObj) {
    f32 value = pObj->v4();

    return 2.5f * value;
}

/**
 * @brief Scales the value returned by the virtual at 0x18
 */
extern "C" f32 fn_802AF91C(Gol802AF8E8Value* pObj) {
    f32 value = pObj->v4();

    return 1.5f * value;
}

/**
 * @brief Gets the ball speed for the current state
 */
extern "C" f32 fn_802AF8E8() {
    u16 state = *(u16*)(((Gol802AF8E8Ex*)lbl_804BF8D0)->mp334 + 0x6C);

    if (state == 2) {
        return 0.75f;
    }
    if (state == 3) {
        return 0.25f;
    }
    return 1.0f;
}

// The vtable retail holds at lbl_803C7FE8, in slot order: the two-word header,
// then the deleting destructor and the thirteen overrides this club item class
// provides. The class itself is unnamed in the binary, so the table is written
// out under its retail name instead of a recovered class (R7), as the next unit
// does for lbl_803C8028.
extern "C" u32 lbl_803C7FE8[16] = {
    0,
    0,
    (u32)fn_802AFD80,
    (u32)fn_802AFC5C,
    (u32)fn_802AFC4C,
    (u32)fn_802AFB80,
    (u32)fn_802AFA5C,
    (u32)fn_802AF98C,
    (u32)fn_802AF950,
    (u32)fn_802AF91C,
    (u32)fn_802AFC44,
    (u32)fn_802AFC3C,
    (u32)fn_802AFC34,
    (u32)fn_802AFC2C,
    (u32)fn_802AF984,
    (u32)fn_802AF8E8,
};
