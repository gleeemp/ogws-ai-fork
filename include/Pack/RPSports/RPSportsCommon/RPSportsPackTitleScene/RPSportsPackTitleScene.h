#ifndef RP_SPORTS_COMMON_PACK_TITLE_SCENE_H
#define RP_SPORTS_COMMON_PACK_TITLE_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility.h>

// Forward declarations
class RPSysMessage;
class Unk8020A110;
class Unk803C3508;
class Unk8020B294;

/**
 * @brief Button state wrapper held at 0x9C (placeholder name)
 * @details Constructed by fn_801D2684: mpState is the button state list
 * (Unk801D2580 in RPSports_801D1408.cpp), mUnk04 is the table
 * lbl_803C1D68. fn_801D2634/263C poll it.
 */
struct Unk801D2684 {
    void* mpState; // at 0x0
    u32 mUnk04;    // at 0x4
};

//! @addtogroup rp_sports
//! @{

/**
 * @brief Sports Pack title screen scene
 */
class RPSportsPackTitleScene : public RPUtlLoadSaveDataScene {
public:
    virtual ~RPSportsPackTitleScene(); // at 0x8

    struct UnkStruct {
        u32 unk0; // at 0x0
        u32 unk4; // at 0x4
        u32 unk8; // at 0x8

        UnkStruct() : unk0(0), unk4(0), unk8(0) {}
    };

    UnkStruct unk54[4];          // at 0x54
    RPSysMessage* mpMessage84;   // at 0x84
    RPSysMessage* mpMessage88;   // at 0x88
    Unk8020A110* mpUnk8C;        // at 0x8C
    Unk803C3508* mpUnk90;        // at 0x90
    Unk8020B294* mpUnk94;        // at 0x94
    s32 mUnk98;                  // at 0x98
    Unk801D2684* mpUnk9C;        // at 0x9C
};

//! @}

#endif
