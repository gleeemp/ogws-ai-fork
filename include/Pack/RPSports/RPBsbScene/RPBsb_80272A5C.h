#ifndef RP_SPORTS_BSB_80272A5C_H
#define RP_SPORTS_BSB_80272A5C_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysMessage;
class RPBsbGameTextEntry;

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * RPBsbGameTextLayout
 *
 ******************************************************************************/

/**
 * @brief Layout wrapper the game text keeps at lbl_804BF818 (0x5C bytes)
 *
 * The 0x2C-byte base is RPUtlLyt (RPUtlLyt.cpp): vtable, animation object,
 * layout, accessor, animation entries and pane array. fn_801C46AC builds that
 * base and fn_80274414 replaces the vtable with lbl_803C65C0; the members from
 * 0x2C are the ones this unit's functions read and write (the message at 0x2C,
 * ten text entries at 0x30 and the word at 0x58 its constructor clears).
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbGameTextLayout {
public:
    void* mpVTable;         // at 0x0
    char unk04[0x18 - 0x04]; // at 0x4
    RPSysLayout* mpLayout;  // at 0x18
    void* mpAnmEntries;     // at 0x1C
    s32 mNumAnmEntries;     // at 0x20
    void** mppPanes;        // at 0x24
    s32 mNumPanes;          // at 0x28
    RPSysMessage* mpMessage; // at 0x2C

    //! Text entries used by fn_802739E0 and fn_80273DBC
    RPBsbGameTextEntry* mpEntries[10]; // at 0x30
    s32 mUnk58;                 // at 0x58
};

/******************************************************************************
 *
 * Unk803C65C0
 *
 ******************************************************************************/

/**
 * @brief Virtual view of RPBsbGameTextLayout for the units that dispatch
 * through its slots
 *
 * The twelve words of lbl_803C65C0 give the nine slots below; RPBsb_8027A510.cpp
 * calls 0x10 (hide), 0x14 (show) and 0x24 on the object, and RPBsb_80272A5C.cpp
 * calls 0x08 with the free flag. RPBsbGameTextLayout keeps the same object as
 * data (RPBsb_80272A5C.cpp stores lbl_803C65C0 into its word at 0x0 by hand),
 * so the slots are named by offset as open work.
 *
 * TODO(fork): placeholder name, taken from the table the slots come from.
 */
class Unk803C65C0 {
public:
    virtual void unk08(int freeFlag); // at 0x08
    virtual void unk0C();             // at 0x0C
    virtual void unk10();             // at 0x10
    virtual void unk14();             // at 0x14
    virtual void unk18();             // at 0x18
    virtual void unk1C();             // at 0x1C
    virtual void unk20();             // at 0x20
    virtual void unk24();             // at 0x24
    virtual void unk28();             // at 0x28
};

/******************************************************************************
 *
 * RPBsbAnmEntry
 *
 ******************************************************************************/

/**
 * @brief Animation entry returned by fn_801C4538 (0x14 bytes)
 *
 * TODO(fork): RPUtlLyt.cpp declares the same object as RPUtlLytEntry; this is
 * the view this unit needs (the animation object at 0x4).
 */
struct RPBsbAnmEntry {
    void* mpVTable;          // at 0x0
    RPSysLytAnmObj* mpAnmObj; // at 0x4
    void* mpLayout;          // at 0x8
    void* mpData;            // at 0xC
    s32 mCount;              // at 0x10
};

/******************************************************************************
 *
 * RPBsbGameTextEntry
 *
 ******************************************************************************/

/**
 * @brief One of the ten text entries at RPBsbGameTextLayout+0x30
 *
 * The entry's vtable is the one behind the layout: fn_80273DBC calls slot
 * 0x24 and fn_802739E0 slot 0x14, then stores the message argument at 0x60,
 * the animation object at 0x64 and the byte flag at 0x1C.
 *
 * TODO(fork): placeholder name; the slots are named by offset as open work.
 */
class RPBsbGameTextEntry {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x1C - 0x04]; // at 0x4
    u8 mUnk1C;              // at 0x1C
    char unk1D[0x60 - 0x1D]; // at 0x1D
    void* mpUnk60;          // at 0x60
    void* mpUnk64;          // at 0x64
};

/******************************************************************************
 *
 * RPBsbGameTextMsgArg
 *
 ******************************************************************************/

/**
 * @brief Message argument taken by fn_80273B90 and fn_802739E0
 *
 * unk4 selects the font colour (0, 2, 4, 6, 8), unk8/unkC are the message
 * group and index, and unk18 picks the pane position branch.
 *
 * TODO(fork): placeholder name; the owner of the struct is another unit.
 */
struct RPBsbGameTextMsgArg {
    char unk00[0x4]; // at 0x0
    s32 unk4;        // at 0x4
    u32 unk8;        // at 0x8
    u32 unkC;        // at 0xC
    char unk10[0x18 - 0x10]; // at 0x10
    u8 unk18;       // at 0x18
};

/******************************************************************************
 *
 * RPBsbState
 *
 ******************************************************************************/

/**
 * @brief State object constructed by fn_80274B54 (0x24 bytes, vtable lbl_803C6630)
 *
 * The first 0x14 bytes are the object base (vtable, previous/next link, key and
 * state); the members from 0x14 are the ones the unit drives: the channel or
 * state word at 0x14, the mode at 0x18, the frame at 0x1C and the request at
 * 0x20. fn_80274A24 and fn_80274A58 test the request against lbl_804BE380
 * (10) and forward the channel.
 *
 * TODO(fork): placeholder name; the class is a data view (RPBsbStateVt is the
 * virtual view of the same object), as RPGolPowerBar.cpp keeps separate views
 * for its object and its screen.
 */
struct RPBsbState {
    void* mpVTable; // at 0x0
    char unk04[0x14 - 0x04]; // at 0x4
    union {
        s32 mUnk14; // at 0x14
        void* mp14; // at 0x14
    };
    s32 mMode;    // at 0x18
    f32 mFrame;   // at 0x1C
    s32 mRequest; // at 0x20
};

/**
 * @brief Virtual view of RPBsbState for its virtual call site (fn_80274A74)
 *
 * The eight slots are the entries of lbl_803C6630, named by offset as open
 * work; slot 0x14 takes the argument fn_80274A74 passes.
 *
 * TODO(fork): placeholder name.
 */
class RPBsbStateVt {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(s32 arg); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x20 - 0x04]; // at 0x4
    s32 mRequest;           // at 0x20
};

/******************************************************************************
 *
 * RPBsbTimerState
 *
 ******************************************************************************/

/**
 * @brief Timed state object whose vtable is lbl_803C6680 (0x2C bytes)
 *
 * Its reset (fn_80274C74, slot 0x14) clears 0x14/0x1C and reloads the timer
 * at 0x20; its update (fn_80274BA8, slot 0x18) advances the timer to the
 * limit at 0x24 and dispatches through the object at 0x28 with the index at
 * 0x1C. The eight slots are the entries of lbl_803C6680, named by offset as
 * open work.
 *
 * TODO(fork): placeholder name.
 */
class RPBsbTimerState {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x14 - 0x04]; // at 0x4
    s32 mState;             // at 0x14
    s32 mMode;              // at 0x18
    void* mpIndex;          // at 0x1C
    f32 mTimer;             // at 0x20
    f32 mLimit;             // at 0x24
    void* mpDispatch;       // at 0x28
};

/******************************************************************************
 *
 * RPBsbLytState
 *
 ******************************************************************************/

/**
 * @brief State object whose vtable is lbl_803C65F0
 *
 * Its slot at 0x14 (fn_802745B8) clears the word at 0x14 and reloads the float
 * at 0x18.
 *
 * TODO(fork): placeholder name; only the members fn_802745B8 touches.
 */
struct RPBsbLytState {
    void* mpVTable; // at 0x0
    char unk04[0x14 - 0x04]; // at 0x4
    s32 mUnk14;             // at 0x14
    f32 mUnk18;             // at 0x18
};

/******************************************************************************
 *
 * RPBsbSoundValue
 *
 ******************************************************************************/

/**
 * @brief Object reached at 0x0 of RPBsbSoundValueHolder
 *
 * fn_802734E0 and fn_80273638 call its slot at 0x38 with the clamped value and a
 * zero mode and use the returned value.
 *
 * TODO(fork): placeholder name; the thirteen slots are named by offset.
 */
class RPBsbSoundValue {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual f32 unk38(f32 value, s32 arg); // at 0x38
};

/**
 * @brief Holder of the sound value object above
 *
 * TODO(fork): placeholder name; the first word of the object unk5C/unk7C
 * return.
 */
struct RPBsbSoundValueHolder {
    RPBsbSoundValue* mpValue; // at 0x0
};

/******************************************************************************
 *
 * RPBsbTimer
 *
 ******************************************************************************/

/**
 * @brief One 8-byte entry of the array at RPBsbTimer+0x24
 *
 * fn_80273290 clears each entry's members; the array holds one entry, from
 * 0x24 to 0x2C.
 *
 * TODO(fork): placeholder name; the entry's meaning is open.
 */
struct RPBsbTimerEntry {
    u32 mUnk00;           // at 0x0
    u8 mUnk04;            // at 0x4
    u8 mUnk05;            // at 0x5
    u8 mUnk06;            // at 0x6
    char unk07[0x8 - 0x7]; // at 0x7
};

/**
 * @brief Object fn_80273290 initializes and fn_802731B4 updates (0x2C bytes)
 *
 * fn_80273290 clears 0x0/0x4/0x8/0xC/0x10/0x14, stores a float at 0x18, clears
 * 0x1C, the three bytes at 0x20 and the entry array from 0x24 to 0x2C.
 * fn_802731B4 writes the computed input value to the float at 0x18;
 * fn_8027A3C4 (RPBsb_80278CC0.cpp) reads the pads and fills 0x10, 0x14, 0x20,
 * 0x21, 0x22, 0x28, 0x29 and 0x2A.
 *
 * TODO(fork): placeholder name; RPBsb_8027A510.cpp keeps it as its
 * Unk8027A510List.
 */
struct RPBsbTimer {
    void* mpUnk00;          // at 0x0
    void* mpUnk04;          // at 0x4
    void* mpUnk08;          // at 0x8
    void* mpUnk0C;          // at 0xC
    s32 mUnk10;             // at 0x10 (the game mode the scene factory switches on)
    s32 mUnk14;             // at 0x14
    f32 mValue;             // at 0x18
    s32 mUnk1C;             // at 0x1C
    u8 mUnk20;              // at 0x20
    u8 mUnk21;              // at 0x21
    u8 mUnk22;              // at 0x22
    char unk23[0x24 - 0x23]; // at 0x23
    union {
        RPBsbTimerEntry mEntries[1]; // at 0x24
        struct {
            u32 mUnk24;             // at 0x24
            u8 mUnk28;              // at 0x28
            u8 mUnk29;              // at 0x29
            u8 mUnk2A;              // at 0x2A
            char unk2B[0x2C - 0x2B]; // at 0x2B
        };
    };
};

/**
 * @brief Input state lbl_804BF708 holds for the whole game session
 *
 * The word at 0x8 is the state of the session (0 and 1 are the ordinary
 * states, 2 the one scenes set up differently) and the word at 0xC the mode
 * the scenes switch on.
 */
struct RPBsbInputMode {
    char unk00[0x8]; // at 0x0
    s32 mMode;       // at 0x8
    s32 mUnk0C;      // at 0xC
};

//! @}

#endif
