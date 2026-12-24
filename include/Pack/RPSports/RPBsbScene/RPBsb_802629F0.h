#ifndef RP_BSB_802629F0_H
#define RP_BSB_802629F0_H
#include <Pack/RPUtility/RPUtlModelDebugObj.h>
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
 * @brief Model with its own pose, kept by the scene object at its 0x258, 0x28C
 * and 0x290 (0x38 bytes)
 *
 * The units copy a pose into the matrix before asking the object to calculate
 * and to enter the draw list.
 *
 * TODO(fork): placeholder names; no symbol in the binary names the class or
 * its slots.
 */
class Unk80263878Obj : public Unk803C1870 {
public:
    Unk80263878Obj();
    virtual ~Unk80263878Obj(); // at 0x8

    //! Creates the model from a resource file
    virtual void unk0C(u32 handle, u32 index, const char* pName); // at 0xC
    //! Creates the model and shows one frame of its texture pattern
    virtual void unk10(u32 handle, u32 index, const char* pName,
                       u32 frame); // at 0x10
    //! Sets two of the bytes the model draws with
    virtual void unk14(); // at 0x14
    //! Applies the matrix with a scale of one and calculates the model
    virtual void unk18(); // at 0x18
    //! Enters the model into the draw list
    virtual void unk1C(); // at 0x1C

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
    virtual void unk1C();              // at 0x1C
};

//! @}

#endif
