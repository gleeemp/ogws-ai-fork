#ifndef RP_SYSTEM_NUNCHUK_CHECK_SCENE_H
#define RP_SYSTEM_NUNCHUK_CHECK_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysScene.h>

// Forward declarations
class RPGrpScreen;
class RPUtlLytBase;
class RPSysKokeshiIcon;
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytPicture;
class RPSysLytResAccessor;
class RPSysLytTextBox;
class RPSysMessage;

namespace nw4r {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw4r

//! @addtogroup rp_system
//! @{

/**
 * @brief One player's nunchuk check layout
 * @details Name not recovered. The scene allocates four of them and fills them
 * from fn_801E2C8C, which creates the animation objects, panes, pictures and
 * text box named below.
 */
class RPSysNunchukCheckLyt { // fabricated
public:
    /**
     * @brief Shows this player's panel and starts its animations
     *
     * @param channel Controller channel the player's remote reports
     * @param ready Whether the player holds the remote the right way
     * @param pName Player name shown in the panel
     */
    void Start(u8 channel, bool ready, const wchar_t* pName);

private:
    void SkipIn(u32 anm, u32 pane);
    s32 PlayIn(u32 anm, u32 pane);
    void SetLED(u32 anm, u32 pane);

public:
    bool mUnk00;                     // at 0x0
    u8 mUnk01;                       // at 0x1
    char unk02[0x4 - 0x2];           // at 0x2
    s32 mUnk04;                      // at 0x4
    bool mUnk08;                     // at 0x8
    bool mUnk09;                     // at 0x9
    char unk0A[0xC - 0xA];           // at 0xA
    nw4r::lyt::Pane* mpPanes[7];     // at 0xC
    RPSysLytPicture* mpPictures[2];  // at 0x28
    RPSysLytAnmObj* mpAnmObjs[8];    // at 0x30
    RPSysLytTextBox* mpTextBox;      // at 0x50
    RPSysLayout* mpLayout;           // at 0x54
    RPSysMessage* mpMessage;         // at 0x58
};

/**
 * @brief Pack Project Nunchuk check scene
 */
class RPSysNunchukCheckScene : public RPSysScene, public IRPSysHostIOSocket {
    // The unit's own helpers are matched as free functions, so the layout is
    // laid out as plain data for them to reach.
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSysNunchukCheckScene(); // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x34

public:
    //! Screen drawn behind the layouts
    RPGrpScreen* mpScreen; // at 0x48
    //! Message shown on the scene's "hold the Nunchuk" text box
    RPSysMessage* mpNunchukMessage; // at 0x4C
    //! Nunchuk check state
    s32 mState; // at 0x50
    //! Icon currently being created
    u8 mIconIndex; // at 0x54
    //! Per-player flags, one per entry of mpLyts
    u8 mUnk55[4]; // at 0x55
    char unk59[0x5A - 0x59]; // at 0x59
    //! Number of players to check
    s16 mPlayerNum; // at 0x5A
    //! Countdown until the nunchuk check continues
    s32 mUnk5C; // at 0x5C
    //! Whether the active player owns the Nunchuk
    bool mUnk60; // at 0x60
    //! Whether the check is already done
    bool mUnk61; // at 0x61
    char unk62[0x64 - 0x62]; // at 0x62
    //! Nunchuk button layout object
    RPUtlLytBase* mpButton; // at 0x64
    //! Whether the button is being pressed
    u8 mUnk68; // at 0x68
    char unk69[0x6C - 0x69]; // at 0x69
    //! Scene layout
    RPSysLayout* mpLayout; // at 0x6C
    //! Per-player layouts
    RPSysNunchukCheckLyt* mpLyts[4]; // at 0x70
    //! Panes the player icons are bound to
    nw4r::lyt::Pane* mpPanes[2]; // at 0x80
    //! Player icons
    RPSysKokeshiIcon* mpIcons[4]; // at 0x88
};

//! @}

#endif
