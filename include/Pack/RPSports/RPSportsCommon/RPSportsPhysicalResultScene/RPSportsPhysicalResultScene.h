#ifndef RP_SPORTS_COMMON_PHYSICAL_RESULT_SCENE_H
#define RP_SPORTS_COMMON_PHYSICAL_RESULT_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

// Forward declarations
class RPGrpScreen;
class RPSportsMenuBgModel;
class RPSysLayout;
class RPSysLytResAccessor;
class Unk803C36C8;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack Wii Fitness results scene
 * @details Members from the functions of RPSportsPhysicalResultScene.cpp:
 * 0x44 is the sports common interface object (0x348 bytes, vtable
 * Unk803C36C8's), 0x48 the screen, 0x4C the layout resource accessor, 0x50 the
 * menu background model and 0x54 the result layout.
 */
class RPSportsPhysicalResultScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsPhysicalResultScene();

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x5C

public:
    //! Sports common interface object
    Unk803C36C8* mpUnk44;               // at 0x44
    //! Screen the scene draws to
    RPGrpScreen* mpScreen;              // at 0x48
    //! Accessor for this scene's layout resources
    RPSysLytResAccessor* mpAccessor;    // at 0x4C
    //! Menu background model
    RPSportsMenuBgModel* mpMenuBgModel; // at 0x50
    //! Result layout
    RPSysLayout* mpLayout;              // at 0x54
};

//! @}

#endif
