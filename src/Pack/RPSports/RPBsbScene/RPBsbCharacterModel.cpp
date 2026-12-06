#include <types.h>

/**
 * @brief Object handled by this unit
 */
struct Unk802631B0 {
    u8 pad_00[0x48]; // at 0x0
    u8* mpUnk48;     // at 0x48
    u8 pad_4C[0x124]; // at 0x4C
    f32 mUnk170;     // at 0x170
    f32 mUnk174;     // at 0x174
    f32 mUnk178;     // at 0x178
    u8 pad_17C[0xA8]; // at 0x17C
    f32 mUnk224;     // at 0x224
};

// Declarations of data defined in other units
extern f32 lbl_804BE118;
extern f32 lbl_804BE11C;
extern const f32 lbl_804C3660;

/**
 * @brief Resets the scale of the specified model
 */
extern "C" void fn_802631B0(Unk802631B0* pObj) {
    pObj->mUnk174 = lbl_804BE11C;
    pObj->mUnk170 = lbl_804C3660;
    pObj->mUnk178 = lbl_804C3660;
}

/**
 * @brief Sets the scale of the specified model
 *
 * @param pObj Object to update
 * @param scale Scale to apply
 * @param factor Factor to apply to the scale
 */
extern "C" void fn_802631C8(Unk802631B0* pObj, f32 scale, f32 factor) {
    pObj->mUnk224 = scale;
    *(f32*)(pObj->mpUnk48 + 0xC) = lbl_804BE118 * (scale * factor);
}
