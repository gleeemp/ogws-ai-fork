#ifndef RP_TNS_SCENE_80240138_H
#define RP_TNS_SCENE_80240138_H
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis scene actor that watches the ball, vtable lbl_803C4B78
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * scene allocates 0xB8 bytes for it and keeps it at 0x5C.
 */
class Unk803C4B78 : public Unk803C42A8 {
public:
    Unk803C4B78();
    virtual ~Unk803C4B78(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C

public:
    u8* mpUnk60;                 // at 0x60
    nw4r::math::MTX33 mBasis;     // at 0x64
    f32 mUnk88;                  // at 0x88
    f32 mUnk8C;                  // at 0x8C
    nw4r::math::VEC2 mVec90;      // at 0x90
    nw4r::math::VEC3 mUnk98;      // at 0x98
    nw4r::math::VEC3 mUnkA4;      // at 0xA4
    f32 mUnkB0;                  // at 0xB0
    BOOL mUnkB4;                 // at 0xB4
};

//! @}

#endif
