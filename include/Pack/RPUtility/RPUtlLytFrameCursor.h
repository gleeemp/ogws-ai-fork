#ifndef RP_UTILITY_LYT_FRAME_CURSOR_H
#define RP_UTILITY_LYT_FRAME_CURSOR_H
#include <Pack/types_pack.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

//! @addtogroup rp_utility
//! @{

// Forward declarations
class RPSysLayout;
class RPSysLytResAccessor;

/**
 * @brief Name part of one cursor animation slot: a flag and a resource name
 *
 * TODO(fork): placeholder names. fn_801C9950 clears the flag byte and copies
 * 0x64 bytes over the name.
 */
struct RPUtlLytAnimName {
    u8 mFlag;         // at 0x0
    char mText[0x64]; // at 0x1
};

/**
 * @brief Frame part of one cursor animation slot: a transform and a position
 *
 * TODO(fork): placeholder names. The base position at 0x1C is a packed pair:
 * % 3 is the horizontal position and / 3 the vertical one.
 */
struct RPUtlLytAnimState {
    f32 mWidth;             // at 0x0
    f32 mHeight;            // at 0x4
    nw4r::math::VEC2 mScale; // at 0x8
    nw4r::math::VEC3 mPos;   // at 0x10
    u8 mByte84;             // at 0x1C
    u8 mByte85;             // at 0x1D
};

/**
 * @brief One cursor animation slot: a name and its frame, 0x88 bytes
 */
struct RPUtlLytAnim {
    RPUtlLytAnimName mName;   // at 0x0
    RPUtlLytAnimState mState; // at 0x68
};

/**
 * @brief Layout frame cursor: one layout and the panes it highlights
 *
 * TODO(fork): placeholder name, taken from the unit (no symbol carries it).
 * 0x0 is the vtable pointer of lbl_803C1B48 (eight slots); the virtuals are
 * not recovered yet, so the unit still stores it by hand in fn_801C9C8C.
 * The member names come from how the functions use them, not from a symbol.
 * 0x4 holds the accessor the cursor mounts its archive into and builds its
 * layout from: RPSysLytResAccessor::create(NULL) is what fn_801C4074 stores
 * at 0x4 of the sibling object in RPUtlLytBase.cpp.
 *
 * @details The cursor holds three animation slots at 0x20, the three panes it
 * selects between at 0x1B8 and the frame it applies at 0x1C4, which
 * fn_801C9E3C seeds from lbl_804BF6C8 (VEC2), lbl_804BF6D0 (VEC2) and
 * lbl_804A4880 (VEC3).
 */
class RPUtlLytFrameCursor {
public:
    void* mpVTable;                  // at 0x0
    RPSysLytResAccessor* mpAccessor; // at 0x4
    s32 mState;                      // at 0x8
    s32 mPrevState;                  // at 0xC
    u32 mIndex;                      // at 0x10
    s32 mMode;                       // at 0x14
    s32 mSubState;                   // at 0x18
    s32 mTimer;                      // at 0x1C
    RPUtlLytAnim mAnims[3];          // at 0x20
    nw4r::lyt::Pane* mpPanes[3];     // at 0x1B8
    RPUtlLytAnim mFrame;            // at 0x1C4
    s32 mUnk24C;                    // at 0x24C
    s32 mUnk250;                     // at 0x250
    RPSysLayout* mpLayout;           // at 0x254
};

//! @}

#endif
