#ifndef RP_GOL_MAP_OBJ_MATO_PIN_H
#define RP_GOL_MAP_OBJ_MATO_PIN_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf map object (the flag pin of the target cup)
 *
 * fabricated: the class has no name in the binary. Its constructor is
 * in RPGolMapObjMatoPin.cpp and its vtable holds one slot, the destructor.
 * Evidence for the layout: the constructor calls the base class's
 * constructor (RPGolMapObjBase) first, the field manager walks
 * these objects 0x70 bytes apart, the byte at 0x50 decides whether the pin is
 * calculated (fn_802C6E70), and the constructor stores three RPSysEffect
 * handles at 0x64, 0x68 and 0x6C.
 */
class RPGolMapObjMatoPin : public RPGolMapObjBase {
public:
    RPGolMapObjMatoPin();
    virtual ~RPGolMapObjMatoPin() {} // at 0x8

    u8 unk50;                  // at 0x50
    char unk51[0x54 - 0x51];
    const f32 (*mUnk54)[4];    // at 0x54 (placement matrix, or NULL)
    nw4r::math::VEC3 mUnk58;   // at 0x58 (the placed position, raised by 0.5 in y)
    RPSysEffect* mpEffects[3]; // at 0x64
};

//! @}

#endif
