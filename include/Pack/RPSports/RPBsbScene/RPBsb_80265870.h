#ifndef RP_SPORTS_BSB_80265870_H
#define RP_SPORTS_BSB_80265870_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

//! @addtogroup rp_bsb
//! @{

// Forward declarations
struct Unk80265870Obj;

/******************************************************************************
 *
 * Unk80265870ObjVt
 *
 ******************************************************************************/

/**
 * @brief Virtual view of Unk80265870Obj for the state callbacks (table
 * lbl_803C5CE8)
 *
 * TODO(fork): placeholder name; only the slots the timer and callbacks call
 * are known, the rest are numbered by their slot offset.
 */
class Unk80265870ObjVt {
public:
    char unk00[0x28]; // at 0x0

    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24
    virtual void unk28(); // at 0x28
    virtual void unk2C(); // at 0x2C
    virtual void unk30(); // at 0x30
    virtual void unk34(); // at 0x34
    virtual void unk38(); // at 0x38
    virtual void unk3C(); // at 0x3C
    virtual void unk40(); // at 0x40
    virtual void unk44(); // at 0x44
};

//! Pointer to a virtual function of Unk80265870Obj
typedef void (Unk80265870ObjVt::*Unk80265870Pmf)();

/******************************************************************************
 *
 * Unk80265870State
 *
 ******************************************************************************/

/**
 * @brief One of the six states the object below switches between (0x20 bytes)
 *
 * TODO(fork): placeholder; no function of this unit reads a state. The object's
 * constructor writes a vtable at 0x0, the owner at 0x4 and two member-function
 * pointers at 0x8 and 0x14 of each state.
 */
struct Unk80265870State {
    void* mpVtbl;             // at 0x0
    Unk80265870Obj* mpOwner;  // at 0x4
    Unk80265870Pmf mpCallback; // at 0x8
    Unk80265870Pmf mpUpdate;   // at 0x14
};

/******************************************************************************
 *
 * Unk80265870Game
 *
 ******************************************************************************/

/**
 * @brief Game object reached at 0x0 of the context below
 *
 * TODO(fork): placeholder; only the flag at 0x485 is known from this unit.
 */
struct Unk80265870Game {
    char unk000[0x485 - 0x000]; // at 0x0
    u8 mUnk485;                 // at 0x485
};

/******************************************************************************
 *
 * Unk80265870Player
 *
 ******************************************************************************/

/**
 * @brief Player object reached at 0x4 of the context below
 *
 * TODO(fork): placeholder view; RPBsb_8025C2C8.cpp owns the full shape (its
 * Unk8025C2C8 carries this byte at 0x280 and the vector at 0x2B8 that
 * fn_8025E2F8 reads).
 */
struct Unk80265870Player {
    char unk000[0x280 - 0x000]; // at 0x0
    u8 mUnk280;                 // at 0x280
};

/******************************************************************************
 *
 * Unk80265870Model
 *
 ******************************************************************************/

/**
 * @brief Model object fn_802640B0 looks up by its 0x114 value
 *
 * The 0x114 member is the key fn_802640B0 compares, in the object
 * RPBsb_80263EE4.cpp returns as its Unk80263EE4Model.
 *
 * TODO(fork): placeholder; only the members this unit writes are declared.
 */
struct Unk80265870Model {
    char unk000[0x3F4 - 0x000]; // at 0x0
    s32 mUnk3F4;                // at 0x3F4
    char unk3F8[0x3FE - 0x3F8]; // at 0x3F8
    u8 mUnk3FE;                 // at 0x3FE
    char unk3FF[0x408 - 0x3FF]; // at 0x3FF
    u8 mUnk408;                 // at 0x408
};

/******************************************************************************
 *
 * Unk80265870Models
 *
 ******************************************************************************/

/**
 * @brief Table of the models above, reached at 0xC of the context below
 *
 * TODO(fork): placeholder; the definition lives in RPBsb_80264194.cpp, whose
 * fn_80264E68/fn_80265074 index it. This unit only passes it on.
 */
struct Unk80265870Models;

/******************************************************************************
 *
 * Unk80265870Score
 *
 ******************************************************************************/

/**
 * @brief Score table reached at 0x180 (0x68 bytes, vtable pointer at 0x0)
 *
 * The two rows of ten counters are the ones RPBsb_80267B40.cpp sums as
 * fn_80267B40(pScore, row): its index arithmetic (row * 0x28 + 0x14) is the
 * same table this unit's SumRow walks.
 *
 * TODO(fork): placeholder; the counters have no recovered names.
 */
struct Unk80265870Score {
    void* mpVtbl;           // at 0x0
    s32 mUnk04;             // at 0x4 (state compared against 2)
    s32 mUnk08;             // at 0x8
    s32 mUnk0C;             // at 0xC
    s32 mUnk10;             // at 0x10
    s32 mRows[2][10];       // at 0x14
    s32 mUnk64;             // at 0x64
};

/******************************************************************************
 *
 * Unk80265870Box
 *
 ******************************************************************************/

/**
 * @brief One entry of the box list below
 *
 * TODO(fork): placeholder; the unit only passes the pointer to fn_802571A0,
 * fn_80257164 and fn_80257470, which walk the entries of the list.
 */
struct Unk80265870Box;

/**
 * @brief Box list the object below carries at 0x100
 */
struct Unk80265870BoxList {
    Unk80265870Box* mpBox; // at 0x0 (first entry)
};

/******************************************************************************
 *
 * Unk80265870Judge
 *
 ******************************************************************************/

/**
 * @brief Object reached at 0xF0 that tests a field against its boxes
 *
 * fn_80271178 (RPBsb_80270E1C.cpp) reads the same 0x100 pointer and calls
 * fn_8025733C/fn_8025728C on its first entry.
 *
 * TODO(fork): placeholder; only the pointer at 0x100 is known.
 */
struct Unk80265870Judge {
    char unk000[0x100 - 0x000]; // at 0x0
    Unk80265870BoxList* mpBoxes; // at 0x100
};

/******************************************************************************
 *
 * Unk80265870Context
 *
 ******************************************************************************/

/**
 * @brief Object the unit keeps at 0xEC (0x24 bytes, plain data)
 *
 * The object's constructor (fn_80268A30, in the unit of RPBsbPitcherAnim.cpp)
 * zeroes the words at 0x0..0x14 and 0x20 and stores -1 at 0x18.
 */
struct Unk80265870Context {
    Unk80265870Game* mpGame;      // at 0x0
    Unk80265870Player* mpPlayer;  // at 0x4
    RPBsbField* mpField;          // at 0x8
    Unk80265870Models* mpModels;  // at 0xC
    //! Tested for null and passed to fn_80289ACC by fn_80268754
    void* mpUnk10;                // at 0x10
    s32 mUnk14;               // at 0x14
    s32 mUnk18;                   // at 0x18
    s32 mUnk1C;                   // at 0x1C
    s32 mUnk20;                   // at 0x20
};

/******************************************************************************
 *
 * Unk80265870Obj
 *
 ******************************************************************************/

/**
 * @brief Object handled by this unit
 *
 * The object its constructor (fn_80268A30) builds: the state machine's six
 * states from 0x2C, the context at 0xEC, the judge at 0xF0, the flags at 0x188
 * and the score table at 0x180. RPBsb_80267B40.cpp and the panels
 * (RPBsb_8024F1FC.cpp, RPBsbRangeBoard.cpp) handle the same object through
 * their own local structs.
 *
 * TODO(fork): the class has no recovered name; a shared header is the follow-up.
 */
struct Unk80265870Obj {
    char unk00[0x28 - 0x00];         // at 0x0
    void* mpVtbl;                    // at 0x28
    Unk80265870State mStates[6];     // at 0x2C
    Unk80265870Context* mpContext;   // at 0xEC
    Unk80265870Judge* mpJudge;       // at 0xF0
    char unkF4[0x160 - 0xF4];         // at 0xF4
    nw4r::math::VEC3 mUnk160;         // at 0x160
    char unk16C[0x170 - 0x16C];       // at 0x16C
    u8 mUnk170;                      // at 0x170
    u8 mUnk171;                      // at 0x171
    u8 mUnk172;                      // at 0x172
    char unk173[0x174 - 0x173];      // at 0x173
    s32 mUnk174;                     // at 0x174
    u32 mUnk178[2];                  // at 0x178
    Unk80265870Score* mpScore;       // at 0x180
    RPBsbField* mpUnk184;            // at 0x184
    u32 mFlags;                      // at 0x188
};

//! @}

#endif
