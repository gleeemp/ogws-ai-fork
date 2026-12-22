#ifndef RP_SPORTS_TNS_8024846C_H
#define RP_SPORTS_TNS_8024846C_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <egg/core.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief Per-player record of the training scene, reached at +0x38 of a player
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. The
 * layout is the one RPTns_8024846C's functions read and write, and
 * RPTns_8022F1EC reads the word at +0x14 as a flag.
 */
struct Unk8024846C {
    u32 field_0x00;  // offset 0x0, size 0x4
    s32 field_0x04;  // offset 0x4, size 0x4
    u32 field_0x08;  // offset 0x8, size 0x4
    u32 field_0x0C;  // offset 0xC, size 0x4
    u32 field_0x10;  // offset 0x10, size 0x4
    u32 field_0x14;  // offset 0x14, size 0x4
    union {
        f32 f;  // offset 0x18, size 0x4
        u32 u;  // offset 0x18, size 0x4
        s32 s;  // offset 0x18, size 0x4
    } field_0x18;
    union {
        f32 f;  // offset 0x1C, size 0x4
        s32 s;  // offset 0x1C, size 0x4
    } field_0x1C;
    union {
        f32 f;  // offset 0x20, size 0x4
        u32 u;  // offset 0x20, size 0x4
    } field_0x20;
    f32 field_0x24;  // offset 0x24, size 0x4
    u32 field_0x28;  // offset 0x28, size 0x4
    u32 field_0x2C;  // offset 0x2C, size 0x4
    u32 field_0x30;  // offset 0x30, size 0x4
    u32 field_0x34;  // offset 0x34, size 0x4
    u8 pad_38[0xC];  // offset 0x38, size 0xC
    u32 field_0x44;  // offset 0x44, size 0x4
    u32 field_0x48;  // offset 0x48, size 0x4
    u32 field_0x4C;  // offset 0x4C, size 0x4
    u32 field_0x50;  // offset 0x50, size 0x4
    u32 field_0x54;  // offset 0x54, size 0x4
    u32 field_0x58;  // offset 0x58, size 0x4
};

/**
 * @brief Head of the debug stub objects of RPTns_8024846C.cpp
 *
 * The deleting destructors of the unit reach RP_DEBUG_STUB_2 through this
 * class's destructor, which is the one form mwcc passes a zero free flag to.
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
class UnkDebugHead : public RP_DEBUG_STUB_2 {
public:
    virtual ~UnkDebugHead() {} // at 0x8
};

class RPSysLytTextBox;

/**
 * @brief Player entry reached at +0x38 of UnkPlayerSelect54
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
struct UnkPlayerEntry38 {
    u8 pad00[0x8];    // at 0x0
    s32 mPlayerIndex; // at 0x8
    u32 mMessageArg;  // at 0xC
};

/**
 * @brief Player-select state reached at +0x54 of Unk803C4E7C
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
struct UnkPlayerSelect54 {
    u8 pad00[0x38];              // at 0x0
    UnkPlayerEntry38* mpEntry38; // at 0x38
    u8 pad3C[0x40 - 0x3C];        // at 0x3C
    s32 mUnk40;                  // at 0x40
    EGG::Vector3f mVec44;        // at 0x44
};

/**
 * @brief Scene flags reached at +0x5C of Unk803C4E7C
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
struct UnkSceneFlags5C {
    u8 pad00[0x1C]; // at 0x0
    s32 mUnk1C;     // at 0x1C
};

/**
 * @brief Child widget held by Unk803C4E58, vtable lbl_803C4E7C
 *
 * The layout at +0x8, the animation at +0x18 and the pane at +0x20 are the
 * objects the unit's functions drive; +0x58 is a flag word and +0x5C points
 * back at the parent that owns the widget.
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
class Unk803C4E7C : public UnkDebugHead {
public:
    char unk04[0x8 - 0x4];       // at 0x4
    RPSysLayout* mpLayout;       // at 0x8
    RPSysLytAnmObj* mpAnm0C;      // at 0xC
    RPSysLytAnmObj* mpAnm10;      // at 0x10
    RPSysLytAnmObj* mpAnm14;      // at 0x14
    RPSysLytAnmObj* mpAnmObj;     // at 0x18
    nw4r::lyt::Pane* mpPane1C;    // at 0x1C
    nw4r::lyt::Pane* mpPane;      // at 0x20
    nw4r::lyt::Pane* mpPane24[4]; // at 0x24
    nw4r::lyt::Pane* mpPane34;    // at 0x34
    nw4r::lyt::Pane* mpPane38;    // at 0x38
    nw4r::lyt::Pane* mpPane3C;    // at 0x3C
    nw4r::lyt::Pane* mpPane40;    // at 0x40
    nw4r::lyt::Pane* mpPane44;    // at 0x44
    RPSysLytTextBox* mpText48;    // at 0x48
    RPSysLytTextBox* mpText4C;    // at 0x4C
    s32 mUnk50;                  // at 0x50
    UnkPlayerSelect54* mUnk54;    // at 0x54
    u32 mFlags;                  // at 0x58
    UnkSceneFlags5C* mpUnk5C;     // at 0x5C
};

/**
 * @brief Owner of four Unk803C4E7C children, vtable lbl_803C4E58
 *
 * The children fill +0x8..+0x14, +0x18 is a counter that the unit's functions
 * decrement and clear, and +0x1C is a flag the constructor sets.
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
class Unk803C4E58 : public UnkDebugHead {
public:
    char unk04[0x8 - 0x4];        // at 0x4
    Unk803C4E7C* mppChildren[4];  // at 0x8
    s32 mUnk18;                   // at 0x18
    s32 mUnk1C;                   // at 0x1C
};

/**
 * @brief Object with two child pointers, vtable lbl_803C4E48
 *
 * fabricated: name and body; the class is unnamed in the binary.
 */
class Unk803C4E48 : public UnkDebugHead {
public:
    char unk04[0x44 - 0x4];  // at 0x4
    void* mpUnk44;          // at 0x44
    void* mpUnk48;          // at 0x48
    s32 mUnk4C;             // at 0x4C
};

/**
 * @brief First object of the unit, vtable lbl_803C4E38
 *
 * fn_802491A8 is its constructor; it stays a C function because the member
 * spelling schedules the float load after the vtable store (see the unit).
 *
 * fabricated name and members; the class is unnamed in the binary.
 */
class Unk803C4E38 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4E38(); // at 0x8

    s32 mUnk04;   // at 0x4
    u32 mUnk08;   // at 0x8
    void* mp0C;   // at 0xC
    void* mp10;   // at 0x10
    s32 mUnk14;   // at 0x14
    f32 mUnk18;   // at 0x18
    f32 mUnk1C;   // at 0x1C
    f32 mUnk20;   // at 0x20
    f32 mUnk24;   // at 0x24
    s32 mUnk28;   // at 0x28
    s32 mUnk2C;   // at 0x2C
    u32 mUnk30;   // at 0x30
    u32 mUnk34;   // at 0x34
};

//! @}

#endif
