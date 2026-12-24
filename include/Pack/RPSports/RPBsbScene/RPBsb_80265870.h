#ifndef RP_SPORTS_BSB_80265870_H
#define RP_SPORTS_BSB_80265870_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPUtility/RPUtlBaseSequence.h>

//! @addtogroup rp_bsb
//! @{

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
 * RPBsbScore
 *
 ******************************************************************************/

/**
 * @brief The count and the score table of a game (0x68 bytes)
 *
 * TODO(fork): placeholder names; no symbol in the binary names the class.
 */
class RPBsbScore {
public:
    RPBsbScore() {
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < INNING_MAX; j++) {
                mRuns[i][j] = 0;
            }
        }
    }

    virtual ~RPBsbScore(); // at 0x8

    //! Starts a new game
    void reset() {
        mStrikes = 0;
        mBalls = 0;
        mOuts = 0;
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < INNING_MAX; j++) {
                mRuns[i][j] = 0;
            }
        }
        mInning = 1;
        mBottom = 0;
    }

public:
    enum { INNING_MAX = 9 };

    s32 mStrikes;     // at 0x4
    s32 mBalls;       // at 0x8
    s32 mOuts;        // at 0xC
    s32 mRuns[2][10]; // at 0x10 (by side and inning, the first inning is 1)
    s32 mInning;      // at 0x60
    s32 mBottom;      // at 0x64 (1 in the second half of an inning)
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
 * fn_80271178 (RPBsbGame.cpp) reads the same 0x100 pointer and calls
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
 * @brief The objects of the game the umpire looks at (0x24 bytes)
 */
struct Unk80265870Context {
    Unk80265870Context()
        : mpGame(NULL), mpPlayer(NULL), mpField(NULL), mpModels(NULL),
          mpUnk10(NULL), mUnk14(0), mUnk18(-1), mUnk20(0) {}

    Unk80265870Game* mpGame;     // at 0x0
    Unk80265870Player* mpPlayer; // at 0x4
    RPBsbField* mpField;         // at 0x8
    Unk80265870Models* mpModels; // at 0xC
    //! Tested for null and passed to fn_80289ACC by fn_80268754
    void* mpUnk10; // at 0x10
    s32 mUnk14;    // at 0x14
    s32 mUnk18;    // at 0x18
    s32 mUnk1C;    // at 0x1C
    s32 mUnk20;    // at 0x20
};

/******************************************************************************
 *
 * RPBsbUmpire
 *
 ******************************************************************************/

/**
 * @brief Judges every pitch and keeps the count and the score (0x18C bytes)
 *
 * TODO(fork): placeholder names; no symbol in the binary names the class.
 */
class RPBsbUmpire : public RPUtlBaseSequence {
public:
    RPBsbUmpire();

    virtual ~RPBsbUmpire();     // at 0x8
    virtual void calcStart();   // at 0x14
    virtual void enterIdle();   // at 0x18
    virtual void calcIdle();    // at 0x1C
    virtual void enterReady();  // at 0x20
    virtual void calcReady();   // at 0x24
    virtual void enterPitch();  // at 0x28
    virtual void calcPitch();   // at 0x2C
    virtual void enterHit();    // at 0x30
    virtual void calcHit();     // at 0x34
    virtual void enterFly();    // at 0x38
    virtual void calcFly();     // at 0x3C
    virtual void enterResult(); // at 0x40
    virtual void calcResult();  // at 0x44

public:
    RPUtlSequenceState<RPBsbUmpire> mIdleState;   // at 0x2C
    RPUtlSequenceState<RPBsbUmpire> mReadyState;  // at 0x4C
    RPUtlSequenceState<RPBsbUmpire> mPitchState;  // at 0x6C
    RPUtlSequenceState<RPBsbUmpire> mHitState;    // at 0x8C
    RPUtlSequenceState<RPBsbUmpire> mFlyState;    // at 0xAC
    RPUtlSequenceState<RPBsbUmpire> mResultState; // at 0xCC
    Unk80265870Context* mpContext;                // at 0xEC
    Unk80265870Judge* mpJudge;                    // at 0xF0
    f32 mUnkF4[12];                               // at 0xF4 (3x4 matrix)
    f32 mUnk124[12];                              // at 0x124 (its inverse)
    nw4r::math::VEC3 mUnk154;                     // at 0x154
    nw4r::math::VEC3 mUnk160;                     // at 0x160
    s32 mUnk16C;                                  // at 0x16C
    u8 mUnk170;                                   // at 0x170
    u8 mUnk171;                                   // at 0x171
    u8 mUnk172;                                   // at 0x172
    s32 mUnk174;                                  // at 0x174
    u32 mUnk178[2];                               // at 0x178
    RPBsbScore* mpScore;                          // at 0x180
    RPBsbField* mpUnk184;                         // at 0x184
    u32 mFlags;                                   // at 0x188
};

//! @}

#endif
