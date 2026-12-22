#ifndef RP_TNS_SCENE_8023E50C_H
#define RP_TNS_SCENE_8023E50C_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118_inline.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

// The manager's objects and node lists, declared in RPTns_8023D650.h.
class Unk8023D650Item;
class Unk8023D650List;

/**
 * @brief Three rows of a 3x3 matrix, as the copies in this unit move them
 *
 * The target copies the 0x24-byte block one 12-byte row at a time (a pair of
 * words and a single), which is what an array of three 12-byte elements
 * compiles to. nw4r::math::MTX33 is one 9-word union and copies flat.
 */
struct Unk8023E50CMtx {
    f32 a[3]; // at 0x0
    f32 b[3]; // at 0xC
    f32 c[3]; // at 0x18
};

/**
 * @brief Message holder at lbl_804BF768, as this unit sees it
 *
 * TODO(fork): placeholder; the sound context chain of the tennis scene. Only
 * the pointer at 0x1C is read here. fn_80233BF4 reads the pointers at 0x14
 * and 0x18 through a local, the one at 0x24 by reloading the global, and
 * the object at 0x30. RPTns_802385EC reads the word at 0x10 (set to 1 once
 * the match has finished) and the pointer at 0x28 as well.
 */
struct Unk804BF768 {
    char unk00[0x10 - 0x0];  // at 0x0
    s32 mUnk10;              // at 0x10
    void* mpUnk14;           // at 0x14
    void* mpUnk18;           // at 0x18
    void* mpUnk1C;           // at 0x1C
    char unk20[0x24 - 0x20]; // at 0x20
    void* mpUnk24;           // at 0x24
    void* mpUnk28;           // at 0x28
    void* mpUnk2C;           // at 0x2C, reset by fn_801C7CA0
    void* mpUnk30;           // at 0x30
};

/**
 * @brief Object at 0x60 of Unk803C4AC0, as this unit sees it
 *
 * TODO(fork): placeholder; fn_8023EC78 stores the object fn_8022C5C0 returns
 * here and fn_8023EA2C reads a position at 0x8 of it. Nothing in the binary
 * names its class.
 */
struct Unk8023E50CTarget {
    char unk00[0x8];       // at 0x0
    nw4r::math::_VEC3 mPos; // at 0x8
};

/**
 * @brief Tennis scene actor, vtable lbl_803C4AC0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8023EE84 runs the Unk803C42A8 constructor and stores this
 * vtable, so it derives from it. RPTns_802281FC allocates it with
 * operator new(0xA4), which is exactly the layout below. The vtable gives the
 * slots: the destructor at 0x8, then unk0C (fn_8023EDE0), unk10 (fn_8023EC68),
 * unk14 (fn_8023EC78), unk18 (fn_8023EC6C), unk1C (fn_8023EA2C) and unk20
 * (fn_8023E934).
 */
class Unk803C4AC0 : public Unk803C42A8 {
public:
    virtual ~Unk803C4AC0(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx,
                       f32* pAngle); // at 0x20

public:
    Unk8023E50CTarget* mpTarget; // at 0x60
    nw4r::math::MTX33 mBasis;     // at 0x64
    f32 mUnk88;                  // at 0x88
    f32 mUnk8C;                  // at 0x8C
    f32 mUnk90;                  // at 0x90
    f32 mUnk94;                  // at 0x94
    f32 mUnk98;                  // at 0x98
    f32 mUnk9C;                  // at 0x9C
    f32 mUnkA0;                  // at 0xA0
};

/**
 * @brief Object holding ten objects and two node lists, vtable lbl_803C4A40
 *
 * TODO(fork): placeholder name; the vtable has one slot, the destructor.
 * RPTns_8023D650 builds the object: it fills the ten objects at 0x4 with
 * fn_8023E038 and the two node lists at 0xC with fn_8023D874, then calls
 * fn_8023D778; its constructor is defined in RPTns_8023D650.h.
 */
class Unk803C4A40 : public RP_DEBUG_STUB_2 {
public:
    Unk803C4A40();

public:
    virtual ~Unk803C4A40(); // at 0x8

    Unk8023D650Item** mpObject;     // at 0x4 (ten objects)
    s32 mNumObject;                 // at 0x8 (ten)
    Unk8023D650List* mpNodeList[2]; // at 0xC
};

/**
 * @brief Tennis scene object, vtable lbl_803C4A4C
 *
 * TODO(fork): placeholder name; the vtable has fifteen slots and only the
 * destructor is in this unit. RPTns_8023D650 builds the object, whose base
 * constructor fn_80232A34 is Unk803C4668's, hence the base above; it stores the
 * manager it builds at 0x8.
 */
class Unk803C4A4C : public Unk803C4668 {
public:
    virtual ~Unk803C4A4C(); // at 0x8

    Unk803C4A40* mpManager; // at 0x8
};

/**
 * @brief The vptr of Unk803C4A4C, carried as data
 *
 * TODO(fork): the object's class has no constructor symbol in the binary (its
 * base's is fn_80232A34, another unit's free function), so a real constructor
 * cannot store its vtable; RPTns_8023D650 writes the word at 0x0 through this
 * view instead, as the header of RPTns_8022C4A4 does for its Unk803C4438.
 */
class Unk803C4A4CData {
public:
    void** mpVtbl; // at 0x0 (lbl_803C4A4C)
};

//! @}

#endif
