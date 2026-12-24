#ifndef RP_SYSTEM_BOOT_SCENE_H
#define RP_SYSTEM_BOOT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem/RPSysScene.h>

// Forward declarations
class RPSysLayout;
class RPSysLytAnmObj;
class RPSysProjectLocal;

//! @addtogroup rp_system
//! @{

/**
 * @brief Pack Project bootup scene
 */
class RPSysBootScene : public RPSysScene {
public:
    virtual ~RPSysBootScene(); // at 0x8

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void taskAsync() override;    // at 0x58
    virtual void UserDraw() override;     // at 0x34

public:
    //! Runtime project localization
    RPSysProjectLocal* mpProjectLocal; // at 0x44
    //! Layout the scene draws
    RPSysLayout* mpLayout; // at 0x48
    //! Layout animation object of the layout
    RPSysLytAnmObj* mpAnmObj; // at 0x4C
    //! Scene state
    s32 mState; // at 0x50
    //! State timer
    s32 mTimer; // at 0x54
};

//! @}

#endif
