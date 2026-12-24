#ifndef RP_SPORTS_TNS_80247C44_H
#define RP_SPORTS_TNS_80247C44_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Training text widget, vtable lbl_803C4DE8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It
 * derives from Unk8023F968 (the constructor calls its constructor and the
 * deleting destructor reaches RP_DEBUG_STUB_2 through its empty destructor),
 * its vtable is lbl_803C4DE8 and the layout it builds holds the tennis text
 * animations, panes and text boxes of this unit. The members are the offsets
 * fn_80247C44 and fn_80247E74 use: the layout at 0x8, two animation objects at
 * 0xC, three panes at 0x14, two text boxes at 0x20, the animation state word at
 * 0x28 and its countdown at 0x2C.
 */
class Unk803C4DE8 : public Unk8023F968 {
public:
    /**
     * @brief Destructor
     */
    virtual ~Unk803C4DE8() {} // at 0x8

    Unk803C4DE8();

    virtual void v0(); // at 0xC
    virtual void v1(); // at 0x10
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

public:
    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnmObj[2];   // at 0xC
    nw4r::lyt::Pane* mpPane[3];    // at 0x14
    RPSysLytTextBox* mpTextBox[2]; // at 0x20
    u32 mFlags;                   // at 0x28
    s32 mCount;                   // at 0x2C
};

//! @}

#endif
