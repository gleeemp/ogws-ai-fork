#ifndef RP_SPORTS_LYT_MENU_FRAME_H
#define RP_SPORTS_LYT_MENU_FRAME_H
#include <Pack/types_pack.h>

#include <egg/math/eggVector.h>

#include <nw4r/math.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytMenuFrameCallback;
class RPSysLytTextBox;
class RPSysMessage;
class RPSysTagProcessor;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

/**
 * @brief Menu frame: layout, message slots and animation objects for a menu
 * screen. Fields whose purpose is not yet known are named by offset.
 */
class RPSysLytMenuFrame {
public:
    // State handlers, called through the callback tables; this unit still
    // defines them as fn_ placeholders pending conversion to members.
    void EnterFrameHidden();
    void EnterFrameIn();
    void CalcFrameIn();
    void EnterFrameShown();
    void CalcFrameShown();
    void EnterFrameOut();
    void CalcFrameOut();

    void EnterBackIn();
    void CalcBackIn();
    void EnterBackIdle();
    void CalcBackIdle();
    void EnterBackActivate();
    void CalcBackActivate();
    void EnterBackDeactivate();
    void CalcBackDeactivate();
    void EnterBackPush();
    void CalcBackPush();
    void EnterBackOut();
    void CalcBackOut();

    void EnterBackTextIdle();
    void CalcBackTextIdle();
    void EnterBackTextChange();
    void CalcBackTextChange();

    void EnterCaptionIdle();
    void CalcCaptionIdle();
    void EnterCaptionChange();
    void CalcCaptionChange();

    void EnterNameHidden();
    void CalcNameHidden();
    void EnterNameIn();
    void CalcNameIn();
    void EnterNameShown();
    void CalcNameShown();
    void EnterNameOut();
    void CalcNameOut();

    void EnterTrainingHidden();
    void CalcTrainingHidden();
    void EnterTrainingIn();
    void CalcTrainingIn();
    void EnterTrainingShown();
    void CalcTrainingShown();
    void EnterTrainingChange();
    void CalcTrainingChange();
    void EnterTrainingOut();
    void CalcTrainingOut();

    void EnterPtGameHidden();
    void CalcPtGameHidden();
    void EnterPtGameIn();
    void CalcPtGameIn();
    void EnterPtGameShown();
    void CalcPtGameShown();
    void EnterPtGameChange();
    void CalcPtGameChange();
    void EnterPtGameOut();
    void CalcPtGameOut();
    void* mpVTable;                              // at 0x0
    RPSysLytResAccessor* mpResAccessor;          // at 0x4
    s32 mUnk08;                                  // at 0x8
    RPSysLytMenuFrameCallback* mpCb0C;           // at 0xC
    EGG::Vector3f mVecs[2];                      // at 0x10
    nw4r::lyt::Pane* mpPane28;                   // at 0x28
    RPSysLytMenuFrameCallback* mpCb2C;           // at 0x2C
    s32 mUnk30;                                  // at 0x30
    u8 mUnk34;                                   // at 0x34
    u8 unk35[0x38 - 0x35];                       // at 0x35
    nw4r::lyt::Pane* mpBoundPanes[2];            // at 0x38
    RPSysLytMenuFrameCallback* mpCb40;           // at 0x40
    u8 mUnk44;                                   // at 0x44
    u8 unk45[0x48 - 0x45];                       // at 0x45
    u32 mUnk48;                                  // at 0x48
    u32 mUnk4C;                                  // at 0x4C
    RPSysMessage* mpMsg50;                       // at 0x50
    u32 mUnk54;                                  // at 0x54
    u32 mUnk58;                                  // at 0x58
    wchar_t mText5C[0x20];                       // at 0x5C
    RPSysLytTextBox* mpTextBox9C;                // at 0x9C
    u32 mUnkA0;                                  // at 0xA0
    RPSysLytMenuFrameCallback* mpCbA4;           // at 0xA4
    u8 mUnkA8;                                   // at 0xA8
    u8 unkA9[0xAC - 0xA9];                       // at 0xA9
    u32 mUnkAC;                                  // at 0xAC
    u32 mUnkB0;                                  // at 0xB0
    RPSysMessage* mpMsgB4;                       // at 0xB4
    u32 mUnkB8;                                  // at 0xB8
    u32 mUnkBC;                                  // at 0xBC
    wchar_t mTextC0[0x20];                       // at 0xC0
    RPSysLytTextBox* mpTextBox100;               // at 0x100
    RPSysLytMenuFrameCallback* mpCb104;          // at 0x104
    u8 mUnk108;                                  // at 0x108
    u8 mUnk109;                                  // at 0x109
    u8 mUnk10A;                                  // at 0x10A
    u8 unk10B[0x10C - 0x10B];                    // at 0x10B
    s32 mUnk10C;                                 // at 0x10C
    s32 mUnk110;                                 // at 0x110
    u8 unk114[0x118 - 0x114];                    // at 0x114
    u32 mUnk118;                                 // at 0x118
    u32 mUnk11C;                                 // at 0x11C
    u32 mUnk120;                                 // at 0x120
    u8 mUnk124;                                  // at 0x124
    u8 unk125[0x126 - 0x125];                    // at 0x125
    wchar_t mText126[0x20];                      // at 0x126
    u8 unk166[0x168 - 0x166];                    // at 0x166
    RPSysLytTextBox* mpTextBox168;               // at 0x168
    RPSysLytTextBox* mpTextBox16C;               // at 0x16C
    nw4r::lyt::Pane* mpPane170;                  // at 0x170
    RPSysLytMenuFrameCallback* mpCb174;          // at 0x174
    u8 mUnk178;                                  // at 0x178
    u8 mUnk179;                                  // at 0x179
    u8 mUnk17A;                                  // at 0x17A
    u8 unk17B[0x17C - 0x17B];                    // at 0x17B
    u32 mUnk17C;                                 // at 0x17C
    u32 mUnk180;                                 // at 0x180
    RPSysMessage* mpMsg184;                      // at 0x184
    u32 mUnk188;                                 // at 0x188
    u32 mUnk18C;                                 // at 0x18C
    wchar_t mText190[0x20];                      // at 0x190
    RPSysLytTextBox* mpTextBox1D0;               // at 0x1D0
    RPSysLytMenuFrameCallback* mpCb1D4;          // at 0x1D4
    u8 mUnk1D8;                                  // at 0x1D8
    u8 mUnk1D9;                                  // at 0x1D9
    u8 mUnk1DA;                                  // at 0x1DA
    u8 unk1DB[0x1DC - 0x1DB];                    // at 0x1DB
    u32 mUnk1DC;                                 // at 0x1DC
    u32 mUnk1E0;                                 // at 0x1E0
    RPSysMessage* mpMsg1E4;                      // at 0x1E4
    u32 mUnk1E8;                                 // at 0x1E8
    u32 mUnk1EC;                                 // at 0x1EC
    wchar_t mText1F0[0x20];                      // at 0x1F0
    RPSysLytTextBox* mpTextBox230;               // at 0x230
    RPSysMessage* mpMsg234;                      // at 0x234
    RPSysTagProcessor* mpTagProcessor;           // at 0x238
    RPSysLayout* mpLayout;                       // at 0x23C

    //! Animation objects, in three groups of six
    struct AnmGroup {
        RPSysLytAnmObj* mAnms[6];
    };
    union {
        AnmGroup mAnmGroups[3];                  // at 0x240
        RPSysLytAnmObj* mAnmObjs[18];
    };

};

/**
 * @brief Pointer to member function of the menu frame, called with no
 * arguments.
 */
typedef void (RPSysLytMenuFrame::*RPSysLytMenuFrameFn)(void);

/**
 * @brief State object owning three arrays of frame callbacks, indexed by the
 * current state at 0x0.
 */
class RPSysLytMenuFrameCallback {
public:
    RPSysLytMenuFrameCallback(RPSysLytMenuFrame* pTarget, s32 stateNum)
        DECOMP_DONT_INLINE;

    void SetStateFuncs(const RPSysLytMenuFrameFn& rEnter,
                       const RPSysLytMenuFrameFn& rCalc, s32 state)
        DECOMP_DONT_INLINE;

    s32 mUnk00;                                  // at 0x0
    s32 mUnk04;                                  // at 0x4
    s32 mUnk08;                                  // at 0x8
    s32 mUnk0C;                                  // at 0xC
    u8 mUnk10;                                   // at 0x10
    u8 mUnk11;                                   // at 0x11
    u8 unk12[0x14 - 0x12];                       // at 0x12
    RPSysLytMenuFrame* mpTarget;                 // at 0x14
    RPSysLytMenuFrameFn* mpUnk18;                // at 0x18
    RPSysLytMenuFrameFn* mpUnk1C;                // at 0x1C
    RPSysLytMenuFrameFn* mpUnk20;                // at 0x20
    s32 mUnk24;                                  // at 0x24
};

#endif
