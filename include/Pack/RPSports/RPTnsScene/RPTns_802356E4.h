#ifndef RP_SPORTS_TNS_802356E4_H
#define RP_SPORTS_TNS_802356E4_H
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class Unk80227C3C;

// fabricated: the objects below are unnamed in the binary. Each sits at
// the offset RPTns_802356E4.cpp reads it from, and the comment names the call
// that proves it.

/**
 * @brief One entry of the manager's event table (fabricated name)
 *
 * The ids the game asserts on are appended once and counted: fn_80234160 sets
 * the value to 1 when it appends an entry, fn_80234204 decrements the value and
 * drops it at 0, and fn_802341BC appends a value-less entry.
 */
struct Unk802356E4Event {
    s32 mId;    // at 0x0
    s32 mValue; // at 0x4
};

/**
 * @brief One state of the manager's state table (fabricated name and body)
 *
 * TODO(fork): nothing in the binary names the class. The manager keeps 29 of
 * them from 0x4 up, one per state the match can be in, and the current one at
 * 0x78; fn_802342C4 selects the first state of each mode (indexes 0, 0xE, 0x13
 * and 0x18) and fn_80234280 dispatches the slot at 0xC of the selected one.
 * The class's destructor takes the two vtable slots at 0x0 and 0x4, so the
 * first one it declares sits at 0x8 and 0xC is the one the match updates.
 */
class Unk802356E4State {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
};

/**
 * @brief Score record of the running match (fabricated name)
 *
 * The state updates pass the two flag words to the score displays, switch
 * state when the kind is 3 and turn the two values into milliseconds.
 */
struct Unk802356E4Record {
    char unk00[0x4 - 0x0];   // at 0x0
    s32 mKind;               // at 0x4
    char unk08[0x38 - 0x8];  // at 0x8
    u32 mUnk38;              // at 0x38
    char unk3C[0x44 - 0x3C]; // at 0x3C
    u32 mUnk44;              // at 0x44
    f32 mUnk48;              // at 0x48
    char unk4C[0x50 - 0x4C]; // at 0x4C
    f32 mUnk50;              // at 0x50
};

/**
 * @brief Scene manager the context holds at 0x24 (the global lbl_804BF768)
 *
 * @details The event ids the update functions ask about (fn_802341BC,
 * fn_80234204, fn_80234160, fn_80234128, fn_80234130) are read from it, and
 * the record it points to at 0x184 holds the numbers the unit displays.
 */
class Unk802356E4Mgr {
public:
    //! Gets the record at 0x180
    Unk802356E4Record* GetUnk180() const {
        return mpUnk180;
    }

    //! Gets the record at 0x184
    Unk802356E4Record* GetUnk184() const {
        return mpUnk184;
    }

    char unk000[0x4 - 0x0]; // at 0x0
    //! The states of the match, 29 of them up to the field at 0x78
    Unk802356E4State* mppState[0x1D]; // at 0x4
    //! State the match runs, the one fn_80234280 dispatches
    Unk802356E4State* mpState; // at 0x78
    s32 mStateIndex;           // at 0x7C
    //! State fn_80234280 switches to, negative while none is pending
    s32 mNextStateIndex; // at 0x80
    //! The 30 ids the lookups of this unit scan, up to the record at 0x178
    Unk802356E4Event mEvent[30]; // at 0x84
    Unk802356E4Event* mpEventEnd; // at 0x174, one past the last used entry
    //! Tennis scene state, allocated 0xB4 bytes and built by fn_80228164
    Unk80227C3C* mpScene;     // at 0x178
    char unk17C[0x180 - 0x17C]; // at 0x17C
    Unk802356E4Record* mpUnk180; // at 0x180
    Unk802356E4Record* mpUnk184; // at 0x184
    void* mpUnk188; // at 0x188
    //! Objects fn_802342C4 switches per variant and enters through fn_80216E14
    void* mpUnk18C[5];  // at 0x18C
    void* mpUnk1A0;     // at 0x1A0
};

/**
 * @brief Scene state at lbl_804BF770
 *
 * TODO(fork): placeholder name; RPTns_80232118.cpp keeps the same global as
 * Unk804BF770 with the bloom name at 0x20. A non-zero word at 0x1C is the state
 * that picks the pause/menu events; fn_80235960 and fn_80235BAC test it.
 * fn_80233EE8 starts its pad scan at the word at 0x24 and walks channels
 * down from it, so that word is a channel count. The word at 0x8 selects the
 * pause/menu event in fn_80237944 and fn_80237A28.
 */
class Unk802356E4At770 {
public:
    char unk00[0x8 - 0x0];  // at 0x0
    s32 mUnk8;              // at 0x8 (the mode whose value picks the slot count in fn_8022D0EC)
    s32 mUnk0C;             // at 0xC (the last index RPTns_80227C3C advances up to)
    char unk10[0x18 - 0x10]; // at 0x10
    s32 mUnk18;             // at 0x18 (index of the variant fn_802342C4 enters)
    s32 mUnk1C;             // at 0x1C
    s32 mUnk20;             // at 0x20
    s32 mUnk24;             // at 0x24
};

//! @}

#endif
