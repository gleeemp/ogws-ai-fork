#ifndef RP_SPORTS_COMMON_TRAINING_MENU_SCENE_H
#define RP_SPORTS_COMMON_TRAINING_MENU_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

// Forward declarations
class RPGrpScreen;
class RPSysLayout;
class RPSysLytMenuFrame;
class RPSysLytResAccessor;
class Unk801FD328Iface;
class Unk801FE230;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack training menu scene
 */
class RPSportsTrainingMenuScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsTrainingMenuScene();

public:
    char unk44[0x4C - 0x44]; // at 0x44
    //! Current state of the training menu state machine
    u32 mState; // at 0x4C
    //! Divisor for the cursor animation frames
    s32 mUnk50; // at 0x50
    //! Frames left in the current state
    s32 mTimer; // at 0x54
    //! Screen the training menu draws to
    RPGrpScreen* mpScreen; // at 0x58
    //! Accessor for the training menu's layout resources
    RPSysLytResAccessor* mpAccessor; // at 0x5C
    //! Menu frame (RPSysLytMenuFrame, 0x288 bytes)
    RPSysLytMenuFrame* mpMenuFrame; // at 0x60
    //! Object created by fn_801D5BB0 (RPSportsMenuBgModel)
    void* mp64; // at 0x64
    //! Menu object created in fn_801EC804 (0x2FC bytes, vtable lbl_803C3050)
    Unk801FD328Iface* mp68; // at 0x68
    //! Training menu object (0x348 bytes, vtable lbl_803C3168)
    Unk801FE230* mpTrainingMenu; // at 0x6C
    //! Object created by fn_801EAA34 (RPSportsLytPlayAdvice)
    void* mp70; // at 0x70
    //! Training menu layout
    RPSysLayout* mpLayout; // at 0x74
};

//! @}

#endif
