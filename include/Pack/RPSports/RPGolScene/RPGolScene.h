#ifndef RP_SPORTS_GOL_SCENE_H
#define RP_SPORTS_GOL_SCENE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon.h>

//! @addtogroup rp_gol
//! @{

// Forward declarations
class UnkGolMainObj;

/**
 * @brief Sports Pack Golf scene
 */
class RPGolScene : public RPSportsBaseScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPGolScene(); // at 0x8

    virtual void OnConfigure();
    virtual void OnLoadResource();
    virtual void OnReset();
    virtual void OnCalculate();
    virtual void OnUserDraw();
    virtual void OnDebugDraw();
    virtual void OnExit();

    //! The golf main object this scene runs: lbl_804BF850
    UnkGolMainObj* unk9C; // at 0x9C
};

//! @}

#endif
