#ifndef RP_SPORTS_TNS_802437EC_H
#define RP_SPORTS_TNS_802437EC_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief VS score display of the tennis scene (0x6C bytes, vtable lbl_803C4D00
 * built by fn_802440E0)
 *
 * fn_80243F60 creates it from "vsScoreServer.arc": one layout, two "blink"
 * animations, nine panes and four text boxes, found by the names the unit
 * holds. fn_80243990 draws four Mii icons over the panes of the score rows and
 * fn_80243A14 writes the two scores and the row names into the text boxes.
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C4D00 : public Unk802400A4 {
public:
    s32 mState;                    // at 0x4 (the base class keeps it here)
    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnm[2];      // at 0xC ("blink_00", "blink_01")
    nw4r::lyt::Pane* mpPane[9];    // at 0x14
    RPSysLytTextBox* mpTextBox[4]; // at 0x38
    u32 mFlags;                    // at 0x48
    s32 mUnk4C[2];                 // at 0x4C (the two sides, fn_80243960)
    s32 mUnk54[2];                 // at 0x54 (as bound last, -1 when unset)
    RPSysKokeshiIcon* mpIcon[4];   // at 0x5C
};

//! @}

#endif
