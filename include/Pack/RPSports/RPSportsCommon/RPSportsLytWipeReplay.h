#ifndef RP_SPORTS_COMMON_SPORTS_LYT_WIPE_REPLAY_H
#define RP_SPORTS_COMMON_SPORTS_LYT_WIPE_REPLAY_H

#include <Pack/types_pack.h>
#include <Pack/RPUtility/RPUtlState.h>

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
 * @brief State every wipe layout object opens with
 * @details 0x28 bytes, written by each wipe constructor (fn_801F27E8, fn_801F2430,
 * fn_801F2FB4, fn_801F3D5C, fn_801F44C4). The polymorphic part of a wipe object follows
 * this prefix: its vtable sits at 0x28 in every one of them.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct RPSportsWipeState {
    RPSportsWipeEntry* mpEntries; // at 0x0 (RPSportsWipeEntry table)
    s32 mUnk4;                    // at 0x4 (1 while the wipe runs)
    s32 mUnk8;                    // at 0x8 (state requested, -1 = none)
    s32 mUnkC;                    // at 0xC (state applied last frame)
    s32 mUnk10;                   // at 0x10
    f32 mUnk14;                   // at 0x14 (frame counter, advanced by the wipe step)
    f32 mUnk18;                   // at 0x18
    s32 mUnk1C;                   // at 0x1C
    void* mpUnk20;                // at 0x20 (lbl_803C2D08 in every constructor)
    s16 mUnk24;                   // at 0x24 (index into mpEntries, -1 = none)
    s8 mUnk26;                    // at 0x26 (index into the model pair, -1 = none)
    char unk27[0x28 - 0x27];      // at 0x27
};

/**
 * @brief Polymorphic wipe object: the shared state, its vtable and the panels
 * @details Every wipe object leads with RPSportsWipeState's 0x28 bytes of data
 * and holds its vtable pointer at 0x28, so the virtual functions are declared
 * after the state and the members declared after them start at 0x2C. The slot
 * numbers are the vtable offsets read from this campaign's wipe tables
 * (lbl_803C2BA8 through lbl_803C2CF0): 0x8 is the deleting destructor, 0x10
 * advances the state, 0x18 starts a wipe with an explicit colour, 0x1C starts
 * one on an entry, and 0x24/0x28 are the per-object update hooks.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
class RPSportsWipePanel : public RPSportsWipeState {
public:
    virtual ~RPSportsWipePanel();        // at 0x8
    virtual void unk0C();                // at 0xC
    virtual void unk10();                // at 0x10
    virtual void unk14();                // at 0x14
    virtual void unk18();                // at 0x18
    virtual void unk1C(u8 idx, s32 arg); // at 0x1C
    virtual void unk20();                // at 0x20
    virtual void unk24();                // at 0x24
    virtual void unk28();                // at 0x28

public:
    char unk2C[0x3F - 0x2C]; // at 0x2C
    u8 mViewA;              // at 0x3F (view index of the first panel)
    u8 mViewB;              // at 0x40 (view index of the second panel)
    char unk41[0x4C - 0x41]; // at 0x41
    RPGrpScreen* mppIn[2];  // at 0x4C
    RPGrpScreen* mppOut[2]; // at 0x54
};

/**
 * @brief Wipe object a layout screen drives
 * @details 0x4C bytes; fn_801F2FB4 builds one, fn_801F2430 and fn_801F27E8 build its
 * subclasses. mpVtbl is the l_803C2BA8/0x803C2BCC/0x803C2BF0 family: slot 0x18 is the
 * panel check, 0x1C the scale and 0x20 the frame-limit test.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct RPSportsWipeObj : RPSportsWipeState {
    void* mpVtbl;                 // at 0x28
    RPGrpModel* mpModel;          // at 0x2C (model the wipe moves and draws)
    f32 mUnk30;                   // at 0x30
    f32 mUnk34;                   // at 0x34
    s32 mUnk38;                   // at 0x38
    s32 mUnk3C;                   // at 0x3C
    u8 mUnk40;                    // at 0x40
    char unk41[0x44 - 0x41];      // at 0x41
    s32 mUnk44;                   // at 0x44
    union {
        RPGrpModel** mppModels; // at 0x48
        RPSysEffect* mpEffect;  // at 0x48
    };
};

/**
 * @brief Wipe object that captures two panels of a layout into textures
 * @details 0x4C bytes. Each panel has a state byte and a capture texture; both are
 * stepped once a frame while lbl_804BDC0C selects the capture pass.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct RPSportsWipeCaptureObj : RPSportsWipeState {
    void* mpVtbl;                        // at 0x28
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
    void* mpVtbl;             // at 0x28
    char unk2C[0x38 - 0x2C];  // at 0x2C
    RPGrpModel* mpModels[2];  // at 0x38
    char unk40[0x44 - 0x40];  // at 0x40
    bool mFinished;           // at 0x44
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
 * @brief Wipe object of a replay screen
 * @details 0x48 bytes; fn_801F44C4 builds one.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct RPSportsWipeReplayObj : RPSportsWipeState {
    void* mpVtbl;              // at 0x28
    s16 mUnk2C;                // at 0x2C
    RPSportsWipeId mId;        // at 0x2E
    char unk32[0x34 - 0x32];   // at 0x32
    f32 mUnk34;                // at 0x34
    RPGrpModel* mppModels[3]; // at 0x38
    u8 mUnk44;                 // at 0x44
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
 * @brief Replay wipe object as its constructor lays it out
 * @details 0xB0 bytes; fn_801F63CC builds one and WipeReplayObj::WipeReplayObj
 * fills it.
 * TODO(fork): placeholder name; the binary does not name the class.
 */
struct WipeReplayObj { // fabricated: the real class is not identified
    u8* mpId;                          // at 0x0
    RPUtlStateBase<EWipeState> mState; // at 0x4
    void* field_0x20;                  // at 0x20
    s16 field_0x24;                    // at 0x24
    s8 field_0x26;                     // at 0x26
    void* field_0x28;                  // at 0x28
    u8 pad_0x2C[0x38 - 0x2C];          // at 0x2C
    RPGrpModel* mpModel;               // at 0x38
    s16 mNumFrame;                     // at 0x3C
    s8 field_0x3E;                     // at 0x3E
    s8 field_0x3F;                     // at 0x3F
    s8 field_0x40;                     // at 0x40
    RPGrpCaptureTexture* mpCapture[2]; // at 0x44
    RPGrpScreen* mpScreen[2];          // at 0x4C
    s32 field_0x54;                    // at 0x54
    s32 field_0x58;                    // at 0x58
    RPSysEffect* mpEffect[6];          // at 0x5C
    char unk_0x74[0xB0 - 0x74];        // at 0x74

    WipeReplayObj(u8* pData);
};

//! @}

#endif
