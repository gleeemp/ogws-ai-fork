#ifndef RP_SPORTS_COMMON_PHYSICAL_MENU_SCENE_H
#define RP_SPORTS_COMMON_PHYSICAL_MENU_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

// Forward declarations
class RPGrpScreen;
class RPSportsMenuBgModel;
class RPSysLayout;
class RPSysLytMenuFrame;
class RPSysLytResAccessor;
class Unk803C3470;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack Wii Fitness menu scene
 * @details Members from the functions of RPSportsPhysicalMenuScene.cpp: 0x44
 * is the physical test menu object (0x340 bytes, vtable lbl_803C3470), 0x48 the
 * menu frame the scene builds with fn_801D8654, 0x4C the screen, 0x50 the
 * layout resource accessor, 0x54 the menu background model and 0x58 the menu
 * layout.
 */
class RPSportsPhysicalMenuScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsPhysicalMenuScene();

public:
    //! Physical test menu object
    Unk803C3470* mpMenu;                // at 0x44
    //! Menu frame (RPSysLytMenuFrame, 0x288 bytes)
    RPSysLytMenuFrame* mpMenuFrame;     // at 0x48
    //! Screen the scene draws to
    RPGrpScreen* mpScreen;              // at 0x4C
    //! Accessor for this scene's layout resources
    RPSysLytResAccessor* mpAccessor;    // at 0x50
    //! Menu background model
    RPSportsMenuBgModel* mpMenuBgModel; // at 0x54
    //! Menu layout
    RPSysLayout* mpLayout;              // at 0x58
};

//! @}

#endif
