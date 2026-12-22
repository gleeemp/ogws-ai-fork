#ifndef RP_SPORTS_BUTTON_A_H
#define RP_SPORTS_BUTTON_A_H
#include <Pack/types_pack.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysMessage;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_sports
//! @{

/**
 * @brief Layout button (0x24 bytes), as seen by the units that create and
 * drive one
 * @details fn_801D0044 (RPSportsButtonA.cpp) creates its layout and animation
 * objects, fn_801CFD64 attaches a pane to it, fn_801CFFE8 releases them and
 * fn_801CFE90 draws it while unk20 is set. unk21 is the flag the button copies
 * onto its pane's visible bit. fn_801FFCAC allocates 0x24 bytes for it.
 * TODO(fork): placeholder name; the class has no symbol.
 */
struct UnkButtonA {
    RPSysLayout* unk00;     // at 0x0
    RPSysLytAnmObj* unk04;  // at 0x4
    RPSysLytAnmObj* unk08;  // at 0x8
    RPSysLytAnmObj* unk0C;  // at 0xC
    nw4r::lyt::Pane* unk10; // at 0x10
    nw4r::lyt::Pane* unk14; // at 0x14
    nw4r::lyt::Pane* unk18; // at 0x18
    s32 unk1C;             // at 0x1C
    u8 unk20;              // at 0x20
    u8 unk21;              // at 0x21
    u8 pad_22[0x24 - 0x22]; // at 0x22
};

/**
 * @brief Button controller (0x30 bytes) constructed by fn_801D13BC
 * @details fn_801D13BC calls the layout base constructor fn_801C4074 (which
 * stores a vtable at 0x0 and a resource accessor at 0x4) and then stores its own
 * vtable (lbl_803C1D48) and a caller index at 0x8. fn_801D1278 builds its
 * layout, four animation objects and message, fn_801D11B0 resets them,
 * fn_801D0E64 drives its state machine and fn_801D0E5C draws the layout.
 * Allocations at the fn_801D13BC call sites are 0x30 bytes.
 * TODO(fork): placeholder name; the class has no symbol and its virtual
 * functions are still defined as fn_ functions in the unit.
 */
class UnkButton {
public:
    virtual void create(void* pArg); // at 0x8
    virtual void reset();            // at 0xC
    virtual void calc();             // at 0x10
    virtual void draw();             // at 0x14
    virtual void unk18();            // at 0x18
    virtual void destroy();          // at 0x1C

public:
    RPSysLytResAccessor* mpAccessor; // at 0x4 (stored by fn_801C4074)
    void* unk08;                    // at 0x8
    s32 mState;                     // at 0xC
    s32 mStep;                      // at 0x10
    RPSysLayout* mpLayout;          // at 0x14
    RPSysLytAnmObj* mAnm[4];         // at 0x18
    s32 mController;                // at 0x28
    RPSysMessage* mpMessage;        // at 0x2C
};

//! @}

#endif
