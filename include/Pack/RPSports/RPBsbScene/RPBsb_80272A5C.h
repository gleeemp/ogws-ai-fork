#ifndef RP_SPORTS_BSB_80272A5C_H
#define RP_SPORTS_BSB_80272A5C_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysMessage;

//! @addtogroup rp_bsb
//! @{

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
 * RPBsbTimer
 *
 ******************************************************************************/

/**
 * @brief Settings of one of the two players (0x8 bytes)
 *
 * TODO(fork): placeholder name; the word at 0x0 is only cleared.
 */
struct RPBsbTimerEntry {
    RPBsbTimerEntry() : mUnk00(0), mUnk04(0), mUnk05(0), mUnk06(0) {}

    u32 mUnk00; // at 0x0
    u8 mUnk04;  // at 0x4 (from fn_801F8470)
    u8 mUnk05;  // at 0x5 (from fn_801F8494)
    u8 mUnk06;  // at 0x6 (nonzero when the player is missing)
};

/**
 * @brief Setup of the scene the game modes are built from (0x2C bytes)
 *
 * fn_802731B4 writes the computed input value to the float at 0x18;
 * fn_8027A3C4 (RPBsb_80278CC0.cpp) reads the pads and fills 0x10, 0x14 and the
 * players' settings.
 *
 * TODO(fork): placeholder name; RPBsb_8027A510.cpp keeps it as its
 * Unk8027A510List.
 */
class RPBsbTimer {
public:
    RPBsbTimer();

    void* mpUnk00;               // at 0x0
    void* mpUnk04;               // at 0x4
    void* mpUnk08;               // at 0x8
    void* mpUnk0C;               // at 0xC
    s32 mUnk10;                  // at 0x10 (the game mode the scene factory switches on)
    s32 mUnk14;                  // at 0x14
    f32 mValue;                  // at 0x18
    RPBsbTimerEntry mEntries[2]; // at 0x1C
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
