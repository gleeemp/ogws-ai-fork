#ifndef RP_SPORTS_8020AF18_H
#define RP_SPORTS_8020AF18_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_sports
//! @{

/**
 * @brief Layout group held at 0x4 of Unk8020B294 (placeholder name)
 * @details 0x14 bytes: one layout, its animation object and the three panes
 * the layout is searched for. fn_8020AF18 fills it; fn_8020B09C and
 * fn_8020B19C rebind its animation to the first pane. The animation object is
 * a one-element array because the creation loop in fn_8020AF18 indexes it by
 * its counter: retail keeps the counter's scaled value in a register and
 * stores through it at 0x4, which a plain member does not produce.
 */
struct Unk8020B120 {
    RPSysLayout* mpLayout;      // at 0x0
    RPSysLytAnmObj* mpAnmObj[1]; // at 0x4
    nw4r::lyt::Pane* mpPanes[3]; // at 0x8
};

/**
 * @brief Animation state held at 0x8 of Unk8020B294 (placeholder name)
 * @details 0x50 bytes; the same object is passed to fn_8020A5F0, which
 * updates the title animations from mState.
 */
struct Unk8020A5F0 {
    RPSysLayout* mpLayout;         // at 0x0
    RPSysLytAnmObj* mpAnmObj04;     // at 0x4
    RPSysLytAnmObj* mpAnmObj08;     // at 0x8
    RPSysLytAnmObj* mpAnmObj0C;     // at 0xC
    RPSysLytAnmObj* mpAnmObj10;     // at 0x10
    RPSysLytAnmObj* mpAnmObj14;     // at 0x14
    RPSysLytAnmObj* mpAnmObj18;     // at 0x18
    RPSysLytAnmObj* mpAnmObj1C;     // at 0x1C
    nw4r::lyt::Pane* mpPane20;      // at 0x20
    nw4r::lyt::Pane* mpPane24;      // at 0x24
    nw4r::lyt::Pane* mpPane28;      // at 0x28
    nw4r::lyt::Pane* mpPane2C;      // at 0x2C
    nw4r::lyt::Pane* mpPane30;      // at 0x30
    nw4r::lyt::Pane* mpPane34;      // at 0x34
    char unk38[0x3C - 0x38];        // at 0x38
    s32 mState;                    // at 0x3C
    void* field_0x40;              // at 0x40
    void* field_0x44;              // at 0x44
    void* field_0x48;              // at 0x48
    void* field_0x4C;              // at 0x4C
};

/**
 * @brief Title layout object held at 0x94 of RPSportsPackTitleScene
 * @details 0xC bytes, vtable lbl_803C3518 (now __vt__11Unk8020B294).
 * TODO(fork): placeholder name; the class is not named in the binary.
 */
class Unk8020B294 : public RP_DEBUG_STUB_2 {
public:
    Unk8020B294();
    virtual ~Unk8020B294(); // at 0x8

    Unk8020B120* mpUnk04; // at 0x4
    Unk8020A5F0* mpUnk08; // at 0x8
};

//! @}

#endif
