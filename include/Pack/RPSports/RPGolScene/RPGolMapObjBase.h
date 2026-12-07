#ifndef RP_GOL_MAP_OBJ_BASE_H
#define RP_GOL_MAP_OBJ_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>

class RPGrpModel;

//! Base of the golf map objects (0x50 bytes, vtable lbl_803C77E8): its
//! constructor is fn_80290A48 and its deleting destructor fn_80290AE4, both in
//! RPGolMapObjBase.cpp. The constructor fills the 3x4 matrix at +0xC, sets the
//! scale at +0x3C to one and points +0x48/+0x4C at mMtx[0]/mMtx[9]; the club
//! unit builds one per club side and the player manager three per player plus
//! one for the ball. fabricated: the class itself is unnamed in the binary
//! (only fn_ symbols name it), so it is named after the unit that builds it.
class RPGolMapObjBase : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolMapObjBase() {} // at 0x8

    RPGrpModel* mpModel;       // at 0x4
    void* mpUnk8;              // at 0x8
    f32 mMtx[12];              // at 0xC (3x4 matrix; mp48 points at its head)
    nw4r::math::VEC3 mScale;   // at 0x3C
    f32* mpUnk48;              // at 0x48 (mMtx)
    nw4r::math::VEC3* mpUnk4C; // at 0x4C (position, mMtx + 9)
};

#endif
