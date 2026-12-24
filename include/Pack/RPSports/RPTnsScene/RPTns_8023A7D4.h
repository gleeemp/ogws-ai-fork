#ifndef RP_TNS_SCENE_8023A7D4_H
#define RP_TNS_SCENE_8023A7D4_H
#include <Pack/RPSports/RPTnsScene/RPTnsObjectPool.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118_inline.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class RPGrpModel;
class Unk803C494C;
namespace EGG {
struct ResTIMG;
}

/**
 * @brief Model holder the trail objects point at
 *
 * TODO(fork): placeholder name and layout; the object is the 0x44-byte one
 * fn_801BE444 constructs, and only the pointer to its model is known.
 */
class Unk801BE444 {
public:
    char unk00[0x4 - 0x0]; // at 0x0
    RPGrpModel* mpModel;  // at 0x4 (fabricated)
    nw4r::math::VEC3 mVec08; // at 0x8
    nw4r::math::MTX33 mMtx14; // at 0x14
    char unk38[0x44 - 0x38]; // at 0x38
};

// The pool's node lists, declared in RPTns_8023A484.h.

/**
 * @brief Entry the draw path of RPTns_8023A484 hands out, vtable lbl_803C4990
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * constructor (fn_8023B9E8, defined in the unit of this header) clears the
 * member at 0x4, and RPTns_8023A484 allocates each of the 0xA4-byte entries
 * with it and then points that member back at the pool's owner, hence the type
 * below. The members are the offsets this unit's functions use: the
 * word at 0x8 is the state the draw functions test against 1, the position at
 * 0x14 and the velocity at 0x20 feed the transform at 0x2C, and the 18 floats
 * from 0x5C on are the block the constructor clears.
 */
class Unk803C4990 : public RP_DEBUG_STUB_2 {
public:
    //! Gets the value at mUnk0C
    f32 GetUnk0C() const {
        return mUnk0C;
    }

    Unk803C4990();
    virtual ~Unk803C4990(); // at 0x8

public:
    Unk803C494C* mpOwner;     // at 0x4 (the object owning the pool)
    s32 mState;               // at 0x8
    f32 mUnk0C;               // at 0xC
    f32 mUnk10;               // at 0x10
    nw4r::math::_VEC3 mPos;   // at 0x14
    nw4r::math::_VEC3 mVel;   // at 0x20
    nw4r::math::MTX33 mUnk2C; // at 0x2C
    nw4r::math::_VEC3 mUnk50; // at 0x50
    f32 mUnk5C[18];           // at 0x5C
};

/**
 * @brief Tennis scene object with the trail buffer, vtable lbl_803C49A0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_8023BCD0, which runs the Unk803C38F8 constructor and then
 * stores this vtable, and its destructor fn_8023BD18. The slots it overrides
 * are the ones whose function lives in this unit; the rest come from
 * Unk803C38F8. The pointer at 0x358 is the 0xD70-byte buffer the constructor
 * allocates and fn_8023BBDC/fn_8023BBE8 copy the first 0x35C bytes of the
 * object through, so the object is 0x35C bytes long.
 */
class Unk803C49A0 : public Unk803C38F8 {
public:
    virtual ~Unk803C49A0(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk14();   // at 0x14
    virtual void unk1C();   // at 0x1C
    virtual void unk28(RPTnsSndEntry* pEntry); // at 0x28
    virtual void unk2C();   // at 0x2C
    virtual void unk30();   // at 0x30
    virtual void unk3C(RPTnsSndEntry* pEntry);   // at 0x3C
    virtual void unk48();   // at 0x48
    virtual int unk50(f32* pX); // at 0x50

public:
    u8* mpBuffer; // at 0x358
};

/**
 * @brief Resource object of one trail type, vtable lbl_803C49F8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_8023C65C, which runs the Unk803C4668 constructor and picks
 * the value at 0xC from the type it is given; RPTns_80232118 allocates one per
 * trail type. The pointer at 0x8 is the 0x44-byte model fn_801BE444 builds and
 * fn_8023C4C8 fills, the word at 0x10 is the type it stores, and the slots
 * 0x1C and 0x24 drop the model through fn_801BE340 and fn_801BE348.
 */
class Unk803C49F8 : public Unk803C4668 {
public:
    /**
     * @brief Constructor
     *
     * @param type Kind of model, sets the scale
     */
    Unk803C49F8(int type);

    virtual ~Unk803C49F8(); // at 0x8
    virtual void unk10();   // at 0x10
    virtual void unk1C();   // at 0x1C
    virtual void unk24();   // at 0x24
    virtual void unk34(Unk8023C1C8Target* pTarget, s32 flag); // at 0x34

public:
    Unk801BE444* mpModel; // at 0x8
    f32 mUnk0C;           // at 0xC
    s32 mType;            // at 0x10
};

/**
 * @brief Pool object RPTns_8023A484 fills, vtable __vt__11Unk803C4940
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * destructor fn_8023BA78 is emitted by this unit, and RPTns_8023A484
 * constructs it with the RP_DEBUG_STUB_2 constructor and a stored vtable, so
 * the class adds no virtual of its own. The constructor is the inlined one of
 * RPTns_8023A484.h: it allocates the entries and the two node lists.
 */
class Unk803C4940 : public RP_DEBUG_STUB_2, public RPTnsObjectPoolBase<Unk803C4990> {
public:
    Unk803C4940();

public:
    virtual ~Unk803C4940(); // at 0x8
};

/**
 * @brief Object that owns the pool of Unk803C4940, vtable __vt__11Unk803C494C
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_8023A484 and its destructor fn_8023BAD0, both emitted
 * around the Unk803C4668 base. The members fill its 0x1C-byte allocation: the
 * pool at 0x8, the display list at 0xC and its size at 0x10, the texture at
 * 0x14 (fn_8023A444 loads bti/block.bti into it and fn_802392B8 draws it) and
 * the word at 0x18 (fn_802396C8 and fn_8023A174 clear it).
 */
class Unk803C494C : public Unk803C4668 {
public:
    /**
     * @brief Constructor
     */
    Unk803C494C();

    virtual ~Unk803C494C(); // at 0x8

public:
    Unk803C4940* mpMgr;   // at 0x8
    void* mpDisplayList;  // at 0xC
    u32 mDisplayListSize; // at 0x10
    EGG::ResTIMG* mpTex;  // at 0x14
    u32 mUnk18;           // at 0x18
};

//! @}

#endif
