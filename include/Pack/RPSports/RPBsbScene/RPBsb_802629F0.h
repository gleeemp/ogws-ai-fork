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
    // TODO(fork): the constructor is out of line (fn_80263C94: the base
    // constructor fn_801C1908, then the vtable lbl_803C5C10) and is not
    // decompiled yet, so its definition is missing.
    Unk80263878Obj();

    virtual void unk08(); // at 0x8
    // TODO(fork): open naming. The callers pass a resource handle, an
    // animation index and a resource name; the slot's body is not decompiled.
    virtual void unk0C(u32 handle, u32 index, const char* pName); // at 0xC
    // TODO(fork): open naming, as 0xC with a state word as the fourth argument
    virtual void unk10(u32 handle, u32 index, const char* pName,
                       u32 state); // at 0x10
    virtual void unk14();          // at 0x14
    virtual void unk18();          // at 0x18
    virtual void unk1C();          // at 0x1C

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
 * The scene units reach the slots at 0x0C (a reset) and 0x18 (an owner
 * pointer); the slots between them are declared to keep the table's order and
 * the rest of lbl_803C7478 (0xA8 bytes, forty slots) is open work.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class Unk80288E90 {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08();              // at 0x8
    virtual void unk0C();              // at 0xC
    virtual void unk10();              // at 0x10
    virtual void unk14();              // at 0x14
    virtual void unk18(void* pOwner);  // at 0x18
};

//! @}

#endif
