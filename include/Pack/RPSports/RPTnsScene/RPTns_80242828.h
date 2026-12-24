#ifndef RP_SPORTS_TNS_80242828_H
#define RP_SPORTS_TNS_80242828_H
#include <Pack/RPSports/RPTnsScene/RPTnsObjectPool.h>
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Holder of the tennis scene entries, vtable lbl_803C4C38
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor is fn_802424D8 in RPTns_80240138.cpp: it allocates 0x14 bytes,
 * stores this vtable, sets mNumObject to 4 and allocates the four entry
 * pointers at mpObjects.
 */
class Unk803C4C38 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4C38(); // at 0x8

public:
    void** mpObjects; // at 0x4
    s32 mNumObject;   // at 0x8
    void* mpList[2];  // at 0xC
};

/**
 * @brief Owner of the entries, vtable lbl_803C4C44
 *
 * TODO(fork): placeholder name; fn_802424D8 in RPTns_80240138.cpp constructs
 * it: it runs Unk8023F968's constructor, stores this vtable and keeps the
 * holder above at 0x8.
 */
class Unk803C4C44 : public Unk8023F968 {
public:
    virtual ~Unk803C4C44(); // at 0x8

public:
    void* mpHolder; // at 0x8
};

/**
 * @brief One tennis scene entry, vtable lbl_803C4C68
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It is
 * allocated with `::operator new(0x38)` by fn_802424D8 in RPTns_80240138.cpp,
 * which also fills the holder's entry array with four of them.
 */
class Unk803C4C68 : public Unk8023F968 {
public:
    Unk803C4C68();

    virtual ~Unk803C4C68(); // at 0x8
    virtual void v0();     // at 0xC
    virtual void v1();     // at 0x10

public:
    //! Layout object, its pane and its two text boxes (fn_80242A8C fills them,
    //! fn_80242C90 tests their 0x8 flag): the four are different types, so the
    //! array stays void*.
    void* mpObjs[4]; // at 0x8

    nw4r::math::VEC3 mUnk18; // at 0x18
    u32 mUnk24;             // at 0x24
    //! Bit 0 tested and cleared by fn_80242828; set to 4 by fn_80242A50
    u32 mFlags; // at 0x28
    RPTnsObjectPool<Unk803C4C68>* mpPool; // at 0x2C
    s32 mUnk30;    // at 0x30
    nw4r::math::VEC3* mpUnk34; // at 0x34
};

//! @}

#endif
