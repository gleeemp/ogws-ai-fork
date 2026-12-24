#ifndef RP_TNS_SCENE_802434B0_H
#define RP_TNS_SCENE_802434B0_H
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis scene actor that follows a target with a depth-of-field camera,
 * vtable lbl_803C4CD8
 *
 * The actor at index 4 of Unk803C42D0: the scene constructor allocates 0x70 bytes for it
 * and fn_80243734 fills them in, running Unk803C42A8's constructor first, which
 * is what makes it a subclass of it. Its vtable keeps the base slots at 0x10,
 * 0x18 and 0x20 and replaces the ones at 0xC (the reset), 0x14 (an unused stub)
 * and 0x1C (the follow update).
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C4CD8 : public Unk803C42A8 {
public:
    Unk803C4CD8();
    virtual ~Unk803C4CD8(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk14();   // at 0x14
    virtual void unk1C();   // at 0x1C

public:
    Unk803C42A8* mpUnk60; // at 0x60 (the actor the camera follows)
    f32 mUnk64;    // at 0x64
    f32 mUnk68;    // at 0x68
    f32 mUnk6C;    // at 0x6C
};

//! @}

#endif
