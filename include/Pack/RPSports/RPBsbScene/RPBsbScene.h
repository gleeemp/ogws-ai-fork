#ifndef RP_SPORTS_BSB_SCENE_H
#define RP_SPORTS_BSB_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

// Forward declarations
class Unk803C17F8;
class RPBsbEnvironment;
class RPBsbSndFxSetup;
class Unk8027A510Obj;

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Sports Pack Baseball scene
 */
class RPBsbScene : public RPSportsBaseScene {
public:
    virtual ~RPBsbScene(); // at 0x8

    virtual void OnConfigure();
    virtual void OnLoadResource();
    virtual void OnReset();
    virtual void OnCalculate();
    virtual void OnUserDraw();
    virtual void OnDebugDraw();
    virtual void OnExit();

    Unk803C17F8* mpUnk9C;     // at 0x9C
    Unk8027A510Obj* mpUnkA0;    // at 0xA0
    RPBsbSndFxSetup* mpUnkA4; // at 0xA4
};

//! @}

#endif
