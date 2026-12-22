#ifndef RP_SPORTS_BSB_8026D570_H
#define RP_SPORTS_BSB_8026D570_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

// Forward declarations
struct Unk8026D574;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Object whose table is lbl_803C5FB8 (also modelled as Unk8026DB18)
 *
 * TODO(fork): placeholder name and slots, named by vtable offset. This unit
 * reaches the slot at 0x2C (a vector getter, returned by value), the slot at
 * 0x54 (a state test) and the member at 0x44 (the motion object).
 */
class Unk8026D570 {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual nw4r::math::VEC3 VF_0x2C(s32 index); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
    virtual void VF_0x40(); // at 0x40
    virtual void VF_0x44(); // at 0x44
    virtual void VF_0x48(); // at 0x48
    virtual void VF_0x4C(); // at 0x4C
    virtual void VF_0x50(); // at 0x50
    virtual s32 VF_0x54();  // at 0x54

    char unk04[0x44 - 0x4]; // at 0x4
    Unk8026D574* pUnk44;   // at 0x44
};

//! @}

#endif
