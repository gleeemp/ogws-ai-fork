#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

// Declarations of functions defined in other units
extern "C" void fn_80346568(void* pObj);

/**
 * @brief Object flags accessed by this unit
 */
struct Unk80332C60Flags {
    // total size: 0x10
    u8 pad_00[0x2];   // offset 0x0, size 0x2
    u8 field_0x2;     // offset 0x2, size 0x1
    u8 pad_03[0x5];   // offset 0x3, size 0x5
    u16 field_0x8;    // offset 0x8, size 0x2
};

/**
 * @brief Inner object accessed by this unit
 */
struct Unk80332C60Inner {
    // total size: 0xB4
    u8 pad_00[0xA4];                        // offset 0x0, size 0xA4
    Unk80332C60Flags* pFlags_0xA4;          // offset 0xA4, size 0x4
    Unk80332C60Flags* pFlags_0xA8;          // offset 0xA8, size 0x4
    Unk80332C60Flags* pFlags_0xAC;          // offset 0xAC, size 0x4
    Unk80332C60Flags* pFlags_0xB0;          // offset 0xB0, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80332C24 {
    // total size: 0x4C
    u8 pad_00[0x4];                 // offset 0x0, size 0x4
    Unk80332C60Inner* pInner;       // offset 0x4, size 0x4
    u8 pad_08[0x40];                // offset 0x8, size 0x40
    void* pUnk_0x48;                // offset 0x48, size 0x4
};

/**
 * @brief Sets or clears a flag bit on the four sub-objects of this object
 *
 * @param pObj Unknown object
 * @param enable Whether the flag should be set
 */
extern "C" void fn_80332C60(Unk80332C24* pObj, int enable) {
    u16* pFlags;

    pFlags = &pObj->pInner->pFlags_0xA8->field_0x8;

    if (enable != 0) {
        *pFlags |= 1;
    } else {
        *pFlags &= ~1;
    }

    pFlags = &pObj->pInner->pFlags_0xA4->field_0x8;

    if (enable != 0) {
        *pFlags |= 1;
    } else {
        *pFlags &= ~1;
    }

    pFlags = &pObj->pInner->pFlags_0xAC->field_0x8;

    if (enable != 0) {
        *pFlags |= 1;
    } else {
        *pFlags &= ~1;
    }

    pFlags = &pObj->pInner->pFlags_0xB0->field_0x8;

    if (enable != 0) {
        *pFlags |= 1;
    } else {
        *pFlags &= ~1;
    }
}

/**
 * @brief Sets a byte field on the four sub-objects of this object
 *
 * @param pObj Unknown object
 * @param val Value to store
 */
extern "C" void fn_80332C2C(Unk80332C24* pObj, u8 val) {
    pObj->pInner->pFlags_0xA8->field_0x2 = val;
    pObj->pInner->pFlags_0xA4->field_0x2 = val;
    pObj->pInner->pFlags_0xAC->field_0x2 = val;
    pObj->pInner->pFlags_0xB0->field_0x2 = val;
}

/**
 * @brief Forwards the unknown object to another function
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80332C24(Unk80332C24* pObj) {
    fn_80346568(pObj->pUnk_0x48);
}
