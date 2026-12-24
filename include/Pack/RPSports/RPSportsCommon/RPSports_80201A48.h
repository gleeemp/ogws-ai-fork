#ifndef RP_SPORTS_80201A48_H
#define RP_SPORTS_80201A48_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysMessage;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Game manager at lbl_804BF730, as seen by this unit
 *
 * TODO(fork): placeholder name and body. Other units declare their own views
 * of the same global (TrainingMenuMgr in RPSportsLytTrainingResult.cpp,
 * Unk8024E9F4Mgr in RPBsbBall.cpp); only the members this unit reads are
 * known here. RPBsbPIBbl.cpp reads the sound state at 0x6C as well.
 */
struct Unk80201A48Mgr {
    char unk00[0x54];        // at 0x0
    s32 mMode;               // at 0x54
    char unk58[0x60 - 0x58];  // at 0x58
    RPSysMessage* mpMessage; // at 0x60

    RPSysMessage* GetMessage() const {
        return mpMessage;
    }
    char unk64[0x6C - 0x64];  // at 0x64
    void* mpSoundState;      // at 0x6C
    char unk70[0x7C - 0x70];  // at 0x70
    void* mpAnmObj7C;        // at 0x7C
    char unk80[0x90 - 0x80];  // at 0x80
    void* mpUnk90;           // at 0x90
};

/**
 * @brief Mode object at lbl_804BF708, as seen by this unit
 *
 * TODO(fork): placeholder name; RPBow_80313028.cpp declares the same global
 * as Unk80313F60Mode with fields at 0x8 and 0xC.
 */
struct Unk80201A48Mode {
    char unk00[0xC]; // at 0x0
    u32 mCursor;     // at 0xC
    char unk10[0xAC - 0x10]; // at 0x10
    s32 mUnkAC;      // at 0xAC
};

/**
 * @brief Entry returned by fn_801F9390, as seen by this unit
 *
 * TODO(fork): placeholder name; RPSports_801F6EBC.cpp declares the entry as
 * Unk801F6EBC_Entry with a vtable and a value at 0x4.
 */
struct Unk80201A48Entry {
    char unk00[0x28]; // at 0x0
    u8 mUnk28;        // at 0x28
    u8 mUnk29;        // at 0x29
};

//! @}

#endif
