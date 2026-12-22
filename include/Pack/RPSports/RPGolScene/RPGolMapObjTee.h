#ifndef RP_GOL_MAP_OBJ_TEE_H
#define RP_GOL_MAP_OBJ_TEE_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf map object (the tee)
 *
 * fabricated: named after the unit that holds its constructor. The field
 * manager keeps an array of them, 0x54 bytes apart.
 */
class RPGolMapObjTee : public RPGolMapObjBase {
public:
    RPGolMapObjTee();
    virtual ~RPGolMapObjTee() {} // at 0x8

    s32 mUnk50; // at 0x50
};

//! @}

#endif
