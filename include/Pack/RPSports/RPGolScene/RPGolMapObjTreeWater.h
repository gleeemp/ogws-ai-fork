#ifndef RP_GOL_MAP_OBJ_TREE_WATER_H
#define RP_GOL_MAP_OBJ_TREE_WATER_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf map object (a tree standing in water)
 *
 * fabricated: named after the unit that holds its functions. It adds nothing to
 * the base class; the field manager keeps an array of them.
 */
class RPGolMapObjTreeWater : public RPGolMapObjBase {
public:
    virtual ~RPGolMapObjTreeWater() {} // at 0x8
};

//! @}

#endif
