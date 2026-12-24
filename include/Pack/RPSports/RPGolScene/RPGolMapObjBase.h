#ifndef RP_GOL_MAP_OBJ_BASE_H
#define RP_GOL_MAP_OBJ_BASE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>
#include <nw4r/math.h>

class RPGrpModel;

//! Transform the map object is set up from: fn_80290658 copies unk08 to the
//! position, unk14 to the scale and unk38/unk2C/unk20 to the matrix rows 0/1/2.
//! fabricated: the binary only ever passes it through as an opaque pointer, so
//! its members are named by offset (the uses above say where each one goes).
struct RPGolMapObjTransform {
    char mUnk00[0x8 - 0x0];         // at 0x0
    nw4r::math::VEC3 mUnk08;        // at 0x8 (the position)
    nw4r::math::VEC3 mUnk14;        // at 0x14 (the scale)
    nw4r::math::VEC3 mUnk20;        // at 0x20 (matrix row 2)
    nw4r::math::VEC3 mUnk2C;        // at 0x2C (matrix row 1)
    nw4r::math::VEC3 mUnk38;        // at 0x38 (matrix row 0)
};

//! Base of the golf map objects (0x50 bytes, vtable 0x803C77E8): its
//! constructor is in RPGolMapObjBase.cpp. The constructor fills the 3x4 matrix at +0xC, sets the
//! scale at +0x3C to one and points +0x48/+0x4C at mMtx[0]/mMtx[9]; the club
//! unit builds one per club side and the player manager three per player plus
//! one for the ball. fabricated: the class itself is unnamed in the binary
//! (only fn_ symbols name it), so it is named after the unit that builds it.
class RPGolMapObjBase : public RPGolStubHead {
public:
    RPGolMapObjBase();
    virtual ~RPGolMapObjBase() {} // at 0x8

    RPGrpModel* mpModel;       // at 0x4
    void* mpUnk8;              // at 0x8
    f32 mMtx[12];              // at 0xC (3x4 matrix; mp48 points at its head)
    nw4r::math::VEC3 mScale;   // at 0x3C
    f32* mpUnk48;              // at 0x48 (mMtx)
    nw4r::math::VEC3* mpUnk4C; // at 0x4C (position, mMtx + 9)
};

#endif
