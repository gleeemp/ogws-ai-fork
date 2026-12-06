#include <Pack/RPSports/RPTnsScene.h>

// Data left in the retail binary, not yet reproduced from source
extern const f32 lbl_804C24A4;

/**
 * @brief Object operated on by this unit
 */
struct Unk80219F5C {
    // total size: 0x20
    u8 pad_00[0x8];   // offset 0x0, size 0x8
    f32 field_0x8;    // offset 0x8, size 0x4
    u8 pad_0C[0x8];   // offset 0xC, size 0x8
    u32 field_0x14;   // offset 0x14, size 0x4
    u32 field_0x18;   // offset 0x18, size 0x4
    f32 field_0x1C;   // offset 0x1C, size 0x4
};

/**
 * @brief Unused stub
 */
extern "C" void fn_8021A3B8() {}

/**
 * @brief Resets the state of this object
 *
 * @param pObj Object
 */
extern "C" void fn_8021A3A4(Unk80219F5C* pObj) {
    pObj->field_0x18 = 0;
    pObj->field_0x1C = lbl_804C24A4;
}

/**
 * @brief Resets the state of this object and its timer
 *
 * @param pObj Object
 */
extern "C" void fn_8021A5C8(Unk80219F5C* pObj) {
    pObj->field_0x18 = 0;
    pObj->field_0x14 = 0;
    pObj->field_0x8 = lbl_804C24A4;
    pObj->field_0x1C = lbl_804C24A4;
}

// Extern Functions
extern "C" void fn_802232F0(void* pObj, f32 value);
extern "C" void fn_8021C0F0(void* pOwner, void* pObj);

// Extern Data
extern "C" void* lbl_804BF770;
extern "C" f32 lbl_804C24A0;
extern "C" f32 lbl_804C24B0;
extern "C" f32 lbl_804C24B4;
extern "C" f32 lbl_804C24B8;
extern "C" f32 lbl_804C24BC;
extern "C" f32 lbl_804C24C0;

/**
 * @brief Follows the target's launch speed and passes the result on
 *
 * @param pObj Object
 */
extern "C" void fn_80219F5C(u8* pObj) {
    u8* pTrg = *(u8**)(pObj + 0x18);
    if (pTrg == NULL) {
        return;
    }

    u8* pSub = *(u8**)(pObj + 0x4);

    // The pad is still held: keep the aim on the target
    if (*(s32*)((u8*)lbl_804BF770 + 0x10) != 0) {
        if (*(u32*)(pTrg + 0x1DC) == *(u32*)(pObj + 0x4)) {
            fn_802232F0(pTrg, lbl_804C24A4);
            fn_8021C0F0(*(void**)(pObj + 0x4), pTrg);
        }
        *(f32*)(pObj + 0x1C) = lbl_804C24A4;
        return;
    }

    *(u32*)(pObj + 0x18) = 0;

    u8* pBall = *(u8**)(pObj + 0xC);
    f32 f3 = *(f32*)(pBall + 0x4430);
    f32 fValue;

    if (f3 > lbl_804C24A4 && f3 < lbl_804C24B0 &&
        *(f32*)(pBall + 0x4420) / f3 > lbl_804C24B4) {
        f32 fT = (lbl_804C24B0 - f3) / lbl_804C24B8;
        if (fT > lbl_804C24A0) {
            fT = lbl_804C24A0;
        }
        fValue = -fT * *(f32*)(pSub + 0xA4);
        if (*(u32*)(pTrg + 0x1DC) == *(u32*)(pObj + 0x4)) {
            fn_802232F0(pTrg, fValue);
            fn_8021C0F0(*(void**)(pObj + 0x4), pTrg);
        }
        *(f32*)(pObj + 0x1C) = fValue;
    } else if (f3 > lbl_804C24BC) {
        f32 fT = (f3 - lbl_804C24BC) / lbl_804C24C0;
        if (fT > lbl_804C24A0) {
            fT = lbl_804C24A0;
        }
        fValue = fT * *(f32*)(pSub + 0xA0);
        if (*(u32*)(pTrg + 0x1DC) == *(u32*)(pObj + 0x4)) {
            fn_802232F0(pTrg, fValue);
            fn_8021C0F0(*(void**)(pObj + 0x4), pTrg);
        }
        *(f32*)(pObj + 0x1C) = fValue;
    } else {
        if (*(u32*)(pTrg + 0x1DC) == *(u32*)(pObj + 0x4)) {
            fn_802232F0(pTrg, lbl_804C24A4);
            fn_8021C0F0(*(void**)(pObj + 0x4), pTrg);
        }
        *(f32*)(pObj + 0x1C) = lbl_804C24A4;
    }
}
