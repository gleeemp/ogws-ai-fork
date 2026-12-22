#ifndef RP_TNS_SCENE_8024DFCC_H
#define RP_TNS_SCENE_8024DFCC_H
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

class RPTnsSndObject;

/**
 * @brief Object handled by this unit, vtable lbl_803C4F80
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8024E250 runs fn_80218F34, the Unk803C3950 constructor, and
 * then stores this vtable, so it derives from it. The vtable overrides the
 * destructor slot at 0x8 and the slots at 0xC (fn_8024E24C), 0x18
 * (fn_8024E180) and 0x1C (fn_8024E248).
 */
class Unk8024DFCC : public Unk803C3950 {
public:
    //! The destructor slot is fn_8024E28C, a C function: retail inlined an
    //! inline base destructor into it, which the modeled base cannot express.

public:
    RPTnsSndObject* mpSound; // at 0x4
    f32 mUnk08;             // at 0x8
    f32 mUnk0C;             // at 0xC
    f32 mUnk10;             // at 0x10
    char unk14[0x20 - 0x14]; // at 0x14
    nw4r::math::MTX33 mMtx;  // at 0x20
};

//! @}

#endif
