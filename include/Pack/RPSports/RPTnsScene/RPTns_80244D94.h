#ifndef RP_SPORTS_TNS_80244D94_H
#define RP_SPORTS_TNS_80244D94_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytWindow.h>

#include <egg/core/eggController.h>
#include <egg/math/eggVector.h>

// Forward declarations
// TODO(fork): the scene manager is declared by the unit that reads it first
// (RPTns_802356E4.h) until the context has a header of its own.
class Unk802356E4Mgr;
class Unk803C4658;
class Unk803C4D00;
struct RPTnsSndSub;
class RPSysMessage;

// fabricated: the classes whose functions live in RPTns_80244D94.cpp are
// unnamed in the binary. The layouts below are the ones its functions read and
// write; each class names the vtable that identifies it in the .data of the
// unit, and each member sits at the offset every one of those functions uses.

//! Object prefix of every widget of the unit: their constructors all call
//! fn_802400A4 (another unit, no name yet) and then store their vtable at +0x0,
//! so the vptr is carried as data rather than as a base class with a
//! constructor. The destructors pass the object to __dt__15RP_DEBUG_STUB_2Fv,
//! which places this family under RP_DEBUG_STUB_2 in the real hierarchy.
class Unk802400A4 {
public:
    void** mpVtbl; // at 0x0
};

//! Per-player cursor entry of Unk80244D28, 0x34 bytes each: fn_8024668C clears
//! four of them at +0x7C and counts them in the word at +0x14C; fn_80244D94
//! runs the state machine (0 honours the pointer, 1 follows it), and the blend
//! at +0x24 is the 0..1 weight it interpolates the two position pairs with.
struct Unk80244D28Entry {
    s32 mState;    // at 0x0
    void* mpUnk04; // at 0x4 (the object the pointer slides between)
    s32 mPadIndex; // at 0x8 (index of the controller that drives it)
    union {
        f32 mUnk0C; // at 0xC
        u32 mUnk0CU;
    };
    union {
        f32 mUnk10; // at 0x10
        u32 mUnk10U;
    };
    union {
        f32 mUnk14; // at 0x14
        u32 mUnk14U;
    };
    union {
        f32 mUnk18; // at 0x18
        u32 mUnk18U;
    };
    union {
        f32 mUnk1C; // at 0x1C
        u32 mUnk1CU;
    };
    union {
        f32 mUnk20; // at 0x20
        u32 mUnk20U;
    };
    f32 mBlend;    // at 0x24
    s32 mTimer;    // at 0x28
    s32 mUnk2C;    // at 0x2C
    s32 mUnk30;    // at 0x30
};

//! The small widget behind one player's marker (0x2C bytes, vtable
//! lbl_803C4D4C built by fn_8024668C): fn_80245FC0 gives it the layout at
//! +0xC, two animations at +0x10/+0x14 and the two panes at +0x18/+0x1C.
class Unk80244D4C : public Unk802400A4 {
public:
    char unk04[0x8 - 0x4];      // at 0x4
    s32 mPadIndex;              // at 0x8
    RPSysLayout* mpLayout;      // at 0xC
    RPSysLytAnmObj* mpAnm[2];   // at 0x10
    nw4r::lyt::Pane* mpPane[2]; // at 0x18
    EGG::Vector2f mPos;         // at 0x20
    s32 mUnk28;                 // at 0x28
};

//! The larger widget of one player (0x160 bytes, vtable lbl_803C4D70 built by
//! fn_8024668C): fn_802460B4 fills it with the layout at +0xC, five animations
//! at +0x10, nine panes from +0x24, two text boxes at +0x48 and the window at
//! +0x58; fn_802454C8 gives it the text at +0x60.
class Unk80244D70 : public Unk802400A4 {
public:
    char unk04[0x8 - 0x4];             // at 0x4
    s32 mPadIndex;                     // at 0x8
    RPSysLayout* mpLayout;             // at 0xC
    RPSysLytAnmObj* mpAnm[5];          // at 0x10
    nw4r::lyt::Pane* mpPane[9];        // at 0x24 (nine panes, fn_802460B4)
    RPSysLytTextBox* mpTextBox[2];     // at 0x48
    EGG::Vector2f mPos;                // at 0x50
    RPSysLytWindow* mpWindow;          // at 0x58
    u32 mUnk5C;                        // at 0x5C
    wchar_t mBuf[0x80];                // at 0x60
};

//! The value/number widget (0x134 bytes, vtable lbl_803C4D98 built by
//! fn_802473B0): fn_8024720C fills it with the layout at +0x8, one animation at
//! +0xC, one pane at +0x10 and six text boxes from +0x14; fn_80246FD0 writes
//! the number at +0x30 into the buffer at +0x34.
class Unk80244D98 : public Unk802400A4 {
public:
    char unk04[0x8 - 0x4];           // at 0x4
    RPSysLayout* mpLayout;           // at 0x8
    RPSysLytAnmObj* mpAnm;           // at 0xC
    nw4r::lyt::Pane* mpPane;         // at 0x10
    RPSysLytTextBox* mpTextBox[6];   // at 0x14
    u32 mFlags;                      // at 0x2C
    s32 mNumber;                     // at 0x30
    wchar_t mBuf[0x80];              // at 0x34
};

//! The second value widget, the one fn_8024792C builds (0x138 bytes, vtable
//! lbl_803C4DC0): fn_80247740 fills its layout at +0x8, and fn_802479FC uses
//! the panes at +0x18/+0x1C and the text boxes at +0x20/+0x24.
class Unk80244DC0 : public Unk802400A4 {
public:
    char unk04[0x8 - 0x4];        // at 0x4
    RPSysLayout* mpLayout;        // at 0x8
    char unk0C[0x10 - 0xC];       // at 0xC
    RPSysLytAnmObj* mpAnm;        // at 0x10
    char unk14[0x18 - 0x14];      // at 0x14
    nw4r::lyt::Pane* mpPane;      // at 0x18
    char unk1C[0x20 - 0x1C];      // at 0x1C
    RPSysLytTextBox* mpTextBox0;  // at 0x20
    RPSysLytTextBox* mpTextBox1;  // at 0x24
    char unk28[0x30 - 0x28];      // at 0x28
    u32 mFlags;                   // at 0x30
    s32 mIndex;                   // at 0x34
    char unk38[0x138 - 0x38];     // at 0x38
};

//! One player as the sports context holds it: fn_80245358 reads the word at
//! +0x2C as the "pointer is hidden" flag, and fn_802454C8 reads the object at
//! +0x38 (the player's record) and the position it keeps at +0x5C..+0x64.
class Unk80244D94Player {
public:
    char unk00[0x2C - 0x0]; // at 0x0
    u32 mUnk2C;             // at 0x2C
    char unk30[0x38 - 0x30]; // at 0x30
    void* mpRecord;         // at 0x38
    char unk3C[0x5C - 0x3C]; // at 0x3C
    f32 mUnk5C;             // at 0x5C
    f32 mUnk60;             // at 0x60
    f32 mUnk64;             // at 0x64
    char unk68[0x74 - 0x68]; // at 0x68
    EGG::Vector3f mUnk74;   // at 0x74
};

//! View of the object at 0x28 of the Sports context, as far as its readers go
// TODO(fork): placeholder; nothing in the binary names it. Its 0x2C is passed
// to the position code and its 0x48 to the swing code (RPTns_80235CD0,
// RPTns_8024846C).
struct Unk80244BF768At28 {
    char unk00[0x28 - 0x0];  // at 0x0
    void* mpUnk28;           // at 0x28
    void* mpUnk2C;           // at 0x2C
    char unk30[0x48 - 0x30]; // at 0x30
    void* mpUnk48;           // at 0x48
};

//! View of the object at 0x30 of the Sports context, as far as its readers go
// TODO(fork): placeholder; nothing in the binary names it. The pointers at 0x10
// and 0x14 are passed to the layout update functions (RPTns_80235CD0), and
// RPTns_8024B084 passes the one at 0x2C to the swing code.
struct Unk80244BF768At30 {
    char unk00[0x8 - 0x0];         // at 0x0
    void* mpUnk08;                 // at 0x8
    void* mpUnk0C;                 // at 0xC
    void* mpUnk10;                 // at 0x10
    Unk803C4D00* mpUnk14;          // at 0x14 (the VS score display, RPTns_80227C3C)
    void* mpUnk18;                 // at 0x18
    char unk1C[0x24 - 0x1C];       // at 0x1C
    void* mpUnk24;                 // at 0x24
    void* mpUnk28;                 // at 0x28
    void* mpUnk2C;                 // at 0x2C
};

//! The sports context the unit's widgets ask for their player objects (the
//! global lbl_804BF768): the table at +0x18 holds one pointer per controller,
//! and the object at +0x14 is the one fn_8023191C adjusts a position with.
class Unk80244BF768 {
public:
    char unk00[0x14 - 0x0];        // at 0x0
    Unk803C4658* mpUnk14;          // at 0x14
    Unk80244D94Player** mppPlayer; // at 0x18
    void* mpUnk1C;                 // at 0x1C
    char unk20[0x24 - 0x20];       // at 0x20
    Unk802356E4Mgr* mpMgr;         // at 0x24
    Unk80244BF768At28* mpUnk28;    // at 0x28
    RPTnsSndSub* mpUnk2C;         // at 0x2C
    Unk80244BF768At30* mpUnk30;    // at 0x30
    RPSysMessage* mpMessage;      // at 0x34
    char unk38[0x3C - 0x38];       // at 0x38
    void* mpUnk3C;                // at 0x3C
};

//! One of the eight 0x2C-byte entries of Unk80244D28 from +0x150, the objects a
//! cursor entry follows: fn_802445D8 reads the position at +0x10/+0x14,
//! fn_8024471C stores the pointer at +0x18 in a cursor, and fn_802449D4 sets
//! the flag at +0x28.
// TODO(fork): placeholder; nothing in the binary names it.
struct Unk80244D28Target {
    s32 mUnk00;              // at 0x0
    s32 mUnk04;              // at 0x4
    s32 mUnk08;              // at 0x8
    s32 mUnk0C;              // at 0xC
    union {
        f32 mUnk10;          // at 0x10
        u32 mUnk10U;
    };
    union {
        f32 mUnk14;          // at 0x14
        u32 mUnk14U;
    };
    void* mpUnk18;          // at 0x18
    char unk1C[0x28 - 0x1C]; // at 0x1C
    u32 mUnk28;             // at 0x28
};

//! The whole training scene's per-player display (0x2D8 bytes, vtable
//! lbl_803C4D28 built by fn_8024668C): the layout at +0x8, the flags at +0x58,
//! the four large widgets at +0x5C, the four small ones at +0x6C, the four
//! cursor entries from +0x7C, counted at +0x14C, and the eight targets the
//! cursors follow from +0x150.
class Unk80244D28 : public Unk802400A4 {
public:
    char unk04[0x8 - 0x4];           // at 0x4
    RPSysLayout* mpLayout;           // at 0x8
    char unk0C[0x58 - 0xC];          // at 0xC (the panes and text boxes of
                                     // fn_80246254 are not recovered here)
    u32 mFlags;                      // at 0x58
    Unk80244D70* mpWidget[4];        // at 0x5C
    Unk80244D4C* mpIndicator[4];     // at 0x6C
    Unk80244D28Entry mEntry[4];      // at 0x7C
    s32 mNumEntries;                 // at 0x14C
    Unk80244D28Target mTarget[8];    // at 0x150
    char unk2B0[0x2D8 - 0x2B0];      // at 0x2B0
};

#endif
