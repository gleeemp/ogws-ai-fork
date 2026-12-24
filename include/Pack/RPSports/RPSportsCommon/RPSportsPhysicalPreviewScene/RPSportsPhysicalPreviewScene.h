#ifndef RP_SPORTS_COMMON_PHYSICAL_PREVIEW_SCENE_H
#define RP_SPORTS_COMMON_PHYSICAL_PREVIEW_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSystem.h>

// Forward declarations
class RPGrpScreen;
class RPSportsMenuBgModel;
class RPSysLayout;
class RPSysSystemWinMgr;
class Unk803C34B8;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Global game state object (lbl_804BF708), as seen by this unit
 * @details RPSportsStaticMem.cpp views the same object as Unk801E7290 with
 * the counter at 0xB0 and the two id arrays at 0xB4/0xC0; other units view it
 * as GolSys / RPBsbInputMode.
 * TODO(fork): placeholder name.
 */
struct Unk801ED7D8Sys {
    char unk00[0x4];        // at 0x0
    s32 mUnk04;             // at 0x4
    char unk08[0xC - 0x8];  // at 0x8
    s32 mUnk0C;             // at 0xC
    char unk10[0xB0 - 0x10]; // at 0x10
    u32 mUnkB0;             // at 0xB0
    u32 mUnkB4[3];          // at 0xB4
    u32 mUnkC0[3];          // at 0xC0
};

/**
 * @brief Sports Pack Wii Fitness game preview scene
 * @details Members from the functions of RPSportsPhysicalPreviewScene.cpp:
 * 0x44 counts the preview entries, 0x48 is the layout menu object (vtable
 * Unk803C34B8's), 0x4C the screen, 0x50 the state, 0x54 a value copied from
 * lbl_804BF5A0, 0x58 the menu background model and 0x5C the layout.
 */
class RPSportsPhysicalPreviewScene : public RPSysScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPSportsPhysicalPreviewScene();

    virtual void Configure() override;    // at 0x44
    virtual void LoadResource() override; // at 0x48
    virtual void Reset() override;        // at 0x4C
    virtual void Calculate() override;    // at 0x50
    virtual void Exit() override;         // at 0x54
    virtual void UserDraw() override;     // at 0x5C

public:
    u32 mUnk44;                 // at 0x44
    Unk803C34B8* mpMenu;        // at 0x48
    RPGrpScreen* mpScreen;      // at 0x4C
    s32 mState;                 // at 0x50
    RPSysSystemWinMgr* mpWinMgr; // at 0x54
    RPSportsMenuBgModel* mpMenuBgModel; // at 0x58
    RPSysLayout* mpLayout;      // at 0x5C
};

//! @}

#endif
