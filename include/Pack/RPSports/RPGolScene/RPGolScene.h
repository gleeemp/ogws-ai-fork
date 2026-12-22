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
 * @details Its vtable is __vt__10RPGolScene, at 0x803C7718: EGG::Scene's and
 * RPSysScene's slots up to taskAsync hold the base classes' implementations,
 * and the seven slots after taskAsync hold fn_8028DFF0, fn_8028DFE8,
 * fn_8028DFB0, fn_8028DFA8, fn_8028DF78, fn_8028DF74 and fn_8028DF80.
 *
 * TODO(fork): those seven are this class's virtual functions, but nothing in
 * the binary names their slots, so the unit still defines them as free
 * functions. Declaring them here needs a name per slot first.
 */
class RPGolScene : public RPSportsBaseScene {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPGolScene(); // at 0x8

    //! The golf main object this scene runs: lbl_804BF850
    UnkGolMainObj* unk9C; // at 0x9C
};

//! @}

#endif
