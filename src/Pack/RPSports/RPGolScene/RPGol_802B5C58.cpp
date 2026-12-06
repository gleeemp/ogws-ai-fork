#include <Pack/types_pack.h>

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
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804A9278[18];
extern "C" u8 lbl_803C8178[];

extern "C" f32 lbl_804BE880;
extern "C" f32 lbl_804C4390;
extern "C" f32 lbl_804C44A8;
extern "C" f32 lbl_804C44AC;
extern "C" f32 lbl_804C4644;
extern "C" f32 lbl_804C4880;
extern "C" f32 lbl_804C4884;
extern "C" const f32 lbl_804C4888;
extern "C" f32 lbl_804C488C;
extern "C" f32 lbl_804C4890;
extern "C" f32 lbl_804C4894;
extern "C" f32 lbl_804C4898;
extern "C" f32 lbl_804C489C;
extern "C" f32 lbl_804C48A0;
extern "C" f32 lbl_804C48A4;
extern "C" f32 lbl_804C48A8;
extern "C" f32 lbl_804C48AC;
extern "C" f32 lbl_804C48B0;
extern "C" f32 lbl_804C48B4;
extern "C" f32 lbl_804C48B8;
extern "C" f32 lbl_804C48BC;
extern "C" f32 lbl_804C48C0;
extern "C" f32 lbl_804C48C4;
extern "C" f32 lbl_804C48C8;

/**
 * @brief Virtual object, as seen by this unit
 */
struct UnkVirtual {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual f32 VF_18();  // at 0x18
};

/**
 * @brief Gets the current state's scale factor
 */
extern "C" f32 fn_802B5C58() {
    u16 state = *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C);

    if (state == 2) {
        return lbl_804C4880;
    }

    if (state == 3) {
        return lbl_804C4884;
    }

    return lbl_804C4888;
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B5C8C(UnkVirtual* pObj) {
    return lbl_804C488C * pObj->VF_18();
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B5CC0(UnkVirtual* pObj) {
    return lbl_804C4890 * pObj->VF_18();
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5CF4() {
    return lbl_804C4894;
}

/**
 * @brief Remaps a value through a power curve and normalizes it
 *
 * @param value Value
 * @param index Table index
 */
extern "C" f32 fn_802B5CFC(f32 value, u32, u16 index) {
    f32 t = fn_802A3CF4(lbl_804C4898, (lbl_804C489C - lbl_804C4644) /
                                           (lbl_804C4888 - lbl_804C4644));
    f32 threshold = (lbl_804C4888 - lbl_804C4644) * t + lbl_804C4644;
    f32 result;

    if (value > threshold) {
        result = fn_802A3BF4(lbl_804C4898, (value - lbl_804C4644) /
                                                 (lbl_804C4888 - lbl_804C4644));
        result = (lbl_804C4888 - lbl_804C4644) * result + lbl_804C4644;
    } else {
        result = fn_802A3BF4(lbl_804C4390, (value - lbl_804C4644) /
                                                 (threshold - lbl_804C4644));
        result = (lbl_804C489C - lbl_804C4644) * result + lbl_804C4644;
    }

    return result / lbl_804A9278[index];
}

/**
 * @brief Remaps a table-scaled value through a power curve
 *
 * @param value Value
 * @param index Table index
 */
extern "C" f32 fn_802B5DCC(f32 value, u32, u16 index) {
    f32 scaled = value * lbl_804A9278[index];

    f32 t = fn_802A3CF4(lbl_804C4898, (lbl_804C489C - lbl_804C4644) /
                                           (lbl_804C4888 - lbl_804C4644));
    f32 threshold = (lbl_804C4888 - lbl_804C4644) * t + lbl_804C4644;
    f32 result;

    if (scaled > lbl_804C489C) {
        result = fn_802A3CF4(lbl_804C4898, (scaled - lbl_804C4644) /
                                                (lbl_804C4888 - lbl_804C4644));
        result = (lbl_804C4888 - lbl_804C4644) * result + lbl_804C4644;
    } else {
        result = fn_802A3CF4(lbl_804C4390, (scaled - lbl_804C4644) /
                                                (lbl_804C489C - lbl_804C4644));
        result = (threshold - lbl_804C4644) * result + lbl_804C4644;
    }

    if (index == 2) {
        return fn_8029683C(result, lbl_804C4644, lbl_804C48A0);
    }

    if (index == 3) {
        return fn_8029683C(result, lbl_804C4644, lbl_804C48A4);
    }

    return result < lbl_804C4644 ? lbl_804C4644 : result;
}

/**
 * @brief Remaps a value through a piecewise curve
 *
 * @param a Value
 * @param b Limit
 */
extern "C" f32 fn_802B5EF0(f32 a, f32 b) {
    f32 t = (b > lbl_804C44AC ? lbl_804C44AC : b) - a;

    if (t <= lbl_804C48A8) {
        return lbl_804C48A8;
    }

    f32 result;

    if (t < lbl_804C44A8) {
        f32 denom = lbl_804C44A8 - lbl_804C48A8;

        if (lbl_804C48A8 == denom) {
            result = lbl_804C489C;
        } else {
            result =
                lbl_804C489C + lbl_804C48AC * (t - lbl_804C48A8) / denom;
        }
    } else {
        f32 denom = lbl_804C4888 - lbl_804C44A8;

        if (lbl_804C48A8 == denom) {
            result = lbl_804C4888;
        } else {
            result = lbl_804C4888 + (lbl_804BE880 - lbl_804C4888) *
                                        (t - lbl_804C44A8) / denom;
        }
    }

    if (result < lbl_804C489C) {
        return lbl_804C489C;
    }

    return result;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5F9C() {
    return lbl_804C48B0;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5FA4() {
    return lbl_804C48B4;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5FAC() {
    return 0xF0;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5FB4() {
    return 0x10F;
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
    *pOut = lbl_804C4880 * value;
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
                fn_802A3CF4(lbl_804C48B8,
                            value > lbl_804C4888 ? lbl_804C4888 : value),
                lbl_804C48BC, lbl_804C48C0, lbl_804C48C4, lbl_804C48B8);
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" u8* fn_802B6058(u8* pObj) {
    fn_802A7B80(pObj, 0);

    *(u8**)pObj = lbl_803C8178;

    lbl_804A9278[0] = lbl_804C4888;
    lbl_804A9278[1] = lbl_804C4888;
    lbl_804A9278[2] = lbl_804C4898;
    lbl_804A9278[3] = lbl_804C48C8;
    lbl_804A9278[4] = lbl_804C4888;
    lbl_804A9278[5] = lbl_804C4888;
    lbl_804A9278[6] = lbl_804C4888;
    lbl_804A9278[7] = lbl_804C4888;
    lbl_804A9278[8] = lbl_804C4888;
    lbl_804A9278[9] = lbl_804C4888;
    lbl_804A9278[10] = lbl_804C4888;
    lbl_804A9278[11] = lbl_804C4888;
    lbl_804A9278[12] = lbl_804C4888;
    lbl_804A9278[13] = lbl_804C4888;
    lbl_804A9278[14] = lbl_804C4888;
    lbl_804A9278[15] = lbl_804C4888;
    lbl_804A9278[16] = lbl_804C4888;

    fn_802AA6B0();

    return pObj;
}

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
