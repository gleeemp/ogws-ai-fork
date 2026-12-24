#ifndef RP_SPORTS_BSB_8026FED0_H
#define RP_SPORTS_BSB_8026FED0_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytTextBox;
class RPSysMessage;
namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_bsb
//! @{

/******************************************************************************
 *
 * Unk803C76F0
 *
 ******************************************************************************/

/**
 * @brief Object an Unk803C64F8 points at from 0x14, vtable lbl_803C76F0
 * (0x30 bytes)
 *
 * fn_80272A5C allocates it while it fills the ball's 0x13C and calls
 * __ct__15RP_DEBUG_STUB_1Fv for it, so it grows from that stub. Its slots are
 * the entries of lbl_803C76F0; the ones this unit calls are 0x1C
 * (fn_8028DD7C) and 0x24 (fn_80270410, the empty function in this unit).
 *
 * TODO(fork): placeholder name; the class is named after its vtable. Its other
 * slots and its members belong to RPBsbGuide.cpp and to no header yet.
 */
class Unk803C76F0 : public Unk803C6300 {
public:
    virtual ~Unk803C76F0(); // at 0x8
    virtual void unk0C(); // at 0xC fn_8028DECC
    virtual void unk10(); // at 0x10 fn_8028DDB0
    virtual void unk18(); // at 0x18 fn_8028DD94
    virtual void unk1C(); // at 0x1C fn_8028DD7C
    virtual void unk20(); // at 0x20 fn_8028DBFC
    virtual void unk24(); // at 0x24 fn_80270410

public:
    RPSysLayout* mpLayout;       // at 0x04
    RPSysLytAnmObj** mppAnmObj;   // at 0x08 (one)
    nw4r::lyt::Pane** mppPane;    // at 0x0C (one)
    RPSysLytTextBox** mppTextBox; // at 0x10 (none allocated)
    char unk14[0x18 - 0x14];      // at 0x14
    s32 mUnk18;                  // at 0x18
    s32 mUnk1C;                  // at 0x1C
    s32 mMode;                   // at 0x20
    u8 mUnk24;                   // at 0x24
    char unk25[0x28 - 0x25];      // at 0x25
    s32 mFrame;                  // at 0x28
    s32 mUnk2C;                  // at 0x2C
};

/******************************************************************************
 *
 * Unk803C64F8
 *
 ******************************************************************************/

/**
 * @brief Object at the ball's 0x13C, vtable lbl_803C64F8 (0x20 bytes)
 *
 * The first 0x14 bytes are the object base Unk803C17F8 (vtable, previous and
 * next link, key and state); fn_80272A5C constructs it there with fn_801BFE4C
 * and replaces the vtable, so it is a second base of this class. The slots are
 * the entries of lbl_803C64F8: the class overrides every one of the base's
 * except 0x20, which stays fn_801BFDE8. The functions 0x0C to 0x18 are
 * RPBsbGame.cpp's, 0x1C and 0x24 are this unit's.
 *
 * TODO(fork): placeholder name; the class is named after its vtable. The
 * members from 0x14 are the ones the ball's callers reach.
 */
class Unk803C64F8 : public Unk803C17F8 {
public:
    Unk803C64F8() : mpUnk14(NULL), mMode(0) {
        mpUnk14 = new Unk803C76F0();
        mUnk1C = -1;
    }

    virtual ~Unk803C64F8(); // at 0x8 fn_802705A4
    virtual void create();   // at 0xC fn_80270590
    virtual void init();   // at 0x10 fn_8027057C
    virtual void reset();   // at 0x14 fn_80270538
    virtual int calc();    // at 0x18 fn_80270474
    virtual int draw();    // at 0x1C fn_80270414
    virtual void VF_0x24();   // at 0x24 fn_802703FC

    Unk803C76F0* mpUnk14; // at 0x14
    s32 mMode;            // at 0x18 (0 to 4, the step fn_8027039C advances)
    s32 mUnk1C;           // at 0x1C (set to -1 by fn_80272A5C)
};

/******************************************************************************
 *
 * RPBsbPadTable
 *
 ******************************************************************************/

/**
 * @brief Pad and mode table at lbl_804A4830 (0x18 bytes, its .bss owner is
 * RPUtlObject.cpp)
 *
 * RPBsb_8027A510.cpp stores its word at 0x0 in a widget, and
 * RPBsb_8027A8DC.cpp compares the pads at 0x10, 0x11 and 0x12 with the one it
 * drives. This unit reads the byte at 0x14, which fn_80270414 tests against
 * the game mode lbl_804BF615.
 *
 * TODO(fork): // fabricated name and grouping: the object belongs to
 * RPUtlObject.cpp, which reads the same bytes as RPUtlObjectDefault, so this
 * view is only what the Bsb units make of them. RPBsbPIBbl.cpp and
 * RPBsb_80274BA8.cpp keep their own copies under other names.
 */
struct RPBsbPadTable {
    Unk8026E440Target* mpTargets[2]; // at 0x0 (cameras of the shots)
    RPGrpScreen* mpScreens[2];       // at 0x8 (their screens)
    u8 mUnk10;               // at 0x10 (a pad channel)
    u8 mUnk11;               // at 0x11 (a pad channel)
    u8 mUnk12;               // at 0x12 (a pad channel)
    u8 mUnk13;               // at 0x13
    u8 mUnk14;               // at 0x14 (compared with lbl_804BF615)
    char unk15[0x18 - 0x15]; // at 0x15
};

// Declarations of data defined in other units
extern RPBsbPadTable lbl_804A4830;

//! @}

#endif
