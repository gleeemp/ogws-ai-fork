#ifndef RP_GOL_MAP_OBJ_MATO_PIN_H
#define RP_GOL_MAP_OBJ_MATO_PIN_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjMato.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf map object (the flag pin of the target cup)
 *
 * fabricated: the class has no name in the binary. Its constructor is
 * fn_802C72C4, its vtable __vt__22RPGolMapObjMatoPin, and evidence for the
 * layout: the constructor calls RPGolMapObjNode's constructor first, the field
 * manager walks these objects 0x70 bytes apart (RPGolFieldManager.cpp, offsets
 * 0x84), the byte at 0x50 decides whether the pin is calculated
 * (fn_802C6E70), and the constructor stores three RPSysEffect handles at 0x64,
 * 0x68 and 0x6C.
 */
class RPGolMapObjMatoPin : public RPGolMapObjNode {
public:
    u8 unk50;                  // at 0x50
    u8 unk51[0x64 - 0x51];
    RPSysEffect* mpEffects[3]; // at 0x64
};

//! @}

#endif
