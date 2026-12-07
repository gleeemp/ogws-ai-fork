#ifndef RP_BSB_802629F0_H
#define RP_BSB_802629F0_H
#include <Pack/types_pack.h>

#include <nw4r/math/math_types.h>

//! @addtogroup rp_sports
//! @{

/******************************************************************************
 *
 * Unk80263878Obj
 *
 ******************************************************************************/

/**
 * @brief Matrix object the scene object keeps at its 0x258, 0x28C and 0x290
 *
 * The units allocate it with `::operator new(0x38)`, construct it with
 * fn_801C1908 (the model-debug object of RPUtlModelDebug, whose model pointer
 * lands at 0x4) and store lbl_803C5C10 into its vtable pointer; a matrix
 * follows the model pointer and the units copy a pose into it before asking
 * the object to calculate and to enter the draw list.
 *
 * The six slots are the six entries of lbl_803C5C10: 0x80263C3C (destructor),
 * 0x80263BFC, 0x80263AE0, 0x80263AC8, 0x80263A44 and 0x80263A10.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk80263878Obj {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C

    u32 mUnk04;             // at 0x4
    nw4r::math::MTX34 mMtx; // at 0x8
};

/******************************************************************************
 *
 * Unk80288E90
 *
 ******************************************************************************/

/**
 * @brief Object the scene object keeps at its 0x230 (0x25C bytes)
 *
 * The units allocate it with `::operator new(0x25C)` and construct it with
 * fn_80288E90, which stores lbl_803C7478 into the vtable pointer at 0x28 and
 * lbl_803C7520 into the second one at 0x2C, so the object leads with 0x28
 * bytes of data and carries two polymorphic parts. Its constructor also fills
 * three pointer-to-member callbacks at 0x34, 0x40 and 0x54.
 *
 * Only the slot at 0x0C is reached from the scene units; it is declared with
 * the two slots before it and the rest of lbl_803C7478 (0xA8 bytes, forty
 * slots) is open work.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk80288E90 {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
};

//! @}

#endif
