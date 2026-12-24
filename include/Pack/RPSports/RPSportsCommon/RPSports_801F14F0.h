#ifndef RP_SPORTS_801F14F0_H
#define RP_SPORTS_801F14F0_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytBounding;
class RPSysLytResAccessor;
class RPUtlLytFrameCursor;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_sports
//! @{

struct Unk801F14F0Node;
struct Unk801F18FCList;

/**
 * @brief What the owner of a list hands to the constructor of one item
 *
 * fabricated: fn_801F17D4 reads these fields and the units that build the
 * lists fill them in. Nothing in the binary names the struct, and the three
 * of them keep a copy of it (RPSportsLytSkillGraph.cpp,
 * RPSportsLytTrainingResult.cpp, RPSports_80201A48.cpp).
 */
struct Unk801F14F0Info {
    s32 mIndex;                      // at 0x0
    RPSysLayout* mpLayout;           // at 0x4
    RPSysLytResAccessor* mpAccessor; // at 0x8
    const char* mpPaneName;          // at 0xC
    const char* mpBoundingName;      // at 0x10
    const char* mpAnmName0;          // at 0x14
    const char* mpAnmName1;          // at 0x18 (NULL when the item shares 0)
    const char* mpAnmName2;          // at 0x1C
};

/**
 * @brief One item of a cursor-driven menu list (0x44 bytes)
 *
 * An item owns its layout, the pane and the bounding box the cursor is tested
 * against, three animation objects (idle, pointed at, leaving) and the four
 * neighbours the direction buttons lead to.
 *
 * Evidence: fn_801F17D4 builds the members, fn_801F14F0 switches on mMode,
 * fn_801F125C stores the result of the bounding test in mIsPointed, and
 * fn_801F18FC walks the neighbours with the d-pad.
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * units that build items keep their own copies of the same layout
 * (RPSportsLytSkillGraph.cpp, RPSports_80201A48.cpp,
 * RPSportsLytTrainingResult.cpp).
 */
struct Unk801F14F0Node {
    s32 mIndex;                      // at 0x0 (0 and 1 for the first pair)
    RPSysLayout* mpLayout;           // at 0x4
    nw4r::lyt::Pane* mpPane;         // at 0x8
    RPSysLytBounding* mpBounding;    // at 0xC
    Unk801F14F0Node* mpNeighbour[4]; // at 0x10 (right, left, up, down)
    Unk801F14F0Node* mpNext;         // at 0x20
    Unk801F14F0Node* mpPrev;         // at 0x24
    RPSysLytAnmObj* mpAnm[3];        // at 0x28 (one per mode)
    s32 mMode;                       // at 0x34 (which of mpAnm is bound)
    s32 mIsPointed;                  // at 0x38 (the cursor is over this item)
    s32 mIsSharedAnm;                // at 0x3C (mpAnm[1] replays mpAnm[0])
    Unk801F18FCList* mpList;         // at 0x40
};

/**
 * @brief The list that owns the items and the cursor that walks them
 *
 * Only what this unit reads is declared: the item at 0x40 reads 0x18 and 0x1C
 * to know whether input is accepted, and fn_801F18E8 draws the cursor at 0x14.
 *
 * TODO(fork): a view of the object RPSports_801F18FC.cpp builds, which declares
 * it as Unk801F18FC and should include this header once that class has a header
 * of its own. mppVtbl is unnamed there and is not called through here.
 */
struct Unk801F18FCList {
    void** mppVtbl;                // at 0x0
    Unk801F14F0Node* mpHead;       // at 0x4
    Unk801F14F0Node* mpPointed;    // at 0x8 (the item the cursor rests on)
    s32 mUnk0C;                    // at 0xC
    s32 mUnk10;                    // at 0x10
    RPUtlLytFrameCursor* mpCursor; // at 0x14
    s32 mUnk18;                    // at 0x18 (with mUnk1C, gates the input)
    s32 mUnk1C;                    // at 0x1C
};

//! @}

#endif
