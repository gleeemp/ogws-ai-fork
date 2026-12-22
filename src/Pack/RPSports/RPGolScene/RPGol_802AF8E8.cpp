#include <types.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF8D0;
extern "C" f32 lbl_804C4560;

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
extern "C" f32 lbl_804C4574;
extern "C" f32 lbl_804C4578;
extern "C" f32 lbl_804C457C;
extern "C" f32 lbl_804C4598;
extern "C" f32 lbl_804BE880;
f32 lbl_804A8D68[18];
extern "C" void* lbl_803C7FE8;

// Extern Functions (curve helpers)
extern "C" f32 fn_802A3BF4(f32 base, f32 value);
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" f32 fn_8029683C(f32 value, f32 lo, f32 hi);
extern "C" void fn_802A7B80(void* pObj, int arg);
extern "C" void fn_802AA6B0(void* pObj);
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
// TODO(fork): 90.39% scheduling: retail loads f1 (C4560) before the vtable store; ours after (see the attempt)
extern "C" void* fn_802AFCE8(void* pObj) {
    fn_802A7B80(pObj, 2);
    *(void**)pObj = lbl_803C7FE8;
    f32* pData = lbl_804A8D68;
    pData[0] = 1.0f;
    pData[1] = 1.0f;
    pData[2] = 0.8f;
    pData[3] = 0.8f;
    pData[4] = 1.0f;
    pData[5] = 1.0f;
    pData[6] = 1.0f;
    pData[7] = 1.0f;
    pData[8] = 1.0f;
    pData[9] = 1.0f;
    pData[10] = 1.0f;
    pData[11] = 1.0f;
    pData[12] = 1.0f;
    pData[13] = 1.0f;
    pData[14] = 1.0f;
    pData[15] = 1.0f;
    pData[16] = 1.0f;
    fn_802AA6B0(pData);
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
                0.01f, 1.28f, lbl_804C4598, 0.0f);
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
// TODO(fork): 93.49% registers: retail keeps delta in f5 and the results in f0 (see the attempt)
extern "C" f32 fn_802AFB80(f32 a, f32 b) {
    f32 delta = ((b > lbl_804C44AC) ? lbl_804C44AC : b) - a;
    if (delta <= lbl_804C4578) {
        return lbl_804C4578;
    }

    f32 result;
    if (delta < lbl_804C44A8) {
        f32 span = lbl_804C44A8 - lbl_804C4578;
        if (lbl_804C4578 == span) {
            result = lbl_804C4574;
        } else {
            result = lbl_804C4574 + lbl_804C457C * (delta - lbl_804C4578) / span;
        }
    } else {
        f32 base = lbl_804C4560;
        f32 span = base - lbl_804C44A8;
        if (lbl_804C4578 == span) {
            result = base;
        } else {
            result = base + (lbl_804BE880 - base) * (delta - lbl_804C44A8) / span;
        }
    }

    if (result < lbl_804C4574) {
        return lbl_804C4574;
    }
    return result;
}

/**
 * @brief Maps a value through the curve, clamped by index (registers differ)
 *
 * @param t Value
 * @param index Index into lbl_804A8D68
 */
// TODO(fork): 85.41% registers: prologue load order and register allocation (see the attempt)
extern "C" f32 fn_802AFA5C(void* /* unused */, f32 t, u16 index) {
    f32 mid;
    f32 value = t * lbl_804A8D68[index];
    f32 ratio = (0.2f - 0.08f) / (1.0f - 0.08f);
    mid = (1.0f - 0.08f) * fn_802A3CF4(0.5f, ratio) +
          0.08f;

    f32 out;
    if (value > 0.2f) {
        f32 x = fn_802A3CF4(0.5f,
                           (value - 0.08f) / (1.0f - 0.08f));
        out = (1.0f - 0.08f) * x + 0.08f;
    } else {
        f32 x = fn_802A3CF4(0.2f,
                           (value - 0.08f) / (0.2f - 0.08f));
        out = (mid - 0.08f) * x + 0.08f;
    }

    if (index == 2) {
        out = fn_8029683C(out, 0.08f, 1.0f);
    } else if (index == 3) {
        out = fn_8029683C(out, 0.08f, 1.0f);
    } else if (out < 0.08f) {
        out = 0.08f;
    }
    return out;
}

/**
 * @brief Maps a value through the curve, scaled by the index entry (registers differ)
 *
 * @param t Value
 * @param index Index into lbl_804A8D68
 */
// TODO(fork): 82.21% registers: prologue load order and register allocation (see the attempt)
extern "C" f32 fn_802AF98C(void* /* unused */, f32 t, u16 index) {
    f32 ratio = (0.2f - 0.08f) / (1.0f - 0.08f);
    f32 mid = (1.0f - 0.08f) * fn_802A3CF4(0.5f, ratio) +
              0.08f;

    f32 out;
    if (t > mid) {
        f32 x = fn_802A3BF4(0.5f,
                           (t - 0.08f) / (1.0f - 0.08f));
        out = (1.0f - 0.08f) * x + 0.08f;
    } else {
        f32 x = fn_802A3BF4(0.2f, (t - 0.08f) / (mid - 0.08f));
        out = (0.2f - 0.08f) * x + 0.08f;
    }

    return out / lbl_804A8D68[index];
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
