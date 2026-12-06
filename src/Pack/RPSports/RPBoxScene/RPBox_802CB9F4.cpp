#include <Pack/types_pack.h>

// Extern Data
//! @brief Global object holding the layout resource accessor of this scene
extern void* lbl_804BF990;
extern const f32 lbl_804C4D70;
extern const f32 lbl_804C4D74;
extern const f32 lbl_804C4D78;

/**
 * @brief Parameter block filled by fn_80306A48 and submitted to fn_80306FB4
 */
struct Unk80306A48 {
    s32 m00;       // at 0x0
    u8 m04;        // at 0x4
    u8 pad05[0x3]; // at 0x5
    s32 m08;       // at 0x8
    s32 m0C;       // at 0xC
    s32 m10;       // at 0x10
    s32 m14;       // at 0x14
    s32 m18;       // at 0x18
    s32 m1C;       // at 0x1C
    s32 m20;       // at 0x20
    f32 m24;       // at 0x24
    s32 m28;       // at 0x28
    s32 m2C;       // at 0x2C
    s32 m30;       // at 0x30
    s32 m34;       // at 0x34
    s32 m38;       // at 0x38
    s32 m3C;       // at 0x3C
    s32 m40;       // at 0x40
    s32 m44;       // at 0x44
};

/**
 * @brief Object this unit operates on
 */
struct Unk802CB9F4 {
    s32 m00;        // at 0x0
    u8 pad04[0x28]; // at 0x4
    f32 m2C;        // at 0x2C
    u8 pad30[0x9C]; // at 0x30
    u8 mCC;         // at 0xCC
    u8 padCD[0x1B]; // at 0xCD
    u32 mE8;        // at 0xE8
};

// Extern Functions
extern "C" void fn_80306A48(Unk80306A48* pObj);
extern "C" void fn_80306FA4(void* pObj, f32 value);
extern "C" void fn_80306FB4(void* pObj, void* pSrc);

extern "C" void fn_802CB9F4(Unk802CB9F4* pObj, s32 arg1, s32 arg2) {
    f32 divisor;

    switch (pObj->m00) {
    case 3:
        divisor = lbl_804C4D74;
        break;
    case 0:
        divisor = lbl_804C4D70;
        break;
    case 1:
        divisor = lbl_804C4D70;
        break;
    case 2:
        divisor = lbl_804C4D70;
        break;
    case 4:
        divisor = lbl_804C4D70;
        break;
    default:
        divisor = lbl_804C4D78;
        break;
    }

    fn_80306FA4(lbl_804BF990, pObj->m2C / divisor);

    Unk80306A48 param;
    Unk80306A48 param2;
    Unk80306A48 copy;
    Unk80306A48 copy2;

    fn_80306A48(&param);
    param.m00 = 3;
    param.m04 = 7;

    copy.m00 = 3;
    copy.m04 = 7;
    copy.m08 = param.m08;
    copy.m0C = param.m0C;
    copy.m10 = param.m10;
    copy.m14 = param.m14;
    copy.m18 = param.m18;
    copy.m1C = param.m1C;
    copy.m20 = param.m20;
    copy.m24 = param.m24;
    copy.m28 = arg1;
    copy.m2C = 0;
    copy.m30 = param.m30;
    copy.m34 = param.m34;
    copy.m38 = param.m38;
    copy.m3C = param.m3C;
    copy.m40 = param.m40;
    copy.m44 = param.m44;

    fn_80306FB4(lbl_804BF990, &copy);

    if (arg2 != -1) {
        fn_80306A48(&param2);
        param2.m00 = 3;
        param2.m04 = 7;
        param2.m28 = -arg2;
        param2.m2C = 1;

        copy2.m00 = 3;
        copy2.m04 = 7;
        copy2.m08 = param2.m08;
        copy2.m0C = param2.m0C;
        copy2.m10 = param2.m10;
        copy2.m14 = param2.m14;
        copy2.m18 = param2.m18;
        copy2.m1C = param2.m1C;
        copy2.m20 = param2.m20;
        copy2.m24 = param2.m24;
        copy2.m28 = -arg2;
        copy2.m2C = 1;
        copy2.m30 = param2.m30;
        copy2.m34 = param2.m34;
        copy2.m38 = param2.m38;
        copy2.m3C = param2.m3C;
        copy2.m40 = param2.m40;
        copy2.m44 = param2.m44;

        fn_80306FB4(lbl_804BF990, &copy2);
    }
}

extern "C" void fn_802CBBF0(Unk802CB9F4* pObj, s32 arg1) {
    Unk80306A48 param;
    Unk80306A48 param2;
    Unk80306A48 copy;
    Unk80306A48 copy2;
    Unk80306A48 copy3;

    if (arg1 != 0) {
        if (pObj->mE8 & 1) {
            return;
        }

        fn_80306A48(&param);
        param.m00 = 1;
        param.m04 = 0;

        copy.m00 = 1;
        copy.m04 = 0;
        copy.m08 = param.m08;
        copy.m0C = param.m0C;
        copy.m10 = param.m10;
        copy.m14 = param.m14;
        copy.m18 = param.m18;
        copy.m1C = param.m1C;
        copy.m20 = param.m20;
        copy.m24 = param.m24;
        copy.m28 = param.m28;
        copy.m2C = param.m2C;
        copy.m30 = param.m30;
        copy.m34 = param.m34;
        copy.m38 = param.m38;
        copy.m3C = param.m3C;
        copy.m40 = param.m40;
        copy.m44 = param.m44;

        fn_80306FB4(lbl_804BF990, &copy);

        param.m00 = 1;
        param.m04 = 1;
        param.m20 = pObj->mCC;

        copy2.m00 = 1;
        copy2.m04 = 1;
        copy2.m08 = param.m08;
        copy2.m0C = param.m0C;
        copy2.m10 = param.m10;
        copy2.m14 = param.m14;
        copy2.m18 = param.m18;
        copy2.m1C = param.m1C;
        copy2.m20 = param.m20;
        copy2.m24 = param.m24;
        copy2.m28 = param.m28;
        copy2.m2C = param.m2C;
        copy2.m30 = param.m30;
        copy2.m34 = param.m34;
        copy2.m38 = param.m38;
        copy2.m3C = param.m3C;
        copy2.m40 = param.m40;
        copy2.m44 = param.m44;

        fn_80306FB4(lbl_804BF990, &copy2);

        pObj->mE8 |= 1;
    } else {
        if (!(pObj->mE8 & 1)) {
            return;
        }

        fn_80306A48(&param2);
        param2.m00 = 1;
        param2.m04 = 3;

        copy3.m00 = 1;
        copy3.m04 = 3;
        copy3.m08 = param2.m08;
        copy3.m0C = param2.m0C;
        copy3.m10 = param2.m10;
        copy3.m14 = param2.m14;
        copy3.m18 = param2.m18;
        copy3.m1C = param2.m1C;
        copy3.m20 = param2.m20;
        copy3.m24 = param2.m24;
        copy3.m28 = param2.m28;
        copy3.m2C = param2.m2C;
        copy3.m30 = param2.m30;
        copy3.m34 = param2.m34;
        copy3.m38 = param2.m38;
        copy3.m3C = param2.m3C;
        copy3.m40 = param2.m40;
        copy3.m44 = param2.m44;

        fn_80306FB4(lbl_804BF990, &copy3);

        pObj->mE8 &= ~1;
    }
}
