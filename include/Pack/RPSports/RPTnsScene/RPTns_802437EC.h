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
 * @brief VS score display of the tennis scene (0x6C bytes)
 *
 * v0 creates it from "vsScoreServer.arc": one layout, two "blink" animations,
 * nine panes and four text boxes. v4 draws four Mii icons over the panes of the
 * score rows and fn_80243A14 writes the scores and the row names.
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk803C4D00 : public Unk8023F968 {
public:
    Unk803C4D00();
    virtual ~Unk803C4D00() {} // at 0x8

    virtual void v0(); // at 0xC
    virtual void v1(); // at 0x10
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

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
