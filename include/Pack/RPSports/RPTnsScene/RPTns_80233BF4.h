#ifndef RP_SPORTS_TNS_80233BF4_H
#define RP_SPORTS_TNS_80233BF4_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Tennis message nodes whose deleting destructors this unit emits,
 *        by the address of their vtable
 *
 * TODO(fork): placeholder names; nothing in the binary names the classes.
 * Each vtable (lbl_803C4710, lbl_803C4700, lbl_803C46F0, lbl_803C46E0 and
 * lbl_803C46D0, in RPTns_80235CD0's data) holds this unit's deleting
 * destructor at 0x8 and one further virtual at 0xC (fn_80233BF4,
 * fn_80233AA0, fn_802339B4, fn_802338A4 and fn_80233738 respectively), and
 * fn_80234488 stores those vtables on the sub-objects at +0x4..+0x14 of the
 * 0x18-byte allocation it builds. They are the sibling nodes of the ones
 * RPTns_80234488.h declares, so they derive from Unk803C46C0 the same way;
 * the base's inline empty destructor is the second null check retail shows
 * around the RP_DEBUG_STUB_2 destructor call.
 */
class Unk803C4710 : public Unk803C46C0 {
public:
    virtual ~Unk803C4710(); // at 0x8
    virtual void unk0C();   // at 0xC
};

class Unk803C4700 : public Unk803C46C0 {
public:
    virtual ~Unk803C4700(); // at 0x8
    virtual void unk0C();   // at 0xC
};

class Unk803C46F0 : public Unk803C46C0 {
public:
    virtual ~Unk803C46F0(); // at 0x8
    virtual void unk0C();   // at 0xC
};

class Unk803C46E0 : public Unk803C46C0 {
public:
    virtual ~Unk803C46E0(); // at 0x8
    virtual void unk0C();   // at 0xC
};

class Unk803C46D0 : public Unk803C46C0 {
public:
    virtual ~Unk803C46D0(); // at 0x8
    virtual void unk0C();   // at 0xC
};

/**
 * @brief Object the scene context holds at 0x30, as fn_80233BF4 sees it
 *
 * TODO(fork): placeholder; fn_80233BF4 passes the pointer at 0xC to
 * fn_80240074. RPTns_80232118 reads its words at 0x1C and 0x20, and
 * RPTns_802385EC passes the pointers at 0x8, 0x1C and 0x20 to fn_80240074,
 * fn_80246F80 and fn_80247450.
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
struct Unk80233BF4Sub {
    char unk00[0x8 - 0x0]; // at 0x0
    void* mpUnk08;         // at 0x8
    void* mpUnk0C;         // at 0xC
    char unk10[0x1C - 0x10]; // at 0x10
    void* mpUnk1C;         // at 0x1C
    void* mpUnk20;         // at 0x20
};

//! @}

#endif
