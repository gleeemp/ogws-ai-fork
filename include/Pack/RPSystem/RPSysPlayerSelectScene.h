#ifndef RP_SYSTEM_PLAYER_SELECT_SCENE_H
#define RP_SYSTEM_PLAYER_SELECT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>
#include <Pack/RPSystem/RPSysScene.h>

// Forward declarations
class RPSysLayout;
class RPSysMessage;
struct Unk801D80;

//! @addtogroup rp_system
//! @{

/**
 * @brief Player-select menu object held by the scene
 * @details The 0x610-byte object built by RPSports_801E51B4.cpp, where it is
 * only viewed as a bare sub-object. Its vtable is lbl_803C25C8: slot 0xC is
 * fn_801E6FF4 (creates the layout resource accessor and resets the state),
 * 0x10 is fn_801E6DA0, 0x14 is fn_801E6D18 (updates the object), 0x18 is
 * fn_801E6D10 (draws the layout) and 0x1C is fn_801E6CBC (empty).
 */
class RPSportsPlayerSelectMenu { // fabricated: class name not recovered
public:
    virtual ~RPSportsPlayerSelectMenu(); // at 0x8
    virtual void VF_0x0C();               // at 0xC
    virtual void VF_0x10(void* pArg);     // at 0x10
    virtual void VF_0x14();               // at 0x14
    virtual void VF_0x18();               // at 0x18
    virtual void VF_0x1C();               // at 0x1C

public:
    char unk04[0x5F0 - 0x4];    // at 0x4
    s32 mUnk5F0;               // at 0x5F0
    char unk5F4[0x610 - 0x5F4]; // at 0x5F4
};

/**
 * @brief Pack Project player select scene
 */
class RPSysPlayerSelectScene : public RPSysScene {
public:
    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54

public:
    //! Scene state
    s32 mState; // at 0x44
    //! State the message window was opened for
    s32 mUnk48; // at 0x48
    //! Flags
    u8 mUnk4C; // at 0x4C
    u8 mUnk4D; // at 0x4D
    //! Per player count - 1: whether the saved Miis are still to be loaded
    bool mLoadOldMii[4]; // at 0x4E
    u8 mUnk52; // at 0x52
    u8 mUnk53; // at 0x53
    //! Selected player slot
    s32 mPlayer; // at 0x54
    //! Pack ID of the current game
    s32 mPack; // at 0x58
    //! Frame counter
    u32 mFrame; // at 0x5C
    //! Unknown value, -1 when the scene is initialized
    s32 mUnk60; // at 0x60
    //! Message shown by the scene
    RPSysMessage* mpMessage; // at 0x64
    //! Menu objects created from the archives
    void* mpUnk68; // at 0x68
    void* mpUnk6C; // at 0x6C
    //! Scene layout
    RPSysLayout* mpLayout; // at 0x70
    //! Layout holders
    Unk801E7EB4Node* mpUnk74; // at 0x74
    Unk801E7EB4Node* mpUnk78; // at 0x78
    Unk801E7EB4Node* mpUnk7C; // at 0x7C
    //! Player-select layout screen
    Unk801D80* mpUnk80; // at 0x80
    //! Sub-objects created from the archives
    void* mpUnk84; // at 0x84
    void* mpUnk88; // at 0x88
};

//! @}

#endif
