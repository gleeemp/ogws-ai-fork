#ifndef RP_SPORTS_BSB_GUIDE_H
#define RP_SPORTS_BSB_GUIDE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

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

/**
 * @brief Base the guide objects at vtable lbl_803C76C8 and lbl_803C76F0 share
 *
 * Retail's deleting destructors carry two pointer guards. The outer one is the
 * deleting destructor's own; the inner one comes from this base's inline
 * destructor (an out-of-line class destructor gives only one). Slot 0x14 is
 * the empty fn_802734A8, which both vtables share, so both classes inherit it
 * and override the rest. The class has no vtable of its own in the binary:
 * everything it declares is inline or empty.
 *
 * TODO(fork): placeholder name; no symbol names the class.
 */
class Unk803C76Base : public RP_DEBUG_STUB_1 {
public:
    virtual ~Unk803C76Base() {} // at 0x8
    virtual void unk0C();      // at 0xC
    virtual void unk10();      // at 0x10
    virtual void VF_0x14();    // at 0x14 (fn_802734A8)
    virtual void unk18();      // at 0x18
    virtual void unk1C();      // at 0x1C
    virtual void unk20();      // at 0x20
    virtual void unk24();      // at 0x24
};

/**
 * @brief Guide object at vtable lbl_803C76C8 (0x34 bytes)
 *
 * RPBsb_80272A5C.cpp allocates 0x34 bytes for it, runs RP_DEBUG_STUB_1's
 * constructor and stores lbl_803C76C8; RPBsbGameText.cpp drives it as its
 * channel at 0x14. The slots are the entries of lbl_803C76C8: 0xC allocates
 * the animation, pane and textbox arrays, 0x10 creates the layout and fills
 * them, 0x18 resets the state, 0x1C draws, 0x20 updates and 0x24 is empty.
 *
 * TODO(fork): placeholder name, taken from its vtable. Member names are by
 * offset; only the types and the roles the code shows are known.
 */
class Unk803C76C8 : public Unk803C76Base {
public:
    virtual ~Unk803C76C8(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20();   // at 0x20
    virtual void unk24();   // at 0x24

    void unkC450();
    void unkC598();
    void unkC790(s32 mode, s32 arg);

public:
    RPSysLayout* mpLayout;        // at 0x04
    RPSysLytAnmObj** mppAnmObj;    // at 0x08 (eight)
    nw4r::lyt::Pane** mppPane;     // at 0x0C (seven)
    RPSysLytTextBox** mppTextBox;  // at 0x10 (five)
    char unk14[0x18 - 0x14];       // at 0x14
    s32 mUnk18;                   // at 0x18
    RPSysMessage* mpMessage;       // at 0x1C
    s32 mMode;                    // at 0x20
    s32 mUnk24;                   // at 0x24
    u8 mUnk28;                    // at 0x28
    u8 mUnk29;                    // at 0x29
    char unk2A[0x2C - 0x2A];       // at 0x2A
    f32 mUnk2C;                   // at 0x2C
    f32 mUnk30;                   // at 0x30
};

//! @}

#endif
