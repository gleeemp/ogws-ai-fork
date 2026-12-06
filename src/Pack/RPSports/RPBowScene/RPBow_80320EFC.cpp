#include <Pack/RPSports/RPBowScene/bowling.h>

#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_8031EB18(u32 id);
extern "C" void fn_80347A2C(u32 id);

/**
 * @brief Object operated on by this unit
 */
struct Unk80320EFC {
    // total size: 0x528
    u8 pad_00[0x4B4];       // offset 0x0, size 0x4B4
    f32 field_0x4B4;        // offset 0x4B4, size 0x4
    f32 field_0x4B8;        // offset 0x4B8, size 0x4
    f32 field_0x4BC;        // offset 0x4BC, size 0x4
    f32 field_0x4C0;        // offset 0x4C0, size 0x4
    f32 field_0x4C4;        // offset 0x4C4, size 0x4
    f32 field_0x4C8;        // offset 0x4C8, size 0x4
    f32 field_0x4CC;        // offset 0x4CC, size 0x4
    f32 field_0x4D0;        // offset 0x4D0, size 0x4
    u8 pad_4D4[0x14];       // offset 0x4D4, size 0x14
    u8 unk_0x4E8[0x30];     // offset 0x4E8, size 0x30
    u32 field_0x518;        // offset 0x518, size 0x4
    u32 field_0x51C;        // offset 0x51C, size 0x4
    u32 field_0x520;        // offset 0x520, size 0x4
    u32 field_0x524;        // offset 0x524, size 0x4
};

/**
 * @brief Object tested against the bounds handled by this unit
 */
struct UnkBBox {
    // total size: 0x10
    f32 field_0x00;         // offset 0x0, size 0x4
    u8 pad_04[0x4];         // offset 0x4, size 0x4
    f32 field_0x08;         // offset 0x8, size 0x4
};

/**
 * @brief Bounds used by the test of this unit
 */
struct UnkBBoxBounds {
    // total size: 0x5C
    u8 pad_00[0x10];        // offset 0x0, size 0x10
    f32 field_0x10;         // offset 0x10, size 0x4
    u8 pad_14[0x38];        // offset 0x14, size 0x38
    f32 field_0x4C;         // offset 0x4C, size 0x4
    f32 field_0x50;         // offset 0x50, size 0x4
    f32 field_0x54;         // offset 0x54, size 0x4
    f32 field_0x58;         // offset 0x58, size 0x4
};

/**
 * @brief Maps an angle to a value between the two ranges of this object
 *
 * @param pObj Unknown object
 * @param angle Angle in radians
 * @return Mapped value
 */
extern "C" f32 fn_80321F0C(Unk80320EFC* pObj, f32 angle) {
    f32 deg = 180.0f * angle / 3.14159f;

    f32 t;

    if (deg < 0.0f) {
        t = (deg - pObj->field_0x4B4) / (pObj->field_0x4B8 - pObj->field_0x4B4);

        if (t < 0.0f) {
            t = 0.0f;
        }

        if (t > 1.0f) {
            t = 1.0f;
        }

        return pObj->field_0x4BC + t * (pObj->field_0x4C0 - pObj->field_0x4BC);
    }

    t = (deg - pObj->field_0x4C4) / (pObj->field_0x4C8 - pObj->field_0x4C4);

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    return pObj->field_0x4CC + t * (pObj->field_0x4D0 - pObj->field_0x4CC);
}

/**
 * @brief Checks the state of the object handled by this unit
 *
 * @param pObj Unknown object
 * @return Whether the state is the expected one
 */
extern "C" u32 fn_80322114(Unk80320EFC* pObj) {
    return *(u32*)(*(u8**)((u8*)pObj + 0x518) + 0x78) == 2;
}

/**
 * @brief Retests this object against its bounds
 *
 * @param pObj Unknown object
 * @param a First parameter
 * @param b Second parameter
 * @param c Third parameter
 * @param d Fourth parameter
 * @param e Fifth parameter
 * @param value Value applied to the rates of this object
 */
extern "C" void fn_803231A4(Unk80320EFC* pObj, u32 a, u32 b, u32 c, u32 d, u8 e,
                            f32 value) {
    pObj->field_0x524 = a;
    pObj->field_0x518 = b;

    pObj->field_0x51C = c;
    pObj->field_0x520 = d;

    memset(pObj->unk_0x4E8, 0, sizeof(pObj->unk_0x4E8));

    ((u8*)pObj)[0x4FE] = e;

    fn_8031EB18(pObj->field_0x518);

    *(f32*)((u8*)pObj + 0x500) = value;
    *(f32*)((u8*)pObj + 0x4F0) = value;
    *(u32*)((u8*)pObj + 0x510) = 1000;

    fn_80347A2C(pObj->field_0x524);
}

/**
 * @brief Tests the specified objects against each other
 *
 * @param unused Unused
 * @param pBox Unknown object
 * @param pBounds Unknown object
 * @return Whether the two objects are apart
 */
extern "C" u32 fn_80323734(u32 unused, const UnkBBox* pBox,
                           const UnkBBoxBounds* pBounds) {
    (void)unused;

    if (pBox->field_0x08 < pBounds->field_0x10) {
        return 0;
    }

    if (pBox->field_0x00 > pBounds->field_0x4C && pBox->field_0x00 < pBounds->field_0x50 &&
        pBox->field_0x08 > pBounds->field_0x54 && pBox->field_0x08 < pBounds->field_0x58) {
        return 0;
    }

    return 1;
}
