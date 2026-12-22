#ifndef RP_SPORTS_TNS_80242FD8_H
#define RP_SPORTS_TNS_80242FD8_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_tns_scene
//! @{

class Unk803C4CB4;

/**
 * @brief Owner of the two ball score entries, vtable lbl_803C4C90
 *
 * TODO(fork): placeholder name, taken from its vtable label; nothing in the
 * binary names the class. fn_80242FD8 (RPTns_80242FD8.cpp) constructs it: it
 * runs Unk8023F968's constructor, stores this vtable and allocates the two
 * 0x54-byte entries at 0x8. Its vtable's remaining slots are fn_80242F90,
 * fn_80242F40, the inherited v2__11Unk8023F968Fv, fn_80242EF8 and fn_80242EB0.
 */
class Unk803C4C90 : public Unk8023F968 {
public:
    virtual ~Unk803C4C90(); // at 0x8
    virtual void v0();     // at 0xC
    virtual void v1();     // at 0x10
    virtual void v3();     // at 0x18
    virtual void v4();     // at 0x1C

public:
    Unk803C4CB4* mpEntry[2]; // at 0x8
    s32 mUnk10;              // at 0x10 (1-based animation index fn_8024306C reads)
};

/**
 * @brief One ball score entry, vtable lbl_803C4CB4
 *
 * TODO(fork): placeholder name, taken from its vtable label; nothing in the
 * binary names the class. fn_80242FD8 allocates 0x54 bytes for each and links
 * them to their owner. fn_8024326C fills the layout, the six animation objects
 * and the seven panes; fn_8024306C reads the flags at 0x40, the index at 0x44,
 * the animation index at 0x48, the counter at 0x4C and the owner at 0x50;
 * fn_80243064 draws and fn_8024324C starts the out animation. Its vtable's
 * third slot is the inherited v2__11Unk8023F968Fv.
 */
class Unk803C4CB4 : public Unk8023F968 {
public:
    virtual ~Unk803C4CB4(); // at 0x8
    virtual void v0();     // at 0xC
    virtual void v1();     // at 0x10
    virtual void v3();     // at 0x18
    virtual void v4();     // at 0x1C

public:
    RPSysLayout* mpLayout;       // at 0x8
    RPSysLytAnmObj* mpAnmObj[6];  // at 0xC
    nw4r::lyt::Pane* mpPane[7];   // at 0x24
    u32 mFlags;                  // at 0x40
    s32 mIndex;                  // at 0x44 (0 or 1, picks the animation)
    s32 mAnmIndex;               // at 0x48
    s32 mUnk4C;                  // at 0x4C
    Unk803C4C90* mpOwner;        // at 0x50
};

//! @}

#endif
