#ifndef RP_TNS_SCENE_8023EF24_H
#define RP_TNS_SCENE_8023EF24_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

class RPTnsSndObject;

/**
 * @brief Tennis scene sound actor, vtable lbl_803C4AE8
 *
 * TODO(fork): placeholder name, from the unit; nothing in the binary names the
 * class. Its constructor fn_8023F524 runs fn_80218F34, the Unk803C3950
 * constructor, and then stores this vtable, so it derives from it. The vtable
 * (16 slots) overrides the destructor at 0x8, the slot at 0xC (fn_8023F3B0)
 * and the slot at 0x18 (fn_8023F220); every other slot is the base's.
 * RPTns_80221664 allocates the object with 0xA4 bytes. The members are the
 * offsets the unit's functions use: the sound object at 0x4, the position
 * vector at 0x8, the two 3x3 matrices at 0x20 and 0x68, the vectors at 0x4C,
 * 0x58 and 0x8C, the state word at 0x64 and the three words at 0x98..0xA0.
 */
class Unk8023EF24 : public Unk803C3950 {
public:
    virtual ~Unk8023EF24(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk18();   // at 0x18

public:
    RPTnsSndObject* mpSound;  // at 0x4
    nw4r::math::VEC3 mPos;    // at 0x8
    char unk14[0x20 - 0x14];   // at 0x14
    nw4r::math::MTX33 mMtx20;  // at 0x20
    char unk44[0x4C - 0x44];   // at 0x44
    nw4r::math::VEC3 mVec4C;   // at 0x4C
    nw4r::math::VEC3 mVec58;   // at 0x58
    s32 mState;               // at 0x64
    nw4r::math::MTX33 mMtx68;  // at 0x68
    nw4r::math::VEC3 mVec8C;   // at 0x8C
    f32 mUnk98;               // at 0x98
    f32 mUnk9C;               // at 0x9C
    s32 mUnkA0;               // at 0xA0
};

//! @}

#endif
