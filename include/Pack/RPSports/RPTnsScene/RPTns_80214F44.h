#ifndef RP_SPORTS_TNS_80214F44_H
#define RP_SPORTS_TNS_80214F44_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class Unk803C40A8;
class Unk803C4658;
class Unk803C4B30;
class Unk803C43E4;
class Unk803C46B0;
class Unk803C38C8;
class RPSysMessage;
struct RPTnsSndInfoHolder;

//! Sound object of one player, kept in the context's table at 0x18
class RPTnsSndObject;

/**
 * @brief Context object the tennis scene keeps at lbl_804BF768, vtable __vt__11Unk803C3870
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its constructor
 * is inlined into fn_80215000, which allocates 0x40 bytes for it and clears the word at
 * 0x10; its deleting destructor stores the vtable, tears down the sound archive and the
 * game resources and then runs RP_DEBUG_STUB_2's destructor with freeFlag 0, so it is
 * the class between the scene context object and RP_DEBUG_STUB_2.
 *
 * RPTnsScene keeps the one instance at 0x9C of its scene object and passes it to the
 * per-frame functions of RPTns_8021462C and RPTns_80214B64.
 */
class Unk803C3870 : public RP_DEBUG_STUB_2 {
public:
    Unk803C3870() : mUnk10(0) {}

    virtual ~Unk803C3870(); // at 0x8

    //! Objects of every player: fn_80215000 stores the Unk803C40A8 it builds
    //! here, and the units that walk it as an array of sound objects read its
    //! first table, `mppSndObject[player + 1]`
    Unk803C40A8* GetPlayerObjects() const { return (Unk803C40A8*)mppSndObject; }

public:
    f32 mUnk04;              // at 0x4
    s32 mUnk08;              // at 0x8
    s32 mUnk0C;              // at 0xC
    s32 mUnk10;              // at 0x10
    //! Scene node whose 0x18 is the tennis scene, read by RPTns_8024B0A4
    Unk803C4658* mpUnk14;    // at 0x14
    //! The sound objects of the scene, one per player from element 1 up: every
    //! reader indexes them as `[player + 1]` (fn_8021D2D0, RPTns_80244D94 and
    //! the widgets of RPTns_80235CD0), and RPTns_80233F68 tests the word at
    //! 0x30 of elements 1 to 4 for the players still in the match.
    // TODO(fork): the declared type is a placeholder for the Unk803C40A8 the
    // constructor stores; the readers that want that object's later tables go
    // through GetPlayerObjects() until they are all converted.
    RPTnsSndObject** mppSndObject; // at 0x18
    Unk803C43E4* mpUnk1C;    // at 0x1C
    //! State of the match
    Unk803C38C8* mpState;    // at 0x20
    //! Sound info holder the scene reads and updates
    RPTnsSndInfoHolder* mpInfoHolder; // at 0x24
    //! Menu widget the state changes drive (fn_80233168, fn_802330D0)
    Unk803C46B0* mpUnk28;    // at 0x28
    void* mpUnk2C;           // at 0x2C
    Unk803C4B30* mpUnk30;    // at 0x30
    RPSysMessage* mpMessage; // at 0x34
    void* mpUnk38;           // at 0x38
    void* mpUnk3C;           // at 0x3C
};

//! Context object of the tennis scene, created by fn_80215000
extern Unk803C3870* lbl_804BF768;

//! @}

#endif
