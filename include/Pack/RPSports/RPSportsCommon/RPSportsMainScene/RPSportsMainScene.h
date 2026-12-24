#ifndef RP_SPORTS_COMMON_MAIN_SCENE_H
#define RP_SPORTS_COMMON_MAIN_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

// Forward declarations
class RPGrpScreen;
class RPSysLayout;
class RPSysLytMenuFrame;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack main menu scene
 */
class RPSportsMainScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsMainScene();

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x5C

public:
    //! Screen the menu layout is drawn on
    RPGrpScreen* mpScreen; // at 0x44

    // TODO(fork): the 0x28-byte object fn_801D5BB0 builds in
    // RPSportsMenuBgModel.cpp; that class has no header yet.
    RP_DEBUG_STUB_1* mpUnk48; // at 0x48

    // TODO(fork): the 0x28-byte object fn_801EAA34 builds; the class is only
    // viewed as Unk801EA7EC in RPSportsLogoModel.cpp so far.
    RP_DEBUG_STUB_1* mpUnk4C; // at 0x4C

    //! Menu layout
    RPSysLayout* mpLayout; // at 0x50

    //! Menu frame
    RPSysLytMenuFrame* mpMenuFrame; // at 0x54
};

//! @}

#endif
