#ifndef RP_TNS_SCENE_80221908_H
#define RP_TNS_SCENE_80221908_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class RPTnsSndObject;

/**
 * @brief Trail object of the tennis scene sound actor, vtable lbl_803C40B8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It
 * derives from RP_DEBUG_STUB_2, its vtable is lbl_803C40B8 (the deleting
 * destructor is the vtable's only slot), and the sound actor allocates it at
 * 0x78 bytes. The members are the offsets this unit's functions use: the
 * sound actor at 0x4, the two saved state words at 0x70/0x74 that
 * fn_80222088/fn_8022209C swap with 0x8/0xC, the position vector at 0x24, the
 * three rotation rows at 0x30, and the floats and words fn_802224DC and the
 * unknown init fn_802229B8 write.
 */
class Unk803C40B8 : public RP_DEBUG_STUB_2 {
public:
    /**
     * @brief Constructor
     */
    Unk803C40B8();

    /**
     * @brief Destructor
     */
    virtual ~Unk803C40B8(); // at 0x8

public:
    RPTnsSndObject* mpSound; // at 0x4
    s32 mUnk08;              // at 0x8
    f32 mUnk0C;              // at 0xC
    f32 mUnk10;              // at 0x10
    f32 mUnk14;              // at 0x14
    f32 mUnk18;              // at 0x18
    f32 mUnk1C;              // at 0x1C
    f32 mUnk20;              // at 0x20
    nw4r::math::VEC3 mVec24; // at 0x24
    nw4r::math::VEC3 mRow30; // at 0x30
    nw4r::math::VEC3 mRow3C; // at 0x3C
    nw4r::math::VEC3 mRow48; // at 0x48
    f32 mUnk54;              // at 0x54
    s32 mUnk58;              // at 0x58
    s32 mUnk5C;              // at 0x5C
    f32 mUnk60;              // at 0x60
    s32 mUnk64;              // at 0x64
    f32 mUnk68;              // at 0x68
    f32 mUnk6C;              // at 0x6C
    s32 mUnk70;              // at 0x70
    f32 mUnk74;              // at 0x74
};

//! @}

#endif
