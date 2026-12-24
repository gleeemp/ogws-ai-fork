#ifndef RP_SPORTS_TNS_80244D94_H
#define RP_SPORTS_TNS_80244D94_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysLytWindow.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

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

//! Zero vector (RPUtlDirMath.cpp)
extern nw4r::math::VEC2 lbl_804BF670;

/**
 * @brief Widget of one player's record (0x160 bytes)
 *
 * v0 builds it from "posSelect_01.brlyt"; v3 writes the player's name and
 * number and colours the window.
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk80244D70 : public Unk8023F968 {
public:
    //! Constructor
    Unk80244D70(s32 index) : mFlags(0) {
        mIndex = index;
    }
    virtual ~Unk80244D70() {} // at 0x8

    virtual void v0(); // at 0xC
    virtual void v1(); // at 0x10
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

    //! Starts the closing animation, once
    void StartOut() {
        if (!(mFlags & 1)) {
            mpAnm[2]->setRate(1.0f);
            mpAnm[2]->restart();
            mFlags |= 1;
        }
    }

    //! Tests whether the closing animation has run
    bool IsFinishedOut() const {
        return !(mFlags & 1) ? false : mpAnm[2]->isFinished();
    }

    s32 mIndex;                    // at 0x8
    RPSysLayout* mpLayout;         // at 0xC
    RPSysLytAnmObj* mpAnm[5];      // at 0x10
    nw4r::lyt::Pane* mpPane[9];    // at 0x24
    RPSysLytTextBox* mpTextBox[2]; // at 0x48
    nw4r::math::VEC2 mPos;         // at 0x50
    RPSysLytWindow* mpWindow;      // at 0x58
    u32 mFlags;                    // at 0x5C
    wchar_t mText[0x80];           // at 0x60
};

/**
 * @brief Marker next to one player (0x2C bytes)
 *
 * v0 builds it from "posSelect_02.brlyt".
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk80244D4C : public Unk8023F968 {
public:
    //! Constructor
    Unk80244D4C(s32 index) : mIndex(index) {}
    virtual ~Unk80244D4C() {} // at 0x8

    virtual void v0(); // at 0xC
    virtual void v1(); // at 0x10
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

    s32 mIndex;                 // at 0x8
    RPSysLayout* mpLayout;      // at 0xC
    RPSysLytAnmObj* mpAnm[2];   // at 0x10
    nw4r::lyt::Pane* mpPane[2]; // at 0x18
    nw4r::math::VEC2 mPos;      // at 0x20
    s32 mIsVisible;             // at 0x28
};

/**
 * @brief Place a cursor can rest on: the four players and the four buttons
 *
 * TODO(fork): placeholder name; nothing in the binary names it.
 */
struct Unk80244D28Target {
    //! Constructor
    Unk80244D28Target()
        : mpRight(NULL), mpLeft(NULL), mpUp(NULL), mpDown(NULL),
          mPos(lbl_804BF670), mState(0), mIsForced(0) {}

    //! Sets the targets the direction buttons lead to
    void SetNeighbours(Unk80244D28Target* pRight, Unk80244D28Target* pLeft,
                       Unk80244D28Target* pUp, Unk80244D28Target* pDown) {
        mpRight = pRight;
        mpLeft = pLeft;
        mpUp = pUp;
        mpDown = pDown;
    }

    Unk80244D28Target* mpRight; // at 0x0
    Unk80244D28Target* mpLeft;  // at 0x4
    Unk80244D28Target* mpUp;    // at 0x8
    Unk80244D28Target* mpDown;  // at 0xC
    nw4r::math::VEC2 mPos;      // at 0x10
    s32 mState;                 // at 0x18 (off, pointed at, pushed)
    RPSysLytAnmObj* mpAnm[3];   // at 0x1C (one per state)
    s32 mIsForced;              // at 0x28
};

/**
 * @brief Cursor of one player
 *
 * In state 0 it moves between the targets with the buttons, in state 1 it
 * follows the pointer.
 *
 * TODO(fork): placeholder name; nothing in the binary names it.
 */
struct Unk80244D28Entry {
    //! Constructor
    Unk80244D28Entry()
        : mState(1), mpTarget(NULL), mPadIndex(0), mPos(lbl_804BF670),
          mStartPos(lbl_804BF670), mDrawPos(lbl_804BF670), mBlend(0.0f),
          mTimer(0), mpHover(NULL) {}

    //! Moves to another target, from where the cursor is drawn now
    void MoveTo(Unk80244D28Target* pTarget) {
        mpTarget = pTarget;
        mStartPos = mDrawPos;
        mBlend = 0.0f;
    }

    s32 mState;                  // at 0x0
    Unk80244D28Target* mpTarget; // at 0x4
    s32 mPadIndex;               // at 0x8
    nw4r::math::VEC2 mPos;       // at 0xC
    nw4r::math::VEC2 mStartPos;  // at 0x14
    nw4r::math::VEC2 mDrawPos;   // at 0x1C
    f32 mBlend;                  // at 0x24
    s32 mTimer;                  // at 0x28
    Unk80244D28Target* mpHover;  // at 0x2C
    s32 mIsValid;                // at 0x30
};

/**
 * @brief Player selection screen (0x2D8 bytes)
 *
 * v0 builds it from "posSelect_00.brlyt"; it owns the widget and the marker of
 * every player, the cursors and the places they can rest on.
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk80244D28 : public Unk8023F968 {
public:
    Unk80244D28();
    virtual ~Unk80244D28() {} // at 0x8

    virtual void v0();           // at 0xC
    virtual void v1();           // at 0x10
    virtual void v2();           // at 0x14
    virtual void v3();           // at 0x18
    virtual void v4();           // at 0x1C
    virtual void v5(void* pArg); // at 0x20

    //! Tests whether the layout has closed
    bool IsClosed() const {
        return !(mFlags & 2) && (mFlags & 4);
    }

    //! Tests whether there is nothing left to update
    bool IsHidden() const {
        return IsClosed() && !(mFlags & 0x20);
    }

    RPSysLayout* mpLayout;          // at 0x8
    nw4r::lyt::Pane* mpPane[8];     // at 0xC
    RPSysLytTextBox* mpTextBox[11]; // at 0x2C
    u32 mFlags;                     // at 0x58
    Unk80244D70* mpWidget[4];       // at 0x5C
    Unk80244D4C* mpMarker[4];       // at 0x6C
    Unk80244D28Entry mEntry[4];     // at 0x7C
    s32 mNumEntries;                // at 0x14C
    Unk80244D28Target mTarget[8];   // at 0x150
    nw4r::math::VEC2 mPlayerPos[4]; // at 0x2B0
    s32 mSelected;                  // at 0x2D0 (target being pushed)
    s32 mDecided;                   // at 0x2D4 (target whose push has ended)
};

/**
 * @brief Point display of the training (0x134 bytes)
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk80244D98 : public Unk8023F968 {
public:
    Unk80244D98();
    virtual ~Unk80244D98() {} // at 0x8

    virtual void v0(); // at 0xC
    virtual void v1(); // at 0x10
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

    //! Tests whether the layout has closed
    bool IsClosed() const {
        return !(mFlags & 2) && (mFlags & 4);
    }

    //! Sets the number, with an animation when it changes
    void SetNumber(s32 number) {
        if (mNumber != number) {
            mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(mpAnm[0], mpPane[0], true);
            mpAnm[0]->restart();
        }

        mNumber = number;
    }

    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnm[1];      // at 0xC
    nw4r::lyt::Pane* mpPane[1];    // at 0x10
    RPSysLytTextBox* mpTextBox[6]; // at 0x14
    u32 mFlags;                    // at 0x2C
    s32 mNumber;                   // at 0x30
    wchar_t mText[0x80];           // at 0x34
};

/**
 * @brief Display of the balls that remain in the training (0x138 bytes)
 *
 * TODO(fork): placeholder name; nothing in the binary names the class.
 */
class Unk80244DC0 : public Unk8023F968 {
public:
    Unk80244DC0();
    virtual ~Unk80244DC0() {} // at 0x8

    virtual void v0(); // at 0xC
    virtual void v1(); // at 0x10
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

    //! Tests whether the layout has closed
    bool IsClosed() const {
        return !(mFlags & 2) && (mFlags & 4);
    }

    //! Sets the number, with an animation when it changes
    void SetNumber(s32 number) {
        if (mNumber != number) {
            mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(mpAnm[1], mpPane[0], true);
            mpAnm[1]->restart();
        }

        mNumber = number;
    }

    RPSysLayout* mpLayout;         // at 0x8
    RPSysLytAnmObj* mpAnm[3];      // at 0xC
    nw4r::lyt::Pane* mpPane[2];    // at 0x18
    RPSysLytTextBox* mpTextBox[4]; // at 0x20
    u32 mFlags;                    // at 0x30
    s32 mNumber;                   // at 0x34
    wchar_t mText[0x80];           // at 0x38
};

//! A player's record. The state updates pass its word at 0x4 to fn_801F9150 as
//! the player whose data they store.
struct Unk80244D94Record {
    //! Gets the name
    wchar_t* GetName() const {
        return mpName;
    }

    //! Gets the controller, negative for a computer player
    s32 GetPadIndex() const {
        return mPadIndex;
    }

    char unk00[0x4 - 0x0];  // at 0x0
    s32 mPlayer;            // at 0x4
    s32 mPadIndex;          // at 0x8 (negative for a computer player)
    wchar_t* mpName;        // at 0xC
    char unk10[0x18 - 0x10]; // at 0x10
    f32 mSkill;             // at 0x18
};

//! One player as the sports context holds it: fn_80245358 reads the word at
//! +0x2C as the "pointer is hidden" flag, and fn_802454C8 reads the object at
//! +0x38 (the player's record) and the position it keeps at +0x5C..+0x64.
class Unk80244D94Player {
public:
    //! Gets the player's record
    Unk80244D94Record* GetRecord() const {
        return mpRecord;
    }

    char unk00[0x2C - 0x0]; // at 0x0
    u32 mUnk2C;             // at 0x2C
    char unk30[0x38 - 0x30]; // at 0x30
    Unk80244D94Record* mpRecord; // at 0x38
    char unk3C[0x5C - 0x3C]; // at 0x3C
    EGG::Vector3f mUnk5C;   // at 0x5C
    char unk68[0x74 - 0x68]; // at 0x68
    EGG::Vector3f mUnk74;   // at 0x74
    char unk80[0xC0 - 0x80]; // at 0x80
    u32 mUnkC0;             // at 0xC0
};

//! Players of the match and their target marks, as this unit sees the object the
//! sports context holds at 0x18
struct Unk80244D94Players {
    char unk00[0x4 - 0x0];           // at 0x0
    Unk80244D94Player* mpPlayer[4];  // at 0x4
    char unk14[0x1E8 - 0x14];        // at 0x14
    void* mpMark[4];                 // at 0x1E8
};

//! View of the object at 0x28 of the Sports context, as far as its readers go
// TODO(fork): placeholder; nothing in the binary names it. Its 0x2C is passed
// to the position code and its 0x48 to the swing code (RPTns_80235CD0,
// RPTns_8024846C).
struct Unk80244BF768At28 {
    //! Gets the object at 0x28
    void* GetUnk28() const {
        return mpUnk28;
    }

    char unk00[0x28 - 0x0];  // at 0x0
    void* mpUnk28;           // at 0x28
    void* mpUnk2C;           // at 0x2C
    char unk30[0x48 - 0x30]; // at 0x30
    void* mpUnk48;           // at 0x48
};

//! View of the object at 0x30 of the Sports context, as far as its readers go
// TODO(fork): placeholder; nothing in the binary names it. The pointers at 0x10
// and 0x14 are passed to the layout update functions (RPTns_80235CD0), and
// RPTns_8024B0A4 passes the one at 0x2C to the swing code.
struct Unk80244BF768At30 {
    char unk00[0x8 - 0x0];         // at 0x0
    void* mpUnk08;                 // at 0x8
    void* mpUnk0C;                 // at 0xC
    void* mpUnk10;                 // at 0x10
    Unk803C4D00* mpUnk14;          // at 0x14 (the VS score display, RPTns_80227C3C)
    void* mpUnk18;                 // at 0x18
    void* mpUnk1C;                 // at 0x1C
    void* mpUnk20;                 // at 0x20
    void* mpUnk24;                 // at 0x24
    void* mpUnk28;                 // at 0x28
    void* mpUnk2C;                 // at 0x2C
};

//! The sports context the unit's widgets ask for their player objects (the
//! global lbl_804BF768): the table at +0x18 holds one pointer per controller,
//! and the object at +0x14 is the one fn_8023191C adjusts a position with.
class Unk80244BF768 {
public:
    //! Gets the screen object at 0x14
    Unk803C4658* GetUnk14() const {
        return mpUnk14;
    }

    //! Gets the table of players
    Unk80244D94Player** GetPlayers() const {
        return mppPlayer;
    }

    //! Gets the players and their marks
    // TODO(fork): the other units still see the object as a table of pointers.
    Unk80244D94Players* GetMatchPlayers() const {
        return reinterpret_cast<Unk80244D94Players*>(mppPlayer);
    }

    //! Gets the target mark of a player
    void* GetPlayerMark(s32 index) const {
        return GetMatchPlayers()->mpMark[index];
    }

    //! Gets the message file of the scene
    RPSysMessage* GetMessage() const {
        return mpMessage;
    }

    //! Gets the manager of the match states
    Unk802356E4Mgr* GetMgr() const {
        return mpMgr;
    }

    //! Gets the object at 0x30
    Unk80244BF768At30* GetUnk30() const {
        return mpUnk30;
    }

    char unk00[0x10 - 0x0];        // at 0x0
    s32 mUnk10;                    // at 0x10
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

#endif
