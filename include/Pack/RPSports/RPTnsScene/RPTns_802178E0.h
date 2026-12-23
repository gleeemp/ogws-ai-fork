#ifndef RP_TNS_SCENE_802178E0_H
#define RP_TNS_SCENE_802178E0_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief One entry of the trail array
 */
struct TrailEntry {
    f32 x;     // at 0x0
    f32 y;     // at 0x4
    f32 z;     // at 0x8
    f32 w;     // at 0xC
    u32 state; // at 0x10
};

/**
 * @brief Scene object with the trail buffer, vtable lbl_803C38F8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80218D2C runs the Unk803C3950 constructor and then stores
 * this vtable, so it derives from it. The vtable gives the virtual slots; the
 * members are the offsets the unit's functions use: the sound object at 0x4,
 * the two position vectors at 0x8 and 0x14, the three 12-byte rows at 0x20,
 * the floats at 0x44/0x48, the 32-entry trail at 0x58 reached through the
 * pointer at 0x2D8, and the floats at 0x308/0x310. The object is 0x358 bytes
 * long: RPTns_8023A7D4 allocates its derived classes at 0x35C, which is this
 * layout plus one pointer, and the ring buffer fn_802194E0 fills belongs to a
 * larger sibling (Unk803C4B10 in the unit's .cpp).
 */
class Unk803C38F8 : public Unk803C3950 {
public:
    virtual ~Unk803C38F8(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20();   // at 0x20
    virtual void unk24(void* pArg); // at 0x24
    virtual void unk28();   // at 0x28
    virtual void unk2C();   // at 0x2C
    virtual void unk30();   // at 0x30
    virtual void unk34();   // at 0x34
    virtual void unk38();   // at 0x38
    virtual void unk3C();   // at 0x3C
    virtual void unk40();   // at 0x40
    virtual void unk44();   // at 0x44
    virtual void unk48();   // at 0x48
    virtual void unk4C();   // at 0x4C
    virtual int unk50(f32* pX); // at 0x50

public:
    RPTnsSndObject* mpSound;      // at 0x4
    nw4r::math::_VEC3 mPos;       // at 0x8
    nw4r::math::_VEC3 mPos2;      // at 0x14
    nw4r::math::_VEC3 mRow20;     // at 0x20
    nw4r::math::_VEC3 mRow2C;     // at 0x2C
    nw4r::math::_VEC3 mRow38;     // at 0x38
    f32 mUnk44;                 // at 0x44
    f32 mUnk48;                 // at 0x48
    nw4r::math::_VEC3 mUnk4C;   // at 0x4C
    TrailEntry mTrail[32];      // at 0x58
    TrailEntry* mpTrail;        // at 0x2D8
    nw4r::math::_VEC3 mUnk2DC;  // at 0x2DC
    f32 mUnk2E8;                // at 0x2E8
    nw4r::math::VEC3 mUnk2EC;  // at 0x2EC
    s32 mUnk2F8;                // at 0x2F8
    s32 mUnk2FC;                // at 0x2FC
    s32 mUnk300;                // at 0x300
    s32 mUnk304;                // at 0x304
    f32 mUnk308;                // at 0x308
    s32 mUnk30C;                // at 0x30C
    f32 mUnk310[18];            // at 0x310
};

/**
 * @brief Tennis scene actor, vtable lbl_803C3998
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80218F9C runs the RP_DEBUG_STUB_2 constructor and then fills
 * the members below from lbl_804A4770 and lbl_804A47AC; the vector at 0xC and
 * at 0x3C is the same one, and the three 12-byte rows at 0x18, 0x24 and 0x30
 * are the block at lbl_804A47AC.
 */
class Unk803C3998 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C3998() {} // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20();   // at 0x20
    virtual void unk24();   // at 0x24
    virtual void unk28();   // at 0x28
    virtual void unk2C();   // at 0x2C

public:
    RPTnsSndObject* mpUnk04; // at 0x4
    u32 mUnk08;      // at 0x8
    nw4r::math::_VEC3 mVec0C;    // at 0xC
    nw4r::math::_VEC3 mRow18;    // at 0x18
    nw4r::math::_VEC3 mRow24;    // at 0x24
    nw4r::math::_VEC3 mRow30;    // at 0x30
    nw4r::math::_VEC3 mVec3C;    // at 0x3C
};

/**
 * @brief Small polymorphic object, vtable lbl_803C39C8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_802194F8 runs the RP_DEBUG_STUB_2 constructor and stores
 * this vtable; the only other slot is empty.
 */
class Unk803C39C8 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C39C8(); // at 0x8
};

/**
 * @brief Actor, vtable lbl_803C3C78
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_80219CD8 runs the RP_DEBUG_STUB_2 constructor, stores this
 * vtable, clears the pointer at 0x4 and sets the float at 0x8. The object at
 * 0x4 is the same sound object as Unk803C38F8's: 0x14 and 0x38 point at
 * subobjects whose word at 0x8 is a channel/state index. The class is 0xC
 * bytes: the derived classes (Unk803C3CA8, Unk803C3D08) place their own
 * members at 0xC and the constructor of Unk803C3CA8 writes them straight
 * after this one returns.
 */
class Unk803C3C78 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C3C78() {} // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20();   // at 0x20
    virtual void unk24();   // at 0x24
    virtual void unk28();   // at 0x28
    virtual void unk2C();   // at 0x2C

public:
    RPTnsSndObject* mpUnk04; // at 0x4
    f32 mUnk08;              // at 0x8
};

//! @}

#endif
