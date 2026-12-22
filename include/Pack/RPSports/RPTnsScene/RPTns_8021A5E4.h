#ifndef RP_TNS_SCENE_8021A5E4_H
#define RP_TNS_SCENE_8021A5E4_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

class Unk803C3CA8;

/**
 * @brief Field object the tennis actor holds, built by fn_8024C010
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Unk803C3CA8's
 * constructor allocates it with `::operator new(0x4474)`, and fn_8024BD18 reaches back to the
 * actor through its pointer at 0x4, so it is 0x4474 bytes long. Only the two floats the aim
 * update reads are recovered, together with the members fn_8024BE00 and fn_8024B734 use.
 */
class Unk8024C010 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk8024C010(); // at 0x8

public:
    Unk803C3CA8* mpUnk4;           // at 0x4 (the actor this field object belongs to)
    f32 mValues[0x100];            // at 0x8 (ring of the normalised samples fn_8024BE00 writes)
    f32* mpCursor;                 // at 0x408 (where the next sample goes)
    f32 mUnk40C[0x1000];           // at 0x40C (ring whose cursor fn_8024BD18 sets to its start)
    f32* mpUnk440C;                // at 0x440C (where the next sample of mUnk40C goes)
    s32 mUnk4410;                  // at 0x4410 (nonzero while a sample is being followed)
    s32 mUnk4414;                  // at 0x4414 (samples since the last hit)
    f32 mUnk4418;                  // at 0x4418 (sum of the window fn_8024BD18 averages)
    f32 mUnk441C;                  // at 0x441C
    f32 mUnk4420;                  // at 0x4420
    f32 mUnk4424;                  // at 0x4424
    f32 mUnk4428;                  // at 0x4428
    f32 mUnk442C;                  // at 0x442C
    f32 mUnk4430;                  // at 0x4430
    f32 mUnk4434;                  // at 0x4434
    f32 mUnk4438;                  // at 0x4438 (the sample the ring stores)
    s32 mUnk443C;                  // at 0x443C (the phase fn_8024B734 switches on)
    f32 mUnk4440[6];               // at 0x4440
    f32 mUnk4458;                  // at 0x4458
    f32 mUnk445C;                  // at 0x445C
    s32 mUnk4460;                  // at 0x4460
    s32 mUnk4464;                  // at 0x4464
    s32 mUnk4468;                  // at 0x4468
    s32 mUnk446C;                  // at 0x446C
    s32 mUnk4470;                  // at 0x4470
};

/**
 * @brief Object built by the actor's constructor, vtable lbl_803C3CA8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8021A5E4 runs the Unk803C3C78 constructor and stores this
 * vtable, so it derives from it. The two objects the constructor builds are
 * what place the class at 0x20 bytes: RPTns_80221664 allocates exactly that
 * much before it calls the constructor. The children's own constructors
 * (fn_8024C010, fn_8022E81C) are still undecompiled, so their classes are
 * named by their constructor and not typed yet. The vtable's slots 0xC, 0x14
 * and 0x1C are fn_8021A5C8, fn_8021A3BC and fn_8021A3B8, the reset and the
 * empty slot RPTns_80219F5C.cpp writes; the members below are the offsets its
 * aim update fn_80219F5C and its state switch fn_8021A110 use.
 */
class Unk803C3CA8 : public Unk803C3C78 {
public:
    Unk8024C010* mpUnk0C;    // at 0xC (the field object fn_8024C010 builds)
    void* mpUnk10;           // at 0x10 (the 0x44C-byte object fn_8022E81C builds)
    s32 mUnk14;              // at 0x14 (aim state fn_8021A110 tests)
    RPTnsSndEntry* mpTarget; // at 0x18 (the entry the aim follows; NULL when none)
    f32 mUnk1C;              // at 0x1C (the aim value fn_80219F5C writes)
};

/**
 * @brief Actor the aim update runs on, vtable lbl_803C3D08
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It
 * derives from Unk803C3C78 (its vtable inherits the slots at 0xC..0x14, which
 * are still fn_80219D80 and fn_80219D94) and its constructor fn_8021B98C runs
 * the Unk803C3C78 constructor beside this unit, in RPTns_8021A804.cpp. The
 * members below are the offsets fn_8021A6B0 and the reset fn_8021B360 use:
 * the two vector pairs at 0x30/0x3C and 0x48/0x54 and the state at 0x6C,
 * which holds the stick the aim follows or -1 for none. The target update
 * fn_8021AD38 also reads the flag at 0x14, the axis at 0x24 it takes the dot
 * products with, and writes the target at 0x60. The object is 0x78
 * bytes; fn_8021B8B8 zeroes 0x70 and sets 0x74 to -1. The state switch
 * fn_8021AFCC stores the state it was asked for at 0xC and reloads the
 * countdown at 0x10, which fn_8021B118 and fn_8021B154 decrement.
 */
class Unk803C3D08 : public Unk803C3C78 {
public:
    virtual ~Unk803C3D08(); // at 0x8

public:
    s32 mUnk0C;               // at 0xC (the state fn_8021AFCC was last asked for)
    s32 mUnk10;               // at 0x10 (countdown fn_8021AFCC reloads)
    s32 mUnk14;               // at 0x14 (nonzero while the target may move)
    nw4r::math::_VEC3 mUnk18; // at 0x18
    nw4r::math::_VEC3 mUnk24; // at 0x24 (the axis the target is compared against)
    nw4r::math::_VEC3 mUnk30; // at 0x30
    nw4r::math::_VEC3 mUnk3C; // at 0x3C
    nw4r::math::_VEC3 mUnk48; // at 0x48
    nw4r::math::_VEC3 mUnk54; // at 0x54
    nw4r::math::_VEC3 mUnk60; // at 0x60 (the target the update writes)
    s32 mUnk6C;              // at 0x6C
    s32 mUnk70;              // at 0x70
    s32 mUnk74;              // at 0x74
};

//! @}

#endif
