#ifndef RP_SPORTS_COMMON_SPORTS_LYT_WIPE_REPLAY_H
#define RP_SPORTS_COMMON_SPORTS_LYT_WIPE_REPLAY_H

#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlState.h>
#include <nw4r/math.h>

// Forward declarations
class RPGrpCaptureTexture;
class RPGrpModel;
class RPGrpScreen;
class RPGrpView;
class RPSysEffect;

//! @addtogroup rp_sports
//! @{

/**
 * @brief One row of a wipe layout's view table
 * @details 0x18 bytes. mpView is compared with RPGrpRenderer::spCurrentView to find the
 * panel the wipe is running on, and mUnk8 is compared with lbl_804BF615.
 */
struct RPSportsWipeEntry {
    char unk0[0x4];          // at 0x0
    RPGrpView* mpView;       // at 0x4
    u8 mUnk8;                // at 0x8
    char unk9[0x18 - 0x9];   // at 0x9
};

/**
 * @brief State of a wipe object
 */
enum EWipeState {
    EWipeState_None = -1,
    EWipeState_Idle,
    EWipeState_Active,
};

/**
 * @brief Root of the wipe objects
 * @details 0x2C bytes, vtable lbl_803C2CF0. The slots are the deleting
 * destructor, the reset, the per-frame step and the draw.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipeState {
public:
    RPSportsWipeState(RPSportsWipeEntry* pEntries) : mpEntries(pEntries) {
        mUnk24 = -1;
        mUnk26 = -1;
    }

    RPSportsWipeEntry* mpEntries;   // at 0x0
    RPUtlState<EWipeState> mState;  // at 0x4
    s16 mUnk24;                     // at 0x24 (index into mpEntries, -1 = none)
    s8 mUnk26; // at 0x26 (index into the model pair, -1 = none)

    virtual ~RPSportsWipeState() {} // at 0x8
    virtual void Reset();         // at 0xC
    virtual void Calc();          // at 0x10
    virtual void Draw();          // at 0x14
};

/**
 * @brief Four-byte id of a wipe replay object
 * @details Copied from the four byte constants lbl_804C2044..0x804C2047 (all 0xFF).
 * TODO(fork): placeholder name; the binary does not name the type.
 */
struct RPSportsWipeId {
    u8 mData[4]; // at 0x0
};

/**
 * @brief Wipe object that can be started on an entry
 * @details Vtable lbl_803C2CC0.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipePanel : public RPSportsWipeState {
public:
    RPSportsWipePanel(RPSportsWipeEntry* pEntries)
        : RPSportsWipeState(pEntries) {}

    virtual void unk18();                // at 0x18
    virtual void unk1C(u8 idx, s32 arg); // at 0x1C
    virtual void unk20();                // at 0x20
};

/**
 * @brief Wipe object that moves and draws a model
 * @details Vtable lbl_803C2C14.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipeObj : public RPSportsWipeState {
public:
    RPSportsWipeObj(RPSportsWipeEntry* pEntries)
        : RPSportsWipeState(pEntries) {
        mpModel = NULL;
        mUnk3C = 0;
        mUnk40 = 0;
    }

    RPGrpModel* mpModel;      // at 0x2C (model the wipe moves and draws)
    nw4r::math::VEC2 mPos;    // at 0x30
    s32 mUnk38;               // at 0x38
    s32 mUnk3C;               // at 0x3C
    u8 mUnk40;                // at 0x40

    virtual void unk18();     // at 0x18
    virtual f32 GetScale();   // at 0x1C
    virtual s32 unk20();      // at 0x20
};

/**
 * @brief Model wipe that shows two-digit numbers
 * @details 0x30C bytes; vtable lbl_803C2BA8.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipeNumberObj : public RPSportsWipeObj {
public:
    RPSportsWipeNumberObj(RPSportsWipeEntry* pEntries);

    virtual void Reset(); // at 0xC
    virtual void Calc();  // at 0x10

    s8 mUnk41;                       // at 0x41
    s32 mCounts[2][2];               // at 0x44
    f32 mUnk54;                      // at 0x54
    s32 mUnk58;                      // at 0x58
    RPGrpModel* mppModels[2][10][8]; // at 0x5C
    RPGrpModel* mppSlots[2][2][3];   // at 0x2DC
};

/**
 * @brief Model wipe that builds a set of models for its mode
 * @details 0x4C bytes; vtable lbl_803C2BCC.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipeRoundObj : public RPSportsWipeObj {
public:
    RPSportsWipeRoundObj(RPSportsWipeEntry* pEntries, s32 mode);

    virtual void Reset(); // at 0xC

    s32 mUnk44;             // at 0x44
    RPGrpModel** mppModels; // at 0x48
};

/**
 * @brief Model wipe with an effect for its mode
 * @details 0x4C bytes; vtable lbl_803C2BF0.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipeEffectObj : public RPSportsWipeObj {
public:
    RPSportsWipeEffectObj(RPSportsWipeEntry* pEntries, s32 mode);

    virtual void Reset(); // at 0xC

    s32 mUnk44;             // at 0x44
    RPSysEffect* mpEffect;  // at 0x48
};

/**
 * @brief Wipe object that captures two panels of a layout into textures
 * @details 0x4C bytes. Each panel has a state byte and a capture texture; both are
 * stepped once a frame while lbl_804BDC0C selects the capture pass.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct RPSportsWipeCaptureObj : RPSportsWipeState {
    char unk2C[0x38 - 0x2C];             // at 0x2C
    RPGrpModel* mpModel;                 // at 0x38
    char unk3C[0x3E - 0x3C];             // at 0x3C
    u8 mUnk3E;                           // at 0x3E (enables the capture pass)
    s8 mUnk3F[2];                        // at 0x3F (per-panel capture state)
    char unk41[0x44 - 0x41];             // at 0x41
    RPGrpCaptureTexture* mppCapture[2];  // at 0x44
};

/**
 * @brief Wipe object that animates one of a pair of models
 * @details 0x4C bytes. mUnk26 picks the model and mFinished is set once its animation
 * reaches the end.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct RPSportsWipePairObj : RPSportsWipeState {
    char unk2C[0x38 - 0x2C];  // at 0x2C
    RPGrpModel* mpModels[2];  // at 0x38
    char unk40[0x44 - 0x40];  // at 0x40
    bool mFinished;           // at 0x44
};


/**
 * @brief Wipe object of a replay screen
 * @details 0x48 bytes; fn_801F44C4 builds one.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipeReplayObj : public RPSportsWipePanel {
public:
    RPSportsWipeReplayObj(RPSportsWipeEntry* pEntries);

    virtual void Reset();  // at 0xC
    virtual void Draw();   // at 0x14
    virtual void unk24();  // at 0x24
    virtual void unk28();  // at 0x28

    s16 mUnk2C;                // at 0x2C
    RPSportsWipeId mId;        // at 0x2E
    char unk32[0x34 - 0x32];   // at 0x32
    f32 mUnk34;                // at 0x34
    RPGrpModel* mppModels[3]; // at 0x38
    u8 mUnk44;                 // at 0x44
};

/**
 * @brief Replay wipe object as its constructor lays it out
 * @details 0xB0 bytes; fn_801F63CC builds one and WipeReplayObj::WipeReplayObj
 * fills it.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class WipeReplayObj : public RPSportsWipePanel { // fabricated name
public:
    s16 mUnk2C;                        // at 0x2C
    RPSportsWipeId mId;                // at 0x2E
    f32 mUnk34;                        // at 0x34
    RPGrpModel* mpModel;               // at 0x38
    s16 mNumFrame;                     // at 0x3C
    s8 field_0x3E;                     // at 0x3E
    s8 field_0x3F;                     // at 0x3F (view index of the first panel)
    s8 field_0x40;                     // at 0x40 (view index of the second panel)
    RPGrpCaptureTexture* mpCapture[2]; // at 0x44
    RPGrpScreen* mpScreen[2];          // at 0x4C
    union {
        RPGrpScreen* mpOut[2]; // at 0x54
        struct {
            s32 field_0x54; // at 0x54
            s32 field_0x58; // at 0x58
        };
    };
    RPSysEffect* mpEffect[6];          // at 0x5C
    nw4r::math::MTX34 mMtx;            // at 0x74
    nw4r::math::VEC3 mScale;           // at 0xA4

    WipeReplayObj(RPSportsWipeEntry* pEntries);

    virtual void Reset();           // at 0xC
    virtual void Draw();            // at 0x14
    virtual s32 unk24(s32 arg);     // at 0x24
    virtual void unk28(s32 arg);    // at 0x28
    virtual void unk2C();           // at 0x2C
};

//! @}

#endif
