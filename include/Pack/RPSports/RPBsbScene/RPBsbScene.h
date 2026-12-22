#ifndef RP_SPORTS_BSB_SCENE_H
#define RP_SPORTS_BSB_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

// Forward declarations
class RPBsbEnvironment;
class Unk8024E6D8FxHook;
class Unk8027A510Obj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Sports Pack Baseball scene
 */
class RPBsbScene : public RPSportsBaseScene {
public:
    virtual ~RPBsbScene(); // at 0x8

    void* mpUnk9C;              // at 0x9C
    Unk8027A510Obj* mpUnkA0;    // at 0xA0
    Unk8024E6D8FxHook* mpUnkA4; // at 0xA4
};

//! @}

#endif
