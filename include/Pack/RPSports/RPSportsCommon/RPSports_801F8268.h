#ifndef RP_SPORTS_801F8268_H
#define RP_SPORTS_801F8268_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSportsPlayerData;
class RPSysKokeshiIcon;
class RPSysPlayer;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Player entry held in the arrays built by fn_801F704C
 * @details The entry is 0x3C bytes (the element size fn_801F704C passes to
 * __construct_new_array, with fn_801F86C4 as constructor and fn_801F8684 as
 * destructor). Its vtable is lbl_803C2E40: the deleting destructor at 0x8,
 * fn_801F8558 at 0xC, fn_801F8540 at 0x10 and a null slot at 0x14. The sport
 * at 0x4 is passed as RPSportsPlayerData::ESport, the player at 0x8 is set
 * by fn_801F7558 (which also stores the index at 0x10 and the data copies at
 * 0x18/0x1C), and the icon at 0xC is the RPSysKokeshiIcon fn_801F8558
 * creates.
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 * Modelled as a struct view with an explicit vtable pointer because the
 * constructor and destructor are the extern "C" fn_801F86C4/fn_801F8684
 * callbacks __construct_new_array is given, not named C++ symbols.
 */
struct Unk801F8268 {
    void* mpVTable;                    // at 0x0
    s32 mSport;                        // at 0x4
    RPSysPlayer* mpPlayer;             // at 0x8
    RPSysKokeshiIcon* mpIcon;          // at 0xC
    s32 mIndex;                        // at 0x10
    u32 mUnk14;                        // at 0x14
    RPSportsPlayerData* mpData;        // at 0x18
    RPSportsPlayerData* mpDefaultData; // at 0x1C
    u8* mpUnk20;                       // at 0x20
    u32 mUnk24;                        // at 0x24
    u8 mUnk28;                         // at 0x28
    u8 mUnk29;                         // at 0x29
    u8 mUnk2A[0x39 - 0x2A];            // at 0x2A
    u8 mUnk39;                         // at 0x39
    u8 mUnk3A;                         // at 0x3A
    char unk3B[0x3C - 0x3B];           // at 0x3B
};

//! @}

#endif
