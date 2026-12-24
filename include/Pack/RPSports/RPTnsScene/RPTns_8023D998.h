#ifndef RP_TNS_SCENE_8023D998_H
#define RP_TNS_SCENE_8023D998_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPSports/RPSportsCommon/Unk8020A110.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief One entry of the animation array of Unk803C4A90 (0x4C bytes)
 *
 * The same bytes are read as an object by fn_8023E738 (RPTns_8023E50C.cpp),
 * which moves the direction at 0xC and the axis at 0x3C in the matrix at 0x18.
 */
struct Unk8023D998Entry {
    nw4r::math::VEC3 pos;  // at 0x0
    nw4r::math::VEC3 dir;  // at 0xC
    nw4r::math::MTX33 rot; // at 0x18
    nw4r::math::VEC3 axis; // at 0x3C
    u16 id;               // at 0x48
};

/**
 * @brief Animation object of one Unk8023D650Item, vtable lbl_803C4A90
 *
 * The object has two polymorphic bases: the model object whose constructor
 * fn_801BE444 is (Unk803C17E8, at 0x0, so the model, position, rotation and
 * scale at 0x4..0x43 are its members) and IRPGrpModelCallback at 0x44, whose
 * vtable is lbl_803C4A90 + 0xC (fn_8023E92C at 0x8, the EditJoint* and
 * ReferViewMtx slots, and fn_8023E0F0 at 0x1C). fn_8023E4C8 constructs it,
 * storing both vtables, and fn_8023E038 builds an array of three for its owner.
 * fn_8023E738 advances the entries at 0x48 and fn_8023D998 fills them from the
 * animation matrices.
 */
class Unk803C4A90 : public Unk803C17E8, public IRPGrpModelCallback {
public:
    virtual ~Unk803C4A90(); // at 0x8

    // Defined in RPTns_8023D650_inline.h
    void ResetEntries();
    void SetLightMtx(const char* pName = "mato");

public:
    Unk8023D998Entry* mpEntries; // at 0x48
    s32 mCount;                  // at 0x4C
    s32 mUnk50;                  // at 0x50
};

//! @}

#endif
