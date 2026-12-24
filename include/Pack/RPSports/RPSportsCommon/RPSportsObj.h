#ifndef RP_SPORTS_COMMON_SPORTS_OBJ_H
#define RP_SPORTS_COMMON_SPORTS_OBJ_H

#include <Pack/types_pack.h>

// Forward declarations
class RPSysMessage;
class RPUtlLytBase;
struct RPSysMenuKokeshiMgr;
struct UnkLytMenuFrame;

/**
 * @brief One entry of the player-select entry table (six entries, 0x90 bytes)
 */
struct RPSportsObjEntry {
    u8 mActive;               // at 0x0
    char unk1[0x4 - 0x1];     // at 0x1
    s32 mUnk4;                // at 0x4
    s32 mUnk8;                // at 0x8
    s32 mUnkC;                // at 0xC
    s32 mUnk10;               // at 0x10
    s32 mUnk14;               // at 0x14
};

/**
 * @brief Player-select entry selector held by the player select scene
 */
struct RPSportsObj {
    s32 mSel;       // at 0x0
    s32 mMode;      // at 0x4
    s32 mPrevSel;   // at 0x8
    s32 mState;     // at 0xC
    s32 mSubState;  // at 0x10
    s32 mUnk14;     // at 0x14
    s32 mPlayer;    // at 0x18
    s32 mChannel;   // at 0x1C

    RPSportsObjEntry* mpEntries;            // at 0x20
    RPSysMenuKokeshiMgr* mpKokeshiMgr;      // at 0x24
    RPSysMessage* mpMessage;                // at 0x28
    UnkLytMenuFrame* mpMenuFrame;           // at 0x2C
    // RPUtlLytFrameCursor (fn_801C9778/fn_801C9764 in RPUtlLytFrameCursor.cpp)
    RPUtlLytBase* mpUnk30;                  // at 0x30
    // Unk801CB3B8 layout animation object (fn_801CB3B8 in RPUtl_801C9E7C.cpp)
    RPUtlLytBase* mpUnk34;                  // at 0x34
    // RPSysLytPlayerSelect (fn_801DF0A4 and friends in RPSysLytPlayerSelect.cpp)
    RPUtlLytBase* mpPlayerSelect;           // at 0x38

    s32 GetRemoteSource();
    s32 GetSource();
    s32 IsMiiTaken(s32 item);
    void UpdateCursors();
};

#endif
