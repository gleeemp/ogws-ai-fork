#ifndef RP_SPORTS_LYT_PLAYER_SELECT_H
#define RP_SPORTS_LYT_PLAYER_SELECT_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLayout.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

// Forward declarations
class RPMenuFrame;
class RPCPadCursor;
class RPRimoconEntryLyt;

/**
 * @brief Player-select layout screen
 * @details Fields whose purpose is not yet known are named by offset.
 */
class RPSysLytPlayerSelect {
public:
    //! The word at 0x0 is a vtable in the layout screen object and a
    //! visibility flag in the 0x28-byte holder the player-select scene makes.
    union {
        void* mpVTable;                          // at 0x0
        u8 mVisible;                             // at 0x0
    };
    s32 mState;                                  // at 0x4
    //! The block at 0x8 is initialized and indexed as one 15-word array,
    //! but later code stores object pointers in its last words.
    union {
        s32 mSlots[15];                          // at 0x8
        struct {
            s32 mUnk08;                          // at 0x8
            s32 mUnk0C;                          // at 0xC
            s32 mUnk10;                          // at 0x10
            s32 mUnk14;                          // at 0x14
            s32 mUnk18;                          // at 0x18
            RPMenuFrame* mpUnk1C;                // at 0x1C
            RPCPadCursor* mpUnk20;               // at 0x20
            RPRimoconEntryLyt* mpUnk24;          // at 0x24
            u8 unk28[0x44 - 0x28];               // at 0x28
        };
    };
    RPSysLayout* mpLayout;                       // at 0x44
    RPSysLytAnmObj* mAnmObjs[46];                // at 0x48
};

#endif
