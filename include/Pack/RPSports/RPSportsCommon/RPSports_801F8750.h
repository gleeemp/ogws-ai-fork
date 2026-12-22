#ifndef RP_SPORTS_801F8750_H
#define RP_SPORTS_801F8750_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytTextBox;
class RPSysMessage;
class RPSysMiddleDB;
namespace nw4r {
namespace lyt {
class Pane;
}
}

//! @addtogroup rp_sports
//! @{

/**
 * @brief One record of cpuData.bin
 * @details The file holds 0x3C records of 0x28 bytes; each entry of
 * Unk801F8750DB points at one of them.
 * TODO(fork): placeholder name and members; no symbol names the record.
 */
struct Unk801F8750CpuData {
    u32 mUnk00;             // at 0x0
    s32 mUnk04;             // at 0x4
    u32 mUnk08;             // at 0x8
    u32 mUnk0C;             // at 0xC
    u32 mUnk10;             // at 0x10
    char unk14[0x20 - 0x14]; // at 0x14
    u32 mUnk20;             // at 0x20
    u32 mUnk24;             // at 0x24
};

/**
 * @brief One entry of the CPU data array: a record and its index
 * @details The index is the message index fn_801F8D70 looks up.
 */
struct Unk801F8750Entry {
    Unk801F8750CpuData* mpData; // at 0x0
    u32 mIndex;                // at 0x4
};

/**
 * @brief CPU data manager
 * @details Holds cpuData.bin, the 0x3C-entry array built from it, and the
 * Mii database the entries are looked up in.
 */
struct Unk801F8750DB {
    Unk801F8750CpuData* mpFile;  // at 0x0
    Unk801F8750Entry* mpEntries; // at 0x4
    RPSysMiddleDB* mpMiddleDB;   // at 0x8
};

/**
 * @brief Layout object driven by this unit
 * TODO(fork): placeholder name; no symbol names the class.
 */
struct Unk801F8750Lyt {
    RPSysMessage* mpMessage;       // at 0x0
    RPSysLayout* mpLayout;         // at 0x4
    RPSysLytAnmObj* mpAnmObj;      // at 0x8
    nw4r::lyt::Pane* mpPane;       // at 0xC
    RPSysLytTextBox* mpTextBox[4]; // at 0x10
    u32 mIsPlaying;               // at 0x20
    s32 mStreamCountdown;         // at 0x24
    u32 mStreamSoundId;           // at 0x28
};

//! @}

#endif
